#!/usr/bin/env python3
"""Write a file's .rodata string objects as the literals they were.

    tools/string_literals.py [src/game/X.c ...]

An object goes when only its own file names it and its bytes are one string
(or nothing names it and it is padding): its uses become the literal, under
`#pragma readonly_strings on` (else CodeWarrior puts literals in .sdata/.data).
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

DEF = re.compile(r"^(?:static )?(?:const )?(?:s8|u8|char|unsigned char|signed char|s32|int) (\w+)(?:\[[^\]\n]*\])+"
                 r"(?: __attribute__\(\((?:section\(\"\.rodata\"\)|aligned\(\d+\))\)\))* = ([^\n]*);[^\n]*\n", re.M)
PRAGMA = "#pragma readonly_strings on\n"


def value(ob, n):
    y = ob.byname.get(n)
    if y is None or not isinstance(y["st_shndx"], int) or ob.secs[y["st_shndx"]].name != ".rodata":
        return None
    if ob.rels.get(y["st_shndx"]):
        return None
    return ob.secs[y["st_shndx"]].data()[y["st_value"]:y["st_value"] + y["st_size"]]


def lit(b):
    s = b.rstrip(b"\0")
    if not s or b"\0" in s or len(b) == len(s) or any(c < 9 or c > 0x7e for c in s):
        return None
    t = s.decode().replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n").replace("\t", "\\t").replace("\r", "\\r")
    return None if re.search(r"[\x00-\x1f]", t) else f'"{t}"'


def sig(o, start):
    kinds, syms, rels = al.sig(o, start)
    return kinds, rels


def one(rel, tmp, names_in):
    p = ROOT / rel
    text = p.read_text()
    o = tmp / (re.sub(r"\W", "_", rel) + ".o")
    if '.rodata' not in text or od.compile_err(text, rel, o, False) is not None:
        return rel, 0, 0
    ob = ct.Obj(o)
    start = al.starts(ob)
    want = [None, None]
    for nm in (0, 1):
        if od.compile_err(text, rel, o, bool(nm)) is not None:
            return rel, 0, 0
        want[nm] = sig(o, start)
    cand = []
    for m in DEF.finditer(text):
        n = m.group(1)
        b = value(ob, n)
        if b is None or any(f != rel for f in names_in.get(n, ())):
            continue
        body = text[:m.start()] + text[m.end():]
        uses = [u for u in re.finditer(rf"\b{n}\b", re.sub(r"/\*.*?\*/", lambda x: " " * len(x[0]), body, flags=re.S))]
        ext = [u for u in re.finditer(rf"^extern[^\n;]*\b{n}\b[^\n;]*;\n", body, re.M)]
        code = [u for u in uses if not any(e.start() <= u.start() < e.end() for e in ext)]
        if any(body[u.start() - 1] == "&" for u in code):
            continue
        if code:
            q = lit(b)
            if q:
                cand.append((n, q, len(b)))
        elif not b.strip(b"\0"):
            cand.append((n, None, len(b)))

    def build(sel, cast):
        t = text
        for n, q, _ in sel:
            t = DEF.sub(lambda m: "" if m.group(1) == n else m.group(0), t)
            t = re.sub(rf"^extern[^\n;]*\b{n}\b[^\n;]*;\n", "", t, flags=re.M)
            if q:
                r = f"({cast}{q})" if cast else q
                t = re.sub(rf"\((?:void|s8|u8|char|const char|s32) \*\){n}\b", lambda m: r, t)
                t = re.sub(rf"\b{n}\b", lambda m: r, t)
        if any(q for _, q, _ in sel) and PRAGMA not in t:
            inc = [m.end() for m in re.finditer(r"^#include[^\n]*\n", t, re.M)]
            k = max([i for i in inc if i < 3000] or [0])
            t = t[:k] + PRAGMA + t[k:]
        return t

    def ok(t):
        return all(od.compile_err(t, rel, o, bool(nm)) is None and sig(o, start) == want[nm] for nm in (0, 1))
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
        for n in set(re.findall(r"\b(?:g\w*Rodata_|D_|pad_)[0-9A-F]{8}\b", p.read_text())):
            names_in.setdefault(n, set()).add(str(p.relative_to(ROOT)))
    files = sys.argv[1:] or [str(p.relative_to(ROOT)) for p in srcs if "/ee/" not in str(p) and "/data/" not in str(p)]
    tmp = Path(tempfile.mkdtemp(dir=ROOT / "build"))
    with ThreadPoolExecutor(24) as ex:
        res = list(ex.map(lambda f: one(f, tmp, names_in), files))
    for r in res:
        if r[2]:
            print(*r)
    print(sum(r[1] for r in res), "of", sum(r[2] for r in res))


if __name__ == "__main__":
    main()
