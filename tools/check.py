#!/usr/bin/env python3
"""ROM view and match check for the built ELF.

    tools/check.py rom build/sta.elf build/sta.rom   write the PT_LOAD bytes
    tools/check.py verify build/sta.rom               SHA-1 against config/sha1sums.txt

The SHA-1 in config/sha1sums.txt is the one definition of a match: no copy of
the retail image is needed.
"""
import hashlib
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parent.parent


def rom_view(elf_path: str) -> bytes:
    with open(elf_path, "rb") as f:
        e = ELFFile(f)
        loads = [s for s in e.iter_segments() if s["p_type"] == "PT_LOAD"]
        if len(loads) != 1:
            sys.exit(f"{elf_path}: expected one PT_LOAD segment, got {len(loads)}")
        return loads[0].data()


def expected_sha1(name: str) -> str:
    for line in (ROOT / "config/sha1sums.txt").read_text().splitlines():
        parts = line.split("#", 1)[0].split()
        if len(parts) == 2 and parts[1] == name:
            return parts[0]
    sys.exit(f"no SHA-1 for {name} in config/sha1sums.txt")


def verify(rom_path: str) -> None:
    got = Path(rom_path).read_bytes()
    want = expected_sha1("sta.rom")
    if hashlib.sha1(got).hexdigest() == want:
        print(f"{rom_path}: OK (matches retail)")
        return
    print(f"{rom_path}: MISMATCH (SHA-1 {hashlib.sha1(got).hexdigest()}, size {len(got):#x};"
          f" retail SHA-1 {want})")
    sys.exit(1)


if __name__ == "__main__":
    cmd = sys.argv[1]
    if cmd == "rom":
        Path(sys.argv[3]).write_bytes(rom_view(sys.argv[2]))
    elif cmd == "verify":
        verify(sys.argv[2])
    else:
        sys.exit(__doc__)
