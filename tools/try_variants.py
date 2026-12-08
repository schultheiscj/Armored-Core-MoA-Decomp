#!/usr/bin/env python3
"""Try several C bodies for one function and report how close each comes.

    venv/Scripts/python.exe tools/try_variants.py UNIT FUNC VARIANTS_FILE

VARIANTS_FILE holds complete function definitions separated by lines of `//---`.
Each is swapped in for the function's current definition (or its INCLUDE_ASM line), built and
diffed with funcdiff.py. A match is left in place; with none, the file goes back to exactly what it
was (the INCLUDE_ASM line, or the draft that was there) and the closest variant is written to
VARIANTS_FILE.best.c. Start from the INCLUDE_ASM to leave the unit building OK on a miss.
"""
import os
import re
import subprocess
import sys

from retryio import open  # noqa: A001

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
from twins import c_source_of  # noqa: E402


def score(unit, func):
    r = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "funcdiff.py"), unit, func],
                       cwd=ROOT, capture_output=True, text=True)
    if r.returncode == 0:
        return 101.0, r.stdout
    m = re.search(r"similarity ([\d.]+)%", r.stdout)
    return (float(m.group(1)) if m else -1.0), r.stdout


def main():
    unit, func, vfile = sys.argv[1:4]
    raw = [v.strip() for v in open(vfile, encoding="utf-8").read().split("//---") if v.strip()]
    # c_source_of() starts at the definition line, so a variant's leading comment would be added
    # on top of the comment already in the file: drop it and leave the file's comment alone. Starting
    # from an INCLUDE_ASM there is no comment yet: a match then gets its own variant's comment.
    # #define lines before a variant and #undef lines after it stay in the file too (c_source_of covers the
    # definition only), so a variant's own copies would pile up on each swap: drop them unless starting from asm
    variants = [re.sub(r"(?:\n[ \t]*#undef[^\n]*)+\s*$", "",
                       re.sub(r"^(?:\s*(?:/\*.*?\*/|//[^\n]*|#define[^\n]*))+\s*", "", v, flags=re.S)) for v in raw]
    path = os.path.join(ROOT, "src", unit, unit + ".c")
    original = c_source_of(unit, func)
    pristine = open(path, encoding="utf-8").read()
    stub = 'INCLUDE_ASM("asm/USA/%s/nonmatchings/%s", %s);' % (unit, unit, func)
    if original is None and stub not in pristine:
        sys.exit("%s has neither a C definition nor its INCLUDE_ASM line in %s" % (func, path))

    def put(text):
        # build the whole text before opening the file, so a failure cannot leave it truncated
        with open(path, "w", encoding="utf-8", newline="\n") as fh:
            fh.write(text)

    def swap(new_def):
        cur = c_source_of(unit, func)
        if cur is None and stub in open(path, encoding="utf-8").read():
            put(open(path, encoding="utf-8").read().replace(stub, new_def, 1))
            return
        if cur is None:
            # e.g. a K&R definition, which c_source_of cannot find again
            put(pristine)
            sys.exit("lost %s's definition; source restored unchanged" % func)
        put(open(path, encoding="utf-8").read().replace(cur, new_def, 1))

    best = (-2.0, None, None)
    for i, v in enumerate(variants):
        swap(v)
        sc, out = score(unit, func)
        print("variant %d: %s" % (i, "MATCH" if sc > 100 else "%.1f%%" % sc))
        if sc > best[0]:
            best = (sc, v, out)
        if sc > 100:
            break
    if best[0] > 100:
        k = variants.index(best[1])
        if original is None:
            # from an INCLUDE_ASM: the pristine file with the match, its own leading comment included
            # (unless a comment already sits right above the INCLUDE_ASM line)
            above = pristine[:pristine.index(stub)].rstrip()
            put(pristine.replace(stub, variants[k] if above.endswith("*/") else raw[k], 1))
        else:
            swap(best[1])
        print("kept variant %d" % k)
        return 0
    # no match: put the file back as it was (INCLUDE_ASM or the draft), keep the closest attempt beside the variants
    put(pristine)
    with open(vfile + ".best.c", "w", encoding="utf-8", newline="\n") as f:
        f.write(best[1] + "\n")
    print("no match; source restored, closest (variant %d) in %s.best.c"
          % (variants.index(best[1]), vfile))
    print(best[2])
    return 1


if __name__ == "__main__":
    sys.exit(main())
