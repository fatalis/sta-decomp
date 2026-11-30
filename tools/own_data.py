#!/usr/bin/env python3
"""Move runs of data objects into their owners, for both builds.

    tools/own_data.py                    plan: which runs can move
    tools/own_data.py --apply [OWNER.c ...]

A run is the consecutive objects of one section with one owner
(build/data_owners.json, tools/data_owners.py after a NONMATCHING build). It
can move when, with the owner's own section (if it has one), it is one stretch
and one link order still serves every section. Unlike move_data.py the owner
may have the section already, and objects of 8 bytes or less move too: each
definition stands at the end of the owner, after the code, so CodeWarrior
neither folds its value nor changes how the code reaches it (the `extern`
before the code decides), and `__attribute__((section))` keeps a small or
non-const object in the section retail has it in.

A run is taken only when the owner's code compiles to the same bytes and
relocations as before in the matching build, every object lands at its retail
address with its data unit's bytes, and the NONMATCHING build compiles. The
owner's NONMATCHING twins and groups of the objects go; the data units lose
the definitions (a unit cut in two gets a second file), and config/sta.jp.yaml
and config/link_order.jp.txt follow. Then: rm -rf asm, ./build.sh --matching,
./build.sh, ninja shift.
"""
import collections
import json
import re
import struct
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import check_data_twins as ct  # noqa: E402
import split_data as sd  # noqa: E402

YAML = ROOT / "config/sta.jp.yaml"
LINK = ROOT / "config/link_order.jp.txt"
SECS = ("data", "rodata", "bss")
ROW = re.compile(r"^      - \[0x([0-9A-F]+), (\S+), (\S+)\]$")
BROW = re.compile(r"^      - \{ start: 0x([0-9A-F]+), type: (\S+), vram: 0x([0-9A-F]+), name: (\S+) \}$")
TWIN = re.compile(r"^/\* data twins \(([^)]*)\): ([\w, ]+) \*/$")
DEFN = re.compile(r"^(?![\s}{]|extern\b|typedef\b|#|/|void \w+\()[^=;(]*?\b(\w+)\s*(?:\[[^\]]*\]\s*)*(?:__attribute__\(\(.*?\)\)\)?\s*)*(?:=|;)")
ATTR = re.compile(r"\s*__attribute__\(\(aligned\((\d+)\)\)\)")


def def_name(line):
    bare = re.sub(r"\s*__attribute__\(\(\w+(?:\([^()]*\))?\)\)", "", line)
    m = DEFN.match(bare)
    return m.group(1) if m else None


def addr_of(n):
    m = re.search(r"_([0-9A-F]{8})$", n)
    return int(m.group(1), 16) if m else None


# ---- the split: rows (section, address, unit) -------------------------------

def read_rows():
    rows = []
    for i, l in enumerate(YAML.read_text().split("\n")):
        m, b = ROW.match(l), BROW.match(l)
        if m:
            rows.append([m.group(2), int(m.group(1), 16) + 0x100000, m.group(3), i])
        elif b:
            rows.append([b.group(2), int(b.group(3), 16), b.group(4), i])
    return rows


# ---- link order -------------------------------------------------------------

def orders(seqs, link):
    """link reordered so every section's sequence is in order (as close to the
    old order as that allows), or None."""
    nodes = list(dict.fromkeys(link + [u for s in seqs for u in s]))
    pos = {u: i for i, u in enumerate(link)}
    succ, indeg = collections.defaultdict(set), collections.Counter()
    for s in seqs:
        for a, b in zip(s, s[1:]):
            if a != b and b not in succ[a]:
                succ[a].add(b)
                indeg[b] += 1
    # a new unit stands where its first successor did
    for u in nodes:
        if u not in pos:
            nxt = [pos[v] for v in succ[u] if v in pos]
            pos[u] = min(nxt) - 0.5 if nxt else len(link)
    import heapq
    h = [(pos[u], u) for u in nodes if not indeg[u]]
    heapq.heapify(h)
    out = []
    while h:
        _, u = heapq.heappop(h)
        out.append(u)
        for v in succ[u]:
            indeg[v] -= 1
            if not indeg[v]:
                heapq.heappush(h, (pos[v], v))
    return out if len(out) == len(nodes) else None


# ---- the owner's text -------------------------------------------------------

def strip_twins(text, names):
    """(text without the NONMATCHING twins and groups of names, {name: twin
    statement}) or (None, why). A static twin's extern leaves #ifndef."""
    lines = text.split("\n")
    out, stmts, hoist = [], {}, []
    i = 0
    while i < len(lines):
        l = lines[i]
        g = sd.GROUP_MARK.match(l)
        if g:
            mem = [x.strip().split("@")[0] for x in g.group(3).split(",")]
            hit = [x for x in mem if x in names]
            if hit:
                if len(hit) != len(mem):
                    return None, "a group reaches outside the run"
                for x in mem:
                    stmts.setdefault(x, None)
                if len(mem) == 1:
                    stmts[mem[0]] = lines[i + 1].replace(g.group(2), mem[0], 1)
                i += 2
                continue
        t = TWIN.match(l)
        if t:
            keep = [x.strip() for x in t.group(2).split(",")]
            mine = [x for x in keep if x in names]
            if mine:
                rest = [x for x in keep if x not in names]
                j = i + 1
                body = []
                want = set(keep)
                while j < len(lines) and want and not lines[j].startswith(("/* data ", "#")):
                    body.append(lines[j])
                    want.discard(def_name(re.sub(r"^static ", "", lines[j])))
                    j += 1
                if rest:
                    out.append(f"/* data twins ({t.group(1)}): {', '.join(rest)} */")
                for b in body:
                    n = def_name(re.sub(r"^static ", "", b))
                    if n in mine:
                        stmts[n] = re.sub(r"^static ", "", b)
                    elif b.startswith("extern") or rest:
                        out.append(b)
                i = j
                continue
        out.append(l)
        i += 1
    text = "\n".join(out)
    # externs of the moved names leave their #ifndef NONMATCHING part
    def ifn(m):
        ext = m.group(1).split("\n")
        mine = [e for e in ext if any(re.search(rf"\b{n}\b", e) for n in names)]
        if not mine:
            return m.group(0)
        left = [e for e in ext if e not in mine and e]
        body = m.group(2) or ""
        res = "".join(e + "\n" for e in mine)
        if not left and not body.replace("#else\n", "").strip():
            return res
        return res + "#ifndef NONMATCHING\n" + "".join(e + "\n" for e in left) + body + "#endif\n"
    text = re.sub(r"^#ifndef NONMATCHING\n((?:extern[^\n]*\n)+)(#else\n(?:(?!#endif)[^\n]*\n)*)?#endif\n",
                  ifn, text, flags=re.M)
    # what is left of emptied blocks
    for _ in range(3):
        text = re.sub(r"^#ifdef NONMATCHING\n(?:#pragma explicit_zero_data on\n|extern[^\n]*\n|\n)*#endif\n", "", text, flags=re.M)
        text = re.sub(r"^#ifndef NONMATCHING\n#else\n#endif\n", "", text, flags=re.M)
    return text, stmts


def unit_defs(unit):
    """name -> definition line, and the unit's declarations."""
    d, decl = {}, []
    for l in (ROOT / unit).read_text().split("\n"):
        n = def_name(l)
        if n:
            d[n] = re.sub(r"\s*/\*.*\*/\s*$", "", l)
        elif re.match(r"(extern|void|s32|int|f32|typedef)\b.*;", l):
            decl.append(l)
    return d, decl


def with_attr(stmt, sec, align):
    s = ATTR.sub("", stmt)
    a = f' __attribute__((section(".{sec}"))) __attribute__((aligned({align})))'
    if sec == "bss" or "=" not in s:
        return re.sub(r"\s*;\s*$", a + ";", s)
    return s.replace(" = ", a + " = ", 1)


def compile_err(text, own, out, nm):
    """None if it compiles, else the compiler's output."""
    import os
    import subprocess
    probe = (ROOT / own).with_name(f".split_probe_{Path(own).name}")
    probe.write_text(text)
    try:
        r = subprocess.run([str(ROOT / "tools/compile_c.sh"), str(probe.relative_to(ROOT)), str(out.relative_to(ROOT))],
                           cwd=ROOT, capture_output=True, text=True,
                           env={**os.environ, "CDEFS": "-DNONMATCHING" if nm else ""})
        return None if r.returncode == 0 else r.stdout + r.stderr
    finally:
        probe.unlink()


def rename_outside(text, n, tag):
    """n -> n + tag outside the regions where the file #defines n already."""
    out, inside = [], False
    for l in text.split("\n"):
        if re.match(rf"#define {n}\b", l):
            inside = True
        elif re.match(rf"#undef {n}\b", l):
            inside = False
        elif not inside and not l.startswith("/* data "):
            l = re.sub(rf"\b{n}\b", n + tag, l)
        out.append(l)
    return "\n".join(out)


def nm_externs(text, names):
    """Declare names before the first NONMATCHING block (a twin that stays
    points at them): their own extern if the file has a one-line one."""
    at = re.search(r"^#if(n?)def NONMATCHING$", text, re.M)
    if not at:
        return None
    add = []
    for x in names:
        m = re.search(rf"^extern [^\n;]*\b{x}\b[^\n;]*;", text, re.M)
        add.append(m.group(0) if m else f"void {x}(void);" if sd.is_func(x) else f"extern u8 {x}[];")
    return text[:at.start()] + "".join(a + "\n" for a in dict.fromkeys(add)) + text[at.start():]


def head_end(text):
    """Where the file's own definitions start: before the first function body
    or data definition outside an #if block."""
    depth, at = 0, 0
    for l in text.split("\n"):
        if l.startswith("#if"):
            depth += 1
        elif l.startswith("#endif"):
            depth -= 1
        elif not depth and (def_name(l) or re.match(r"[A-Za-z_][^;=]*\)\s*\{?\s*$", l) or
                            re.match(r"(?:static )?(?:inline )?[A-Za-z_][^;=]*\)\s*\{", l) or
                            l.startswith("#pragma explicit_zero_data")):
            if not re.match(r"typedef|extern", l):
                return at
        at += len(l) + 1
    return len(text)


def owner_def(r, own_ext, hdr_ext, text, labels):
    """The definition in the owner's declared type (split_data.twin), or None."""
    n, u = r["name"], r["unit"]
    asm_u = r.get("unit0", u)
    if asm_u not in labels:
        labels[asm_u] = sd.labels_of(asm_u, r["section"]) if r["section"] not in sd.UNINIT else {}
    one = {k: v[:1] for k, v in own_ext.items()}
    hdr = {k: v[:1] for k, v in hdr_ext.items()}
    try:
        d, _ = sd.twin(r, one, hdr, labels[asm_u], sd.move_data.local_structs(text), text)
    except Exception:
        return None
    if d is None:
        return None
    return d[0]


def block(sec, defs, decls):
    head = ["", f"/* .{sec} */"]
    if sec != "bss":
        head.append("#pragma explicit_zero_data on")
    return "\n".join(head + decls + defs) + "\n"


# ---- objects ----------------------------------------------------------------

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


def sec_layout(o, sec, start):
    """name -> address of the objects of `.sec` if it starts at start."""
    a, where = start, {}
    first = True
    for k, s in enumerate(o.secs):
        if s.name != f".{sec}" or not s["sh_size"]:
            continue
        al = max(s["sh_addralign"], 1)
        b = (a + al - 1) // al * al
        if first and b != start:
            return None
        first = False
        for y in o.syms:
            if y["st_shndx"] == k and y.name and y["st_info"]["type"] != "STT_SECTION":
                where[y.name] = b + y["st_value"]
        a = b + s["sh_size"]
    return where, a


def main():
    apply = "--apply" in sys.argv
    only = [a for a in sys.argv[1:] if a.startswith("src/")]
    inv = json.loads((ROOT / "build/data_owners.json").read_text())
    rec = {r["name"]: r for r in inv}
    link = [l.strip() for l in LINK.read_text().split("\n") if l.strip() and not l.startswith("#")]
    head = [l for l in LINK.read_text().split("\n") if l.startswith("#")]
    rows = read_rows()
    # section -> [(addr, unit path)]
    tbl = collections.defaultdict(list)
    for typ, a, name, _ in rows:
        sec = typ.lstrip(".")
        sec = "text" if sec in ("c", "asm", "hasm") else sec
        path = None
        if typ in ("c", "hasm") or typ.startswith("."):
            path = next((p for p in (f"src/{name}.c", f"src/{name}.s") if (ROOT / p).exists()), None)
        elif typ == "asm":
            path = f"asm/{name}.s"
        elif typ in ("data", "rodata", "bss"):
            path = f"asm/data/{name}.{typ}.s"
        if path is None:
            continue
        tbl[sec].append((a, path))

    code = [u for u in link if not u.startswith("src/game/data/")]

    def seqs(t):
        out = [code]        # code units keep their order
        for sec, l in t.items():
            if sec == "text":        # the code's order is link order itself
                continue
            s = []
            for _, p in sorted(l):
                if p in link or p.startswith("src/game/data/"):
                    if p not in s:
                        s.append(p)
            out.append(s)
        return out

    tmp = Path(tempfile.mkdtemp(dir=ROOT / "build"))
    texts, unit_lines = {}, {}
    uobj, base = {}, {}
    labels, hdr_ext = {}, sd.externs(sd.headers_text())
    for r in inv:
        r["unit0"] = r["unit"]
        if r["section"] not in sd.UNINIT and r["unit"] not in labels:
            labels[r["unit"]] = sd.labels_of(r["unit"], r["section"])

    def data_obj(u):
        if u not in uobj:
            o = tmp / (Path(u).stem + ".u.o")
            # compile in place: the flags follow the path
            import os
            import subprocess
            subprocess.run([str(ROOT / "tools/compile_c.sh"), u, str(o.relative_to(ROOT))], cwd=ROOT, check=True,
                           env={**os.environ, "CDEFS": ""}, capture_output=True)
            uobj[u] = ct.Obj(o)
        return uobj[u]

    for u in {r["unit"] for r in inv}:
        unit_lines[u] = None
    # candidate runs
    runs = []
    for sec in SECS:
        ev = [(addr_of(r["name"]), r["size"], r["owner"], r["name"]) for r in inv
              if r["section"] == sec and addr_of(r["name"]) is not None]
        ev += [(a, 0, p, None) for a, p in tbl[sec] if not p.startswith("src/game/data/")]
        ev.sort(key=lambda e: (e[0], e[3] is not None))
        i = 0
        while i < len(ev):
            j = i
            while j + 1 < len(ev) and ev[j + 1][2] == ev[i][2]:
                j += 1
            n = [e for e in ev[i:j + 1] if e[3]]
            if n:
                runs.append((sec, ev[i][2], ev[i:j + 1]))
            i = j + 1
    stats, moved = collections.Counter(), {}
    why = collections.Counter()
    for sec, own, evs in runs:
        names = [e[3] for e in evs if e[3]]
        if only and own not in only:
            continue
        if not own.startswith("src/game/"):
            continue
        if own.startswith("src/game/ee/"):
            why["ee-gcc owner"] += len(names)
            continue
        mine = [a for a, p in tbl[sec] if p == own]
        own_in = [e for e in evs if not e[3]]
        if mine and len(own_in) != len(mine) or len(mine) > 1:
            why["not one stretch with the owner's own section"] += len(names)
            continue
        if any(rec[n]["name"].startswith("pad_") and False for n in names):
            continue
        # cut the data units' rows
        t2 = {s: list(l) for s, l in tbl.items()}
        start = min([e[0] for e in evs])
        l = [x for x in t2[sec] if x[1] != own]
        mv = set(names)
        new_units = {}
        ok = True
        for u in dict.fromkeys(rec[n]["unit"] for n in names):
            alln = sorted((addr_of(r["name"]), r["name"]) for r in inv if r["unit"] == u and r["name"] not in moved)
            left = [x for x in alln if x[1] not in mv]
            l = [x for x in l if x[1] != u]
            # the remainders: stretches of left
            parts, cur = [], []
            for x in alln:
                if x[1] in mv:
                    if cur:
                        parts.append(cur)
                    cur = []
                else:
                    cur.append(x)
            if cur:
                parts.append(cur)
            for k, p in enumerate(parts):
                stem = re.sub(r"_[0-9A-F]{8}$", "", Path(u).stem)
                f = u if k == 0 else f"src/game/data/{stem}_{p[0][0]:08X}.c"
                l.append((p[0][0], f))
                new_units[f] = [x[1] for x in p]
        l.append((start, own))
        t2[sec] = l
        lk = orders(seqs(t2), [u for u in link])
        if lk is None:
            why["link order"] += len(names)
            continue
        # the owner's text
        txt = texts.get(own) or (ROOT / own).read_text()
        st = strip_twins(txt, mv)
        if st[0] is None:
            why[st[1]] += len(names)
            continue
        stripped, stm = st
        defs, decls = {}, []
        for n in names:
            d, dc = unit_defs(rec[n]["unit"])
            defs[n] = d.get(n)
            decls += [x for x in dc if x not in decls]
        if any(v is None for v in defs.values()):
            why["no definition found"] += len(names)
            continue
        # the matching owner as it is
        if own not in base:
            o = tmp / (Path(own).stem + ".base.o")
            if not sd.compile_to(txt, own, o, False):
                why["owner does not compile"] += len(names)
                continue
            base[own] = o
        b = ct.Obj(base[own])
        al = {n: None for n in names}
        order = sorted(names, key=addr_of, reverse=(sec == "bss"))
        firsta = min(addr_of(n) for n in names)
        for n in names:
            a = addr_of(n)
            m = ATTR.search(defs[n])
            size = rec[n]["size"]
            want = int(m.group(1)) if m else (16 if size >= 16 else 8 if size >= 8 else 4)
            # a run that starts the section: as rigid as its address
            al[n] = min(want, a & -a) if not (n == min(names, key=addr_of)) else min(16, a & -a)
        own_ext = sd.externs(stripped)
        # the side of the owner's own objects each block is on: CodeWarrior
        # writes initialised objects in order, uninitialised ones in reverse
        cut = mine[0] if mine else None
        early = [n for n in order if cut is not None and (addr_of(n) < cut) != (sec == "bss")]
        late = [n for n in order if n not in early]
        choice = {}
        for n in names:
            s = stm.get(n)
            tw = owner_def(dict(rec[n]), own_ext, hdr_ext, stripped, labels)
            choice[n] = list(dict.fromkeys(x for x in (tw, s, defs[n], re.sub(r"^const ", "", defs[n])) if x))
        pick = {n: 0 for n in names}
        bad = None
        renamed = []                # views in a file that renames the name for some parts
        view, extra = [], []        # names the code sees as another type; declarations to add
        tag = f"__as_{Path(own).stem}"

        def as_view(n):
            """The code keeps its declared type under a link alias
            (tools/rel_syms.py); the object is defined as its data unit has it."""
            if n in view or n in renamed:
                return False
            (renamed if re.search(rf"^#define {n}\b", stripped, re.M) else view).append(n)
            choice[n] = [defs[n]]
            pick[n] = 0
            return True
        for attempt in range(len(names) * 4 + 12):
            body = [with_attr(choice[n][pick[n]], sec, al[n]) for n in order]
            known = re.compile(r"\b(?:%s)\b" % "|".join(map(re.escape, names)))
            need = []
            for x in decls:
                m = re.search(r"(\w+)\s*(?:\(|\[|;)", x)
                if m and m.group(1) not in names and any(re.search(rf"\b{m.group(1)}\b", y) for y in body) \
                        and not re.search(rf"\b{m.group(1)}\b", stripped):
                    need.append(x)
            fwd = [f"extern {re.sub(r' *=.*|;$', '', ATTR.sub('', choice[n][pick[n]]))};" for n in order
                   if any(re.search(rf"\b{n}\b", y) for y in body if not def_name(y) == n) and n not in own_ext
                   and not re.search(rf"\b{n}\b", stripped)]
            line = dict(zip(order, body))
            new = stripped
            for n in renamed:
                new = rename_outside(new, n, tag)
            ext = need + fwd + [x for x in extra if x not in need]
            ev, lv = [n for n in early if n in view], [n for n in late if n in view]
            dfn = [f"#define {n} {n}{tag}" for n in view]
            if early:
                at = head_end(new)
                new = (new[:at] + "".join(f"#undef {n}\n" for n in ev)
                       + block(sec, [line[n] for n in early], ext).lstrip("\n")
                       + "".join(f"#define {n} {n}{tag}\n" for n in ev) + "\n" + new[at:])
            if late:
                new = new.rstrip("\n") + "\n" + block(sec, [line[n] for n in late],
                                                       [f"#undef {n}" for n in lv] + ([] if early else ext))
            if view:
                new = ("/* views: these names have this unit's types under a link alias, their data's own below */\n"
                       + "\n".join(dfn) + "\n" + new)
            o = tmp / f"{Path(own).stem}.{sec}.{attempt}.o"
            import os
            import subprocess
            src = ROOT / own
            probe = src.with_name(f".split_probe_{src.name}")
            probe.write_text(new)
            try:
                r = subprocess.run([str(ROOT / "tools/compile_c.sh"), str(probe.relative_to(ROOT)), str(o.relative_to(ROOT))],
                                   cwd=ROOT, capture_output=True, text=True, env={**os.environ, "CDEFS": ""})
            finally:
                probe.unlink()
            if r.returncode == 0:
                # a type smaller than the object (its trailing padding): the
                # next form, which has the object's size
                probe_o = ct.Obj(o)
                short = [n for n in names if (probe_o.blob(n) or (0, -1))[1] != rec[n]["size"]]
                again = [n for n in short if pick[n] + 1 < len(choice[n])]
                if again:
                    pick[again[0]] += 1
                    continue
                if any([as_view(n) for n in short]):
                    continue
                bad = "size" if short else None
                break
            # which definition does the compiler reject: try its next form
            err = r.stdout + r.stderr
            hit = [n for n in names if re.search(rf"#\s+\d+:.*\b{n}\b|'{n}'|\b{n}\b", err) and pick[n] + 1 < len(choice[n])]
            und = [x for x in re.findall(r"undefined identifier '(\w+)'", err) if not any(re.search(rf"\b{x}\b", y) for y in extra)]
            red = [x for x in re.findall(r"identifier '(\w+)' redeclared", err)]
            if und:
                for x in dict.fromkeys(und):
                    extra.append(f"void {x}(void);" if sd.is_func(x) else f"extern u8 {x}[];")
                continue
            stuck = [x for x in red if x in choice and pick[x] + 1 >= len(choice[x])]
            if stuck and as_view(stuck[0]):
                continue
            if red and red[0] in choice and pick[red[0]] + 1 < len(choice[red[0]]):
                hit = [red[0]]
            if not hit and not red:
                # an initialiser the type cannot take
                hit2 = [n for n in names if n not in view and re.search(rf"\b{n}", err)]
                if hit2 and as_view(hit2[0]):
                    continue
            if not hit:
                bad = "type does not fit: " + (re.findall(r"#\s+(\w[^\n]{5,60})", err)[-1:] or ["?"])[0]
                break
            pick[hit[0]] += 1
        else:
            bad = "no form compiles"
        if bad:
            why["size" if bad == "size" else "type does not fit"] += len(names)
            if "-v" in sys.argv:
                print("  ", own, sec, bad)
            continue
        n_o = ct.Obj(o)
        if norm_code(n_o) != norm_code(b):
            why["the owner's code changes"] += len(names)
            continue
        lay = sec_layout(n_o, sec, start)
        fail = None
        if lay is None:
            fail = "alignment"
        elif {k: v - start for k, v in lay[0].items()} != (sec_layout(n_o, sec, 0) or ({},))[0]:
            # `ld -r` (objdiff's base object) lays the section out from 0
            fail = "start less aligned than the section"
        else:
            where, _ = lay
            for n in names:
                if where.get(n) != addr_of(n):
                    fail = "lands elsewhere"
                    if "-v" in sys.argv:
                        print("  ", own, sec, n, hex(where.get(n, 0)))
                    break
                c = ct.compare(n_o.blob(n), data_obj(rec[n]["unit"]).blob(n))
                if c:
                    fail = "bytes: " + c.split(" ")[0]
                    if "-v" in sys.argv:
                        print("  ", own, n, c)
                    break
            if not fail and mine:
                for nm, a in sec_layout(b, sec, mine[0])[0].items():
                    if not nm.startswith("@") and where.get(nm) != a or \
                            nm.startswith("@") and a not in where.values():
                        fail = "moves the owner's own objects"
                        break
        if fail:
            why[fail] += len(names)
            continue
        for _ in range(4):
            err = compile_err(new, own, tmp / "nm.o", True)
            und = list(dict.fromkeys(re.findall(r"undefined identifier '(\w+)'", err or "")))
            more = nm_externs(new, und) if und else None
            if not more:
                break
            new = more
        # the added declarations must leave the matching code alone too
        if err is None and (compile_err(new, own, o, False) is not None or norm_code(ct.Obj(o)) != norm_code(b)):
            err = "matching code changes"
        if err is not None:
            why["NONMATCHING does not compile"] += len(names)
            continue
        # taken
        texts[own] = new
        for u in dict.fromkeys(rec[n]["unit"] for n in names):
            data_obj(u)
        base[own] = o
        tbl = collections.defaultdict(list, t2)
        link = [u for u in lk]
        parts_of = collections.defaultdict(list)
        for n in names:
            moved[n] = own
            parts_of[rec[n]["unit"]].append(n)
        for f, ns in new_units.items():
            for n in ns:
                rec[n]["unit_new"] = f
        # later runs see the remainders as units of their own
        for u in parts_of:
            for r in inv:
                if r["unit"] == u and r["name"] not in moved and r.get("unit_new") and r["unit_new"] != u:
                    unit_lines.setdefault(r["unit_new"], u)
        # write the remainders now, so unit_defs and data_obj find them
        if apply:
            write_units(inv, moved, parts_of, rec, uobj)
            for r in inv:
                if r.get("unit_new"):
                    r["unit"] = r.pop("unit_new")
            (ROOT / own).write_text(new)
            for u in list(uobj):
                if not (ROOT / u).exists():
                    uobj.pop(u)
            link = [u for u in link if not u.startswith("src/game/data/") or (ROOT / u).exists()]
        else:
            for r in inv:
                r.pop("unit_new", None)
            # planning: keep the tables as they were
            tbl = collections.defaultdict(list, {s: list(x) for s, x in tbl.items()})
        stats[sec] += len(names)
        print(f"{own}: .{sec} {len(names)} objects, {sum(rec[n]['size'] for n in names):#x} bytes", flush=True)
        if not apply:
            # each run is planned against the tree as it is
            tbl = collections.defaultdict(list)
            for typ, a, name, _ in rows:
                s2 = "text" if typ in ("c", "asm", "hasm") else typ.lstrip(".")
                p = next((p for p in (f"src/{name}.c", f"src/{name}.s") if (ROOT / p).exists()), None) \
                    if typ in ("c", "hasm") or typ.startswith(".") else (f"asm/{name}.s" if typ == "asm" else f"asm/data/{name}.{typ}.s")
                if p:
                    tbl[s2].append((a, p))
            link = [l.strip() for l in LINK.read_text().split("\n") if l.strip() and not l.startswith("#")]
            texts.pop(own), base.pop(own)
            for n in names:
                moved.pop(n)
    print(f"{sum(stats.values())} objects {dict(stats)}; left: "
          + ", ".join(f"{k} {v}" for k, v in why.most_common()), file=sys.stderr)
    if apply:
        write_rows(tbl)
        LINK.write_text("\n".join(head + link) + "\n")
        retarget(inv)
        sd.write_group_syms()


def retarget(inv):
    """The owners' twin and group lines name the data unit an object is in
    now (a unit cut in two has a new file)."""
    unit = {r["name"]: r["unit"] for r in inv}
    for p in sorted((ROOT / "src/game").rglob("*.c")):
        t = p.read_text()

        def twin(m):
            by = collections.OrderedDict()
            for n in m.group(2).split(", "):
                by.setdefault(unit.get(n, m.group(1)), []).append(n)
            return "\n".join(f"/* data twins ({u}): {', '.join(ns)} */" for u, ns in by.items())

        def group(m):
            n = m.group(3).split("@")[0].strip()
            return f"/* data group ({unit.get(n, m.group(1))}): {m.group(2)}: {m.group(3)} */"
        new = re.sub(r"^/\* data twins \(([^)]*)\): ([\w, ]+) \*/$", twin, t, flags=re.M)
        new = sd.GROUP_MARK.sub(group, new)
        if new != t:
            p.write_text(new)


def write_units(inv, moved, parts_of, rec, uobj):
    """The data units without what moved; a unit cut in two gets a new file."""
    for u in parts_of:
        text = (ROOT / u).read_text()
        files = collections.OrderedDict()
        for r in sorted((r for r in inv if r["unit"] == u and r["name"] not in moved), key=lambda r: addr_of(r["name"])):
            files.setdefault(r.get("unit_new", u), []).append(r["name"])
        if not files:
            (ROOT / u).unlink()
            continue
        for f, ns in files.items():
            out = []
            lowest = min(ns, key=addr_of)
            for l in text.split("\n"):
                n = def_name(l)
                if n and n not in ns:
                    continue
                if n == lowest:
                    a = addr_of(n)
                    al = min(16, a & -a)
                    if al > 4 and "aligned" not in l:
                        note = re.search(r"\s*/\*.*\*/\s*$", l)
                        core = l[:note.start()] if note else l
                        core = core.replace(" = ", f" __attribute__((aligned({al}))) = ", 1) if " = " in core \
                            else re.sub(r";\s*$", f" __attribute__((aligned({al})));", core)
                        l = core + (note.group(0) if note else "")
                out.append(l)
            t = "\n".join(out)
            t = re.sub(r"(/\* (?:\w+_)?)[0-9A-F]{8}(: the game's [\w.]+ (?:from|at) 0x)[0-9A-F]{8}",
                       lambda m: f"{m.group(1)}{addr_of(lowest):08X}{m.group(2)}{addr_of(lowest):08X}", t, count=1)
            (ROOT / f).write_text(t)


def write_rows(tbl):
    """config/sta.jp.yaml's data, rodata and bss rows of the game, from tbl."""
    lines = YAML.read_text().split("\n")
    for sec in SECS:
        idx = []
        for i, l in enumerate(lines):
            m, b = ROW.match(l), BROW.match(l)
            t, n = (m.group(2), m.group(3)) if m else (b.group(2), b.group(4)) if b else (None, None)
            if t == f".{sec}" and n.startswith("game/"):
                idx.append(i)
        rowsn = []
        for a, p in sorted(tbl[sec]):
            if not p.startswith("src/game/"):
                continue
            nm = p[len("src/"):-2]
            if sec == "bss":
                rowsn.append((a, f"      - {{ start: 0x101E80, type: .bss, vram: 0x{a:08X}, name: {nm} }}"))
            else:
                rowsn.append((a, f"      - [0x{a - 0x100000:06X}, .{sec}, {nm}]"))
        # other rows between them (asm stretches) keep their place by address
        keep = []
        for i in range(idx[0], idx[-1] + 1):
            if i in idx:
                continue
            m, b = ROW.match(lines[i]), BROW.match(lines[i])
            a = int(m.group(1), 16) + 0x100000 if m else int(b.group(3), 16) if b else None
            if a is None:
                raise SystemExit(f"row {lines[i]}")
            keep.append((a, lines[i]))
        lines[idx[0]:idx[-1] + 1] = [x for _, x in sorted(rowsn + keep)]
    YAML.write_text("\n".join(lines))


if __name__ == "__main__":
    main()
