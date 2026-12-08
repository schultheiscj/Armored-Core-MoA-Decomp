#!/usr/bin/env python3
"""Translate MOA's libsnd (Psy-Q 4.x, in SLUS_010.30) to C, instruction for instruction, for the PC port.

    venv/Scripts/python.exe tools/snd_lift.py ../moa-enhanced/psyq/libsnd.c
    venv/Scripts/python.exe tools/snd_lift.py ../moa-enhanced/psyq/libspu.c --lib libspu --only NAME,...

Rewrites the block between the `BEGIN LIFTED` and `END LIFTED` markers of the given file (the port's
psyq/libsnd.c); the rest of that file (the CPU state, memory access, the calls out to libspu/libetc/libapi, the
public entry points) is hand-written and stays. The functions are configs/USA/psyq_funcs.txt's lib `libsnd` rows
(plus LIFT_EXTRA), read from the executable (game data, never written) with tools/sdk_align.py's loader.

Each MIPS instruction becomes one C statement on the register file `G` (uint32_t registers, hi, lo) and the memory
helpers (lb/lbu/lh/lhu/lw/sb/sh/sw, lwl/lwr/swl/swr; the port's file routes 0x1F801C00-0x1F801FFF to the SPU
core): the same loads and stores at the same widths, the same arithmetic. A branch evaluates its condition, runs its
delay slot, then jumps (goto); `jal` runs the delay slot then calls (another lifted function directly, anything
else through its `N_<name>` glue in the hand-written part); `jalr` goes through `call_psx()`; `jr ra` returns; a
`jr` through a jump table becomes a switch over the table's entries, read from the executable. Constants and
addresses are the executable's own (MOA's), so the library's state stays where the console has it.
"""
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import sdk_align as S  # noqa: E402

REG = ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
       "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"]
LIFT_EXTRA = {0x80027F28}            # between SsVabOpenHead and SpuMalloc: libsnd's, unnamed (psyq_funcs '?')
BEGIN = "/* ==== BEGIN LIFTED (tools/snd_lift.py in the decomp: do not edit by hand) ==== */"
END = "/* ==== END LIFTED ==== */"


def r(n):
    return "0" if n == 0 else "G." + REG[n]


def s16(x):
    return x - 0x10000 if x & 0x8000 else x


def hexs(v):
    return ("-0x%X" % -v) if v < 0 else ("0x%X" % v)


def plus(base, off):
    if off == 0:
        return base
    return "%s + 0x%X" % (base, off) if off > 0 else "%s - 0x%X" % (base, -off)


def ident(name):
    return re.sub(r"\W", "_", name)


class Lifter:
    def __init__(self, funcs, names, exe):
        self.funcs = funcs                       # [Func]
        self.names = names                       # addr -> C name of every known function
        self.lifted = {f.addr for f in funcs}
        self.exe = exe
        self.extern = {}                         # addr -> name of the natives called
        self.hiv = {}                            # register -> the `lui` value it holds (straight-line code)

    def track(self, w):
        """Follow which registers hold a `lui` value, so addresses built from one print as constants."""
        op, rt = w >> 26, (w >> 16) & 31
        if op == 0x0F:
            self.hiv[rt] = (w & 0xFFFF) << 16
            return
        wr = S.writes(w)
        if wr:
            self.hiv.pop(wr, None)

    def forget_calls(self):
        for k in [k for k in self.hiv if not (16 <= k <= 23 or k in (28, 29, 30))]:
            del self.hiv[k]

    def callee(self, t):
        n = self.names.get(t, "func_%08X" % t)
        if t in self.lifted:
            return "L_%s();" % ident(n)
        self.extern[t] = n
        return "N_%s();" % ident(n)

    def stmt(self, w, pc):
        """One non-control instruction as C (None for a nop)."""
        op, rs, rt, rd = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
        sa, fn, imm = (w >> 6) & 31, w & 0x3F, w & 0xFFFF
        si = s16(imm)
        if w == 0:
            return None

        def set_(reg, expr):
            return None if reg == 0 else "%s = %s;" % (r(reg), expr)
        if op == 0:
            a, b = r(rs), r(rt)
            if fn == 0x00:
                return set_(rd, "%s << %d" % (b, sa))
            if fn == 0x02:
                return set_(rd, "%s >> %d" % (b, sa))
            if fn == 0x03:
                return set_(rd, "(uint32_t)((int32_t)%s >> %d)" % (b, sa))
            if fn == 0x04:
                return set_(rd, "%s << (%s & 31)" % (b, a))
            if fn == 0x06:
                return set_(rd, "%s >> (%s & 31)" % (b, a))
            if fn == 0x07:
                return set_(rd, "(uint32_t)((int32_t)%s >> (%s & 31))" % (b, a))
            if fn == 0x10:
                return set_(rd, "G.hi")
            if fn == 0x11:
                return "G.hi = %s;" % a
            if fn == 0x12:
                return set_(rd, "G.lo")
            if fn == 0x13:
                return "G.lo = %s;" % a
            if fn == 0x18:
                return "mult(%s, %s);" % (a, b)
            if fn == 0x19:
                return "multu(%s, %s);" % (a, b)
            if fn == 0x1A:
                return "mdiv(%s, %s);" % (a, b)
            if fn == 0x1B:
                return "mdivu(%s, %s);" % (a, b)
            if fn in (0x20, 0x21):
                if rt == 0:
                    return set_(rd, a)
                if rs == 0:
                    return set_(rd, b)
                return set_(rd, "%s + %s" % (a, b))
            if fn in (0x22, 0x23):
                return set_(rd, "%s - %s" % (a, b) if rs else "0 - %s" % b)
            if fn == 0x24:
                return set_(rd, "%s & %s" % (a, b))
            if fn == 0x25:
                if rt == 0:
                    return set_(rd, a)
                if rs == 0:
                    return set_(rd, b)
                return set_(rd, "%s | %s" % (a, b))
            if fn == 0x26:
                return set_(rd, "%s ^ %s" % (a, b))
            if fn == 0x27:
                return set_(rd, "~(%s | %s)" % (a, b))
            if fn == 0x2A:
                return set_(rd, "(int32_t)%s < (int32_t)%s" % (a, b))
            if fn == 0x2B:
                return set_(rd, "%s < %s" % (a, b))
            if fn == 0x0D:
                return "brk(0x%X, %d);" % (pc, (w >> 16) & 0x3FF)
            raise ValueError("special %02X at %08X" % (fn, pc))
        a = r(rs)
        if op in (0x08, 0x09) and rs in self.hiv:
            return set_(rt, "0x%08X" % ((self.hiv[rs] + si) & 0xFFFFFFFF))
        if op == 0x0D and rs in self.hiv:
            return set_(rt, "0x%08X" % (self.hiv[rs] | imm))
        if op in (0x08, 0x09):
            return set_(rt, plus(a, si) if rs else "0x%X" % (si & 0xFFFFFFFF))
        if op == 0x0A:
            return set_(rt, "(int32_t)%s < %d" % (a, si))
        if op == 0x0B:
            return set_(rt, "%s < 0x%Xu" % (a, si & 0xFFFFFFFF))
        if op == 0x0C:
            return set_(rt, "%s & 0x%X" % (a, imm))
        if op == 0x0D:
            return set_(rt, ("%s | 0x%X" % (a, imm)) if rs else "0x%X" % imm)
        if op == 0x0E:
            return set_(rt, "%s ^ 0x%X" % (a, imm))
        if op == 0x0F:
            return set_(rt, "0x%X" % (imm << 16))
        addr = plus(a, si) if rs else "0x%X" % (si & 0xFFFFFFFF)
        if rs in self.hiv:
            addr = "0x%08X" % ((self.hiv[rs] + si) & 0xFFFFFFFF)
        loads = {0x20: "lb", 0x21: "lh", 0x23: "lw", 0x24: "lbu", 0x25: "lhu"}
        if op in loads:
            return set_(rt, "%s(%s)" % (loads[op], addr))
        if op in (0x22, 0x26):
            return set_(rt, "%s(%s, %s)" % ("lwl" if op == 0x22 else "lwr", addr, r(rt)))
        stores = {0x28: "sb", 0x29: "sh", 0x2B: "sw", 0x2A: "swl", 0x2E: "swr"}
        if op in stores:
            return "%s(%s, %s);" % (stores[op], addr, r(rt))
        raise ValueError("op %02X at %08X" % (op, pc))

    def branch(self, w, pc):
        """(condition C, target) for a conditional branch, else None."""
        op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
        t = (pc + 4 + (s16(w & 0xFFFF) << 2)) & 0xFFFFFFFF
        a, b = r(rs), r(rt)
        if op == 4:
            return ("%s == %s" % (a, b) if rs != rt else "1"), t
        if op == 5:
            return "%s != %s" % (a, b), t
        if op == 6:
            return "(int32_t)%s <= 0" % a, t
        if op == 7:
            return "(int32_t)%s > 0" % a, t
        if op == 1 and rt in (0, 1):
            return ("(int32_t)%s < 0" if rt == 0 else "(int32_t)%s >= 0") % a, t
        return None

    def jump_table(self, f, k):
        """The targets of the `jr` at word k: the table its register was loaded from."""
        reg = (f.words[k] >> 21) & 31
        for i in range(k - 1, -1, -1):
            w = f.words[i]
            if w >> 26 == 0x23 and (w >> 16) & 31 == reg:
                rel = [v for j, kind, v in f.rel if j == i and kind == "data"]
                if not rel:
                    break
                tbl, out = rel[0], []
                while True:
                    e = struct.unpack_from("<I", self.exe.data, tbl - self.exe.base + 0x800 + 4 * len(out))[0]
                    if not f.addr <= e < f.addr + f.size:
                        break
                    out.append(e)
                return out
        raise ValueError("no jump table for jr at %08X" % (f.addr + 4 * k))

    def lift(self, f):
        w, n = f.words, len(f.words)
        targets, tables = set(), {}
        for k in range(n):
            br = self.branch(w[k], f.addr + 4 * k)
            if br:
                targets.add(br[1])
            if w[k] >> 26 == 2:
                targets.add(((w[k] & 0x3FFFFFF) << 2) | (f.addr & 0xF0000000))
            if w[k] >> 26 == 0 and w[k] & 0x3F == 8 and (w[k] >> 21) & 31 != 31:
                tables[k] = self.jump_table(f, k)
                targets.update(tables[k])
        out = []
        k = 0
        self.hiv = {}
        while k < n:
            pc = f.addr + 4 * k
            if pc in targets:
                out.append("L_%08X:" % pc)
                self.hiv = {}
            x = w[k]
            op, fn = x >> 26, x & 0x3F
            br = self.branch(x, pc)
            ctl = br or op in (2, 3) or (op == 0 and fn in (8, 9))
            if not ctl:
                s = self.stmt(x, pc)
                self.track(x)
                if s:
                    out.append("    " + s)
                k += 1
                continue
            slot = self.stmt(w[k + 1], pc + 4) if k + 1 < n else None
            if k + 1 < n:
                self.track(w[k + 1])
            if op == 3 or (op == 0 and fn == 9):
                self.forget_calls()
            if f.addr + 4 * (k + 1) in targets and slot:
                raise ValueError("branch into a delay slot at %08X" % (pc + 4))
            sl = ("    " + slot) if slot else None
            if br:
                cond, t = br
                if not f.addr <= t < f.addr + f.size:
                    raise ValueError("branch out of the function at %08X" % pc)
                if cond == "1":
                    out += [sl] if sl else []
                    out.append("    goto L_%08X;" % t)
                elif sl:
                    out.append("    c = %s;" % cond)
                    out.append(sl)
                    out.append("    if (c) goto L_%08X;" % t)
                else:
                    out.append("    if (%s) goto L_%08X;" % (cond, t))
            elif op == 2:
                t = ((x & 0x3FFFFFF) << 2) | (pc & 0xF0000000)
                out += [sl] if sl else []
                if f.addr <= t < f.addr + f.size:
                    out.append("    goto L_%08X;" % t)
                else:
                    out.append("    " + self.callee(t))
                    out.append("    return;")
            elif op == 3:
                t = ((x & 0x3FFFFFF) << 2) | (pc & 0xF0000000)
                out += [sl] if sl else []
                out.append("    " + self.callee(t))
            elif fn == 9:
                out.append("    t = %s;" % r((x >> 21) & 31))
                out += [sl] if sl else []
                out.append("    call_psx(t);")
            elif (x >> 21) & 31 == 31:
                out += [sl] if sl else []
                out.append("    return;")
            else:
                out.append("    t = %s;" % r((x >> 21) & 31))
                out += [sl] if sl else []
                out.append("    switch (t) {")
                for e in sorted(set(tables[k])):
                    out.append("    case 0x%08X: goto L_%08X;" % (e, e))
                out.append("    default: bad_jump(0x%08X, t); return;" % pc)
                out.append("    }")
            k += 2
        body = "\n".join(out)
        used = [v for v in ("c", "t") if re.search(r"^    %s = " % v, body, re.M)]
        decl = ("    uint32_t %s;\n" % ", ".join(used)) if used else ""
        return decl, body


def main():
    import argparse
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("file")
    ap.add_argument("--lib", default="libsnd", help="the psyq_funcs.txt library to translate")
    ap.add_argument("--only", help="comma-separated names: just these functions of it")
    args = ap.parse_args()
    rows = {}
    for line in open(os.path.join(ROOT, "configs", "USA", "psyq_funcs.txt"), encoding="utf-8"):
        if line.startswith("#") or not line.strip():
            continue
        f = line.split(None, 7)
        rows[int(f[1], 16)] = (f[0].split(":")[-1], f[2], f[3], f[4], f[5])
    moa, exe, _ = S.load_moa(ROOT)
    names = {}
    for addr, (sym, lib, obj, pname, how) in rows.items():
        names[addr] = pname.rstrip("?") if pname not in ("?", "-") else sym
    only = set(args.only.split(",")) if args.only else None
    extra = LIFT_EXTRA if args.lib == "libsnd" and not only else set()
    funcs = sorted((m for m in moa if m.unit == "main" and (
        (rows.get(m.addr, ("", ""))[1] == args.lib and (only is None or names.get(m.addr) in only))
        or m.addr in extra)), key=lambda m: m.addr)
    if only and len(funcs) != len(only):
        print("not found:", only - {names[f.addr] for f in funcs})
        return 1
    L = Lifter(funcs, names, exe)
    parts = [BEGIN, "/* %d functions, %d bytes of MOA's %s (SLUS_010.30 0x%08X-0x%08X). */" % (
        len(funcs), sum(f.size for f in funcs), args.lib, funcs[0].addr, funcs[-1].addr + funcs[-1].size), ""]
    parts.append("/* forward declarations */")
    for f in funcs:
        parts.append("static void L_%s(void);" % ident(names[f.addr]))
    parts.append("")
    bodies = []
    for f in funcs:
        r_ = rows.get(f.addr, (f.name, "libsnd", "?", "?", "?"))
        decl, body = L.lift(f)
        bodies.append("/* %s: %s (%s %s, %s), 0x%X bytes */\nstatic void L_%s(void) {\n%s%s\n}\n" % (
            names[f.addr], f.name, r_[1], r_[2], r_[4], f.size, ident(names[f.addr]), decl, body))
    parts.append("/* the natives these call (defined in the hand-written part above) */")
    for a in sorted(L.extern):
        parts.append("static void N_%s(void);   /* 0x%08X */" % (ident(L.extern[a]), a))
    parts.append("")
    parts += bodies
    parts.append("/* every lifted function by its PlayStation address (call_psx, snd_fn) */")
    parts.append("static const LiftedFn lifted_fns[] = {")
    for f in funcs:
        parts.append("    { 0x%08Xu, L_%s, \"%s\" }," % (f.addr, ident(names[f.addr]), names[f.addr]))
    parts.append("};")
    parts.append(END)
    block = "\n".join(parts) + "\n"
    path = args.file
    text = open(path, encoding="utf-8").read()
    if BEGIN in text:
        a, b = text.index(BEGIN), text.index(END) + len(END) + 1
        text = text[:a] + block + text[b:]
    else:
        text += "\n" + block
    open(path, "w", encoding="utf-8", newline="\n").write(text)
    print("%d functions lifted, %d natives called: %s" % (len(funcs), len(L.extern),
                                                       ", ".join(sorted(set(L.extern.values())))))
    return 0


if __name__ == "__main__":
    sys.exit(main())
