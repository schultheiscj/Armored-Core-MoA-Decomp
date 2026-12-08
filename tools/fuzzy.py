#!/usr/bin/env python3
"""AC1 near twins by mnemonic similarity, for the bodies `xport.py list --loose` misses (any changed instruction).

    venv/Scripts/python.exe tools/fuzzy.py UNIT [--max-bytes 1200] [--min-ratio 0.75]

For each INCLUDE_ASM function of UNIT (up to --max-bytes), the AC1 function whose mnemonic sequence is most
similar (difflib ratio, AC1 functions within +-35% of its length), printed when the ratio is at least
--min-ratio: `size name ratio ac1unit:ac1func (ac1 size)`, smallest first. AC1's C for the pair is a draft:
rename through `tools/m2c_func.py`/`xport.py` conventions and fix MOA's offsets. From battleA's scratch
fuzzy.py (session 3): ~130 fdat207 twins that the loose list missed, most matching with small edits.
The AC1 sequences are cached in build/xport/ac1_seq.pkl (delete it after AC1's asm changes).
"""
import argparse
import difflib
import glob
import os
import pickle
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
AC1 = os.path.join(os.path.dirname(ROOT), "Armored Core")
CACHE = os.path.join(ROOT, "build", "xport", "ac1_seq.pkl")
INS = re.compile(r"^\s*/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/\s+(\S+)(.*)$", re.M)


def seq(path):
    t = open(path, encoding="utf-8", errors="replace").read()
    return [m.group(1) for m in INS.finditer(t)]


def ac1_index():
    if os.path.exists(CACHE):
        return pickle.load(open(CACHE, "rb"))
    idx = []
    for p in glob.glob(os.path.join(AC1, "asm", "USA", "*", "*matchings", "*", "func_*.s")):
        s = seq(p)
        if s:
            idx.append((p.split(os.sep)[-4], os.path.basename(p)[:-2], s))
    os.makedirs(os.path.dirname(CACHE), exist_ok=True)
    pickle.dump(idx, open(CACHE, "wb"))
    return idx


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("unit")
    ap.add_argument("--max-bytes", type=int, default=1200)
    ap.add_argument("--min-ratio", type=float, default=0.75)
    a = ap.parse_args()
    idx = ac1_index()
    src = open(os.path.join(ROOT, "src", a.unit, a.unit + ".c"), encoding="utf-8").read()
    left = set(re.findall(r'^INCLUDE_ASM\("[^"]+", (\w+)\);', src, re.M))
    rows = []
    for p in glob.glob(os.path.join(ROOT, "asm", "USA", a.unit, "nonmatchings", a.unit, "func_*.s")):
        name = os.path.basename(p)[:-2]
        if name not in left:
            continue
        s = seq(p)
        n = len(s)
        if not n or n * 4 > a.max_bytes:
            continue
        best = (0, None)
        sm = difflib.SequenceMatcher(None, autojunk=False)
        sm.set_seq2(s)
        for (u, f, t) in idx:
            if abs(len(t) - n) > 0.35 * n:
                continue
            sm.set_seq1(t)
            floor = max(a.min_ratio, best[0])
            if sm.real_quick_ratio() < floor or sm.quick_ratio() < floor:
                continue
            r = sm.ratio()
            if r > best[0]:
                best = (r, (u, f, len(t) * 4))
        if best[0] >= a.min_ratio:
            rows.append((n * 4, name, best))
    for n, name, (r, (u, f, sz)) in sorted(rows):
        print("%5d %s  %.2f  %s:%s (%d)" % (n, name, r, u, f, sz))


if __name__ == "__main__":
    main()
