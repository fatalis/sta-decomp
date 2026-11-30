#!/usr/bin/env python3
"""Write a file's .rodata string objects as the literals they were.

    tools/string_literals.py [src/game/X.c ...]

An object goes when only its own file names it and its bytes are one string
(or nothing names it and it is padding): its uses become the literal
(compile_c.sh's `-str readonly` puts those in .rodata).
A change stays only when, in both builds, each section has the same bytes and
start alignment and each relocation points at the same place.
"""
import re
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import drop_align as al  # noqa: E402
import check_data_twins as ct  # noqa: E402
import own_data as od  # noqa: E402

DEF = re.compile(r"^(?:static )?(?:const )?(?:s8|u8|char|unsigned char|signed char|s32|u32|int|unsigned int) (\w+)(?:\[[^\]\n]*\])+"
                 r"(?: __attribute__\(\((?:section\(\"\.rodata\"\)|aligned\(\d+\))\)\))* = ([^\n]*);[^\n]*\n", re.M)
WHY = "--why" in sys.argv


def value(ob, n):
    y = ob.byname.get(n)
    if y is None or not isinstance(y["st_shndx"], int) or ob.secs[y["st_shndx"]].name != ".rodata":
        return None
    if ob.rels.get(y["st_shndx"]):
        return None
    return ob.secs[y["st_shndx"]].data()[y["st_value"]:y["st_value"] + y["st_size"]]


def lit(b, empty=False):
    s = b.rstrip(b"\0")
    if not s:
        return '""' if empty and len(b) in (1, 2, 4, 8) else None
    if b"\0" in s or len(b) == len(s):
        return None
    esc = {10: "\\n", 9: "\\t", 13: "\\r", 34: '\\"', 92: "\\\\"}
    if any(c < 32 and c not in esc for c in s):
        return None
    if any(c > 0x7e for c in s):
        try:
            s.decode("shift_jis")
        except UnicodeDecodeError:
            return None
    return '"' + "".join(esc.get(c) or (chr(c) if 32 <= c < 127 else f"\\{c:03o}") for c in s) + '"'


def sig(o, start):
    """drop_align's test, with .rodata taken without the zeros around it: they
    are padding when the objects there are literals (the ROM check tells)."""
    kinds, syms, rels = al.sig(o, start)
    buf, a = kinds.get(".rodata", (b"", 1))
    kinds = {k: v for k, v in kinds.items() if not k.startswith(".rodata")}
    lead = len(buf) - len(buf.lstrip(b"\0"))
    kinds[".rodata"] = (lead % 8, buf.strip(b"\0"))

    def mv(t):
        return (t[0], t[1] - lead) if isinstance(t, tuple) and t[0] == ".rodata" else t
    return kinds, sorted(((mv(a), b, mv(c), d) for a, b, c, d in rels), key=str)


def fourcc(ob, text, rel, names_in):
    """Four-character tags cut into an object per byte: (name, "TAGS"+i, size)."""
    rows = sorted((al.ADDR[m.group(1)], m.group(1)) for m in DEF.finditer(text) if m.group(1) in al.ADDR)
    out, k = [], 0
    while k + 3 < len(rows):
        g = rows[k:k + 4]
        v = [value(ob, n) for _, n in g]
        if all(v) and [a for a, _ in g] == [g[0][0] + i for i in range(4)] and [len(x) for x in v[:3]] == [1, 1, 1] \
                and not v[3][1:].strip(b"\0") and len(v[3]) > 1 \
                and not any(f != rel for _, n in g for f in names_in.get(n, ())):
            t = "".join(chr(x[0]) for x in v)
            if t.isprintable():
                out += [(n, f'"{t}"+{i}', len(v[i])) for i, (_, n) in enumerate(g)]
                k += 4
                continue
        k += 1
    return out


def one(rel, tmp, names_in):
    p = ROOT / rel
    text = p.read_text()
    o = tmp / (re.sub(r"\W", "_", rel) + ".o")
    if '.rodata' not in text or od.compile_err(text, rel, o, False) is not None:
        return rel, 0, 0
    ob = ct.Obj(o)
    start = al.starts(ob, rel)
    want = [None, None]
    for nm in (0, 1):
        if od.compile_err(text, rel, o, bool(nm)) is not None:
            return rel, 0, 0
        want[nm] = sig(o, start)
    cand = fourcc(ob, text, rel, names_in)
    tags = {n for n, _, _ in cand}
    for m in DEF.finditer(text):
        n = m.group(1)
        b = value(ob, n)
        if n in tags or b is None or any(f != rel for f in names_in.get(n, ())):
            continue
        body = text[:m.start()] + text[m.end():]
        uses = [u for u in re.finditer(rf"\b{n}\b", re.sub(r"/\*.*?\*/", lambda x: " " * len(x[0]), body, flags=re.S))]
        ext = [u for u in re.finditer(rf"^extern[^\n;]*\b{n}\b[^\n;]*;\n", body, re.M)]
        code = [u for u in uses if not any(e.start() <= u.start() < e.end() for e in ext)]
        if any(body[u.start() - 1] == "&" and body[u.end()] != "[" for u in code):
            continue
        if code:
            q = lit(b, True)
            if q:
                cand.append((n, q, len(b)))
        elif not b.strip(b"\0"):
            cand.append((n, None, len(b)))

    def build(sel, cast):
        t = text
        for n, q, _ in sel:
            t = DEF.sub(lambda m: "" if m.group(1) == n else m.group(0), t)
            t = re.sub(rf"^extern[^\n;]*\b{n}\b[^\n;]*;\n", "", t, flags=re.M)
            if q and "+" in q[-3:] and q[-1].isdigit() and q[-3] == '"':
                w, i = q[:-2], int(q[-1])
                t = re.sub(rf"\b{n}\[(\d+)\]", lambda m: f"{w}[{i + int(m.group(1))}]", t)
                t = re.sub(rf"(?:\((?:const )?s8 \*\)&?)?&?\b{n}\b", lambda m: w if i == 0 else f"({w} + {i})", t)
                continue
            if q:
                r = f"({cast}{q})" if cast else q
                t = re.sub(rf"\((?:void|s8|u8|char|const char|s32) \*\){n}\b", lambda m: r, t)
                t = re.sub(rf"\b{n}\b", lambda m: r, t)
        return t

    def ok(t):
        if WHY:
            e = od.compile_err(t, rel, o, False)
            if e is not None:
                print("   ", rel, "ERR", re.sub(r"\s+", " ", str(e))[100:400])
                return False
            g = sig(o, start)
            for k in want[0][0]:
                if g[0].get(k) != want[0][0][k]:
                    print("   ", rel, k, "\n      WANT", want[0][0][k], "\n      GOT ", g[0].get(k)) if len(str(want[0][0][k])) < 900 else print(rel, k)
            if g[1] != want[0][1]:
                print("   ", rel, "relocs", [x for x in g[1] if x not in want[0][1]][:2], [x for x in want[0][1] if x not in g[1]][:2])
        return all(od.compile_err(t, rel, o, bool(nm)) is None
                   and any(sig(o, {**start, ".rodata": r}) == want[nm] for r in (start.get(".rodata", 0), 0, 8)) for nm in (0, 1))
    if not any(q for _, q, _ in cand):
        return rel, 0, len(cand)
    sets = [cand, [c for c in cand if c[1]]]
    for cast in ("", "(s8 *)", "(void *)"):
        for sel in sets:
            t = build(sel, cast)
            if ok(t):
                p.write_text(t)
                return rel, len(sel), len(cand)
    # a run of them at either end
    n = len(cand)
    for size in range(n - 1, 0, -1):
        for i in ({0, n - size} if n > 8 else range(n - size + 1)):
            sel = cand[i:i + size]
            if not any(q for _, q, _ in sel):
                continue
            for cast in ("", "(s8 *)"):
                t = build(sel, cast)
                if ok(t):
                    p.write_text(t)
                    return rel, len(sel), n
    return rel, 0, n


def main():
    srcs = [p for p in sorted((ROOT / "src/game").rglob("*.c"))]
    names_in = {}
    for p in srcs + sorted((ROOT / "include").rglob("*.h")):
        for n in set(re.findall(r"\b(?:g\w*Rodata_|gStr\w*_|D_|pad_)[0-9A-F]{8}\b", p.read_text())):
            names_in.setdefault(n, set()).add(str(p.relative_to(ROOT)))
    files = [a for a in sys.argv[1:] if a != "--why"] or [str(p.relative_to(ROOT)) for p in srcs if "/ee/" not in str(p) and "/data/" not in str(p)]
    tmp = Path(tempfile.mkdtemp(dir=ROOT / "build"))
    with ThreadPoolExecutor(24) as ex:
        res = list(ex.map(lambda f: one(f, tmp, names_in), files))
    for r in res:
        if r[2]:
            print(*r)
    print(sum(r[1] for r in res), "of", sum(r[2] for r in res))


if __name__ == "__main__":
    main()
