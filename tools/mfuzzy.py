#!/usr/bin/env python3
"""MOA near twins by mnemonic similarity: for each open (INCLUDE_ASM) body of the --dst units, the most similar
body already in C in the --src units.

    venv/Scripts/python.exe tools/mfuzzy.py --dst UNIT... --src UNIT... [--min-ratio 0.8] [--max-bytes 3000]

Prints `size unit func ratio srcunit:srcfunc(size)`. Like tools/fuzzy.py, but against MOA's own matched C
(another overlay, a stage2 unit, another battle program): the source's C is a draft that usually needs only
the other unit's names and a few offsets. From the overlays' scratch mfuzzy.py (session 4), which found more
twins there than fuzzy.py.
"""
import argparse
import difflib
import glob
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
INS = re.compile(r"^\s*/\* \w+ \w+ \w+ \*/\s+(\S+)", re.M)


def left(u):
    s = open(os.path.join(ROOT, "src", u, u + ".c"), encoding="utf-8").read()
    return set(re.findall(r"INCLUDE_ASM\([^,]+,\s*(\w+)\)", s))


def seq(path):
    return INS.findall(open(path, encoding="utf-8", errors="replace").read())


def funcs(u):
    # a fresh split puts the bodies that are already C under matchings/ (the source side needs them)
    return {os.path.basename(p)[:-2]: p
            for d in ("nonmatchings", "matchings")
            for p in glob.glob(os.path.join(ROOT, "asm", "USA", u, d, u, "*.s"))}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--dst", nargs="+", required=True)
    ap.add_argument("--src", nargs="+", required=True)
    ap.add_argument("--min-ratio", type=float, default=0.8)
    ap.add_argument("--max-bytes", type=int, default=3000)
    a = ap.parse_args()
    src = []
    for u in a.src:
        lf = left(u)
        for n, p in funcs(u).items():
            if n not in lf:
                s = seq(p)
                if len(s) > 6:
                    src.append((u, n, s))
    rows = []
    for u in a.dst:
        lf, fs = left(u), funcs(u)
        for n in sorted(lf):
            if n not in fs:
                continue
            s = seq(fs[n])
            if not s or len(s) * 4 > a.max_bytes:
                continue
            best = (0, None)
            for su, sn, ss in src:
                if not (0.65 * len(s) <= len(ss) <= 1.35 * len(s)):
                    continue
                sm = difflib.SequenceMatcher(None, s, ss, autojunk=False)
                floor = max(a.min_ratio, best[0])
                if sm.real_quick_ratio() < floor or sm.quick_ratio() < floor:
                    continue
                r = sm.ratio()
                if r > best[0]:
                    best = (r, "%s:%s(%d)" % (su, sn, len(ss) * 4))
            if best[0] >= a.min_ratio:
                rows.append((len(s) * 4, u, n, best))
    for size, u, n, (r, what) in sorted(rows):
        print("%5d %s %s %.3f %s" % (size, u, n, r, what))


if __name__ == "__main__":
    main()
