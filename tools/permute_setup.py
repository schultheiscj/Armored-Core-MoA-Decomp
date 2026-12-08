#!/usr/bin/env python3
"""Make a decomp-permuter directory for one function, for the Windows toolchain.

    venv/Scripts/python.exe tools/permute_setup.py UNIT FUNC [--out DIR]

Writes DIR (default permuter/FUNC, gitignored) with:
  base.c      the unit's C preprocessed with -DPERMUTER, other function bodies stripped
  target.o    the retail function, assembled from its splat asm
  compile.sh  PsyQ 4.0 cc1 -> maspsx -> as, the build's own flags (run by the permuter under bash)
  settings.toml

Then run, from the repo root, with the binutils on PATH:
  PATH="$PWD/tools/windows/binutils:$PATH" venv/Scripts/python.exe tools/decomp-permuter/permuter.py \
      permuter/FUNC -j8 --stop-on-zero
"""
import argparse
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
sys.path.insert(0, os.path.join(ROOT, "tools", "decomp-permuter"))
import build_ac  # noqa: E402
from strip_other_fns import strip_other_fns  # noqa: E402


def fwd(p):
    return os.path.abspath(p).replace("\\", "/")


KR_DEF = re.compile(r"^[^\n;{}#]*?\b(\w+)\(([\w\s,]*)\)\s*\n((?:[ \t]+[^;{}()\n]*;\s*\n)+)\s*\{", re.M)


def strip_kr_fns(s, keep):
    """strip_other_fns only knows `f(...) {`: K&R definitions (`f(a)\\n    T a;\\n{`) keep their bodies, and the
    permuter's pycparser then fails on what is inside them (GTE __asm__ operands). Turn each into `T f();` (menu5)."""
    out, pos = [], 0
    while True:
        m = KR_DEF.search(s, pos)
        if not m:
            out.append(s[pos:])
            return "".join(out)
        j, lvl = m.end() - 1, 0
        while True:
            lvl += {"{": 1, "}": -1}.get(s[j], 0)
            if lvl == 0:
                break
            j += 1
        if m.group(1) == keep:
            out.append(s[pos:j + 1])
        else:
            out.append(s[pos:m.start()] + m.group(0)[:m.group(0).index("(")] + "();")
        pos = j + 1


def externalize_data(s, keep):
    """Turn file-scope data definitions with initializers (`static const char s[] = "...";`, `T x = {...};`) into
    `extern` declarations: their bytes in base.o's data sections are counted by the scorer as insertions (a matched
    fdat206 function scored 49500) or hit relocations it doesn't know (menu6). Function bodies are left alone."""
    out, i, n, start = [], 0, len(s), 0
    depth, paren = 0, 0
    while i < n:
        c = s[i]
        if c == '"' or c == "'":            # skip a string or char literal
            j = i + 1
            while j < n and s[j] != c:
                j += 2 if s[j] == "\\" else 1
            i = j + 1
            continue
        if c == "(":
            paren += 1
        elif c == ")":
            paren -= 1
        elif c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0 and paren == 0:
                # the end of a function body or of an initializer: a body ends the chunk here
                chunk = s[start:i + 1]
                if not re.search(r"=\s*\{", chunk):
                    out.append(chunk)
                    start = i + 1
        elif c == ";" and depth == 0 and paren == 0:
            chunk = s[start:i + 1]
            out.append(_extern_of(chunk, keep))
            start = i + 1
        i += 1
    out.append(s[start:])
    return "".join(out)


def _extern_of(chunk, keep):
    body = chunk.strip()
    if body.startswith("typedef") or "=" not in body or "(" in body.split("=", 1)[0] and keep in body:
        return chunk
    head = body.split("=", 1)[0].rstrip()
    if "(" in head and ")" in head and "[" not in head and "*" not in head.split("(")[0][-2:]:
        return chunk                         # a function-pointer variable or similar: leave it
    head = re.sub(r"\bstatic\b\s*", "", head)
    lead = chunk[:len(chunk) - len(chunk.lstrip())]
    return lead + "extern " + head + ";"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("func")
    ap.add_argument("--out")
    a = ap.parse_args()
    out = a.out or os.path.join(ROOT, "permuter", a.func)
    os.makedirs(out, exist_ok=True)

    src = os.path.join(ROOT, "src", a.unit, a.unit + ".c")
    i_file = os.path.join(out, "full.i")
    cpp = build_ac.cpp_bin()
    r = subprocess.run([cpp] + build_ac.CPP_FLAGS + ["-DPERMUTER", "-o", i_file, src], cwd=ROOT,
                       capture_output=True, text=True)
    if r.returncode:
        sys.exit(r.stderr)
    text = open(i_file, encoding="utf-8").read()
    open(os.path.join(out, "base.c"), "w", encoding="utf-8", newline="\n").write(
        externalize_data(strip_kr_fns(strip_other_fns(text, a.func), a.func), a.func))

    asm = "asm/USA/%s/nonmatchings/%s/%s.s" % (a.unit, a.unit, a.func)
    t_s = os.path.join(out, "target.s")
    open(t_s, "w", newline="\n").write(
        '.include "labels.inc"\n.set noat\n.set noreorder\n.section .text\n.include "%s"\n' % asm)
    r = subprocess.run([build_ac.tool("as")] + build_ac.AS_FLAGS + ["-I", "include", "-I", ".",
                        "-o", os.path.join(out, "target.o"), t_s], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        sys.exit(r.stdout + r.stderr)

    cc1 = fwd(build_ac.cc1_bin())
    maspsx = fwd(build_ac.maspsx_py())
    as_bin = fwd(build_ac.tool("as"))
    py = fwd(sys.executable)
    flags = " ".join(build_ac.CC1_FLAGS)
    mflags = " ".join(f for f in build_ac.MASPSX_FLAGS if not f.startswith("--aspsx-version"))
    asflags = " ".join(build_ac.MASPSX_AS_FLAGS[:-2])
    sh = """#!/bin/bash
# $1 = input .c, $3 = output .o (permuter calling convention)
set -e
IN="$1"
OUT="$3"
cd "%(root)s"
"%(cc1)s" "$IN" %(flags)s -o "$OUT.s" < /dev/null
{ echo '.include "labels.inc"'; cat "$OUT.s"; } > "$OUT.2.s"
"%(py)s" "%(maspsx)s" %(mflags)s --aspsx-version=2.56 --gnu-as-path="%(as)s" %(asflags)s -I include -o "$OUT" "$OUT.2.s"
rm -f "$OUT.s" "$OUT.2.s"
""" % dict(root=fwd(ROOT), cc1=cc1, flags=flags, py=py, maspsx=maspsx, mflags=mflags, **{"as": as_bin},
           asflags=asflags)
    open(os.path.join(out, "compile.sh"), "w", newline="\n").write(sh)
    open(os.path.join(out, "settings.toml"), "w", newline="\n").write(
        'func_name = "%s"\ncompiler_type = "gcc"\n' % a.func)
    print("permuter dir: %s" % os.path.relpath(out, ROOT))


if __name__ == "__main__":
    main()
