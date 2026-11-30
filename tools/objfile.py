"""Compiled objects: reading them, and compiling a changed source to one.

Used by own_data.py, drop_align.py, const_rodata.py and string_literals.py.
"""
import collections
import re
import struct
import subprocess
from pathlib import Path

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

ROOT = Path(__file__).resolve().parent.parent
INIT = {".data", ".rodata", ".sdata"}


class Obj:
    def __init__(self, path):
        self.f = open(path, "rb")
        self.e = ELFFile(self.f)
        self.secs = list(self.e.iter_sections())
        self.syms = list(self.e.get_section_by_name(".symtab").iter_symbols())
        self.byname = {s.name: s for s in self.syms if s.name and s["st_shndx"] != "SHN_UNDEF"}
        self.rels = collections.defaultdict(list)       # section index -> [(offset, type, sym)]
        for s in self.secs:
            if isinstance(s, RelocationSection):
                for r in s.iter_relocations():
                    self.rels[s["sh_info"]].append((r["r_offset"], r["r_info_type"], self.syms[r["r_info_sym"]],
                                                    r.entry.get("r_addend")))

    def blob(self, name):
        """(kind, size, bytes, [(offset, type, target)]) of a defined object, or None."""
        s = self.byname.get(name)
        if s is None:
            return None
        size = s["st_size"]
        if s["st_shndx"] in ("SHN_COMMON", 0xFF03):      # 0xFF03: small common (ee-gcc)
            return ("bss", size, b"", [])
        sec = self.secs[s["st_shndx"]]
        kind = "init" if sec.name in INIT else "bss"
        if kind == "bss":
            return (kind, size, b"", [])
        data = bytearray(sec.data()[s["st_value"]:s["st_value"] + size])
        rels = []
        for off, typ, tsym, add in self.rels[s["st_shndx"]]:
            o = off - s["st_value"]
            if not 0 <= o < size:
                continue
            if tsym["st_info"]["type"] == "STT_SECTION" or not tsym.name:
                # section-relative: name the object it points into
                a = (add if add is not None else struct.unpack_from("<I", data, o)[0])
                target = self.object_at(tsym["st_shndx"], a)
                if add is None:
                    data[o:o + 4] = b"\0\0\0\0"
            else:
                target = (tsym.name, 0)
                if add is None:
                    target = (tsym.name, struct.unpack_from("<i", data, o)[0])
                    data[o:o + 4] = b"\0\0\0\0"
            rels.append((o, typ, target))
        return (kind, size, bytes(data), sorted(rels, key=lambda r: r[0]))

    def object_at(self, shndx, addr):
        best = None
        for s in self.syms:
            if s["st_shndx"] == shndx and s.name and s["st_info"]["type"] in ("STT_OBJECT", "STT_NOTYPE", "STT_FUNC") \
                    and s["st_value"] <= addr < s["st_value"] + max(s["st_size"], 1):
                best = (s.name, addr - s["st_value"])
        if best is None:
            # past every symbol's end (a jump table into a function the C made
            # shorter): the nearest symbol before it
            cands = [s for s in self.syms if s["st_shndx"] == shndx and s.name and "." not in s.name
                     and s["st_value"] <= addr
                     and s["st_info"]["type"] in ("STT_OBJECT", "STT_NOTYPE", "STT_FUNC")]
            if cands:
                s = max(cands, key=lambda s: (s["st_value"], s["st_info"]["type"] == "STT_FUNC",
                                              not s.name.startswith("__gnu")))
                best = (s.name, addr - s["st_value"])
        return best or (f"?{shndx}", addr)


def compare(a, b):
    """'' if two blobs agree, else what differs."""
    if a is None or b is None:
        return "not defined" + (" in the owner" if a is None else " in the data unit")
    if a[0] != b[0]:
        # zeros are zeros, initialised or not
        z = lambda x: x[0] == "bss" or (not any(x[2]) and not x[3])
        if not (z(a) and z(b) and a[1] == b[1]):
            return f"section {a[0]} vs {b[0]}"
        return ""
    if a[1] < b[1] and (b[0] == "bss" or (not any(b[2][a[1]:]) and all(o < a[1] for o, _, _ in b[3]))):
        # the owner's type; the data unit's object also held the zero padding
        # up to the next label
        b = (b[0], a[1], b[2][:a[1]], b[3])
    if a[1] != b[1]:
        return f"size {a[1]:#x} vs {b[1]:#x}"
    if a[2] != b[2]:
        i = next(i for i in range(len(a[2])) if a[2][i] != b[2][i])
        return f"bytes differ at +{i:#x}"
    if [(o, t) for o, t, _ in a[3]] != [(o, t) for o, t, _ in b[3]]:
        return "relocation offsets differ"
    for (o, _, x), (_, _, y) in zip(a[3], b[3]):
        if x != y:
            return f"+{o:#x} points at {x[0]}+{x[1]:#x} vs {y[0]}+{y[1]:#x}"
    return ""


def compile_err(text, own, out):
    """Compile text as the source own (its flags go by path): None if it
    compiles to out, else the compiler's output."""
    probe = (ROOT / own).with_name(f".split_probe_{Path(own).name}")
    probe.write_text(text)
    try:
        # compile_c.sh writes ee-gcc's .s beside the object, at a path from the root
        r = subprocess.run([str(ROOT / "tools/compile_c.sh"), str(probe.relative_to(ROOT)),
                            str(Path(out).resolve().relative_to(ROOT))],
                           cwd=ROOT, capture_output=True, text=True)
        return None if r.returncode == 0 else r.stdout + r.stderr
    finally:
        probe.unlink()


def norm_code(o):
    """Every .text section: bytes and relocations by name."""
    out = []
    for k, s in enumerate(o.secs):
        if s.name.startswith(".text"):
            rel = []
            for off, typ, sym, add in o.rels[k]:
                nm = sym.name if sym.name and sym["st_info"]["type"] != "STT_SECTION" else f"?{sym['st_shndx']}"
                nm = re.sub(r"__as_\w+$", "", re.sub(r"^@\d+", "@", nm))
                rel.append((off, typ, "?" if nm.startswith("?") else nm))
            out.append((s.name, s.data(), rel))
    return out
