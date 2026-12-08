#!/usr/bin/env python3
"""Compiler probe (Windows port of AC1's probe.sh): compile hand-written C for retail functions with
every candidate cc1 (and maspsx --aspsx-version) and report which reproduce the retail instructions.

    venv/Scripts/python.exe tools/compiler_probe/probe.py FILE.c UNIT FUNC [FUNC ...]
        [--cc NAME ...] [--asv 2.56 ...] [--show] [--flags "..."]

Each FUNC's retail asm (asm/USA/UNIT/nonmatchings/UNIT/FUNC.s) is assembled alone, the C file is
compiled, and the two objects are compared instruction by instruction (objdump, relocations unresolved
on both sides, so symbol references compare equal). --show prints a side-by-side diff for the first
candidate.
"""
import argparse
import os
import re
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
BIN = os.path.join(ROOT, "tools", "windows", "binutils")
AS = os.path.join(BIN, "mips-linux-gnu-as.exe")
OBJDUMP = os.path.join(BIN, "mips-linux-gnu-objdump.exe")
CPP = os.path.join(ROOT, "tools", "windows", "gcc-win", "bin", "gcc.exe")
CCS = {
    "psyq4.0": os.path.join(ROOT, "tools", "windows", "gcc-psyq4.0-win", "CC1PSX.EXE"),
    "cyg2.7.2": os.path.join(ROOT, "tools", "windows", "gcc-2.7.2-win", "CC1PSX.EXE"),
    "sn2.8.1": os.path.join(ROOT, "tools", "windows", "gcc-psx", "CC1PSX.EXE"),
}
for extra in os.listdir(os.path.join(ROOT, "tools", "windows")):
    p = os.path.join(ROOT, "tools", "windows", extra, "CC1PSX.EXE")
    if extra.startswith("cc1-") and os.path.exists(p):
        CCS[extra[4:]] = p
FLAGS = ("-O2 -mips1 -mcpu=3000 -w -funsigned-char -fpeephole -ffunction-cse -fpcc-struct-return "
         "-fcommon -msoft-float -mgas -fgnu-linker -gcoff -G0 -quiet").split()
ASF = ["-EL", "-march=r3000", "-mtune=r3000", "-no-pad-sections", "-G0", "-I", os.path.join(ROOT, "include")]


def run(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, **kw)


def dis(obj, func):
    out = run([OBJDUMP, "-d", "-z", "-M", "no-aliases", obj]).stdout
    lines, on, start = [], False, 0
    for l in out.split("\n"):
        m = re.match(r"^([0-9a-f]+) <%s>:$" % re.escape(func), l)
        if m:
            on = True
            start = int(m.group(1), 16)
            continue
        if on and re.match(r"^[0-9a-f]+ <[^.L].*>:$", l):
            break
        if on and "\t" in l:
            parts = l.split("\t")
            if len(parts) >= 3:
                ins = "\t".join(parts[2:])
                ins = re.sub(r" <.*>$", "", ins).strip()
                # branch targets are absolute in the section: make them function-relative
                if re.match(r"^b\w*\t", ins):
                    ops = ins.split(",")
                    try:
                        ops[-1] = "+0x%x" % (int(ops[-1].split("\t")[-1], 16) - start)
                        ins = ",".join(ops) if "\t" not in ops[-1] else ins
                    except ValueError:
                        pass
                lines.append(ins)
    return lines


def rel_branches(lines, base):
    out = []
    for l in lines:
        out.append(l)
    return out


def target_obj(unit, func, tmp):
    s = None
    for sub in ("nonmatchings", "matchings"):
        p = os.path.join(ROOT, "asm", "USA", unit, sub, unit, func + ".s")
        if os.path.exists(p):
            s = p
    if not s:
        sys.exit("no asm for %s in %s" % (func, unit))
    src = os.path.join(tmp, "t_%s.s" % func)
    open(src, "w").write('.include "macro.inc"\n.set noat\n.set noreorder\n.section .text\n.include "%s"\n'
                         % s.replace("\\", "/"))
    obj = src[:-2] + ".o"
    r = run([AS] + ASF + ["-O0", "-o", obj, src])
    if r.returncode:
        sys.exit(r.stderr)
    return obj


def compile_c(cfile, cc1, asv, tmp, flags):
    i = os.path.join(tmp, "p.i")
    r = run([CPP, "-E", "-P", "-undef", "-nostdinc", "-I", os.path.join(ROOT, "include"), "-o", i, cfile])
    if r.returncode:
        return None, "cpp: " + r.stderr
    s = os.path.join(tmp, "p.s")
    r = run([cc1, i] + flags + ["-o", s], stdin=subprocess.DEVNULL)
    if r.returncode:
        return None, "cc1: " + r.stderr[:400]
    o = os.path.join(tmp, "p.o")
    r = run([sys.executable, os.path.join(ROOT, "tools", "maspsx", "maspsx.py"), "--aspsx-version=" + asv,
             "--run-assembler", "--gnu-as-path=" + AS] + ASF + ["-o", o, s], stdin=subprocess.DEVNULL)
    if r.returncode:
        return None, "maspsx: " + (r.stderr or r.stdout)[:400]
    return o, None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("cfile")
    ap.add_argument("unit")
    ap.add_argument("funcs", nargs="+")
    ap.add_argument("--cc", nargs="*", default=None)
    ap.add_argument("--asv", nargs="*", default=["2.56"])
    ap.add_argument("--show", action="store_true")
    ap.add_argument("--flags", default="")
    a = ap.parse_args()
    tmp = tempfile.mkdtemp(prefix="probe_")
    targets = {f: dis(target_obj(a.unit, f, tmp), f) for f in a.funcs}
    flags = FLAGS + a.flags.split()
    shown = False
    for cc in a.cc or list(CCS):
        for asv in a.asv:
            o, err = compile_c(a.cfile, CCS[cc], asv, tmp, flags)
            if err:
                print("%-10s as%-5s %s" % (cc, asv, err.strip().split("\n")[0]))
                continue
            res = []
            for f in a.funcs:
                got = dis(o, f)
                res.append("%s=%s" % (f, "OK" if got == targets[f] else "--(%d/%d)" % (
                    sum(1 for x, y in zip(got, targets[f]) if x == y), len(targets[f]))))
                if a.show and not shown:
                    print("=== %s (%s, as %s): target | compiled" % (f, cc, asv))
                    for k in range(max(len(got), len(targets[f]))):
                        x = targets[f][k] if k < len(targets[f]) else ""
                        y = got[k] if k < len(got) else ""
                        print("%s %-40s | %s" % (" " if x == y else "*", x, y))
            shown = True
            print("%-10s as%-5s %s" % (cc, asv, " ".join(res)))


if __name__ == "__main__":
    main()
