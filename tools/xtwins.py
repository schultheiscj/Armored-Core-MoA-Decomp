#!/usr/bin/env python3
"""Cross-game twin finder: MOA functions whose asm equals an AC1 function's.

    venv/Scripts/python.exe tools/xtwins.py [--loose] [--list UNIT] [--ac1 PATH]

Both games' splat asm is normalized: every symbol operand (func_/D_/jtbl_/.L names, and named
symbols such as AC1's Psy-Q library names) becomes '@', and branch labels become 'label:'.
--loose also masks immediates (a near twin: other struct offsets or constants).

AC1's asm (`asm/USA/<unit>/{nonmatchings,matchings}/**/func_*.s` and named functions) holds every
function, matched or not, so the index covers all of AC1. Reports, per MOA unit, the functions and
bytes with an exact AC1 twin, and the whole-decomp share. --list UNIT prints each twin pair.
"""
import argparse
import glob
import os
import re
import sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
AC1 = os.path.join(os.path.dirname(ROOT), "Armored Core")
INS = re.compile(r"/\*\s+[0-9A-F]+\s+[0-9A-F]{8}\s+([0-9A-F]{8})\s+\*/\s*(.*)")
REG = re.compile(r"\$\w+")
IMM = re.compile(r"-?0x[0-9A-Fa-f]+|\b\d+\b")
GLABEL = re.compile(r"^glabel\s+(\S+)", re.M)


def norm_ins(text, loose):
    text = re.sub(r"\s+", " ", text).strip()
    parts = text.split(" ", 1)
    op = parts[0]
    ops = parts[1] if len(parts) > 1 else ""
    syms = []

    def sym(m):
        s = m.group(0)
        if s in ("hi", "lo", "gp_rel"):
            return s
        syms.append(s)
        return "@"
    # symbols: identifiers not preceded by $ or % or a digit/hex prefix
    ops = re.sub(r"(?<![\w$%.])(?:\.L[0-9A-Fa-f_]+|[A-Za-z_][\w.]*)", sym, ops)
    if loose:
        ops = IMM.sub("#", ops)
    return op + " " + ops, syms


def read_func(path, loose=False):
    """(normalized instruction tuple, symbols in order, instruction count)."""
    norm, syms, n = [], [], 0
    for line in open(path, encoding="utf-8", errors="replace"):
        line = line.split("/* handwritten")[0]
        m = INS.search(line)
        if m:
            ins, s = norm_ins(m.group(2), loose)
            norm.append(ins)
            syms.extend(s)
            n += 1
        else:
            t = line.strip()
            if t.startswith(".L") and t.endswith(":"):
                norm.append("label:")
                syms.append(t[:-1])
    return tuple(norm), syms, n


def func_files(asm_unit_dir):
    """Every function .s under a unit's nonmatchings/ and matchings/ (one function per file)."""
    out = []
    for sub in ("nonmatchings", "matchings"):
        for p in glob.glob(os.path.join(asm_unit_dir, sub, "**", "*.s"), recursive=True):
            head = open(p, encoding="utf-8", errors="replace").read(4096)
            m = GLABEL.search(head)
            if m:
                out.append((m.group(1), p))
    return out


def index_ac1(loose):
    idx = defaultdict(list)
    for udir in sorted(glob.glob(os.path.join(AC1, "asm", "USA", "*"))):
        unit = os.path.basename(udir)
        for name, p in func_files(udir):
            norm, syms, n = read_func(p, loose)
            idx[norm].append((unit, name, syms))
    return idx


def moa_units():
    units = []
    for line in open(os.path.join(ROOT, "configs", "USA", "units.txt")):
        f = line.split()
        if f and not f[0].startswith("#"):
            units.append(f[0])
    return units


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--loose", action="store_true")
    ap.add_argument("--list", default=None, help="print each twin of this MOA unit")
    ap.add_argument("--min", type=int, default=0, help="only count functions of at least N instructions")
    args = ap.parse_args()
    idx = index_ac1(args.loose)
    print("AC1 index: %d distinct bodies from %d functions" % (len(idx), sum(len(v) for v in idx.values())))
    tot_f = tot_b = tw_f = tw_b = 0
    uniq = {}          # MOA normalized body -> (bytes, twin?)
    for unit in moa_units():
        files = func_files(os.path.join(ROOT, "asm", "USA", unit))
        uf = ub = tf = tb = 0
        for name, p in sorted(files):
            norm, syms, n = read_func(p, args.loose)
            if n < args.min:
                continue
            uf += 1
            ub += n * 4
            hit = idx.get(norm)
            if hit:
                tf += 1
                tb += n * 4
                if args.list == unit:
                    print("  %s %s (%d) = %s" % (unit, name, n * 4,
                          ", ".join("%s:%s" % (u, f) for u, f, _ in hit[:4]) + (" ..." if len(hit) > 4 else "")))
            uniq.setdefault(norm, (n * 4, bool(hit)))
        print("%-8s %5d funcs %7d bytes | AC1 twin %5d funcs (%5.1f%%) %7d bytes (%5.1f%%)" % (
            unit, uf, ub, tf, 100.0 * tf / max(uf, 1), tb, 100.0 * tb / max(ub, 1)))
        tot_f += uf
        tot_b += ub
        tw_f += tf
        tw_b += tb
    print("ALL      %5d funcs %7d bytes | AC1 twin %5d funcs (%5.1f%%) %7d bytes (%5.1f%%)" % (
        tot_f, tot_b, tw_f, 100.0 * tw_f / tot_f, tw_b, 100.0 * tw_b / tot_b))
    ub = sum(b for b, _ in uniq.values())
    tb = sum(b for b, t in uniq.values() if t)
    print("distinct MOA bodies: %d (%d bytes); with an AC1 twin: %d (%d bytes, %.1f%%)" % (
        len(uniq), ub, sum(1 for _, t in uniq.values() if t), tb, 100.0 * tb / ub))


if __name__ == "__main__":
    sys.exit(main())
