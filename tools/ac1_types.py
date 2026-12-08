#!/usr/bin/env python3
"""Type-only copies of AC1's headers for code ported from AC1 (include/ac1/*.h).

    venv/Scripts/python.exe tools/ac1_types.py

Each AC1 header (../Armored Core/include, read only) is copied with every object and
function declaration removed: typedefs, struct/union/enum definitions, macros and inline helper
functions stay. AC1's declarations name AC1 addresses (func_8004DEB0, D_801A5F28, ...) that mean other
things in MOA, so a port declares what it uses under MOA's names instead (tools/xport.py port).
`#include "x.h"` of another AC1 header becomes `#include "ac1/x.h"`; the shared SDK headers
(common.h, gte.h, psyq_*.h, include_asm.h) stay MOA's own copies, which are AC1's files.
Inline helpers or macros that still name an AC1 address are listed: a port that uses one needs it
rewritten.
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cstmt  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
AC1_INC = os.path.join(os.path.dirname(ROOT), "Armored Core", "include")
OUT = os.path.join(ROOT, "include", "ac1")
SHARED = {"common.h", "gte.h", "psyq_gte.h", "psyq_gpu.h", "psyq_gte_types.h", "include_asm.h"}
ADDR = re.compile(r"\b(?:func|D|jtbl)_[0-9A-F]{8}\w*")


def convert(name):
    text = open(os.path.join(AC1_INC, name), encoding="utf-8").read()
    out = ["/* AC1's %s, types and macros only (tools/ac1_types.py; generated, do not edit). */\n" % name]
    dropped = 0
    flagged = []
    for kind, st in cstmt.statements(text):
        if kind == "pp":
            m = re.match(r'(\s*#\s*include\s+")([^"]+)(".*)', st, re.S)
            if m and m.group(2) not in SHARED and os.path.exists(os.path.join(AC1_INC, m.group(2))):
                st = m.group(1) + "ac1/" + m.group(2) + m.group(3)
            if re.match(r"\s*#\s*define", st) and ADDR.search(st):
                flagged.append(st.strip().split("\n")[0][:100])
            out.append(st)
        elif kind in ("type", "blank"):
            out.append(st)
        elif kind == "fndef":
            if ADDR.search(cstmt._strip(st)):
                flagged.append(st.strip().split("\n")[0][:100])
            out.append(st)
        else:  # decl, asm
            dropped += 1
            # keep the comment lines in front of a dropped declaration only when they head a section
            lead = re.match(r"(\s*(?:/\*.*?\*/\s*|//[^\n]*\n\s*)*)", st, re.S).group(1)
            if "@" in lead:
                out.append(lead)
    body = "".join(out)
    body = re.sub(r"\n{3,}", "\n\n", body)
    # AC1's include guards (MAIN_H, FDAT000_H) are MOA's own headers' guards too: prefix them
    m = re.search(r"#\s*ifndef\s+(\w+)\s*\n\s*#\s*define\s+\1\b", body)
    if m:
        body = re.sub(r"\b%s\b" % m.group(1), "AC1_" + m.group(1), body)
    return body, dropped, flagged


def main():
    os.makedirs(OUT, exist_ok=True)
    for name in sorted(os.listdir(AC1_INC)):
        if not name.endswith(".h") or name in SHARED:
            continue
        body, dropped, flagged = convert(name)
        open(os.path.join(OUT, name), "w", encoding="utf-8", newline="\n").write(body)
        print("%-12s %5d declarations dropped%s" % (name, dropped, ", %d AC1 names left in macros/inlines" % len(flagged) if flagged else ""))
        for f in flagged[:5]:
            print("    " + f)


if __name__ == "__main__":
    main()
