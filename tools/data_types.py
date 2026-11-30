"""The C side of data objects: externs, struct layouts, and a definition in a
unit's declared type from splat's bytes (own_data.py, move_data.py).
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import data_to_c  # noqa: E402
import move_data  # noqa: E402
from names import is_func  # noqa: E402

UNINIT = {"bss", "sbss"}
ALIGNED = re.compile(r"\s*__attribute__\(\(aligned\((\d+)\)\)\)")
EXT_STMT = re.compile(r"^[ \t]*extern\s+((?:[^;(){}]|__attribute__\(\(\w+(?:\([^()]*\))?\)\))*?);[^\n]*\n?", re.M)
ATTR = re.compile(r"\s*__attribute__\(\(\w+(?:\([^()]*\))?\)\)")
FIRST = re.compile(r"^(?P<spec>(?:\w+\s+)*?\w+)\s*(?P<ptr>\**)\s*(?P<name>\w+)\s*(?P<dims>(?:\[[^\]]*\]\s*)*)"
                   r"(?P<attr>__attribute__\(\(.*\)\))?\s*$")
REST = re.compile(r"^\s*(?P<ptr>\**)\s*(?P<name>\w+)\s*(?P<dims>(?:\[[^\]]*\]\s*)*)(?P<attr>__attribute__\(\(.*\)\))?\s*$")


def externs(text):
    """name -> dict(spec, ptr, dims [str], single, start, end, stmt)."""
    out = {}
    for m in EXT_STMT.finditer(text):
        parts = ATTR.sub("", m.group(1)).split(",")
        f = FIRST.match(parts[0].strip())
        if not f:
            continue
        decls = [f] + [REST.match(p) for p in parts[1:]]
        if any(d is None for d in decls):
            continue
        for d in decls:
            out.setdefault(d.group("name"), []).append(dict(
                spec=f.group("spec"), ptr=d.group("ptr"),
                dims=[x.strip()[1:-1].strip() for x in re.findall(r"\[[^\]]*\]", d.group("dims"))],
                single=len(decls) == 1, start=m.start(), end=m.end(), stmt=m.group(0)))
    return out


def headers_text():
    return "".join(p.read_text() for p in sorted((ROOT / "include").rglob("*.h")))


def def_line(text, name):
    """The data unit's one-line definition of name: (start, end, line)."""
    for m in re.finditer(rf"^(?!\s*(?:extern|#|/\*|typedef))[^\n;(]*\b{re.escape(name)}\b\s*(?:\[[^\]]*\])*"
                         rf"[^\n;]*;[^\n]*$", text, re.M):
        return m.start(), m.end(), m.group(0)
    return None


def labels_of(unit, kind):
    asm = ROOT / "asm/data/game/data" / f"{Path(unit).stem}.{kind}.s"
    if not asm.exists():
        return {}
    return {lab[0]: lab for lab in data_to_c.parse(asm)}


def typed_def(rec, own_ext, hdr_ext, labels, local, owner_text):
    """((definition, extra declarations), where) or (None, reason)."""
    n = rec["name"]
    for where, ex in (("owner", own_ext), ("header", hdr_ext)):
        if n in ex:
            if len(ex[n]) > 1:
                return None, "several externs"
            e = ex[n][0]
            break
    else:
        return None, "no extern"
    spec, ptr, dims = e["spec"], e["ptr"], e["dims"]
    words = spec.split()
    base = words[-1]
    if base in ("struct", "union", "enum"):
        return None, "tagged type"
    size = rec["size"]
    u = def_line((ROOT / rec["unit"]).read_text(), n)
    attr = ALIGNED.search(u[2]) if u else None
    attr = f" __attribute__((aligned({attr.group(1)})))" if attr else ""
    if any(d == "" for d in dims[1:]):
        return None, "unsized inner dimension"
    es0 = move_data.type_size(base, ptr, owner_text) if not dims else None
    if not dims and es0 is not None and size != es0:
        # a scalar on an object carve sized to the next label: the rest is
        # padding when it is zero and no code reaches into it
        if size < es0:
            return None, "view: smaller than its type"
        if rec.get("reach", 0) >= es0:
            return None, "code reaches past its type"
    if rec["section"] in UNINIT:
        if dims and dims[0] == "":
            rest = "".join(f"[{d}]" for d in dims[1:])
            es = move_data.type_size(base, ptr, owner_text) if not rest else None
            if es and size % es == 0:
                ds = f"[{size // es:#x}]"
            else:
                ds = f"[{size:#x} / sizeof({spec}{' ' + ptr if ptr else ''}{rest})]" + rest
        else:
            ds = "".join(f"[{d}]" for d in dims)
        return (f"{spec} {ptr}{n}{ds}{attr};", []), where
    if len(dims) > 1:
        return None, "initialised, several dimensions"
    lab = labels.get(n)
    if lab is None:
        return None, "no splat label"
    need = set()
    items = lab[2]
    es = move_data.type_size(base, ptr, owner_text)
    num = lambda v: re.fullmatch(r"-?(0x[0-9A-Fa-f]+|\d+)", v)
    if not dims and es and es % 4 == 0 and all(i[0] == "word" for i in items) \
            and 4 * len(items) > es and all(num(i[1]) and int(i[1], 0) == 0 for i in items[es // 4:]):
        items = items[:es // 4]
    elif not dims and es:
        # cut the items at the type's size, if that falls on an item and the rest is zero
        width = {"word": 4, "short": 2, "byte": 1}
        acc, cut = 0, None
        for k, i in enumerate(items):
            if acc == es:
                cut = k
                break
            acc += width.get(i[0], 10 ** 6)
        if cut is not None and all(i[0] in width and num(i[1]) and int(i[1], 0) == 0 for i in items[cut:]):
            items = items[:cut]
    cache = data_to_c.struct_scalar.__defaults__[0]
    data_to_c.struct_scalar("")
    added = {k: v for k, v in local.items() if k not in cache}
    cache.update(added)
    try:
        d = data_to_c.define(n, items, {n: {(base, ptr, bool(dims))}}, False, need, lab[3])
    finally:
        for k in added:
            cache.pop(k, None)
    shape = re.match(rf"{re.escape(base)}\s*{re.escape(ptr)}\s*{re.escape(n)}\s*(\[)?", d) if d else None
    quals = " ".join(words[:-1])
    if shape is None or bool(shape.group(1)) != bool(dims):
        d = None if ptr else struct_init(n, base, dims, quals, items, owner_text, need)
        if d is None:
            return None, "type does not fit"
    elif quals:
        d = f"{quals} {d}"
    if attr:
        d = d.replace(" = ", f"{attr} = ", 1)
    ext = [f"void {s}(void);" if is_func(s) else f"extern u8 {s}[];"
           for s in sorted(need) if not re.search(rf"\b{s}\b", owner_text)]
    return (d, ext), where


TYPEDEF_STRUCT = re.compile(r"typedef\s+struct\s*\w*\s*\{(?P<body>[^{}]*)\}\s*(?P<name>\w+)\s*"
                            r"(?:__attribute__\(\(\w+(?:\([^()]*\))?\)\)\s*)?;")
MEMBER = re.compile(r"^(?P<type>(?:(?:unsigned|signed|const|volatile)\s+)*\w+)\s+(?P<decls>[^;]+)$")


def struct_defs(text):
    return {m.group("name"): m.group("body") for m in TYPEDEF_STRUCT.finditer(text)}


def layout(t, defs, depth=0):
    """(size, align, [(offset, scalar type, ptr)]) of a type, or None for one
    this cannot lay out (bitfields, unions, nested anonymous structs)."""
    if t in data_to_c.ESZ or t in ("u64", "s64"):
        n = data_to_c.ESZ.get(t, 8)
        return n, n, [(0, t, "")]
    if t not in defs or depth > 8:
        return None
    off, align, flat = 0, 1, []
    for d in defs[t].split(";"):
        d = " ".join(d.split())
        if not d:
            continue
        m = MEMBER.match(d)
        if not m or ":" in d or "(" in d:
            return None
        mt = m.group("type").split()[-1]
        for v in m.group("decls").split(","):
            v = v.strip()
            vm = re.fullmatch(r"(\**)\s*\w+\s*((?:\[[^\]]+\]\s*)*)", v)
            if not vm:
                return None
            k = 1
            for dim in re.findall(r"\[([^\]]+)\]", vm.group(2)):
                try:
                    k *= int(dim, 0)
                except ValueError:
                    return None
            if vm.group(1):
                es, ea, ef = 4, 4, [(0, mt, "*")]
            else:
                lo = layout(mt, defs, depth + 1)
                if lo is None:
                    return None
                es, ea, ef = lo
            off = (off + ea - 1) // ea * ea
            align = max(align, ea)
            for i in range(k):
                flat += [(off + i * es + o, st, sp) for o, st, sp in ef]
            off += es * k
    size = (off + align - 1) // align * align
    return size, align, flat


TYPEDEF_UNION = re.compile(r"typedef\s+union\s*\w*\s*\{(?P<body>[^{}]*)\}\s*(?P<name>\w+)\s*;")


def union_member(base, text, defs):
    """(member name, its layout) of a typedef'd union: the first member that
    covers the whole union with plain scalars (a u128 has no C literal; a
    designated initialiser `.member` picks another view of the same bytes)."""
    bodies = {m.group("name"): m.group("body") for m in TYPEDEF_UNION.finditer(headers_text() + text)}
    if base not in bodies:
        return None
    members = []
    for d in bodies[base].split(";"):
        d = " ".join(d.split())
        if not d:
            continue
        m = MEMBER.match(d)
        if not m or ":" in d:
            return None
        for v in m.group("decls").split(","):
            vm = re.fullmatch(r"(\w+)\s*((?:\[[^\]]+\]\s*)*)", v.strip())
            if not vm:
                return None
            k = 1
            for dim in re.findall(r"\[([^\]]+)\]", vm.group(2)):
                k *= int(dim, 0)
            lo = layout(m.group("type").split()[-1], defs)
            members.append((vm.group(1), (lo[0] * k, lo[1], [(o + i * lo[0], st, sp) for i in range(k) for o, st, sp in lo[2]]) if lo else None))
    size = max((lo[0] for _, lo in members if lo), default=0)
    for name, lo in members:
        if lo and lo[0] == size and all(st != "u128" for _, st, _ in lo[2]):
            return name, lo
    return None


def struct_init(n, base, dims, quals, items, text, need):
    """A brace-elided initialiser for a struct type from splat's bytes, or None."""
    defs = struct_defs(headers_text())
    defs.update(struct_defs(text))
    um = union_member(base, text, defs)
    lo = um[1] if um else layout(base, defs)
    if lo is None or lo[0] == 0:
        return None
    size, _, flat = lo
    data, syms = data_to_c.obj_bytes(items, False)
    if dims:
        if len(data) % size:
            # zero padding to the object's alignment after the last element
            cut = len(data) // size * size
            if not cut or any(data[cut:]) or any(a >= cut for a in syms):
                return None
            data = data[:cut]
        count = len(data) // size
    elif len(data) == size or (len(data) > size and not any(data[size:])
                               and all(a < size for a in syms)):
        count = 1           # (zero padding to the object's alignment after it)
        data = data[:size]
    else:
        return None
    vals, per = [], []
    for k in range(count):
        one = []
        for o, st, sp in flat:
            a = k * size + o
            es = 4 if sp else data_to_c.ESZ.get(st, 8)
            sub = {0: syms[a]} if a in syms else {}
            if any(x in syms for x in range(a + 1, a + es)):
                return None
            if st in ("u64", "s64"):
                if sub:
                    return None
                one.append(f"{int.from_bytes(data[a:a + 8], 'little'):#x}")
                continue
            v = data_to_c.values(st, sp, data[a:a + es], sub, need)
            if v is None:
                return None
            one.append(v[0])
        per.append(one)
    if um:
        # a union: each element as its plain-scalar member
        vals = [f"{{ .{um[0]} = {{ {', '.join(one)} }} }}" for one in per]
    else:
        vals = [v for one in per for v in one]
    q = f"{quals} " if quals else ""
    dim = f"[{count:#x}]" if dims else ""
    body = ", ".join(vals)
    if um and not dims:
        body = vals[0][2:-2]                # one union: { .w = { ... } }
    return f"{q}{base} {n}{dim} = {{ {body} }};"
