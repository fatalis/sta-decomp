#!/usr/bin/env python3
"""Drop __attribute__((aligned(N))) where it changes nothing.

    tools/drop_align.py [src/game/X.c ...]

CodeWarrior aligns an object by its size (4 up to 4 bytes, 8 up to 15, 16
beyond). An attribute goes when the file's sections (bytes and alignment),
symbols and relocations stay where they are in both builds without it.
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

ATTR = re.compile(r" ?__attribute__\(\(aligned\(\d+\)\)\)")


ADDR = {m.group(1): int(m.group(2), 16) for f in ("symbol_addrs.txt", "symbol_addrs.carve.txt")
        for m in re.finditer(r"^(\w+) = 0x([0-9A-Fa-f]+)", (ROOT / "config" / f).read_text(), re.M)}


ROWS = {(m.group(3), m.group(2)): int(m.group(1), 16) + 0x100000 for m in re.finditer(
    r"^ +- \[0x([0-9A-Fa-f]+), (\.\w+), ([\w/]+)\]", (ROOT / "config/sta.jp.yaml").read_text(), re.M)}


def starts(ob, rel=""):
    """Where in 16 bytes each kind starts: where retail has its first object
    (or the unit's section, whose first object may be a literal)."""
    unit = re.sub(r"^src/|\.c$", "", rel)
    start, first = {k: a % 16 for (u, k), a in ROWS.items() if u == unit}, {}
    for k, s in enumerate(ob.secs):
        if s["sh_size"]:
            first.setdefault(s.name, k)
    for n, y in ob.byname.items():
        for name, k in first.items():
            if y["st_shndx"] == k and n in ADDR:
                start[name] = (ADDR[n] - y["st_value"]) % 16
    return start


def sig(o, start=None, rel=""):
    """What the file links as: each section kind's bytes, largest alignment, and
    where every symbol and relocation lands (an object has a section of its own)."""
    ob = ct.Obj(o)
    kinds, place = {}, {}
    start = starts(ob, rel) if start is None else start
    first = {}
    for k, s in enumerate(ob.secs):
        if s["sh_size"]:
            first.setdefault(s.name, k)
    for k, s in enumerate(ob.secs):
        if not re.match(r"\.(text|data|rodata|bss|sdata|sbss)$", s.name):
            continue
        if s["sh_size"] and first[s.name] == k:
            kinds[s.name + " first"] = (b"", s["sh_addralign"])  # what precedes the file's section
        buf, al = kinds.get(s.name, (b"\0" * start.get(s.name, 0), 1))
        a = s["sh_addralign"] or 1
        if start.get(s.name) is None and s["sh_size"]:
            buf += f"<{s.name} align {a}>".encode()  # address unknown: no change
        if s["sh_size"] and first[s.name] == k and start.get(s.name, 0) % a:
            buf += b"<moved>"  # the linker would move the whole section
        buf += b"\0" * (-len(buf) % a)
        place[k] = (s.name, len(buf))
        buf += s.data() if s["sh_type"] != "SHT_NOBITS" else b"\0" * s["sh_size"]
        kinds[s.name] = (buf, max(al, a))

    def at(shndx, off):
        n, b = place.get(shndx, (str(shndx), 0))
        return n, b + off
    syms = sorted((n, at(y["st_shndx"], y["st_value"]), y["st_size"], y["st_value"] if y["st_shndx"] == "SHN_COMMON" else 0)
                  for n, y in ob.byname.items() if not n.startswith(("@", ".")))
    rels = sorted(((at(k, off), typ, at(sym["st_shndx"], sym["st_value"]) if sym["st_shndx"] != "SHN_UNDEF" else (sym.name, 0),
                   add or 0) for k, rs in ob.rels.items() if k in place for off, typ, sym, add in rs), key=str)
    return {k: (b, a if start.get(k) is None else min(a, 16)) for k, (b, a) in kinds.items()}, syms, rels


def one(p, tmp):
    rel, text = str(p.relative_to(ROOT)), p.read_text()
    o = tmp / (re.sub(r"\W", "_", rel) + ".o")
    ms = list(ATTR.finditer(text))
    if not ms:
        return rel, 0, 0
    want = []
    for nm in (False, True):
        if od.compile_err(text, rel, o, nm) is not None:
            return rel, 0, len(ms)
        want.append(sig(o, rel=rel))

    def ok(t):
        return all(od.compile_err(t, rel, o, nm) is None and sig(o, rel=rel) == want[nm] for nm in (False, True))
    new, gone = text, 0
    for m in reversed(ms):
        t = new[:m.start()] + new[m.end():]
        if ok(t):
            new, gone = t, gone + 1
    if gone:
        p.write_text(new)
    return rel, gone, len(ms)


def main():
    files = [ROOT / a for a in sys.argv[1:]] or \
        [p for p in sorted((ROOT / "src/game").rglob("*.c")) if "/ee/" not in str(p) and not p.name.startswith(".")]
    tmp = Path(tempfile.mkdtemp(dir=ROOT / "build"))
    with ThreadPoolExecutor(24) as ex:
        res = list(ex.map(lambda f: one(f, tmp), files))
    print(f"{sum(r[1] for r in res)} of {sum(r[2] for r in res)} alignment attributes dropped")


if __name__ == "__main__":
    main()
