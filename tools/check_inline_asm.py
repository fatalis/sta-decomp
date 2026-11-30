#!/usr/bin/env python3
"""Inline-asm policy for game code (run by tools/compile_c.sh on each unit).

    tools/check_inline_asm.py [src/game/....c ...]

Inline asm is allowed for VU0 code only, and only as the body of a macro
defined in a header (include/ or src/game/), which the .c file then uses:
  * a .c file has no asm of its own, not even in a #define;
  * in a header, asm appears only in a #define, in the asm("..." : ...) form;
  * a VU0 instruction the assembler cannot write may be a .word of a COP2
    opcode;
  * every asm statement has a VU0 (COP2) instruction, and beyond those only
    the moves, quadword loads/stores and loop steps in HELPERS.
An lq/sq quadword copy with no VU0 instruction is allowed in include/game/vu0.h
only, ExitHandler's sync; ei in include/game/interrupt.h only, and the sync/bc0f
DMA wait in include/game/dma.h only. sqrt.s, rsqrt.s, any other sync, ei or bc0f
and the like stay refused, as does any other asm statement with no VU0
instruction. The headers are checked on every call.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
# header -> the one set of instructions an asm statement there may have with no
# VU0 instruction: Vu0_CopyQword's copy, ExitHandler, the DMA wait
EXCEPTIONS = {
    ROOT / "include/game/vu0.h": {"lq", "sq"},
    ROOT / "include/game/interrupt.h": {"sync", "ei"},
    ROOT / "include/game/dma.h": {"sync", "nop", "bc0f"},
}
ASM = re.compile(r"\b(?:__asm__|__asm|asm)\b")
QUALIFIED = re.compile(r"(?:\s*(?:__volatile__|__volatile|volatile)\b)?\s*\(")
TOKEN = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|/\*.*?\*/|//[^\n]*', re.S)
VU0 = re.compile(r"(?:lqc2|sqc2|qmtc2|qmfc2|ctc2|cfc2|v[a-z0-9]+)(?:\.(?:[xyzw]+|n?i))*$")
HELPERS = {"lq", "sq", "lwc1", "swc1", "mfc1", "mtc1", "move", "addi", "addiu", "bne", "bnez", "nop"}


def blank_comments(text: str) -> str:
    def sub(m):
        s = m.group()
        return re.sub(r"[^\n]", " ", s) if s[0] == "/" else s
    return TOKEN.sub(sub, text)


def blank_strings(text: str) -> str:
    def sub(m):
        s = m.group()
        return s if s[0] == "/" else s[0] + " " * (len(s) - 2) + s[-1]
    return TOKEN.sub(sub, text)


def check_statement(body: str, bare: str, at: int, header: Path) -> str | None:
    """body: macro text, bare: the same with string contents blanked."""
    m = QUALIFIED.match(bare, at)
    if not m:
        return "only the asm(\"...\" : ...) form is allowed"
    depth, end, i = 1, None, m.end()
    while i < len(bare) and depth:
        depth += {"(": 1, ")": -1}.get(bare[i], 0)
        if end is None and (depth == 0 or (bare[i] == ":" and depth == 1)):
            end = i
        i += 1
    if depth:
        return "asm statement does not end inside its macro"
    if re.search(r"[^\s\"]", bare[m.end():end]):
        return "the asm template must be string literals only"
    template = "".join(s[1:-1] for s in re.findall(r'"(?:\\.|[^"\\])*"', body[m.end():end]))
    vu0, ops = False, set()
    allowed = EXCEPTIONS.get(header, set())
    for line in re.split(r"\\n|\\r|;", template.replace("\\t", " ")):
        line = re.sub(r"^\s*(?:[\w.$%]+:\s*)+", "", line.split("#")[0]).strip()
        if not line or line.startswith(".set"):
            continue
        op = line.split()[0]
        ops.add(op)
        word = re.fullmatch(r"\.word\s+(0x[0-9A-Fa-f]{8})", line)
        if VU0.match(op) or (word and int(word[1], 16) >> 26 == 0x12):
            vu0 = True
        elif op not in HELPERS and op not in allowed:
            return f"`{op}` is not a VU0 instruction"
    if ops == allowed:
        return None
    for op in sorted(ops & (allowed - HELPERS)):
        return f"`{op}` is allowed only in this header's own exception"
    return None if vu0 else "asm statement has no VU0 instruction"


def check(path: Path) -> list[str]:
    raw = path.read_text(errors="replace")
    if not ASM.search(raw):
        return []
    text = blank_comments(raw)
    errors = []
    header = path.suffix == ".h"
    for m in re.finditer(r"(?:[^\n]*\\\n)*[^\n]*(?:\n|$)", text):
        body = re.sub(r"\\\n", "  ", m.group())
        bare = blank_strings(body)
        for a in ASM.finditer(bare):
            line = text.count("\n", 0, m.start()) + 1
            if not header:
                err = "inline asm is not allowed in a .c file (VU0 code: a macro in a header)"
            elif not re.match(r"\s*#\s*define\b", body):
                err = "inline asm outside a #define"
            else:
                err = check_statement(body, bare, a.end(), path)
            if err:
                errors.append(f"{path}:{line}: {err}")
    return errors


def main() -> None:
    files = [Path(a) for a in sys.argv[1:]]
    for d in ("include", "src/game"):
        files += sorted((ROOT / d).rglob("*.h"))
    errors = [e for f in files for e in check(f)]
    if errors:
        sys.exit("\n".join(errors))


if __name__ == "__main__":
    main()
