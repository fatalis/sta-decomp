#!/usr/bin/env python3
"""Drop the NAME__as_PART aliases drop_aliases.py leaves.

    tools/unify_aliases.py [--why] [--func | --data | --tidy] [src/game/X.c ...]

A function gets one prototype for the whole file (its own, a part's, or the
defining file's, as it is or with void * pointers), and calls whose view
differs get casts. A data object keeps its own declaration, or takes a part's
view, and the other views become casts at their uses. A change stays only
when the file compiles to the same code and data, in the matching build, and
the NONMATCHING build still compiles. Casts that make no difference go again.
"""
import re
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import check_data_twins as ct  # noqa: E402
import drop_aliases as da  # noqa: E402
import own_data as od  # noqa: E402

MARK = da.MARK
WHY = "--why" in sys.argv
USE = da.USE
DECL = r"^(?![#\s])(?!return\b|else\b|goto\b|case\b|typedef\b)"


def code_spans(text):
    """Comments and strings, which are not uses."""
    return [m.span() for m in re.finditer(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"', text, re.S)]


def regions(text, n):
    """(start, end, alias, define span, undef span) of each #define n n__as_X."""
    out = []
    for m in re.finditer(rf"^#define {n} ({n}__as_\w+)[ \t]*\n", text, re.M):
        u = re.compile(rf"^#undef {n}[ \t]*\n", re.M).search(text, m.end())
        out.append((m.end(), u.start() if u else len(text), m.group(1), m.span(), u.span() if u else None))
    return out


def uses(text, n):
    """(position, token length, alias or None) of every use of n outside declarations,
    and the spans of the declarations (with whose they are)."""
    skip = code_spans(text)
    regs = regions(text, n)
    cut = [r[3] for r in regs] + [r[4] for r in regs if r[4]]
    decls = []
    for m in re.finditer(DECL + rf"[^\n;={{}}()]*\b({n}(?:__as_\w+)?)\b[^;{{}}=]*;[^\n]*\n", text, re.M):
        nm = m.group(1)
        inr = next((r[2] for r in regs if r[0] <= m.start() < r[1]), None) if nm == n else nm
        decls.append((m.start(), m.end(), None if nm == n and not inr else inr))
    out = []
    for m in re.finditer(rf"\b{n}(__as_\w+)?\b", text):
        i = m.start()
        if any(a <= i < b for a, b in skip) or any(a <= i < b for a, b in cut) or any(d[0] <= i < d[1] for d in decls):
            continue
        a = n + m.group(1) if m.group(1) else next((r[2] for r in regs if r[0] <= i < r[1]), None)
        out.append((i, m.end() - i, a))
    return out, decls, cut


def splice(text, edits):
    last = None
    for a, b, s in sorted(edits, key=lambda e: (e[0], e[1]), reverse=True):
        if last is not None and b > last:
            return None  # overlapping (a call in a call's arguments)
        text = text[:a] + s + text[b:]
        last = a
    return text


def parse_proto(s):
    m = re.match(r"\s*((?:extern |static |inline )*)([A-Za-z_][\w ]*?[ *]+)(\w+)\((.*)\)\s*;?", s, re.S)
    if not m:
        return None
    ps = m.group(4).strip()
    types = None if not ps else [] if ps == "void" else [da.ptype(p) if not re.search(r"[(\[]", p) else "void *"
                                                        for p in da.split_args(ps) or [ps]]
    ret = re.sub(r"\s+", " ", re.sub(r"\s*\*\s*", " *", m.group(2))).strip().replace("* *", "**")
    return (ret, types)


def void(sig):
    f = lambda t: "void *" if t and "*" in t else t  # noqa: E731
    return (f(sig[0]), None if sig[1] is None else [f(t) for t in sig[1]])


def fmt(n, sig):
    ret, types = sig
    ps = "" if types is None else ", ".join(types) or "void"
    return f"{ret}{'' if ret.endswith('*') else ' '}{n}({ps});"


FLT = ("f32", "float")
SCALAR = ("s8", "u8", "s16", "u16", "s32", "u32", "s64", "u64", "f32", "int", "float", "char", "short", "long",
          "unsigned", "unsigned int", "unsigned char", "unsigned short", "signed char", "u128", "s128", "volatile s32", "...")
SIMPLE = r"&?\w+(?:(?:->|\.)\w+|\[\w+\])*"


def unify_func(text, n, tags, sig, keep_extra=True):
    """One prototype sig for n; the aliases in tags go."""
    us, decls, cut = uses(text, n)
    gone = {f"{n}__as_{t}" for t in tags}
    sigs = {}
    for a, b, who in decls:
        p = parse_proto(text[a:b].strip().split("/*")[0])
        if p:
            sigs.setdefault(who, p)
    # a static inline or definition in the file is not ours to change
    edits = []
    regs = regions(text, n)
    for r in regs:
        if r[2] in gone:
            edits.append((*r[3], ""))
            if r[4]:
                edits.append((*r[4], ""))
    placed = False
    for a, b, who in sorted(decls):
        if who in gone or who is None:
            s = ""
            if not placed:
                s, placed = fmt(n, sig) + "\n", True
            edits.append((a, b, s))
    if not placed:
        return None
    if sig[1] is None:
        return None
    for i, ln, who in us:
        if who is not None and who not in gone:
            continue
        old = sigs.get(who)
        o = i + ln
        if text[o:o + 1] != "(":
            edits.append((i, o, n))
            continue
        e = da.close(text, o)
        args = da.split_args(text[o + 1:e]) if e else None
        if args is None or old is None:
            return None
        rest = []
        if sig[1] and sig[1][-1] == "...":
            rest = args[len(sig[1]) - 1:]
            args = args[:len(sig[1]) - 1]
        full = [t for t in sig[1] if t != "..."]
        if len(args) > len(full):
            if not keep_extra or not all(re.fullmatch(r"\s*" + SIMPLE + r"\s*", x) for x in args[len(full):]):
                return None
            args = args[:len(full)]
        if len(args) != len(full):
            return None
        olds = list(old[1]) if old[1] is not None else [None] * len(args)
        if len(olds) >= len(args) and [t in FLT for t in olds[:len(args)]] != [t in FLT for t in full]:
            # integer and float arguments go in separate registers, so only
            # the order within each kind is fixed
            fs = [k for k in range(len(args)) if olds[k] in FLT]
            gs = [k for k in range(len(args)) if olds[k] not in FLT]
            if len(fs) != sum(t in FLT for t in full):
                return None
            perm = [(fs if t in FLT else gs).pop(0) for t in full]
            args = [(" " if j else "") + args[k].strip() for j, k in enumerate(perm)]
            olds = [olds[k] for k in perm]
        changed = len(args) + len(rest) != len(da.split_args(text[o + 1:e]))
        for k, t in enumerate(full):
            m = olds[k] if k < len(olds) else None
            if m == t or t is None or (m is None and "*" not in t) or t == "...":
                continue
            c = "void *" if "*" in t else t if m and "*" in m else m
            arg = args[k].strip()
            if t not in SCALAR and "*" not in t:
                # a struct by value: the same bytes as the function's type
                d = re.fullmatch(r"\*\(\w+ \*\)(&?\w+)", arg)
                if not d and not re.fullmatch(SIMPLE, arg):
                    return None
                changed = True
                lead = args[k][:len(args[k]) - len(args[k].lstrip())]
                args[k] = f"{lead}*({t} *){d.group(1) if d else '&' + arg}"
                continue
            if m and m not in SCALAR and "*" not in m and re.fullmatch(SIMPLE, arg) and "*" not in t:
                lead = args[k][:len(args[k]) - len(args[k].lstrip())]
                args[k] = f"{lead}*({t} *)&{arg}"
                changed = True
                continue
            old_c = re.match(r"\((\w[\w ]*\**)\)(?=&?\w)", arg)
            if old_c and "*" in t and "*" in old_c.group(1):
                arg = arg[old_c.end():]
            lead = args[k][:len(args[k]) - len(args[k].lstrip())]
            args[k] = f"{lead}{MARK}({c}){arg}" if re.fullmatch(SIMPLE, arg) else f"{lead}{MARK}({c})({arg})"
            changed = True
        pre = re.search(r"[;{}]\s*$", text[:i]) and text[e + 1] == ";"
        call = f"{n}({','.join(args + rest)})"
        if old[0] != sig[0] and old[0] != "void" and not pre:
            if sig[0] == "void":
                return None
            call = f"{MARK}({old[0]}){call}"
            if text[e + 1:e + 3] == "->" or text[e + 1] in "[.":
                call = f"({call})"
            changed = True
        if changed:
            edits.append((i, e + 1, call))
        else:
            edits.append((i, o, n))
    return splice(text, edits)


def func_names(text):
    out = {}
    for m in USE.finditer(text):
        n, t = m.groups()
        if re.search(DECL + rf"[^\n;={{}}()]*\b{n}__as_{t}\([^;{{}}]*\)\s*;", text, re.M):
            out.setdefault(n, {})[t] = 1
        else:
            for r in regions(text, n):
                if r[2] == f"{n}__as_{t}" and re.search(DECL + rf"[^\n;={{}}()]*\b{n}\([^;{{}}]*\)\s*;", text[r[0]:r[1]], re.M):
                    out.setdefault(n, {})[t] = 1
    return out


def fdefs():
    out = {}
    for f in (ROOT / "src/game").rglob("*.c"):
        if "/data/" in str(f):
            continue
        for m in re.finditer(DECL + r"(?!extern|static)([A-Za-z][\w ]*?[ *]+)(\w+)\(([^;{}]*?)\)\s*\{", f.read_text(), re.M):
            out[m.group(2)] = parse_proto(m.group(1) + m.group(2) + "(" + m.group(3) + ")")
    return out


def do_func(text, n, tags, ok, dfn):
    us, decls, _ = uses(text, n)
    cands = []

    def add(p):
        if p and p[1] is not None and None not in p[1]:
            for q in (void(p), p):
                if q not in cands:
                    cands.append(q)
    for a, b, who in decls:
        if who is None:
            add(parse_proto(text[a:b].strip().split("/*")[0]))
    add(void(dfn) if dfn else None)
    for a, b, who in decls:
        add(parse_proto(text[a:b].strip().split("/*")[0]))
    last = None
    for c in cands:
        v = unify_func(text, n, tags, c)
        if v is not None:
            if ok(v):
                return da.slim(v, ok), list(tags)
            last = v
    best = (0, None, None)
    for c in cands[:8]:
        t, got = text, []
        for tag in tags:
            v = unify_func(t, n, [tag], c)
            if v is not None and ok(v):
                t = v
                got.append(tag)
        if len(got) > best[0]:
            best = (len(got), t, got)
    if best[0]:
        return da.slim(best[1], ok), best[2]
    return None, last


def decl_parts(s):
    """(type, dims) of an object declaration, None if it is something else."""
    s = re.sub(r"/\*.*?\*/", "", s)
    s = re.sub(r"__attribute__\s*\(\(.*?\)\)\)?", "", s)
    m = re.match(r"\s*(?:extern\s+)?([A-Za-z_][\w ]*?[ *]+(?:volatile\s+)?)(\w+)\s*((?:\[[^\]]*\])*)\s*(?:;|=|$)", s)
    if not m or "," in s:
        return None
    ty = re.sub(r"\s+", " ", re.sub(r"\s*\*", " *", m.group(1))).strip().replace("* *", "**")
    return ty, re.findall(r"\[[^\]]*\]", m.group(3))


def view(n, real, want, text, i, j):
    """(start, end, replacement) that reads n as want where it is declared as real."""
    (rt, rd), (wt, wd) = real, want
    base = n if rd else f"&{n}"
    star = "" if wt.endswith("*") else " "
    if rt.startswith("const ") and not wt.startswith("const "):
        base = f"{base}"
    if wd:
        inner = "".join(wd[1:])
        ptr = f"{wt}{star}(*){inner}" if inner else f"{wt}{star}*"
        ex = f"({ptr}){base}"
        if re.match(r"\s*\[", text[j:]):
            return i, j, f"(({ptr}){base})"
        if text[i - 1:i] == "&" and text[i - 2:i] != "&&":
            return i - 1, j, f"({ex})"
        if text[i - 1:i] == "*" or re.match(r"\s*[-+]", text[j:]):
            return i, j, f"({ex})"
        return i, j, f"({ex})" if not re.match(r"\s*[,)]", text[j:]) else ex
    if re.match(r"\.", text[j:]):
        return i, j + 1, f"(({wt}{star}*){base})->"
    if text[i - 1:i] == "&" and text[i - 2:i] != "&&" and not re.search(r"[\w)\]]\s*$", text[:i - 1]) \
            and not re.match(r"\s*(->|\[|\()", text[j:]):
        return i - 1, j, f"({wt}{star}*){base}"
    return i, j, f"(*({wt}{star}*){base})"


def byvalue(n, want):
    wt = want[0]
    return f"(({wt}){n})"


HEADERS = "\n".join(h.read_text() for h in sorted((ROOT / "include").rglob("*.h")))


def name_structs(text):
    """extern struct { ... } X__as_T;  gets its type a name, so a cast can say it."""
    def f(m):
        ty = "View_" + m.group(4)
        return f"typedef {m.group(2)} {ty};\nextern {ty} {m.group(3)}{m.group(5)};\n"
    return re.sub(r"^(extern) ((?:volatile )?struct \{[^\n]*\}) (\w+?__as_(\w+))((?:\[[^\]]*\])*);\n", f, text, flags=re.M)


def definition(text, n, a):
    """(span of the whole definition, span of its type and dims, type, dims, has initializer)."""
    for m in re.finditer(DECL + rf"(?!extern\b)((?:const )?[A-Za-z][\w ]*?[ *]+){n}\s*((?:\[[^\]]*\])*)([^;=]*)([=;])", text, re.M):
        if "(" in m.group(1) or m.group(3).strip() and "__attribute__" not in m.group(3):
            continue
        ty = re.sub(r"\s+", " ", re.sub(r"\s*\*", " *", m.group(1))).strip().replace("* *", "**")
        return m, ty, re.findall(r"\[[^\]]*\]", m.group(2))
    return None


def do_data_one(text, n, tag, ok, flip):
    a = f"{n}__as_{tag}"
    us, decls, _ = uses(text, n)
    mine = next((decl_parts(text[d[0]:d[1]].rstrip()) for d in decls if d[2] == a), None)
    if mine is None:
        # an array of function pointers: the stored function gets a cast
        fp = [d for d in decls if d[2] == a and "(*" in text[d[0]:d[1]]]
        m = re.search(rf"^extern [^\n]*\(\*{a}\[\]\)\([^\n]*\);\n", text, re.M)
        if not (fp or m):
            return None
        t = text
        for r in sorted(regions(text, n), reverse=True):
            if r[2] == a:
                if r[4]:
                    t = t[:r[4][0]] + t[r[4][1]:]
                body = re.sub(rf"\b{n}\b", a, t[r[0]:r[4][0] if r[4] else len(t)]) if r[4] else t[r[0]:]
                t = t[:r[3][0]] + body + (t[r[4][0]:] if r[4] else "")
        m = re.search(rf"^extern ([^\n]*)\(\*(?:{a}|{n})\[\]\)(\([^\n]*\));\n", t, re.M)
        if not m or a not in m.group(0):
            return None
        t = t[:m.start()] + t[m.end():]
        for v in (re.sub(rf"\b{a}(\[\w+\]) = (?=\w)", rf"{n}\1 = (void *)", t), t):
            v = re.sub(rf"\b{a}\b(?=\[\w+\] = )", n, v)
            v = re.sub(rf"\b{a}\b", f"(({m.group(1).strip()} (**){m.group(2)}){n})", v)
            if ok(v):
                return v
        return None
    d_ = definition(text, n, a)
    in_def = d_ and (d_[0].start(), d_[0].end())
    us = [u for u in us if not (in_def and in_def[0] <= u[0] < in_def[1])]
    plain = [(d[0], d[1]) for d in decls if d[2] is None and not (in_def and in_def[0] <= d[0] < in_def[1])]
    pt = None
    for s, e in plain:
        pt = decl_parts(text[s:e].rstrip())
    h = None
    if pt is None:
        h = re.search(rf"^extern [^\n;]*\b{n}\b[^\n;]*;", HEADERS, re.M)
        if h:
            pt = decl_parts(h.group(0))
    edits = []
    for r in regions(text, n):
        if r[2] == a:
            edits.append((*r[3], ""))
            if r[4]:
                edits.append((*r[4], ""))
    mydecls = sorted(d for d in decls if d[2] == a)
    first_use = min((u[0] for u in us if u[2] == a), default=len(text))
    if plain and plain[0][0] > first_use:  # the file's own comes too late
        line = text[plain[0][0]:plain[0][1]]
        edits += [(plain[0][0], plain[0][1], ""), (mydecls[0][1], mydecls[0][1], line)]
    attempts = []

    def promote():
        es = list(edits)
        for k, d in enumerate(mydecls):
            es.append((d[0], d[1], re.sub(rf"\b{a}\b", n, text[d[0]:d[1]]) if k == 0 else ""))
        for i, ln, who in us:
            if who == a:
                es.append((i, i + ln, n))
        return es

    def casts(real, mode, extra=(), where=""):
        es = list(edits) + list(extra)
        top = min([mydecls[0][0]] + [r[3][0] for r in regions(text, n) if r[2] == a])
        early = where and top < mydecls[0][0]
        if early:
            inc = [m.end() for m in re.finditer(r"^#include[^\n]*\n", text, re.M)]
            es.append((max(inc), max(inc), where) if inc and max(inc) > top else (top, top, where))
        for k, d in enumerate(mydecls):
            es.append((d[0], d[1], where if k == 0 and not early else ""))
        for i, ln, who in us:
            if who != a:
                continue
            if mode == "value" and not re.match(r"\s*(=[^=]|\+\+|--|[-+|&]=)", text[i + ln:]) and text[i - 1:i] != "&":
                es.append((i, i + ln, byvalue(n, mine)))
            else:
                es.append(view(n, real, mine, text, i, i + ln))
        return es
    others = any(d[2] and d[2] != a for d in decls)
    if pt is None and not others:
        # the only view: its declaration stays, under the real name, and the
        # definition takes its type when that is the same size
        attempts.append(promote())
        if d_:
            m, ty, dims = d_
            wt, wd = mine
            st = "" if wt.endswith("*") else " "
            for dim in {"".join(wd), "".join(["[1]"] + wd[1:]) if wd else ""}:
                attempts.append(promote() + [(m.start(1), m.end(2), f"{wt}{st}{n}{dim}")])
            if wd:
                q = text[m.start():m.end(2)]
                attempts.append(promote() + [(m.start(1), m.end(2), f"{wt}{st}{n}[sizeof({q.replace(n, '').strip()}) / sizeof({wt})]")
                                             ] if 0 else promote())
    if pt is None and d_ and not others and (not mine[1] or mine[1] == ["[]"]):
        # the definition's plain words and the view, as one union
        m, ty, dims = d_
        st = "" if ty.endswith("*") else " "
        un = f"U_{n}"
        for al in ("", " __attribute__((aligned(16)))"):
            es = list(edits)
            for k, d in enumerate(mydecls):
                es.append((d[0], d[1], f"typedef union {{ {ty}{st}raw{''.join(dims) or '[1]'}; {mine[0]} v{'[1]' if mine[1] else ''}; }} {un};\n"
                           f"extern {un} {n}{al};\n" if k == 0 else ""))
            for i, ln, who in us:
                if who == a:
                    es.append((i, i + ln, f"{n}.v"))
            es.append((m.start(1), m.end(2), f"{un} {n}"))
            attempts.append(es)
    if "aligned(16)" in text[mydecls[0][0]:mydecls[0][1]] and (pt or d_):
        wt = mine[0] + "_A16"
        real = pt or (d_[1], d_[2])
        ex = "" if pt else f"extern {d_[1]} {n}{''.join(d_[2])} __attribute__((aligned(16)));\n"
        td = "" if re.search(rf"\b{wt}\b", text) else f"typedef {mine[0]} {wt} __attribute__((aligned(16)));\n"
        es = list(edits)
        for k, d in enumerate(mydecls):
            es.append((d[0], d[1], td + ex if k == 0 else ""))
        for i, ln, who in us:
            if who == a:
                es.append(view(n, real, (wt, mine[1]), text, i, i + ln))
        attempts.append(es)
    if pt is None and d_:
        ty, dims = d_[1], d_[2]
        st = "" if ty.endswith("*") else " "
        for rd in ([dims] if dims else [[]]):
            un = (["[]"] + rd[1:]) if rd else []
            attempts.append(casts((ty, rd), "cast", (), f"extern {ty}{st}{n}{''.join(un)};\n"))
            attempts.append(casts((ty, rd), "cast", (), f"extern {ty}{st}{n}{''.join(rd)};\n"))
    if pt is None and not d_ and others:
        attempts.append(promote())
    if pt is not None:
        for mode in ("value", "cast"):
            if mode == "value" and (mine[1] or pt[1] or "*" not in mine[0]):
                continue
            attempts.append(casts(pt, mode))
        if d_ and not h and not others:
            # retype the definition and drop nothing else
            pass
        if flip and plain:
            es = list(edits)
            for d in mydecls:
                es.append((d[0], d[1], ""))
            new = re.sub(rf"\b{a}\b", n, text[mydecls[0][0]:mydecls[0][1]])
            for k, (s, e) in enumerate(sorted(plain)):
                es.append((s, e, new if k == 0 else ""))
            for i, ln, who in us:
                if who == a:
                    es.append((i, i + ln, n))
                elif who is None:
                    es.append(view(n, mine, pt, text, i, i + ln))
            attempts.append(es)
            if d_:
                m = d_[0]
                st = "" if mine[0].endswith("*") else " "
                attempts.append(es + [(m.start(1), m.end(2), f"{mine[0]}{st}{n}{''.join(mine[1]) if '[]' not in mine[1] else '[1]'}")])
    last = None
    for es in attempts:
        v = splice(text, es)
        if v is not None:
            last = v
            if ok(v):
                return v
    if WHY and flip:
        do_data_one.last = last
    return None


TIDY = [(r"\(\*\((\w+ \**)\)&\(\(\w+ \*+\)\(?(?:\*\(\w+ \*+\)&)?(\w+)\)?\)\)", r"(*(\1)&\2)"),
        (r"&\(\(\w+ \*\)\(\*\(\w+ \*\*\)&(\w+)\)\)", r"&\1"),
        (r"&\(\(\w+ \*+\)(\w+)\)(?=\))", r"&\1"),
        (r"\((\w+ \*+)\)\((\w+ \*+)\)(?=&?[A-Za-z_])", r"(\1)"),
        (r"\(\*\((\w+ \*)\*\)&(\w+)\)", r"((\1)\2)"),
        (r"\((s8|u8|s16|u16)\)\(s32\)(?=[A-Za-z_])", r"(\1)"),
        (r"\((void \*)\)\(\((?:s32|u32)\)(\w+)\)", r"(\1)\2"),
        (r"\(void \*\)(?=&?[A-Za-z_]\w*[,)])", ""),
        (r"\(\(void \*\)(&?\w+)\)", r"(\1)"),
        (r"\(((?:\w+) \*+)\)\((\(\(\w+ \*+\)\w+\))\)", r"(\1)\2")]


def tidy(text, ok):
    """Simplify the casts one at a time, where that makes no difference."""
    for pat, to in TIDY:
        pos = 0
        spots = list(re.finditer(pat, text))
        if not spots:
            continue
        v = re.sub(pat, to, text)
        if ok(v):
            text = v
            continue
        while True:
            m = re.compile(pat).search(text, pos)
            if not m:
                break
            v = text[:m.start()] + m.expand(to) + text[m.end():]
            if ok(v):
                text, pos = v, m.start()
            pos = max(pos, m.start()) + 1
    return text


def do_union(text, n, ok):
    """One declaration for every view of n: a part's own type for the whole file,
    or a union with a member for each view."""
    us, decls, _ = uses(text, n)
    d_ = definition(text, n, "")
    in_def = (d_[0].start(), d_[0].end()) if d_ else (-1, -1)
    us = [u for u in us if not in_def[0] <= u[0] < in_def[1]]
    decls = [d for d in decls if not in_def[0] <= d[0] < in_def[1]]
    views = {}
    for d in decls:
        q = decl_parts(text[d[0]:d[1]].rstrip())
        if q is None:
            return None
        views.setdefault(d[2], (q[0], tuple(q[1])))
    if None not in views and d_ and any(u[2] is None for u in us):
        return None
    edits = []
    for r in regions(text, n):
        edits.append((*r[3], ""))
        if r[4]:
            edits.append((*r[4], ""))
    if not decls or not us:
        return None
    top = min(u[0] for u in us)
    place = min([d for d in decls if d[0] < top], key=lambda d: -d[0], default=None)
    if place is None:
        return None

    def build(decl, ren, dtype):
        es = list(edits)
        for d in decls:
            es.append((d[0], d[1], decl if d is place else ""))
        for i, ln, who in us:
            r = ren(i, i + ln, who)
            if r is None:
                return None
            es.append(r)
        if d_ and dtype:
            m = d_[0]
            es.append((m.start(1), m.end(2), dtype))
        return splice(text, es)
    tries = []
    for who, (ty, dims) in views.items():
        st = "" if ty.endswith("*") else " "
        dd = f"{ty}{st}{n}{''.join(dims)}"
        tries.append(build(f"extern {dd};\n", lambda i, j, w: (i, j, n), dd.replace("[]", "[1]")))
    kinds = list(dict.fromkeys(views.values()))
    mem = {k: "abcdefghijkl"[x] for x, k in enumerate(kinds)} if len(kinds) < 12 else {}
    un = f"U_{n}"

    def member(ty, dims, m):
        return f"{ty}{'' if ty.endswith('*') else ' '}{m}{''.join(dims)};"
    if mem:
        base = lambda t: t[0]  # noqa: E731
        if all(k[1][:1] for k in kinds):  # arrays: a union for each element
            cnt = next((k[1][0] for k in kinds if k[1][0] != "[]"), "[]")
            u = " ".join(member(base(k), k[1][1:], mem[k]) for k in kinds)

            def ren(i, j, w):
                if w not in views:
                    return None
                x = re.match(r"\s*\[", text[j:])
                if x:
                    e, dep = j + x.end(), 1
                    while dep:
                        dep += (text[e] == "[") - (text[e] == "]")
                        e += 1
                    inner = text[j:e]
                    return (i, e, f"{n}{inner}.{mem[views[w]]}") if n not in inner else (i, j, f"{n}__el_{mem[views[w]]}")
                return i, j, f"({member(base(views[w]), [], '').rstrip('; ')} *){n}"
            v = build(f"typedef union {{ {u} }} {un};\nextern {un} {n}{cnt};\n", ren, f"{un} {n}{cnt if cnt != '[]' else '[1]'}")
            while v and (x := re.search(rf"\b{n}__el_(\w)\[", v)):  # nested subscripts, outermost last
                e, dep = x.end(), 1
                while dep:
                    dep += (v[e] == "[") - (v[e] == "]")
                    e += 1
                v = v[:x.start()] + n + v[x.end() - 1:e] + f".{x.group(1)}" + v[e:]
            tries.append(v)
        u = " ".join(member(k[0], [("[1]" if q == "[]" else q) for q in k[1]], mem[k]) for k in kinds)
        vol = ""
        tries.append(build(f"typedef union {{ {u} }} {un};\nextern {vol}{un} {n};\n",
                           lambda i, j, w: (i, j, f"{n}.{mem[views[w]]}") if w in views else None, f"{un} {n}"))
        raw = [k for k in kinds]
        if d_:
            q = f"{d_[1]}{'' if d_[1].endswith('*') else ' '}raw{''.join(d_[2]) or ''};"
            tries.append(build(f"typedef union {{ {q} {u} }} {un};\nextern {un} {n};\n",
                               lambda i, j, w: (i, j, f"{n}.{mem[views[w]]}") if w in views else None, f"{un} {n}"))
    for v in tries:
        if v is not None and ok(v):
            return v
    return None


def one(rel, tmp, mode, defs):
    p = ROOT / rel
    t0 = text = p.read_text()
    if mode != "tidy" and not USE.search(text):
        return rel, 0, 0
    o = tmp / (re.sub(r"\W", "_", rel) + ".o")
    if od.compile_err(text, rel, o, False) is not None:
        return rel, 0, 0
    want = da.sig(ct.Obj(o))
    total = len(set(USE.findall(text)))

    if od.compile_err(text, rel, o, True) is not None:
        return rel, 0, total

    def nmsig():
        # small objects are common symbols, which are in no section
        ob = ct.Obj(o)
        syms = sorted((y.name, y["st_size"]) for y in ob.byname.values() if y["st_info"]["type"] != "STT_FILE"
                      and not re.match(r"@|\.", y.name))
        return da.sig(ob), syms
    nmwant = nmsig()

    def ok(t):
        return t is not None and od.compile_err(t, rel, o, False) is None and da.sig(ct.Obj(o)) == want \
            and od.compile_err(t, rel, o, True) is None and nmsig() == nmwant
    gone = 0
    if mode in ("", "func"):
        for n, tags in func_names(text).items():
            v, got = do_func(text, n, list(tags), ok, defs.get(n))
            if v is not None:
                text, gone = v, gone + len(got)
            elif WHY:
                e = isinstance(got, str) and od.compile_err(got, rel, o, False)
                print("WHY", rel, n, len(tags), "err " + re.sub(r"\s+", " ", str(e))[150:500] if e else "code" if got else "shape")
    if mode in ("", "data"):
        v = name_structs(text)
        if v != text and ok(v):
            text = v
        for flip in (False, False, True):
            funcs = func_names(text)
            for n, t in list(dict.fromkeys(USE.findall(text))):
                if t in funcs.get(n, {}):
                    continue
                v = do_data_one(text, n, t, ok, flip)
                if v is not None:
                    text, gone = v, gone + 1
                elif WHY and flip:
                    v = getattr(do_data_one, "last", None) if mode == "data" else None
                    e = v and od.compile_err(v, rel, o, False)
                    e2 = v and not e and od.compile_err(v, rel, o, True)
                    print("WHYD", rel, n, t, "ERR " + re.sub(r"\s+", " ", str(e))[120:420] if e else
                          "NM " + re.sub(r"\s+", " ", str(e2))[120:420] if e2 else "code" if v else "none")
                    do_data_one.last = None
        for n in list(dict.fromkeys(m[0] for m in USE.findall(text))):
            if n in func_names(text):
                continue
            k = len(set(USE.findall(text)))
            v = do_union(text, n, ok)
            if v is not None:
                text = v
                gone += k - len(set(USE.findall(text)))
    if mode == "tidy":
        text = tidy(text, ok)
    if text != t0:
        p.write_text(text)
    return rel, gone, total


def main():
    mode = "tidy" if "--tidy" in sys.argv else "func" if "--func" in sys.argv else "data" if "--data" in sys.argv else ""
    files = [a for a in sys.argv[1:] if not a.startswith("--")] or \
        [str(p.relative_to(ROOT)) for p in sorted((ROOT / "src/game").rglob("*.c"))
         if "/data/" not in str(p) and not p.name.startswith(".")]
    tmp = Path(tempfile.mkdtemp(dir=ROOT / "build"))
    defs = fdefs()
    with ThreadPoolExecutor(24 if not WHY else 1) as ex:
        res = list(ex.map(lambda f: one(f, tmp, mode, defs), files))
    for rel, g, n in sorted(res, key=lambda r: -r[1]):
        if g:
            print(f"{rel}: {g} of {n}")
    print(f"{sum(r[1] for r in res)} of {sum(r[2] for r in res)} aliases dropped", file=sys.stderr)


if __name__ == "__main__":
    main()
