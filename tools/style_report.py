#!/usr/bin/env python3
"""How far the game C is from reading like source: counts of what decompiling leaves.

    tools/style_report.py            totals over src/game (data/ left out)
    tools/style_report.py --files    per file, worst first
    tools/style_report.py --write    the totals into docs/ROADMAP.md

The counts are regex counts: good for a trend, not exact.
"""
import collections
import datetime
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ADDR = r"_00[0-9A-F]{6}"
PATS = [
    ("local typedef struct/union", r"^typedef (?:struct|union)"),
    ("type names with an address", rf"^(?:\}}|typedef struct[^\n]*\}})[^;\n]*?\b\w+_\d{ADDR}_*;"),
    ("pad members", r"\bpad\w*\["),
    ("`*(T *)(p + N)`", r"\*\((?:const )?\w+ ?\*+\)\s*\([^()]*\+ ?(?:0x)?[0-9A-F]+\)"),
    ("`M2C_FIELD`", r"\bM2C_FIELD\b"),
    ("extern variables in .c", r"^\s*extern [^(\n]*;"),
    ("prototypes in .c", r"^(?:extern )?(?:\w+ )+\**\w+\([^(){};]*\);"),
    ("`static inline`", r"^static inline"),
    ("`#define` in .c", r"^\s*#define"),
    ("goto", r"\bgoto\b"),
    ("pi literals", r"\b(?:3\.14159|6\.2831)\d*"),
]


def strip(t):
    return re.sub(r"/\*.*?\*/", "", t, flags=re.S)


def conflicts(texts):
    protos, ext = collections.defaultdict(set), collections.defaultdict(set)
    for t in texts:
        for m in re.finditer(r"^(?:extern )?((?:\w+ )+\**)(\w+)\(([^(){};]*)\);", t, re.M):
            protos[m[2]].add(re.sub(r"\s", "", m[1] + m[3]))
        for m in re.finditer(r"^\s*extern ([\w ]+?[ *]+)(\w+)((?:\[[^\]]*\])*)\s*(?:__attribute__[^;]*)?;", t, re.M):
            ext[m[2]].add((m[1] + m[3]).replace(" ", ""))
    return [("prototypes spelled more than one way", sum(len(v) > 1 for v in protos.values())),
            ("externs typed more than one way", sum(len(v) > 1 for v in ext.values()))]


def main():
    files = [p for p in sorted((ROOT / "src/game").rglob("*.c")) if "/data/" not in str(p)]
    texts = {p: strip(p.read_text()) for p in files}
    count = {p: [len(re.findall(r, t, re.M)) for _, r in PATS] for p, t in texts.items()}
    if "--files" in sys.argv:
        for p in sorted(files, key=lambda p: -sum(count[p])):
            print(f"{sum(count[p]):5}", p.relative_to(ROOT / "src/game"), *count[p])
        return
    rows = [(n, sum(c[i] for c in count.values())) for i, (n, _) in enumerate(PATS)] + conflicts(texts.values())
    rows.append(("code files", len(files)))
    lines = [f"| {datetime.date.today()} | count |", "| --- | ---: |"] + [f"| {n} | {v:,} |" for n, v in rows]
    print("\n".join(lines))
    if "--write" in sys.argv:
        p = ROOT / "docs/ROADMAP.md"
        t = p.read_text()
        new, n = re.subn(r"(<!-- style:start -->\n).*?(<!-- style:end -->)",
                         lambda m: m[1] + "\n".join(lines) + "\n" + m[2], t, flags=re.S)
        if not n:
            sys.exit("docs/ROADMAP.md: no <!-- style:start --> block")
        p.write_text(new)


if __name__ == "__main__":
    main()
