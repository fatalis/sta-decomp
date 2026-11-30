#!/usr/bin/env python3
"""Spell game prototypes and extern globals as their definitions do, where the
change is safe. Run it after the declarations are in their final places.

    tools/unify_protos.py dry            count what would change (no edits)
    tools/unify_protos.py run [FILE...]  change the units (default: every src/game unit)

A name's canonical spelling is its definition's: a function body or a file-scope
variable definition, when every type it names is declared in include/. A
declaration in another unit is replaced only where the change is one the
definition can justify:
  - the same type at each position, or
  - a pointer where the definition has a pointer to a named type (never a typed
    pointer made void *, never a pointer made an integer), or
  - an incomplete array the definition sizes ([] -> [N]), or
  - another parameter list, when the definition's pointers name types.
Each unit keeps its change only if its object's code, data and symbols are the
same as before (type_views.signature); a change the compiler rejects is dropped.
The rest is left: argument order, width and sign differences, and a definition whose
type is a builtin. Those are the matching knobs (docs/ROADMAP.md).

The names left, and what they differ in, are written to build/unify_protos_left.txt.
"""
import collections
import concurrent.futures as cf
import re
import sys
import tempfile
from pathlib import Path

import clang.cindex as ci

sys.path.insert(0, str(Path(__file__).resolve().parent))
import objfile  # noqa: E402
import type_views as v  # noqa: E402

K, TK, SC = v.K, ci.TypeKind, ci.StorageClass
ROOT = v.ROOT
INC = str(ROOT / "include") + "/"
GAME = ROOT / "src/game"
MODE = sys.argv[1] if len(sys.argv) > 1 else "dry"
ONLY = [ROOT / f for f in sys.argv[2:]] or None
if MODE not in ("dry", "run"):
    sys.exit(__doc__)


def strip_comments(t):
    t = re.sub(r"/\*.*?\*/", " ", t, flags=re.S)
    t = re.sub(r"//[^\n]*", " ", t)
    return re.sub(r"\s+", " ", t).strip()


def top_decls(p, text):
    tu, _ = v.parse(p, text)
    out = []
    for c in tu.cursor.get_children():
        if v.here(c, p) and c.kind in (K.FUNCTION_DECL, K.VAR_DECL):
            out.append(("fn" if c.kind == K.FUNCTION_DECL else "var", c.spelling, c))
    return out


def span(c, text):
    """Byte span of a declaration through its ';', None if it declares several names."""
    data = text.encode()
    s = c.extent.start.offset
    e = data.index(b";", c.extent.end.offset) + 1
    seg = strip_comments(data[s:e].decode(errors="replace"))
    d = 0
    for ch in seg:
        d += ch in "([{"
        d -= ch in ")]}"
        if ch == "," and d == 0:
            return None
    return s, e


def var_text(c, text):
    """extern text of a variable definition: type and name, no initializer."""
    s, e = span(c, text)
    t = strip_comments(text.encode()[s:e].decode())
    d, cut = 0, len(t)
    for i, ch in enumerate(t):
        d += ch in "([{"
        d -= ch in ")]}"
        if ch == "=" and d == 0:
            cut = i
            break
    decl = re.sub(r"^(static|extern)\s+", "", t[:cut].strip().rstrip(";").strip())
    return "extern " + decl + ";"


def fn_text(c, text):
    body = [x for x in c.get_children() if x.kind == K.COMPOUND_STMT]
    if not body:
        return None
    head = strip_comments(text.encode()[c.extent.start.offset:body[0].extent.start.offset].decode())
    return re.sub(r"^(static|inline)\s+", "", head).rstrip() + ";"


def named_decls(t):
    while t.kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY):
        t = t.get_pointee() if t.kind == TK.POINTER else t.element_type
    if t.kind in (TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO):
        return None
    d = t.get_declaration()
    return [] if d.kind == ci.CursorKind.NO_DECL_FOUND else [d]


def headers_for(c):
    types = [c.result_type] + [a.type for a in c.get_arguments()] if c.kind == K.FUNCTION_DECL else [c.type]
    hs = set()
    for t in types:
        ds = named_decls(t)
        if ds is None:
            return None
        for d in ds:
            f = d.location.file
            if f is None or not f.name.startswith(INC):
                return None
            hs.add(f.name[len(INC):])
    return hs


def collect(files):
    defs, per_unit = collections.defaultdict(list), {}
    for p in files:
        text = p.read_text()
        ds = top_decls(p, text)
        per_unit[p] = (text, ds)
        for kind, name, c in ds:
            if kind == "fn" and c.is_definition() and c.storage_class != SC.STATIC:
                defs[name].append((p, kind, c, text))
            elif kind == "var" and c.storage_class not in (SC.EXTERN, SC.STATIC):
                defs[name].append((p, kind, c, text))
    return defs, per_unit


def canon_of(found):
    if len(found) != 1:
        return None, "several definitions"
    p, kind, c, text = found[0]
    hs = headers_for(c)
    if hs is None:
        return None, "type not in include/"
    t = fn_text(c, text) if kind == "fn" else var_text(c, text)
    if t is None:
        return None, "no body"
    return (kind, c, t, hs), ""


BUILTIN = {"void", "char", "s8", "u8", "s16", "u16", "s32", "u32", "s64", "u64", "s128", "u128", "f32", "f64",
           "int", "unsigned int", "short", "unsigned short", "long", "unsigned long", "float", "double",
           "signed char", "unsigned char", "long long", "unsigned long long"}


def named_base(t):
    """The innermost type under pointers and arrays, spelled as declared, is a named type."""
    while t.kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY):
        t = t.get_pointee() if t.kind == TK.POINTER else t.element_type
    s = re.sub(r"\bconst\b", "", t.spelling).strip()
    return s not in BUILTIN


def pos_kind(o, k):
    """How a declared type o relates to the canonical k: same, ptr (a pointer to a named type
    where the definition has one), arr (an incomplete array the definition completes), or other."""
    o, k = o.get_canonical(), k.get_canonical()
    if o.spelling == k.spelling:
        return "same"
    if o.kind == TK.POINTER and k.kind == TK.POINTER:
        return "ptr" if named_base(k) else "other"
    if o.kind == TK.INCOMPLETEARRAY and k.kind == TK.CONSTANTARRAY and o.element_type.get_canonical().spelling == \
            k.element_type.get_canonical().spelling:
        return "arr"
    return "other"


def join(t, n):
    """A declarator in this repo's style: Actor *a, s32 a."""
    if not n:
        return t
    return t + n if t.endswith("*") else f"{t} {n}"


def fn_proto(c, canon, orig):
    """canonical prototype text with this declaration's parameter names; None if not expressible."""
    ret = canon.result_type.spelling
    if "(" in ret or "[" in ret:
        return None
    oa = list(orig.get_arguments())
    ps = []
    for i, a in enumerate(canon.get_arguments()):
        t = a.type.spelling
        if "(" in t or "[" in t:
            return None
        ps.append(join(t, oa[i].spelling if i < len(oa) else ""))
    return f"{join(ret, orig.spelling)}({', '.join(ps) or 'void'});"


def judge(orig, canon_c):
    """'same', 'replace', or None (leave)."""
    if orig.kind == K.FUNCTION_DECL:
        oa, ca = list(orig.get_arguments()), list(canon_c.get_arguments())
        if len(oa) != len(ca):
            # another parameter list: the definition's, when its pointers name types (the gate
            # checks that the callers still compile to the same code)
            pts = [canon_c.result_type] + [a.type for a in ca]
            if all(t.get_canonical().kind != TK.POINTER or named_base(t) for t in pts):
                return "replace"
            return None
        ks = [pos_kind(orig.result_type, canon_c.result_type)] + [pos_kind(x.type, y.type) for x, y in zip(oa, ca)]
    else:
        ks = [pos_kind(orig.type, canon_c.type)]
    if all(k == "same" for k in ks):
        return "same"
    if all(k in ("same", "ptr", "arr") for k in ks):
        return "replace"
    return None


def process(p, canon, text0, ds0):
    rel = str(p.relative_to(ROOT))
    names = []
    for kind, name, c in ds0:
        if name in canon and name not in names:
            names.append(name)
    if not names:
        return rel, None, []
    tmp = Path(tempfile.mkdtemp(dir=ROOT / "build"))
    o = tmp / "o.o"
    try:
        if objfile.compile_err(text0, rel, o) is not None:
            return rel, "base does not compile", []
        want_sig = v.signature(o)
        text, log = text0, []
        for name in names:
            kind_c, canon_c, ctext, hs = canon[name]
            ds = top_decls(p, text)
            todo = []
            for kind, n, c in ds:
                if n != name or c.storage_class == SC.STATIC or (kind == "fn" and c.is_definition()):
                    continue
                j = judge(c, canon_c)
                if j == "replace":
                    if kind == "fn":
                        ntext = fn_proto(c, canon_c, c)
                    else:
                        ntext = ctext
                    if ntext is None:
                        log.append((name, "not expressible"))
                        continue
                    todo.append((c, ntext))
                elif j is None:
                    log.append((name, "other types"))
            if not todo:
                continue
            spans = [(span(c, text), t) for c, t in todo]
            if any(s is None for s, _ in spans):
                log.append((name, "several names in one declaration"))
                continue
            new = text.encode()
            for (s, e), t in sorted(spans, key=lambda x: -x[0][0]):
                new = new[:s] + t.encode() + new[e:]
            new = new.decode()
            why = None
            for cand in (new, add_includes(new, hs)):
                e = objfile.compile_err(cand, rel, o)
                if e is not None:
                    why = "compile: " + re.sub(r"\s+", " ", e)[-150:]
                    continue
                if v.signature(o) != want_sig:
                    why = "code changes"
                    continue
                text, why = cand, None
                break
            log.append((name, "ok" if why is None else why))
        if text != text0:
            p.write_text(text)
        return rel, None, log
    finally:
        for x in tmp.iterdir():
            x.unlink()
        tmp.rmdir()


def add_includes(text, hs):
    need = [h for h in sorted(hs) if f'"{h}"' not in text and f"<{h}>" not in text]
    if not need:
        return text
    ms = list(re.finditer(r"^#include [^\n]*\n", text, re.M))
    at = ms[-1].end() if ms else 0
    return text[:at] + "".join(f'#include "{h}"\n' for h in need) + text[at:]


if __name__ == "__main__":
    files = sorted(GAME.rglob("*.c"))
    defs, per_unit = collect(files)
    canon, why = {}, collections.Counter()
    for name, found in defs.items():
        r, reason = canon_of(found)
        if r is None:
            why[reason] += 1
            continue
        canon[name] = r
    print("canonical", len(canon), dict(why))
    if MODE == "dry":
        cnt = collections.Counter()
        for p, (text, ds) in per_unit.items():
            for kind, name, c in ds:
                if name in canon and c.storage_class != SC.STATIC and not (kind == "fn" and c.is_definition()):
                    cnt[judge(c, canon[name][1]) or "left"] += 1
        print("declarations", dict(cnt))
        sys.exit(0)
    todo = [(p, per_unit[p]) for p in (ONLY or files)]
    results, reasons, fails = collections.Counter(), collections.Counter(), []
    with cf.ThreadPoolExecutor(16) as ex:
        futs = [ex.submit(process, p, canon, text, ds) for p, (text, ds) in todo]
        for f in cf.as_completed(futs):
            rel, err, log = f.result()
            if err:
                print("SKIP", rel, err)
            for name, res in log:
                results["ok" if res == "ok" else "fail"] += 1
                if res != "ok":
                    reasons[res.split(":")[0]] += 1
                    fails.append(f"{name}\t{rel}\t{res}")
    print(dict(results), dict(reasons))
    (ROOT / "build/unify_protos_left.txt").write_text("\n".join(sorted(fails)) + "\n")
