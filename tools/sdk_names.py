#!/usr/bin/env python3
"""Name the exe's Psy-Q library functions from AC1's (exact or loose asm twins).

    venv/Scripts/python.exe tools/sdk_names.py [--write]

AC1's configs/USA/sym.main.txt names its SDK functions. A MOA exe function whose normalized asm
(tools/xtwins.py) equals a named AC1 function gets that name; --loose twins (immediates masked) are
listed apart, to check by hand. Prints the exe's functions in address order with the AC1 name found,
so the library block's bounds show. --write writes configs/USA/sym.main.txt entries for exact twins.
"""
import argparse
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import xtwins  # noqa: E402

AC1 = xtwins.AC1


def ac1_named():
    names = {}
    for l in open(os.path.join(AC1, "configs", "USA", "sym.main.txt")):
        m = re.match(r"(\w+)\s*=\s*0x([0-9A-Fa-f]+);", l)
        if m and not re.match(r"(func|D)_[0-9A-F]{8}$", m.group(1)):
            names[m.group(1)] = int(m.group(2), 16)
    return names


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--write", action="store_true")
    a = ap.parse_args()
    names = ac1_named()
    exact, loose = {}, {}
    for name, p in xtwins.func_files(os.path.join(AC1, "asm", "USA", "main")):
        if name in names:
            exact.setdefault(xtwins.read_func(p)[0], []).append(name)
            loose.setdefault(xtwins.read_func(p, True)[0], []).append(name)
    rows = []
    for name, p in xtwins.func_files(os.path.join(ROOT, "asm", "USA", "main")):
        addr = int(name[5:], 16) if name.startswith("func_") else None
        e = exact.get(xtwins.read_func(p)[0])
        lo = None if e else loose.get(xtwins.read_func(p, True)[0])
        n = xtwins.read_func(p)[2]
        rows.append((addr or 0, name, n, e, lo))
    rows.sort()
    for addr, name, n, e, lo in rows:
        print("%08X %-14s %5d  %s" % (addr, name, n * 4, ("= " + "/".join(e)) if e else ("~ " + "/".join(lo)) if lo else ""))
    print("exact %d, loose %d of %d" % (sum(1 for r in rows if r[3]), sum(1 for r in rows if r[4]), len(rows)))
    if a.write:
        out = os.path.join(ROOT, "configs", "USA", "sym.main.txt")
        have = open(out).read() if os.path.exists(out) else ""
        with open(out, "a", newline="\n") as f:
            for addr, name, n, e, lo in rows:
                if e and len(set(e)) == 1 and (e[0] + " =") not in have:
                    f.write("%s = 0x%08X; // type:func\n" % (e[0], addr))


if __name__ == "__main__":
    main()
