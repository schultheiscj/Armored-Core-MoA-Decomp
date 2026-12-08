#!/usr/bin/env python3
"""Copy into include/<unit>.h the declarations from include/main.h whose names src/<unit>/<unit>.c uses.

    venv/Scripts/python.exe tools/fixdecls.py UNIT...

One-off repair (2026-11-27): early ports put the exe's symbols' declarations in include/main.h, which the
other units no longer include (each unit header declares what its own C uses).
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import cstmt  # noqa: E402
import portlib  # noqa: E402


def main():
    main_h = open(os.path.join(ROOT, "include", "main.h"), encoding="utf-8").read()
    decls = []
    for kind, st in cstmt.statements(main_h):
        if kind == "decl":
            names = cstmt.declared_names(st)
            if len(names) == 1:
                decls.append((names[0], re.sub(r"\s+", " ", cstmt._strip(st)).strip()))
    for unit in sys.argv[1:]:
        c = portlib.strip_comments(open(os.path.join(ROOT, "src", unit, unit + ".c"), encoding="utf-8").read())
        used = set(re.findall(r"\b\w+\b", c))
        hp = os.path.join(ROOT, "include", unit + ".h")
        n = 0
        for name, text in decls:
            h = open(hp, encoding="utf-8").read()
            if name in used and not portlib.declared(h, name):
                portlib._insert_decl(hp, text)
                n += 1
        print("%s: %d declarations copied" % (unit, n))


if __name__ == "__main__":
    main()
