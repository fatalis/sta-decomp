#!/usr/bin/env python3
"""Drop NAME__as_PART aliases whose part can use the file's own declaration.

    tools/drop_aliases.py [src/game/X.c ...]

A merged unit (tools/merge_tu.py) keeps a part's own view of a name as
`#define NAME NAME__as_PART` + a declaration + `#undef NAME`. An alias goes
(its #define, declaration and #undef, and the suffix wherever it is used) when
the file then compiles to the same code and data, in the matching build, and
the NONMATCHING build still compiles. For a function the plain prototype may
get `void *` for its pointers, where the unit itself declares it (not a header
or the definition), so parts with different pointer types share it. A function the
file defines (or a header declares) keeps that prototype, and the part's calls
get casts where the two signatures differ. Parts of a name go together when they can, else one at a time.
"""
import re
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import check_data_twins as ct  # noqa: E402
import own_data as od  # noqa: E402

WHY = "--why" in sys.argv  # say what keeps each alias
USE = re.compile(r"\b([A-Za-z]\w*?)__as_(\w+)\b")


def drop(text, n, tags):
    for t in tags:
        a = f"{n}__as_{t}"
        # the region's #define ... #undef, the declaration, then the uses
        m = re.search(rf"^#define {n} {a}\n", text, re.M)
        if m:
            u = re.compile(rf"^#undef {n}\n", re.M).search(text, m.end())
            if u:
                text = text[:u.start()] + text[u.end():]
            text = text[:m.start()] + text[m.end():]
        text = re.sub(rf"^(?!#)[^\n(;={{}}]*\b{a}\b[^\n;{{}}]*;[^\n]*\n", "", text, count=1, flags=re.M)
        text = re.sub(rf"\b{a}\b", n, text)
    return text


def voidified(text, n):
    """The file's own one-line prototype of n with void * for its pointers."""
    m = re.search(rf"^(?:extern )?([A-Za-z][\w ]*?[ *]+){n}\(([^()\n]*)\);[^\n]*$", text, re.M)
    if not m:
        return None
    ret = "void *" if "*" in m.group(1) else m.group(1)
    ps = [("void *" if "*" in p else p.strip()) for p in m.group(2).split(",")]
    new = f"{ret}{n}({', '.join(ps)});"
    return None if new == m.group(0) else text[:m.start()] + new + text[m.end():]


def split_args(s):
    """Top-level comma split of an argument list, None when it is unbalanced."""
    out, depth, cur, quote = [], 0, "", ""
    i = 0
    while i < len(s):
        c = s[i]
        if quote:
            if c == "\\":
                cur += c
                i += 1
                c = s[i]
            elif c == quote:
                quote = ""
        elif c in "\"'":
            quote = c
        elif c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        if c == "," and not depth and not quote:
            out.append(cur)
            cur = ""
        else:
            cur += c
        i += 1
    if depth or quote:
        return None
    return out + [cur] if cur.strip() or out else []


def close(text, i):
    """Index of the parenthesis closing the one at i."""
    depth, quote = 0, ""
    while i < len(text):
        c = text[i]
        if quote:
            if c == "\\":
                i += 1
            elif c == quote:
                quote = ""
        elif c in "\"'":
            quote = c
        elif c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
            if not depth:
                return i
        i += 1
    return None


def ptype(p):
    """The type of one parameter; its name goes, if it has one."""
    p = re.sub(r"/\*.*?\*/", "", p).strip()
    if "(" in p or "[" in p:
        return None
    m = re.match(r"^(.*[\w*]\s*[\s*])([A-Za-z_]\w*)$", p, re.S)
    if m and m.group(2) not in ("int", "char", "short", "long", "float", "double", "unsigned", "signed") \
            and m.group(1).strip() not in ("struct", "union", "const", "unsigned", "signed", "volatile"):
        p = m.group(1)
    return re.sub(r"\s+", " ", re.sub(r"\s*\*\s*", " *", p)).strip().replace("* *", "**")


def proto(text, name):
    """(return type, [types] or None for (), start) of name's definition, else its prototype."""
    best = None
    for m in re.finditer(rf"^((?:extern |static |inline )*)([A-Za-z_][\w ]*?[ *]+){name}\(([^;{{}}]*?)\)\s*([;{{])", text, re.M):
        if m.group(2).split()[0] in ("return", "else", "goto", "case", "typedef"):
            continue
        ps = m.group(3).strip()
        types = None if not ps else [] if ps == "void" else [ptype(p) for p in split_args(ps) or [ps]]
        ret = re.sub(r"\s+", " ", re.sub(r"\s*\*\s*", " *", m.group(2))).strip()
        head = text[m.start(2):m.end(3)] + ");"
        if best is None or (m.group(4) == "{" and not best[4]):
            best = (ret, types, m.start(), head, m.group(4) == "{")
    return best


MARK = "/*@cast*/"


def slim(text, ok):
    """Take out the casts cast_calls added that make no difference."""
    while MARK in text:
        i = text.index(MARK)
        rest = text[i + len(MARK):]
        bare = text[:i] + rest[close(rest, 0) + 1:]
        m = re.match(r"\((\w+(?:(?:->|\.)\w+)*)\)(?=[,)])", bare[i:])
        if m:
            bare = bare[:i] + m.group(1) + bare[i + m.end():]
        text = bare if ok(bare) else text[:i] + rest
    return text


def cast_calls(text, n, tag):
    """Drop one alias, casting at its calls where its signature is not n's."""
    a = f"{n}__as_{tag}"
    mine = proto(text, a)
    real = proto(text, n)
    if real is None or not real[4]:
        for inc in re.findall(r'^#include "([^"]+)"', text, re.M):
            for h in (ROOT / "include" / inc, ROOT / "src/game" / inc):
                if h.exists() and (r := proto(h.read_text(), n)):
                    real = r[:2] + (-1,) + r[3:4] + (True,)
    if mine is None or real is None or not real[4] or real[1] is None or None in real[1]:
        return None
    # the calls: by the alias, or by the plain name inside the #define region
    at = {m.start() for m in re.finditer(rf"\b{a}\b(?=\()", text)}
    d = re.search(rf"^#define {n} {a}\n", text, re.M)
    if d:
        u = re.compile(rf"^#undef {n}\n", re.M).search(text, d.end())
        end = u.start() if u else len(text)
        at |= {m.start() for m in re.finditer(rf"\b{n}\b(?=\()", text[:end]) if m.start() > d.end()}
    # the declaration is not a call
    dm = re.search(rf"^(?!#)[^\n(;={{}}]*\b{a}\b[^\n;{{}}]*;", text, re.M)
    at = sorted((i for i in at if not (dm and dm.start() <= i < dm.end())), reverse=True)
    if not at:
        return None
    for i in at:
        o = text.index("(", i)
        e = close(text, o)
        args = split_args(text[o + 1:e]) if e else None
        if args is None or len(args) != len(real[1]) or (mine[1] is not None and len(mine[1]) != len(args)):
            return None
        for k, t in enumerate(real[1]):
            m = mine[1][k] if mine[1] is not None else None
            if m == t or (m is None and "*" not in t):
                continue
            c = "void *" if "*" in t else t if "*" in m else m
            arg = args[k].strip()
            simple = re.fullmatch(r"&?\w+(?:(?:->|\.)\w+|\[\w+\])*", arg)
            lead = args[k][:len(args[k]) - len(args[k].lstrip())]
            old = re.match(r"\(\w[\w ]*\**\)(?=&?\w)", arg)
            if old and "*" in t and not old.group(0).startswith("(sizeof") and "*" in old.group(0):
                arg = arg[old.end():]  # the part's own pointer cast
                simple = re.fullmatch(r"&?\w+(?:(?:->|\.)\w+|\[\w+\])*", arg)
            args[k] = f"{lead}{MARK}({c}){arg}" if simple else f"{lead}{MARK}({c})({arg})"
        # a statement's value is not used, so only a used one needs its type
        stmt = re.search(r"[;{}]\s*$", text[:i]) and text[e + 1] == ";"
        call = f"{n}({','.join(args)})"
        if mine[0] != real[0] and mine[0] != "void" and not stmt:
            call = f"{MARK}({mine[0]}){call}"
            if text[e + 1:e + 3] == "->" or text[e + 1] in "[.":
                call = f"({call})"
        # the plain name is free in calls nested in this one's arguments too
        text = text[:i] + call + text[e + 1:]
    fwd = None
    first = re.search(rf"\b{a}\b", text).start()
    if real[2] > first and not re.search(rf"^(?:extern )?[A-Za-z][\w ]*?[ *]+{n}\([^;{{}}]*\);", text[:first], re.M):
        fwd = real[3]
    if fwd:
        # declared before its definition: in the alias declaration's place
        text = re.sub(rf"^(?!#)([^\n(;={{}}]*\b{a}\b[^\n;{{}}]*;[^\n]*\n)", lambda m: fwd.replace("\n", " ") + "\n" + m.group(1),
                      text, count=1, flags=re.M)
    return drop(text, n, [tag])


def sig(o):
    return (od.norm_code(o), [(s.name, s["sh_size"], s["sh_addralign"], s.data() if s["sh_type"] != "SHT_NOBITS" else b"")
                              for s in o.secs if re.match(r"\.(data|rodata|bss|sdata|sbss)$", s.name)])


def one(rel, tmp):
    p = ROOT / rel
    t0 = text = p.read_text()
    names = {}
    for m in USE.finditer(text):
        names.setdefault(m.group(1), {})[m.group(2)] = 1
    if not names:
        return rel, 0, 0, None
    o = tmp / (re.sub(r"\W", "_", rel) + ".o")
    if od.compile_err(text, rel, o, False) is not None:
        return rel, 0, 0, "does not compile as it is"
    want = sig(ct.Obj(o))

    def ok(t):
        return t is not None and od.compile_err(t, rel, o, False) is None and sig(ct.Obj(o)) == want
    gone, total = 0, sum(len(v) for v in names.values())
    for n, tags in names.items():
        left = list(tags)
        for form in (lambda t: t, lambda t: voidified(t, n)):
            v = form(drop(text, n, left))
            if ok(v):
                text, gone, left = v, gone + len(left), []
                break
        for t in list(left) if len(left) > 1 else []:
            for form in (lambda x: x, lambda x: voidified(x, n)):
                v = form(drop(text, n, [t]))
                if ok(v):
                    text, gone = v, gone + 1
                    left.remove(t)
                    break
        for t in left:
            v = cast_calls(text, n, t)
            if ok(v):
                text, gone = slim(v, ok), gone + 1
            elif WHY:
                e = v and od.compile_err(v, rel, o, False)
                print("WHY", rel, n, t, "shape" if v is None else "code" if e is None else "err " + str(e)[150:700].replace("\n", " "))
    if text == t0:
        return rel, 0, total, None
    if od.compile_err(text, rel, o, True) is not None:
        return rel, 0, total, "NONMATCHING does not compile"
    p.write_text(text)
    return rel, gone, total, None


def main():
    files = [a for a in sys.argv[1:] if a != "--why"] or [str(p.relative_to(ROOT)) for p in sorted((ROOT / "src/game").rglob("*.c"))
                             if "/data/" not in str(p) and not p.name.startswith(".")]
    tmp = Path(tempfile.mkdtemp(dir=ROOT / "build"))
    with ThreadPoolExecutor(24) as ex:
        res = list(ex.map(lambda f: one(f, tmp), files))
    for rel, g, n, why in sorted(res, key=lambda r: -r[1]):
        if g or why:
            print(f"{rel}: {g} of {n}" + (f" ({why})" if why else ""))
    print(f"{sum(r[1] for r in res)} of {sum(r[2] for r in res)} aliases dropped", file=sys.stderr)


if __name__ == "__main__":
    main()
