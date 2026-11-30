#!/usr/bin/env python3
"""Local struct types: show them side by side, move them to one shared type.

    tools/type_views.py list [FILE ...]               every local record: size, fields
    tools/type_views.py find OFFSET[:BITS] [FILE ...] local records with a field there
    tools/type_views.py show FILE:TYPE ...            one offset table over them
    tools/type_views.py merge NAME[@SIZE] FILE:TYPE ...     print one struct that covers them
    tools/type_views.py migrate CANON FILE:TYPE ... [-- CANON FILE:TYPE ...] [--write]

Needs libclang and its Python bindings (a developer tool, not the build's): clang
parses each unit for a 32-bit MIPS ABI, so layouts and the type of every member
access are the compiler's, not a regex's.

migrate turns TYPE (a typedef in src/game/FILE.c) into CANON (a typedef in an
include/ header): type names, and each member access through TYPE, renamed by
offset to CANON's member of the same type there. It is done per function: the
ones whose unit keeps its code, data and symbols are kept (all at once, else one by one),
the rest keep TYPE and are listed with the reason. Types that point at or hold
each other go in one run. --cast also converts a member that is a pointer to a
local type (or a pointer held as an integer), with a cast at the use. The typedef goes when nothing
uses it any more. Without --write it only reports.
"""
import collections
import ctypes
import re
import sys
import tempfile
from pathlib import Path

import clang.cindex as ci

sys.path.insert(0, str(Path(__file__).resolve().parent))
import objfile  # noqa: E402

ROOT = objfile.ROOT
K = ci.CursorKind
ci.conf.lib.clang_getFileLocation.argtypes = [ci.SourceLocation] + [ctypes.c_void_p] * 4
# n32: 32-bit pointers and __int128
ARGS = ["-target", "mips64el-linux-gnuabin32", "-I", str(ROOT / "include"), "-D__MWERKS__", "-std=gnu89",
        "-w", "-Wno-everything", "-Wno-incompatible-pointer-types", "-Wno-int-conversion",
        "-Wno-implicit-function-declaration", "-Wno-return-type", "-ferror-limit=0"]


def units(files):
    if files:
        return [path(f) for f in files]
    return [p for p in sorted((ROOT / "src/game").rglob("*.c")) if "/data/" not in str(p)]


def path(f):
    return ROOT / "src/game" / (f if f.endswith(".c") else f + ".c")


def short(p):
    return str(p.relative_to(ROOT / "src/game"))[:-2]


def parse(p, text=None):
    tu = ci.Index.create().parse(str(p), args=ARGS, unsaved_files=[(str(p), text)] if text is not None else None)
    errors = [d for d in tu.diagnostics if d.severity >= 3]
    return tu, errors


def here(c, p):
    return c.location.file is not None and c.location.file.name == str(p)


def flat(t, base=0, prefix="", arrays=False):
    """[(bit offset, bit width, path, type)] of a record type, aggregates and their members."""
    out = []
    for f in t.get_canonical().get_fields():
        off = base + f.get_field_offsetof()
        anon = not f.spelling or "(" in f.spelling
        name = prefix + f.spelling
        width = f.get_bitfield_width() if f.is_bitfield() else f.type.get_size() * 8
        if not anon:
            out.append((off, width, name, f.type))
        if f.type.get_canonical().kind == ci.TypeKind.RECORD and not f.is_bitfield():
            out += flat(f.type, off, prefix if anon else name + ".", arrays)
        elif arrays:
            ct = f.type.get_canonical()
            if ct.kind == ci.TypeKind.CONSTANTARRAY and ct.element_count <= 16:
                el = ct.element_type
                for i in range(ct.element_count):
                    o = off + i * el.get_size() * 8
                    out.append((o, el.get_size() * 8, f"{name}[{i}]", el))
                    if el.get_canonical().kind == ci.TypeKind.RECORD:
                        out += flat(el, o, f"{name}[{i}].", arrays)
    return out


def is_pad(name):
    return re.fullmatch(r"_?(p[0-9A-Fa-fx]+|(pad|rest|unused)_?[0-9A-Fa-fx]*_?)", name.split(".")[-1]) is not None


def records(tu, p):
    """typedef name -> (cursor, record type) of the unit's own records."""
    out = {}
    for c in tu.cursor.get_children():
        if c.kind == K.TYPEDEF_DECL and here(c, p):
            t = c.underlying_typedef_type.get_canonical()
            if t.kind == ci.TypeKind.RECORD and t.get_declaration().location.file and \
                    t.get_declaration().location.file.name == str(p):
                out[c.spelling] = (c, t)
    return out


def spec(f):
    s = f.spelling
    return re.sub(r"\bstruct |\bunion ", "", s)


def field_text(x):
    off, w, name, t = x
    bit = f".{off % 8}" if off % 8 or w % 8 else ""
    return f"{off // 8:#x}{bit}:{spec(t)}{f':{w}' if bit or w % 8 else ''} {name}"


# ---- commands ---------------------------------------------------------------

def cmd_list(files):
    n = 0
    for p in units(files):
        tu, err = parse(p)
        for name, (_, t) in records(tu, p).items():
            n += 1
            print(f"{short(p)}:{name} {t.get_size():#x}:",
                  "; ".join(field_text(x) for x in flat(t) if not is_pad(x[2])))
    print(n, "records")


def cmd_find(at, files):
    off, _, w = at.partition(":")
    off = int(off, 0) * 8
    w = int(w) if w else None
    for p in units(files):
        tu, _ = parse(p)
        for name, (_, t) in records(tu, p).items():
            hit = [x for x in flat(t) if x[0] == off and (w is None or x[1] == w) and not is_pad(x[2])]
            if hit:
                print(f"{short(p)}:{name} {t.get_size():#x}: {field_text(hit[0])}")


def cmd_show(specs):
    table = collections.defaultdict(lambda: collections.defaultdict(list))
    sizes = collections.defaultdict(list)
    for s in specs:
        f, name = s.split(":")
        p = path(f)
        tu, _ = parse(p)
        t = records(tu, p)[name][1]
        sizes[t.get_size()].append(name)
        used = member_uses(tu, p, t)
        for x in flat(t):
            if not is_pad(x[2]) or x[2] in used:
                table[(x[0], x[1])][spec(x[3])].append(x[2])
    print("sizes:", ", ".join(f"{k:#x} x{len(v)}" for k, v in sorted(sizes.items())))
    for (off, w), ts in sorted(table.items()):
        o = f"{off // 8:#05x}" + (f".{off % 8}:{w}" if off % 8 or w % 8 else "")
        print(f"{o:12}", "; ".join(f"{t} x{len(v)} ({', '.join(sorted(set(v)))})" for t, v in ts.items()))


def member_uses(tu, p, t):
    decl = t.get_declaration()
    out = set()
    for c in tu.cursor.walk_preorder():
        if c.kind == K.MEMBER_REF_EXPR and c.referenced is not None and c.referenced.semantic_parent == decl:
            out.add(c.spelling)
    return out


# ---- merge ------------------------------------------------------------------

BASIC = {"signed char": "s8", "unsigned char": "u8", "char": "s8", "short": "s16", "unsigned short": "u16",
         "int": "s32", "unsigned int": "u32", "float": "f32", "long long": "s64", "unsigned long long": "u64",
         "double": "f64", "__int128": "s128", "unsigned __int128": "u128"}
KNOWN = {"Vec", "Mtx", "Flags8", "Bits8"}


def ctype(t):
    """(type text, dimensions) that means the same in a header, or None."""
    dims = []
    c = t
    while c.get_canonical().kind == ci.TypeKind.CONSTANTARRAY:
        c = c.get_canonical()
        dims.append(c.element_count)
        c = c.element_type
    n = re.sub(r"\b(const|volatile) ", "", spec(c))
    if n in KNOWN:
        return n, dims
    k = c.get_canonical()
    if k.kind == ci.TypeKind.POINTER:
        e, stars = k, ""
        while e.kind == ci.TypeKind.POINTER:
            e, stars = e.get_pointee().get_canonical(), stars + "*"
        b = BASIC.get(re.sub(r"\b(const|volatile) ", "", spec(e)))
        return (b + " " + stars if b else "s8 *"), dims
    b = BASIC.get(re.sub(r"\b(const|volatile) ", "", spec(k)))
    return (b, dims) if b else None


def leaves(t, used):
    """The members of a record a header can spell: (bit offset, width, type, dims, name, is bits)."""
    out = []

    def walk(t, base):
        for f in t.get_canonical().get_fields():
            off = base + f.get_field_offsetof()
            if f.is_bitfield():
                b = BASIC.get(spec(f.type.get_canonical()))
                out.append((off, f.get_bitfield_width(), b, [], f.spelling, f.type.get_canonical().get_size() * 8))
                continue
            c = ctype(f.type)
            if c and not (is_pad(f.spelling) and f.spelling not in used):
                out.append((off, f.type.get_size() * 8, c[0], c[1], f.spelling, 0))
            elif not c and f.type.get_canonical().kind == ci.TypeKind.RECORD:
                walk(f.type, off)
            elif not c and f.type.get_canonical().kind == ci.TypeKind.CONSTANTARRAY:
                out.append((off, f.type.get_size() * 8, "u8", [f.type.get_size()], f.spelling, 0))
    walk(t, 0)
    return out


def cmd_merge(head, specs):
    name, _, size = head.partition("@")
    fields, bits, sizes = {}, {}, []
    for s in specs:
        f, n = s.split(":")
        tu, _ = parse(path(f))
        t = records(tu, path(f))[n][1]
        sizes.append(t.get_size())
        used = member_uses(tu, path(f), t)
        run = []
        for off, w, ty, dims, nm, unit in leaves(t, used):
            if unit:
                run.append((off, w, ty, unit))
            elif nm not in ("",) and (off, ty, tuple(dims)) not in fields:
                # a trailing [1] or a filler array says little
                fields[(off, ty, tuple(dims))] = w
        units = {}
        for off, w, ty, unit in run:
            units.setdefault((off // unit * unit, ty, unit), []).append((off % unit, w))
        for k, v in units.items():
            bits.setdefault(k, set()).add(tuple(sorted(v)))
    size = int(size, 0) if size else max(sizes)
    items = [(off, w, ty, list(d), None) for (off, ty, d), w in fields.items()]
    for (off, ty, unit), vs in bits.items():
        for v in vs:
            items.append((off, unit, ty, [], v))
    # a smaller array at an offset where a longer one of the type starts
    items = [x for x in items if not any(y is not x and y[4] is None and x[4] is None and y[0] == x[0] and y[2] == x[2] and
                                         y[3] and x[3] and y[1] > x[1] for y in items)]
    items.sort(key=lambda x: (x[0], -x[1]))
    out, pos, i, seen = [], 0, 0, set()

    def ident(off, ty):
        n = f"x{off // 8:X}"
        sfx = {"f32": "f", "s32": "i", "u32": "u", "s16": "h", "u16": "uh", "s8": "c", "u8": "b", "Vec": "v", "Flags8": "g",
               "Mtx": "m", "Bits8": "t"}.get(ty, "p")
        if n not in seen:
            seen.add(n)
            return n
        while n + sfx in seen:
            sfx += "_"
        seen.add(n + sfx)
        return n + sfx

    def decl(x):
        off, w, ty, dims, b = x
        if b is None:
            return f"{ty}{'' if ty.endswith('*') else ' '}{ident(off, ty)}{''.join(f'[{d:#x}]' if d > 9 else f'[{d}]' for d in dims)};"
        parts, at = [], 0
        for o, bw in b:
            if o > at:
                parts.append(f"{ty} :{o - at};")
            bn = f"b{off // 8:X}_{o}" + (f"w{bw}" if bw > 1 else "")
            while bn in seen:
                bn += "_"
            seen.add(bn)
            parts.append(f"{ty} {bn}:{bw};")
            at = o + bw
        if at < w:
            parts.append(f"{ty} :{w - at};")
        return "struct { " + " ".join(parts) + " };"

    def pad(a, z):
        return f"u8 pad{a // 8:X}[{(z - a) // 8:#x}];"
    while i < len(items):
        a, z, j = items[i][0], items[i][0] + items[i][1], i + 1
        while j < len(items) and items[j][0] < z:
            z = max(z, items[j][0] + items[j][1])
            j += 1
        if a > pos:
            out.append("    " + pad(pos, a))
        grp = items[i:j]
        if len(grp) == 1:
            out.append("    " + decl(grp[0]))
        else:
            # alternatives: greedily, members that do not overlap share a struct
            alts = []
            for x in grp:
                for al in alts:
                    if al[-1][0] + al[-1][1] <= x[0]:
                        al.append(x)
                        break
                else:
                    alts.append([x])
            out.append(f"    union {{             /* {a // 8:#05x} */")
            for al in alts:
                if len(al) == 1 and al[0][0] == a:
                    out.append("        " + decl(al[0]))
                    continue
                txt, at = [], a
                for x in al:
                    if x[0] > at:
                        txt.append(f"u8 q{len(seen):X}_{at // 8:X}[{(x[0] - at) // 8:#x}];")
                        seen.add(f"q{len(seen)}")
                    txt.append(decl(x))
                    at = x[0] + x[1]
                out.append("        struct { " + " ".join(txt) + " };")
            out.append("    };")
        pos, i = z, j
    if size * 8 > pos:
        out.append("    " + pad(pos, size * 8))
    print(f"typedef struct {{\n" + "\n".join(out) + f"\n}} {name};")


# ---- migrate ----------------------------------------------------------------

def find_canon(tu, name):
    for c in tu.cursor.get_children():
        if c.kind == K.TYPEDEF_DECL and c.spelling == name:
            return c.underlying_typedef_type.get_canonical()
    return None


def header_of(canon):
    for h in sorted((ROOT / "include").rglob("*.h")):
        if re.search(rf"^(?:typedef\b.*)?\}}[^;\n]*\b{canon};|^typedef [^;{{]*\b{canon};", h.read_text(), re.M):
            return h.relative_to(ROOT / "include").as_posix()
    sys.exit(f"{canon}: no typedef in include/")


def shape(t, names={}):
    """A type up to what a member rename keeps: scalars by kind, arrays by element."""
    t = t.get_canonical()
    if t.kind in (ci.TypeKind.CONSTANTARRAY, ci.TypeKind.INCOMPLETEARRAY):
        return ("[]", shape(t.element_type, names))
    if t.kind == ci.TypeKind.POINTER:
        return ("*", shape(t.get_pointee(), names))
    if t.kind == ci.TypeKind.RECORD:
        n = t.get_declaration().hash
        return ("record", names.get(n, n))
    return (spec(t).replace("const ", "").replace("volatile ", ""),)


def file_offset(loc):
    """Where a token stands in the file, a macro's argument included."""
    f, l, c, o = (ctypes.c_void_p(), ctypes.c_uint(), ctypes.c_uint(), ctypes.c_uint())
    ci.conf.lib.clang_getFileLocation(loc, ctypes.byref(f), ctypes.byref(l), ctypes.byref(c), ctypes.byref(o))
    return o.value


def bytep(t):
    """A pointer to bytes, or to nothing in particular."""
    t = t.get_canonical()
    return t.kind == ci.TypeKind.POINTER and spec(t.get_pointee()) in ("signed char", "unsigned char", "char", "void")


def pick(cf, off, w, bits, ty, name, hashes):
    """CANON's path for a member at a bit offset, or (None, what is there)."""
    at = [x for x in cf if x[0] == off]
    if bits:
        same = [x for x in at if x[1] == w and w % 8 | (x[3].get_canonical().get_size() * 8 != w) and
                x[3].get_canonical().get_size() == ty.get_canonical().get_size()]
        same = same or [x for x in at if x[1] == w and x[3].get_canonical().get_size() == ty.get_canonical().get_size()]
    else:
        want = shape(ty, hashes)
        same = [x for x in at if x[1] % 8 == 0 and shape(x[3], hashes) == want and
                (x[1] == w or want[0] == "[]")]
    if not same and bits:       # the same bits of another base type (the object decides)
        same = [x for x in at if x[1] == w and (w % 8 or x[3].get_canonical().get_size() * 8 != w)]
    if not same and not bits and bytep(ty):
        same = [x for x in at if bytep(x[3])]
    if not same and not bits and spec(ty.get_canonical()) in ("int", "unsigned int"):
        same = [x for x in at if x[1] == 32 and spec(x[3].get_canonical()) in ("int", "unsigned int")]
    if same:
        # the one of the same name, else the shallowest
        same.sort(key=lambda x: (x[2].split(".")[-1] != name, x[2].count(".") + x[2].count("[")))
        return same[0][2], ""
    got = ", ".join(field_text(x) for x in at[:3]) or "nothing"
    return None, f"{name} at {off // 8:#x}: {spec(ty)}{f':{w}' if bits else ''}, {{CANON}} has {got}"


def word(t):
    """A pointer or a 32-bit integer."""
    t = t.get_canonical()
    return t.kind == ci.TypeKind.POINTER or spec(t) in ("int", "unsigned int")


def cast_member(cf, off, f, names, hashes, is_arg):
    """(before the expression, path, after it) for a member that is a pointer on one side."""
    if f.is_bitfield() or not word(f.type):
        return None
    at = [x for x in cf if x[0] == off and x[1] == 32 and word(x[3])]
    at.sort(key=lambda x: (x[3].get_canonical().kind != ci.TypeKind.POINTER, x[2].count(".")))
    if not at or not (at[0][3].get_canonical().kind == ci.TypeKind.POINTER or
                      f.type.get_canonical().kind == ci.TypeKind.POINTER):
        return None
    path, ct = at[0][2], at[0][3].get_canonical()
    ft = f.type.get_canonical()
    if is_arg and ft.kind == ci.TypeKind.POINTER and ct.kind == ci.TypeKind.POINTER and \
            ct.get_pointee().get_canonical().kind == ci.TypeKind.RECORD and not bytep(ft):
        want = shape(ft.get_pointee(), hashes)
        for x in flat(ct.get_pointee()):
            if x[0] == 0 and shape(x[3], hashes) == want:
                return "&", path, "->" + x[2]
    ty = re.sub(r"\b(\w+)\b", lambda m: names.get(m[1], m[1]), spec(f.type))
    if "(" in ty:
        return None
    return f"(({ty})", path, ")"


def edits(tu, p, text, names, canons):
    """group (function or declaration) -> ([(start, end, new)], [why not])."""
    data = text.encode()
    recs = records(tu, p)
    todo = {n: recs[n] for n in names if n in recs}
    decls = {t.get_declaration().hash: n for n, (_, t) in todo.items()}
    # a local record and its canon have one shape
    hashes = {t.get_declaration().hash: names[n] for n, (_, t) in todo.items()}
    hashes.update({canons[n].get_declaration().hash: names[n] for n in todo})
    flats = {n: flat(canons[n], arrays=True) for n in todo}
    out = collections.defaultdict(lambda: ([], []))

    def width(f):
        return f.get_bitfield_width() if f.is_bitfield() else f.type.get_size() * 8

    def base_of(c):
        k = [x for x in c.get_children() if x.kind.is_expression()]
        while k and k[0].kind in (K.UNEXPOSED_EXPR,) and len(list(k[0].get_children())) == 1:
            k = list(k[0].get_children())
        return k[0] if k else None

    def owner(c):
        par = c.referenced.semantic_parent if c.referenced is not None else None
        # members of anonymous records belong to what holds them
        return par.hash if par is not None else None

    def chain(c):
        """The member tokens from the local record down to c (a.b.c), or None."""
        ms, off = [], 0
        while True:
            ms.insert(0, c)
            off += c.referenced.get_field_offsetof()
            if owner(c) in decls:
                return ms, off
            b = base_of(c)
            if b is None or b.kind != K.MEMBER_REF_EXPR or b.referenced is None or \
                    b.type.get_canonical().kind != ci.TypeKind.RECORD:
                return None
            c = b

    args = set()
    for x in tu.cursor.walk_preorder():
        if x.kind == K.CALL_EXPR and here(x, p):
            for y in x.get_arguments():
                while y is not None and y.kind in (K.UNEXPOSED_EXPR, K.PAREN_EXPR, K.CSTYLE_CAST_EXPR):
                    k = [z for z in y.get_children() if z.kind.is_expression()]
                    y = k[0] if len(k) == 1 else None
                if y is not None and y.kind == K.MEMBER_REF_EXPR:
                    args.add((y.extent.start.offset, y.extent.end.offset))

    def args_of(c):
        return (c.extent.start.offset, c.extent.end.offset) in args

    def decays(c):
        """An array member passed to a call as it stands."""
        return (c.extent.start.offset, c.extent.end.offset) in args

    def tok(c):
        o = file_offset(c.location)
        return (o, o + len(c.spelling)) if data[o:o + len(c.spelling)] == c.spelling.encode() else None

    def ref(c, key):
        if c.kind == K.TYPE_REF and here(c, p):
            n = c.referenced.spelling
            if n in todo and c.referenced == todo[n][0]:
                o = file_offset(c.location)
                if data[o:o + len(n)] == n.encode():
                    out[key][0].append((o, o + len(n), names[n]))
                else:
                    out[key][1].append(f"{n} in a macro")
        if c.kind == K.MEMBER_REF_EXPR and c.referenced is not None and here(c, p):
            ch = chain(c)
            if ch:
                ms, off = ch
                n = decls[owner(ms[0])]
                f = c.referenced
                new, why = pick(flats[n], off, width(f), f.is_bitfield(), f.type, f.spelling, hashes)
                a, z = tok(ms[0]), tok(ms[-1])
                if not why and (a is None or z is None):
                    why = f"{c.spelling} in a macro"
                adr = None
                if why and not f.is_bitfield() and f.type.get_canonical().kind == ci.TypeKind.CONSTANTARRAY and \
                        decays(c) and a and z:
                    at = [x for x in flats[n] if x[0] == off and x[1] % 8 == 0]
                    if at:
                        at.sort(key=lambda x: (x[2].count(".") + x[2].count("["), -x[1]))
                        adr = at[0]
                if adr:
                    new = adr[2]
                    s = file_offset(c.extent.start)
                    if adr[3].get_canonical().kind != ci.TypeKind.CONSTANTARRAY:
                        out[key][0].append((s, s, "&"))
                    out[key][0].append((a[0], z[1], new))
                    b = base_of(ms[0])
                    if b is not None:
                        ref(b, key)
                    return
                if why and a and z and "--cast" in sys.argv:
                    # a pointer, or one held as an integer: the member, as what its target
                    # starts with, or cast
                    new = cast_member(flats[n], off, f, names, hashes, args_of(c))
                    if new:
                        s, e = file_offset(c.extent.start), z[1]
                        pre, path, post = new
                        out[key][0].append((s, s, pre))
                        out[key][0].append((a[0], e, path + post))
                        b = base_of(ms[0])
                        if b is not None:
                            ref(b, key)
                        return
                if why and len(ms) > 1:
                    pass                    # its outer members may map on their own
                elif why:
                    out[key][1].append(why.replace("{CANON}", names[n]))
                else:
                    if data[a[0]:z[1]] != new.encode():
                        out[key][0].append((a[0], z[1], new))
                    b = base_of(ms[0])
                    if b is not None:
                        ref(b, key)
                    return
        for k in c.get_children():
            ref(k, key)

    for c in tu.cursor.get_children():
        if not here(c, p):
            continue
        if c.kind == K.TYPEDEF_DECL or c.kind in (K.STRUCT_DECL, K.UNION_DECL):
            if c.kind == K.TYPEDEF_DECL and c.spelling in todo:
                continue
            if c.kind == K.TYPEDEF_DECL:
                ref(c, f"type {c.spelling}")
            elif not any(c == t.get_declaration() for _, t in todo.values()):
                for k in c.get_children():
                    ref(k, f"record {c.hash}")
            continue
        ref(c, c.spelling)
    return out


def code_by_function(path):
    o = objfile.Obj(path)
    out = {}
    for name, s in o.byname.items():
        if s["st_info"]["type"] == "STT_FUNC" and isinstance(s["st_shndx"], int):
            sec = o.secs[s["st_shndx"]]
            a, z = s["st_value"], s["st_value"] + s["st_size"]
            rel = [(x, ty, sy.name if not sy.name.startswith("@") else "@") for x, ty, sy, _ in o.rels[s["st_shndx"]]
                   if a <= x < z]
            out[name] = (sec.data()[a:z], rel)
    return out


def apply(text, groups):
    data = bytearray(text.encode())
    for s, e, new in sorted({x for g in groups for x in g}, key=lambda x: (x[0], x[1]), reverse=True):
        data[s:e] = new.encode()
    return data.decode()


def add_include(text, hdr):
    if f'#include "{hdr}"' in text:
        return text
    ms = list(re.finditer(r'^#include [^\n]*\n', text, re.M))
    at = ms[-1].end() if ms else 0
    return text[:at] + f'#include "{hdr}"\n' + text[at:]


def drop_unused(p, text, names):
    """Remove the typedefs of names the unit no longer uses."""
    for n in names:
        if len(re.findall(rf"\b{n}\b", re.sub(r"/\*.*?\*/", "", text, flags=re.S))) != 1:
            continue
        tu, _ = parse(p, text)
        r = records(tu, p).get(n)
        if not r:
            continue
        data = text.encode()
        s, e = r[0].extent.start.offset, r[0].extent.end.offset
        e = data.index(b";", e) + 1
        if data[e:e + 1] == b"\n":
            e += 1
        text = (data[:s] + data[e:]).decode()
    return text


def signature(path):
    """What of an object reaches the link: code by function, the data sections with
    their relocations, the defined symbols. The compiler's own @N names are left out."""
    o = objfile.Obj(path)

    def nm(s):
        return "@" if s.name.startswith("@") or not s.name else s.name
    secs = []
    for i, s in enumerate(o.secs):
        if s.name.startswith((".data", ".rodata", ".sdata", ".bss", ".sbss")):
            secs.append((s.name, s["sh_size"], s["sh_addralign"], b"" if s["sh_type"] == "SHT_NOBITS" else s.data(),
                         [(x, ty, nm(y), y["st_value"] if nm(y) == "@" else 0) for x, ty, y, _ in o.rels[i]]))
    syms = sorted((y.name, y["st_value"], y["st_size"], o.secs[y["st_shndx"]].name
                   if isinstance(y["st_shndx"], int) else str(y["st_shndx"]))
                  for y in o.byname.values() if not y.name.startswith("@") and
                  y["st_info"]["type"] in ("STT_OBJECT", "STT_FUNC"))
    return code_by_function(path), secs, syms


def migrate_unit(p, names, write):
    """names: local type -> canon. Returns (converted groups, {group: why})."""
    tmp = Path(tempfile.mkdtemp(dir=ROOT / "build"))
    rel = str(p.relative_to(ROOT))
    old = p.read_text()
    text = old
    for canon in sorted(set(names.values())):
        text = add_include(text, header_of(canon))
    out = tmp / "o.o"
    last = {}

    def obj(t):
        e = objfile.compile_err(t, rel, out)
        last["err"] = e
        return signature(out) if e is None else None

    want = obj(old)
    base = code_by_function(out)
    try:
        if obj(text) != want:
            return [], {"*": "the header changes the unit"}
        tu, err = parse(p, text)
        # CodeWarrior takes casts as lvalues, clang drops the statement: an access
        # it did not see is left as it was, and the compiler below says so
        if [e for e in err if "lvalue" not in e.spelling]:
            return [], {"*": f"clang: {err[0].spelling}"}
        canons = {n: find_canon(tu, c) for n, c in names.items()}
        if None in canons.values():
            return [], {"*": "the header type is hidden by a local one"}
        names = {n: c for n, c in names.items() if n in records(tu, p)}      # the rest are done
        groups = edits(tu, p, text, names, canons)
        why = {k: "; ".join(sorted(set(w))) for k, (e, w) in groups.items() if w}
        ok = [k for k in groups if k not in why and groups[k][0]]
        # prototypes and externs share a key with the function they declare
        while ok:
            got = obj(apply(text, [groups[k][0] for k in ok]))
            if got == want:
                break
            bad = []
            if got is not None:
                now = code_by_function(out)
                bad = [k for k in ok if k in base and base[k] != now.get(k)]
                if not bad:
                    # an inline helper of a function that differs
                    uses = {c.spelling: {x.spelling for x in c.walk_preorder() if x.kind == K.DECL_REF_EXPR}
                            for c in tu.cursor.get_children() if c.kind == K.FUNCTION_DECL and c.is_definition()}
                    diff = [k for k in base if base[k] != now.get(k)]
                    bad = sorted({h for k in diff for h in uses.get(k, ()) if h in ok and h not in base})
                    if "-v" in sys.argv:
                        print("differ:", *diff, "helpers:", *bad)
            if bad:
                for k in bad:
                    why[k] = "code differs"
                ok = [k for k in ok if k not in bad]
                continue
            if "-v" in sys.argv:
                print((last["err"] or "differs outside the functions")[:600])
            # which of them it is: grow from nothing, until nothing more fits
            kept, rest, grew = [], ok, True
            while grew:
                grew = False
                for k in list(rest):
                    if obj(apply(text, [groups[j][0] for j in kept + [k]])) == want:
                        kept.append(k)
                        rest = [x for x in rest if x != k]
                        grew = True
            for k in rest:
                why[k] = "does not compile to the same object on its own"
            ok = kept
            break
        new = apply(text, [groups[k][0] for k in ok])
        new = drop_unused(p, new, list(names))
        if obj(new) != want:
            return [], {"*": "differs once its typedefs are dropped"}
        if write and ok:
            p.write_text(new)
        return ok, why
    finally:
        for f in tmp.iterdir():
            f.unlink()
        tmp.rmdir()


def cmd_migrate(args, write):
    by = collections.defaultdict(dict)
    while args:
        n = args.index("--") if "--" in args else len(args)
        for s in args[1:n]:
            f, name = s.split(":")
            by[path(f)][name] = args[0]
        args = args[n + 1:]
    done = left = 0
    for p, names in by.items():
        ok, why = migrate_unit(p, names, write)
        done += len(ok)
        left += len(why)
        print(f"{short(p)}: {len(ok)} converted, {len(why)} left")
        for k, w in why.items():
            print(f"    {k}: {w}")
    print(f"{done} converted, {left} left" + ("" if write else " (dry run)"))


def main():
    a = sys.argv[1:]
    write = "--write" in a
    a = [x for x in a if x != "--write"]
    if a[:1] == ["list"]:
        cmd_list(a[1:])
    elif a[:1] == ["find"] and len(a) > 1:
        cmd_find(a[1], a[2:])
    elif a[:1] == ["show"] and len(a) > 1:
        cmd_show(a[1:])
    elif a[:1] == ["merge"] and len(a) > 2:
        cmd_merge(a[1], a[2:])
    elif a[:1] == ["migrate"] and len(a) > 2:
        cmd_migrate([x for x in a[1:] if x not in ("-v", "--cast")], write)
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
