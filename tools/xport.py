#!/usr/bin/env python3
"""AC1's finished C compiled with MOA's compiler: which MOA functions it reproduces.

    venv/Scripts/python.exe tools/xport.py index            # compile AC1's src/**/*.c, write the index
    venv/Scripts/python.exe tools/xport.py report [--loose] # per-unit share of MOA covered by AC1 C
    venv/Scripts/python.exe tools/xport.py list UNIT [--loose] [--max N]   # each MOA function's AC1 source

AC1 (../Armored Core, read only) is 100% C. Each of its .c files is preprocessed with
AC1's include dirs and SKIP_ASM (INCLUDE_ASM lines vanish), compiled with MOA's cc1 (GCC 2.8.1 SN32)
and maspsx, and every function in the object is normalized: objdump -dr, operands carrying a
relocation masked as '@' (with the symbol kept for the rename map), branch targets made
function-relative. MOA's side is the built object of each unit (build/USA/src/<unit>/<unit>.c.o, the
retail asm assembled), normalized the same way.

An exact hit means AC1's function body, renamed, compiles to MOA's instructions: a port candidate to
verify with the real build. --loose also masks immediates and registers (a near twin: AC1's C is a
draft). The index is written to build/xport/ac1_index.json.
"""
import argparse
import concurrent.futures as cf
import glob
import json
import os
import re
import subprocess
import sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
AC1 = os.path.join(os.path.dirname(ROOT), "Armored Core")
BIN = os.path.join(ROOT, "tools", "windows", "binutils")
AS = os.path.join(BIN, "mips-linux-gnu-as.exe")
OBJDUMP = os.path.join(BIN, "mips-linux-gnu-objdump.exe")
CPP = os.path.join(ROOT, "tools", "windows", "gcc-win", "bin", "gcc.exe")
CC1 = os.path.join(ROOT, "tools", "windows", "gcc-psx", "CC1PSX.EXE")
OUT = os.path.join(ROOT, "build", "xport")
FLAGS = ("-O2 -mips1 -mcpu=3000 -w -funsigned-char -fpeephole -ffunction-cse -fpcc-struct-return "
         "-fcommon -msoft-float -mgas -fgnu-linker -gcoff -G0 -quiet").split()
ASF = ["-EL", "-march=r3000", "-mtune=r3000", "-no-pad-sections", "-G0"]


def run(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, **kw)


FUNC_HDR = re.compile(r"^([0-9a-f]+) <([^>]+)>:$")
INS_LINE = re.compile(r"^\s*([0-9a-f]+):\t([0-9a-f]{8}) \t(.*)$")
REL_LINE = re.compile(r"^\s*([0-9a-f]+): (R_MIPS_\w+)\t(.*)$")
CONST_SYM = re.compile(r"^D_(1F8[0-9A-F]{5})$")   # scratchpad and I/O: constants in C, symbols in splat's asm


def functions(obj, keep=None):
    """{name: (normalized tuple, [reloc symbols], n instructions)} for the .text functions of obj."""
    out = run([OBJDUMP, "-dr", "-z", "-M", "no-aliases", "-j", ".text", obj]).stdout
    funcs = {}
    cur = None
    start = 0
    rows = []

    def flush():
        if cur and (keep is None or cur in keep):
            funcs[cur] = finish(rows, start)
    for l in out.split("\n"):
        m = FUNC_HDR.match(l)
        if m:
            name = m.group(2)
            if name.startswith(".L") or name.startswith("L"):
                continue
            flush()
            cur, start, rows = name, int(m.group(1), 16), []
            continue
        m = INS_LINE.match(l)
        if m and cur:
            rows.append([int(m.group(1), 16), m.group(3), None, int(m.group(2), 16)])
            continue
        m = REL_LINE.match(l)
        if m and cur and rows:
            rows[-1][2] = (m.group(2), m.group(3))
    flush()
    return funcs


def finish(rows, start):
    """(normalized instructions, [[symbol, addend], ...] in order, instruction count). REL addends come
    from the instruction fields: R_MIPS_26 target, HI16 paired with the next LO16 of the symbol."""
    norm, syms = [], []
    pending = {}   # symbol -> (hi, [indices of its HI16 entries in syms])
    cpending = {}  # constant symbol -> (hi, [indices of its HI16 instructions in norm])
    for addr, text, rel, word in rows:
        text = re.sub(r" <[^>]*>$", "", text).strip()
        parts = text.split("	", 1)
        op = parts[0]
        ops = parts[1] if len(parts) > 1 else ""
        cm = CONST_SYM.match(re.sub(r"[+-]0x[0-9a-f]+$", "", rel[1])) if rel else None
        if cm and rel[0] in ("R_MIPS_HI16", "R_MIPS_LO16"):
            # splat's %hi/%lo(D_1F80XXXX) (scratchpad, I/O) is a constant in C: print what C's object shows
            value = int(cm.group(1), 16)
            if rel[0] == "R_MIPS_HI16":
                hi, idx = cpending.get(cm.group(0), (None, []))
                if hi != (word & 0xFFFF):
                    idx = []
                idx.append(len(norm))
                cpending[cm.group(0)] = (word & 0xFFFF, idx)
                norm.append((op, ops, value + ((word & 0xFFFF) << 16)))   # filled by its LO16 (or at the end)
                continue
            lo = word & 0xFFFF
            lo = lo - 0x10000 if lo & 0x8000 else lo
            hi, idx = cpending.get(cm.group(0), (0, []))
            full = (value + ((hi or 0) << 16) + lo) & 0xFFFFFFFF
            for k in idx:
                norm[k] = (norm[k][0], norm[k][1], full)
            low = full & 0xFFFF
            if "(" in ops:
                ops = re.sub(r"-?\b(0x[0-9a-f]+|\d+)\(", "%d(" % (low - 0x10000 if low & 0x8000 else low), ops)
            elif op in ("ori", "andi", "xori"):
                ops = re.sub(r",[^,]*$", ",0x%x" % low, ops)
            else:
                ops = re.sub(r",[^,]*$", ",%d" % (low - 0x10000 if low & 0x8000 else low), ops)
            norm.append(op + " " + ops)
            continue
        if rel:
            kind, sym = rel
            sym = re.sub(r"[+-]0x[0-9a-f]+$", "", sym)
            if kind == "R_MIPS_26":
                syms.append([sym, (word & 0x3FFFFFF) << 2, "26"])
                ops = "@"
            elif kind == "R_MIPS_HI16":
                hi, idx = pending.get(sym, (None, []))
                if hi != (word & 0xFFFF):
                    idx = []
                idx.append(len(syms))
                pending[sym] = (word & 0xFFFF, idx)
                syms.append([sym, (word & 0xFFFF) << 16, "HI16"])
                ops = re.sub(r",[^,]*$", ",@", ops)
            elif kind in ("R_MIPS_LO16", "R_MIPS_GPREL16"):
                lo = word & 0xFFFF
                lo = lo - 0x10000 if lo & 0x8000 else lo
                hi, idx = pending.get(sym, (0, []))
                add = ((hi or 0) << 16) + lo
                for k in idx:
                    syms[k][1] = add
                syms.append([sym, add, "LO16"])
                ops = re.sub(r"-?\b(0x[0-9a-f]+|\d+)\(", "@(", ops) if "(" in ops else re.sub(r",[^,]*$", ",@", ops)
            else:
                syms.append([sym, 0, kind])
                ops = "@" + kind
        elif op.startswith("b") or op in ("j",):
            m = re.search(r"(0x[0-9a-f]+|[0-9a-f]+)$", ops)
            if m and op != "break":
                try:
                    tgt = int(m.group(1), 16)
                    ops = ops[:m.start()] + "+%x" % (tgt - start)
                except ValueError:
                    pass
        norm.append(op + " " + ops)
    for k, ins in enumerate(norm):
        if isinstance(ins, tuple):   # a constant symbol's HI16: %hi of the value its LO16 completed
            op, ops, full = ins
            norm[k] = op + " " + re.sub(r",[^,]*$", ",0x%x" % (((full + 0x8000) >> 16) & 0xFFFF), ops)
    return tuple(norm), syms, len(rows)


def loosen(norm):
    out = []
    for ins in norm:
        op, _, ops = ins.partition(" ")
        ops = re.sub(r"\b(zero|at|v[01]|a[0-3]|t\d|s[0-8]|k[01]|gp|sp|fp|ra)\b", "r", ops)
        ops = re.sub(r"-?\b(0x[0-9a-f]+|\d+)\b", "#", ops)
        out.append(op + " " + ops)
    return tuple(out)


def compile_ac1(cfile):
    rel = os.path.relpath(cfile, AC1).replace("\\", "/")
    base = os.path.join(OUT, "ac1", rel.replace("/", "_"))
    os.makedirs(os.path.dirname(base), exist_ok=True)
    i, s, o = base + ".i", base + ".s", base + ".o"
    r = run([CPP, "-E", "-P", "-undef", "-nostdinc", "-D_LANGUAGE_C", "-DVER_USA", "-DSKIP_ASM",
             "-I", os.path.join(AC1, "include"), "-I", os.path.join(AC1, "build", "USA"), "-o", i, cfile])
    if r.returncode:
        return rel, None, "cpp: " + r.stderr[:300]
    r = run([CC1, i] + FLAGS + ["-o", s], stdin=subprocess.DEVNULL)
    if r.returncode:
        return rel, None, "cc1: " + r.stderr[:300]
    r = run([sys.executable, os.path.join(ROOT, "tools", "maspsx", "maspsx.py"), "--aspsx-version=2.56",
             "--run-assembler", "--gnu-as-path=" + AS] + ASF + ["-I", os.path.join(AC1, "include"), "-o", o, s],
            stdin=subprocess.DEVNULL, cwd=AC1)
    if r.returncode:
        return rel, None, "maspsx: " + (r.stderr or r.stdout)[:300]
    return rel, o, None


def cmd_index(a):
    files = sorted(glob.glob(os.path.join(AC1, "src", "**", "*.c"), recursive=True))
    index = {}
    with cf.ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
        for rel, o, err in ex.map(compile_ac1, files):
            if err:
                print("%s: %s" % (rel, err.strip().split("\n")[0]))
                continue
            unit = rel.split("/")[1]
            fs = functions(o)
            for name, (norm, syms, n) in fs.items():
                index["%s:%s" % (unit, name)] = {"norm": list(norm), "syms": syms, "n": n, "file": rel}
            print("%s: %d functions" % (rel, len(fs)))
    os.makedirs(OUT, exist_ok=True)
    json.dump(index, open(os.path.join(OUT, "ac1_index.json"), "w"))
    print("indexed %d AC1 functions" % len(index))


def moa_units():
    us = []
    for line in open(os.path.join(ROOT, "configs", "USA", "units.txt")):
        f = line.split()
        if f and not f[0].startswith("#"):
            us.append(f[0])
    return us


def moa_funcs(unit):
    objs = glob.glob(os.path.join(ROOT, "build", "USA", "src", unit, "**", "*.c.o"), recursive=True)
    fs = {}
    for o in objs:
        fs.update(functions(o))
    return fs


def load_index(loose):
    index = json.load(open(os.path.join(OUT, "ac1_index.json")))
    by = defaultdict(list)
    for key, v in index.items():
        norm = tuple(v["norm"])
        by[loosen(norm) if loose else norm].append(key)
    return index, by


def cmd_report(a):
    index, by = load_index(a.loose)
    tf = tb = hf = hb = 0
    seen = {}
    for unit in moa_units():
        fs = moa_funcs(unit)
        uf = ub = xf = xb = 0
        for name, (norm, syms, n) in fs.items():
            if n <= 2:   # empty `jr ra; nop` bodies: splat writes them as C already
                pass
            key = loosen(norm) if a.loose else norm
            hit = key in by
            uf += 1
            ub += 4 * n
            if hit:
                xf += 1
                xb += 4 * n
            seen.setdefault(norm, (4 * n, hit))
        print("%-8s %5d funcs %7d bytes | from AC1 C %5d funcs (%5.1f%%) %7d bytes (%5.1f%%)" % (
            unit, uf, ub, xf, 100.0 * xf / max(uf, 1), xb, 100.0 * xb / max(ub, 1)))
        tf += uf
        tb += ub
        hf += xf
        hb += xb
    print("ALL      %5d funcs %7d bytes | from AC1 C %5d funcs (%5.1f%%) %7d bytes (%5.1f%%)" % (
        tf, tb, hf, 100.0 * hf / tf, hb, 100.0 * hb / tb))
    db = sum(b for b, _ in seen.values())
    dh = sum(b for b, h in seen.values() if h)
    print("distinct MOA bodies %d (%d bytes); covered by AC1 C: %d (%d bytes, %.1f%%)" % (
        len(seen), db, sum(1 for _, h in seen.values() if h), dh, 100.0 * dh / db))


def cmd_list(a):
    index, by = load_index(a.loose)
    fs = moa_funcs(a.unit)
    rows = []
    for name, (norm, syms, n) in fs.items():
        key = loosen(norm) if a.loose else norm
        if key in by and (a.max is None or 4 * n <= a.max):
            rows.append((n, name, by[key]))
    for n, name, keys in sorted(rows):
        print("%s %4d %s" % (name, 4 * n, " ".join(keys[:3]) + (" +%d" % (len(keys) - 3) if len(keys) > 3 else "")))
    print("%d functions" % len(rows))


# AC1 units whose copy of a body to prefer, per MOA unit (their types come along as include/ac1/<unit>.h)
PREF = {"main": ["main"], "fdat206": ["fdat201"]}
for _u in ("fdat207", "fdat208", "fdat209", "fdat210", "fdat211"):
    PREF[_u] = ["fdat202", "fdat203", "fdat204"]
ADDRNAME = re.compile(r"\b(?:func|D|jtbl)_[0-9A-F]{8}\w*")


def ac1_body(unit, func):
    """The definition of func in AC1's src/<unit>/*.c (original text), and the file's #defines it uses."""
    for p in sorted(glob.glob(os.path.join(AC1, "src", unit, "**", "*.c"), recursive=True)):
        s = open(p, encoding="utf-8").read()
        m = re.search(r"^(?![ \t/*])[^\n;{}#()=]*\b%s\([^;{]*\)(?:\n[ \t]+[^;{}()\n]*;)*\s*\{" % re.escape(func), s, re.M)
        if not m:
            continue
        i, depth = m.end(), 1
        while depth:
            depth += {"{": 1, "}": -1}.get(s[i], 0)
            i += 1
        body = s[m.start():i]
        defs = [d for d in re.findall(r"^#define\s+(\w+)[^\n]*$", s[:m.start()], re.M)]
        lines = [l for l in re.findall(r"^#define\s+\w+[^\n]*$", s[:m.start()], re.M)
                 if re.match(r"#define\s+(\w+)", l).group(1) in set(re.findall(r"\w+", body))]
        return body, lines
    return None, None


_decls = {}


def ac1_decls(unit):
    """name -> declaration text, from AC1's preprocessed source of unit (as compiled by `index`)."""
    if unit in _decls:
        return _decls[unit]
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    import cstmt
    i = glob.glob(os.path.join(OUT, "ac1", "src_%s_*.c.i" % unit))
    d = {}
    if i:
        for kind, st in cstmt.statements(open(i[0], encoding="utf-8").read()):
            if kind not in ("decl", "fndef"):
                continue
            names = cstmt.declared_names(st)
            core = cstmt._strip(st)
            if kind == "fndef":
                core = core[:core.index("{")].strip()
                if re.search(r"\)\s*\n?[^)]*;", core):     # K&R parameter declarations: old-style prototype
                    core = core[:core.index(")") + 1] if core.count("(") == 1 else core
                    core = re.sub(r"\(([^()]*)\)$", "()", core)
                core += ";"
            elif "=" in core:
                core = core[:core.index("=")].rstrip() + ";"
                if not core.startswith("extern"):
                    core = "extern " + core
            core = re.sub(r"\bstatic\s+", "", core)
            core = re.sub(r"\s+", " ", core).strip()
            for n in names:
                if len(names) == 1 and (n not in d or (kind == "decl" and d[n][0] == "fndef")):
                    d[n] = (kind, core)
    _decls[unit] = {k: v[1] for k, v in d.items()}
    return _decls[unit]


def make_port(unit, mname, msyms, key, index):
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    import portlib
    aunit, aname = key.split(":")
    entry = index[key]
    body, defines = ac1_body(aunit, aname)
    if body is None:
        return None, "no AC1 source"
    mapping = {aname: mname}
    csyms = {}
    targets = {}
    for ea, em in zip(entry["syms"], msyms):
        sa, adda = ea[0], ea[1]
        sm, addm = em[0], em[1]
        if sa.startswith(".") or sm.startswith("."):
            continue
        # a %hi can serve several %lo offsets (CSE shares the lui): map through LO16 and jumps only
        if "HI16" in (ea[2:3] + em[2:3]):
            continue
        base = portlib.addr_of(unit, sm)
        if base is None:
            return None, "no address for %s" % sm
        t = base + addm - adda
        if targets.setdefault(sa, t) != t:
            return None, "%s maps to two addresses" % sa
        if sa == aname:
            continue
        name, entry_c = portlib.name_for(unit, t, sm.startswith("func_") and adda == addm and addm == 0)
        mapping[sa] = name
        if entry_c:
            csyms[name] = entry_c
    new = portlib.rename(body, mapping)
    new = re.sub(r"^static\s+", "", new)
    left = set(ADDRNAME.findall(portlib.strip_comments(new))) - set(mapping.values())
    if left:
        return None, "unmapped " + ",".join(sorted(left)[:3])
    pre = "".join(portlib.rename(l, mapping) + "\n" for l in defines)
    text = "/* AC1 %s %s */\n%s%s" % (aunit, aname, pre, new)
    if defines:
        text += "\n" + "".join("#undef %s\n" % re.match(r"#define\s+(\w+)", l).group(1) for l in defines)
    decls = []
    known = ac1_decls(aunit)
    for sa, n in mapping.items():
        if sa not in known:
            continue
        d = portlib.rename(known[sa], {k: v for k, v in mapping.items()})
        if set(ADDRNAME.findall(d)) - set(mapping.values()):
            return None, "declaration of %s names other AC1 symbols" % sa
        a = targets.get(sa, portlib.addr_of(unit, n) or 0) if sa != aname else portlib.addr_of(unit, mname)
        decls.append((portlib.header_for(unit, a or 0), n, d))
    return portlib.Port(unit, mname, text, decls, csyms, types=aunit), None


def asm_left(unit):
    s = open(os.path.join(ROOT, "src", unit, unit + ".c"), encoding="utf-8").read()
    return set(re.findall(r'^INCLUDE_ASM\("[^"]+", (\w+)\);', s, re.M))


def cmd_port(a):
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    import portlib
    index = json.load(open(os.path.join(OUT, "ac1_index.json")))
    by = defaultdict(list)
    for key, v in index.items():
        by[tuple(v["norm"])].append(key)
    sdk = set()
    sp = os.path.join(ROOT, "configs", "USA", "sdk_funcs.txt")
    if os.path.exists(sp):
        sdk = {l.split()[0] for l in open(sp) if l.strip() and not l.startswith("#")}
    for unit in a.units:
        ok, out = portlib.build_ok(unit)   # fresh objects and ELF for the symbol tables
        if not ok:
            print("%s: does not build OK now; fix that first\n%s" % (unit, out[-800:]))
            return
        portlib._symcache.pop(unit, None)
        left = asm_left(unit)
        fs = moa_funcs(unit)
        # one AC1 type header per MOA unit: AC1's per-unit headers define the same type names differently
        h = open(os.path.join(ROOT, "include", unit + ".h"), encoding="utf-8").read()
        allowed = re.findall(r'#include "ac1/(\w+)\.h"', h)
        if not allowed:
            if unit in PREF:
                allowed = PREF[unit][:1]
            else:
                count = defaultdict(int)
                for mname, (norm, msyms, n) in fs.items():
                    if mname in left and norm in by:
                        for k in set(x.split(":")[0] for x in by[norm]):
                            count[k] += 1
                allowed = sorted(count, key=lambda k: (-count[k], k))[:1]
        pref = allowed
        ports, skipped = [], []
        for mname, (norm, msyms, n) in sorted(fs.items()):
            if mname not in left or mname in sdk or norm not in by:
                continue
            if a.max is not None and 4 * n > a.max:
                continue
            keys = sorted((k for k in by[norm] if k.split(":")[0] in allowed), key=lambda k: (pref.index(k.split(":")[0]), k))
            if not keys:
                skipped.append((mname, "twin only in other AC1 units than " + ",".join(allowed)))
                continue
            port, why = None, None
            for key in keys[:4]:
                port, why = make_port(unit, mname, msyms, key, index)
                if port:
                    break
            if port:
                ports.append(port)
            else:
                skipped.append((mname, why))
        print("%s: %d candidates, %d not portable" % (unit, len(ports), len(skipped)))
        for m, why in skipped[:a.verbose]:
            print("  skip %s: %s" % (m, why))
        if a.dry:
            continue
        kept = portlib.batch(unit, ports)
        print("%s: ported %d of %d" % (unit, len(kept), len(ports)))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("index")
    p = sub.add_parser("port")
    p.add_argument("units", nargs="+")
    p.add_argument("--max", type=int, default=None, help="only bodies up to N bytes")
    p.add_argument("--dry", action="store_true")
    p.add_argument("--verbose", type=int, default=10)
    p = sub.add_parser("report")
    p.add_argument("--loose", action="store_true")
    p = sub.add_parser("list")
    p.add_argument("unit")
    p.add_argument("--loose", action="store_true")
    p.add_argument("--max", type=int, default=None)
    a = ap.parse_args()
    {"index": cmd_index, "report": cmd_report, "list": cmd_list, "port": cmd_port}[a.cmd](a)


if __name__ == "__main__":
    main()
