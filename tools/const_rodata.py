#!/usr/bin/env python3
"""Define .rodata objects as const instead of with section(".rodata").

    tools/const_rodata.py [--why] [src/game/X.c ...]

CodeWarrior writes a const object to .rodata by itself. The definition and the
file's own extern become const (uses get a cast back where they need one), and
the change stays only when every section, symbol and relocation lands in the
same place in both builds (tools/drop_align.py's test).
"""
import re
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import check_data_twins as ct  # noqa: E402
import drop_align as al  # noqa: E402
import own_data as od  # noqa: E402

SEC = ' __attribute__((section(".rodata")))'
DEF = re.compile(r'^(?!extern|#|typedef)([^\n=;]*?)\b(\w+)((?:\[[^\]\n]*\])*)((?: __attribute__\(\([^\n]*?\)\)\)?)*) =', re.M)
WHY = "--why" in sys.argv


def forms(text, n):
    """The file with n const and no section attribute, plainest first."""
    m = next((m for m in DEF.finditer(text) if m.group(2) == n and SEC in m.group(4)), None)
    if not m:
        return
    head = m.group(1)
    c = head if re.search(r"\bconst\b", head) else ("" + head + "const " if head.rstrip().endswith("*") else "const " + head)
    if head.startswith("static "):
        c = "static const " + head[7:] if "const" not in head else head
    d = f"{c}{n}{m.group(3)}{m.group(4).replace(SEC, '')} ="
    plain = text[:m.start()] + head + n + m.group(3) + m.group(4).replace(SEC, "") + " =" + text[m.end():]
    if "const" in head:
        yield plain
    t = text[:m.start()] + d + text[m.end():]
    ext = re.compile(rf"^extern (?!const\b)([^\n;(]*\b{n}\b[^\n;]*;)", re.M)

    def const_ext(x):
        b = x.group(1)
        star = re.match(rf"([^\n;]*\*\s*){n}\b", b)
        return "extern " + (b[:star.end(1)] + "const " + b[star.end(1):] if star else "const " + b)
    e = ext.search(t)
    if not e:
        yield t
        return
    te = ext.sub(const_ext, t)
    yield te
    ty = re.match(rf"extern ([^\n;]*?)\b{n}((?:\[[^\]]*\])*)", e.group(0))
    if ty and "*" not in ty.group(1):
        base = ty.group(1).strip()
        dims = re.findall(r"\[[^\]]*\]", ty.group(2))
        cast = f"(({base} *){n})" if len(dims) == 1 else f"(({base} (*){''.join(dims[1:])}){n})" if dims else f"(*({base} *)&{n})"
        out = []
        for line in te.split("\n"):
            if re.match(rf"(extern|/\*|#define|#undef)", line) or re.match(r"[^\s{}][^\n]*= ", line):
                out.append(line)
            else:
                out.append(re.sub(rf"\b{n}\b", cast, line))
        yield "\n".join(out)


def one(rel, tmp):
    p = ROOT / rel
    t0 = text = p.read_text()
    names = [m.group(2) for m in DEF.finditer(text) if SEC in m.group(4)]
    if not names:
        return rel, 0, 0, []
    o = tmp / (re.sub(r"\W", "_", rel) + ".o")
    if od.compile_err(text, rel, o, False) is not None:
        return rel, 0, len(names), [("*", "does not compile")]
    start = al.starts(ct.Obj(o), rel)
    want = []
    for nm in (False, True):
        if od.compile_err(text, rel, o, nm) is not None:
            return rel, 0, len(names), [("*", "NM")]
        want.append(al.sig(o, start))
    last = [""]

    def ok(t):
        for nm in (False, True):
            e = od.compile_err(t, rel, o, nm)
            if e is not None:
                last[0] = "ERR " + re.sub(r"\s+", " ", str(e))[120:330]
                return False
            g = al.sig(o, start)
            if g != want[nm]:
                w = want[nm]
                ks = [k for k in w[0] if g[0].get(k) != w[0][k]] + [k for k in g[0] if k not in w[0]]
                last[0] = "sections " + " ".join(ks) if ks else "symbols" if g[1] != w[1] else "relocs"
                return False
        return True
    gone, why = 0, []
    # all at once first: definition order may only work out together
    for pick in range(3):
        t = text
        for n in names:
            fs = list(forms(t, n))
            if fs:
                t = fs[min(pick, len(fs) - 1)]
        if ok(t):
            p.write_text(t)
            return rel, len(names), len(names), []
    for n in names:
        for f in forms(text, n):
            if ok(f):
                text, gone = f, gone + 1
                break
        else:
            why.append((n, last[0]))
    if text != t0:
        p.write_text(text)
    return rel, gone, len(names), why


def main():
    files = [a for a in sys.argv[1:] if not a.startswith("--")] or \
        [str(p.relative_to(ROOT)) for p in sorted((ROOT / "src/game").rglob("*.c")) if "/ee/" not in str(p)]
    tmp = Path(tempfile.mkdtemp(dir=ROOT / "build"))
    with ThreadPoolExecutor(24) as ex:
        res = list(ex.map(lambda f: one(f, tmp), files))
    for rel, g, n, why in res:
        if n:
            print(f"{rel}: {g} of {n}")
            for w in why if WHY else ():
                print("   ", *w)
    print(sum(r[1] for r in res), "of", sum(r[2] for r in res))


if __name__ == "__main__":
    main()
