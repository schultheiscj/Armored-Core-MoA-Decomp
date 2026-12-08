#!/usr/bin/env python3
"""Generate the splat configs for Armored Core: Master of Arena (USA).

    venv/Scripts/python.exe tools/gen_configs.py [--print]

Writes configs/USA/<unit>.yaml for every code unit, an empty configs/USA/sym.<unit>.txt where
none exists, and configs/USA/units.txt (unit, retail file, vram, sha1) that tools/build_ac.py reads.

Units (both discs carry the same executable, renamed, and a byte-identical GG/COM/FDAT.T):
  main      dumps/disc1/SLUS_010.30   PS-X EXE at 0x80011000 (crt0 clears .bss 0x8003EA88-0x80050DD8,
                                      gp 0x8003EA28)
  fdat206-211  FDAT.T entries 206-211, the six programs, loaded one at a time at 0x80050DD8 (.bss end)
  fdatNNN      stage overlays. Stage k owns FDAT.T entries 5k..5k+4: the battle program's loader (fdat207
               func_80055628 and its copies) reads entry 5k+v into its overlay area and 5k+4 (data) after it,
               where v and the area depend on the program:
                 fdat207  v=0  0x800A0DD0  stages 0-19 and 40 (entries 0, 5, ..., 95, 200)
                 fdat208  v=0  0x80098E40  stages 20-39 (entries 100, 105, ...)
                 fdat209  v=1  0x80097EC0
                 fdat210  v=2  0x8009EFE8
                 fdat211  v=3  0x80098118
               Entries 100-197 that exist are these per-program variants (some are one-function stubs).

Layout per FDAT entry: rodata from offset 0, then .text, then .data. The text range starts at the
first function start whose code runs unbroken to the lowest function the unit references (jal
targets) and ends after the last `jr ra` + delay slot.
"""
import argparse
import hashlib
import os
import struct

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
JR_RA = 0x03E00008
GP = 0x8003EA28
PROG_BASE = 0x80050DD8
OVL_BASE = 0x800A0DD0

PROGRAMS = [206, 207, 208, 209, 210, 211]
OVERLAYS = list(range(0, 100, 5)) + [200]
# stage overlays of the other battle programs: entry 5k+v loads at VARIANT_BASE[v]
VARIANT_BASE = {0: 0x80098E40, 1: 0x80097EC0, 2: 0x8009EFE8, 3: 0x80098118}
SMALL = [100, 101, 102, 103, 105, 106, 108, 110, 111, 112, 113, 115, 116, 118, 120, 122, 125, 127, 130, 135, 137,
         140, 142, 145, 147, 150, 151, 153, 155, 157, 160, 165, 166, 167, 168, 170, 171, 173, 175, 176, 178,
         180, 181, 182, 183, 185, 186, 187, 188, 190, 195, 197]


def words(b):
    return list(struct.unpack_from("<%dI" % (len(b) // 4), b))


def ascii4(w):
    bs = w.to_bytes(4, "little")
    return all(32 <= c < 127 or c in (0, 9, 10) for c in bs) and sum(1 for c in bs if c >= 32) >= 3


def is_data(w, i, base, size):
    import rabbitizer
    x = w[i]
    if x == 0:
        return False
    if base <= x < base + size or 0x80000000 <= x < 0x80200000:
        return True
    if not rabbitizer.Instruction(x).isValid():
        return True
    op = x >> 26
    if op in (0x18, 0x19, 0x1A, 0x1B, 0x1D, 0x27, 0x2C, 0x2D, 0x37, 0x3F):  # MIPS III / MIPS16, not R3000
        return True
    if op in (2, 3) and ((x & 0x3FFFFFF) << 2) >= 0x200000:  # j/jal beyond the 2 MB of RAM
        return True
    # text: a run of at least four ASCII-looking words (code like `ori v0,v0,0x30` passes one or two)
    if ascii4(x):
        lo = i
        while lo > 0 and ascii4(w[lo - 1]):
            lo -= 1
        hi = i
        while hi + 1 < len(w) and ascii4(w[hi + 1]):
            hi += 1
        if hi - lo >= 3:
            return True
    return False


def text_end(w, k, base, size):
    """From word k (the last called function), follow `jr ra` ends while the next run up to the
    following `jr ra` is all code (no data word, not all zero)."""
    jr = [i for i, x in enumerate(w) if x == JR_RA]
    j = min(x for x in jr if x >= k)
    k = j + 2
    while True:
        nxt = [x for x in jr if x >= k]
        if not nxt:
            return k
        seg = range(k, nxt[0] + 2)
        if any(w[i] for i in seg) and not any(is_data(w, i, base, size) for i in seg):
            k = nxt[0] + 2
            continue
        return k


def layout(path, base):
    b = open(path, "rb").read()
    size = len(b)
    w = words(b)
    jr = [i for i, x in enumerate(w) if x == JR_RA]
    refs = set()
    for x in w:
        if x >> 26 == 3:
            t = ((x & 0x3FFFFFF) << 2) | 0x80000000
            if base <= t < base + size:
                refs.add((t - base) // 4)
    # a stub overlay may call nothing of its own: its leading jump table points into its text
    k = 0
    while k < len(w) and base <= w[k] < base + size:
        refs.add((w[k] - base) // 4)
        k += 1
    first_ref = min(i for i in refs if any(j >= i for j in jr))
    i = first_ref
    while i > 0 and not is_data(w, i - 1, base, size):
        i -= 1
    while w[i] == 0 and i < first_ref:
        i += 1
    text0 = i * 4
    text1 = text_end(w, max(refs), base, size) * 4
    return {"base": base, "size": size, "text0": text0, "text1": text1,
            "sha1": hashlib.sha1(b).hexdigest(), "first_ref": first_ref * 4}


HEAD = """name: {name}
sha1: {sha1}
options:
  basename: {u}
  target_path: {target}
  base_path: ../..
  platform: psx
  compiler: PSYQ

  asm_path: asm/USA/{u}
  src_path: src/{u}
  build_path: build/USA
  ld_script_path: linkers/USA/{u}.ld
  elf_path: build/USA/{u}.elf
  ld_dependencies: {lddeps}

  find_file_boundaries: True
  migrate_rodata_to_functions: True
  disassemble_all: True
  pair_rodata_to_text: False
  gp_value: 0x{gp:08X}

  o_as_suffix: False
  use_legacy_include_asm: False

  asm_function_macro: glabel
  asm_jtbl_label_macro: jlabel
  asm_data_macro: dlabel
  generate_asm_macros_files: False
{extra}
  section_order: [".rodata", ".text", ".data", ".sdata", ".sbss", ".bss"]

  symbol_addrs_path:
    - configs/USA/sym.main.txt
{symfile}
  undefined_funcs_auto_path: linkers/USA/undefined_funcs_auto.{u}.txt
  undefined_syms_auto_path: linkers/USA/undefined_syms_auto.{u}.txt

  subalign: 4

  string_encoding: ASCII
  data_string_encoding: ASCII
  rodata_string_guesser_level: 2
  data_string_guesser_level: 2

  ld_bss_is_noload: True

"""


def fdat_yaml(unit, e, L, what):
    return HEAD.format(name="%s FDAT.T entry %d" % (what, e), sha1=L["sha1"], u=unit,
                       target="dumps/fdat/FDAT_%03d.BIN" % e, lddeps="False", gp=GP, extra="",
                       symfile="    - configs/USA/sym.%s.txt\n" % unit) + """\
# {what}: GG/COM/FDAT.T entry {e} (tools/acdisc.py -> dumps/fdat/FDAT_{e:03d}.BIN),
# loaded at 0x{base:08X}. Generated by tools/gen_configs.py; edit the generator.
segments:
  - name: {u}
    type: code
    start: 0x0
    vram: 0x{base:08X}
    align: 4
    subalign: 4
    subsegments:
      - [0x0, .rodata, {u}]
      - [0x{t0:X}, c, {u}]
      - [0x{t1:X}, data, {u}_data]
  - [0x{size:X}]
""".format(what=what, e=e, u=unit, base=L["base"], t0=L["text0"], t1=L["text1"], size=L["size"])


def main_yaml(L):
    return HEAD.format(name="Main Executable (SLUS_010.30)", sha1=L["sha1"], u="main",
                       target="dumps/disc1/SLUS_010.30", lddeps="True", gp=GP,
                       extra="\n  dump_symbols: True\n  dump_symbols_references: True\n", symfile="") + """\
# PS-X EXE: t_addr 0x80011000, t_size 0x2E000, entry 0x80011D84 (PsyQ crt0, clears .bss
# 0x8003EA88-0x80050DD8, sets gp 0x8003EA28). The FDAT.T programs load at the .bss end.
# Generated by tools/gen_configs.py; edit the generator.
segments:
  - name: header
    type: header
    start: 0x0

  - name: main
    type: code
    start: 0x800
    vram: 0x80011000
    align: 4
    subalign: 4
    subsegments:
      - [0x800, .rodata, main]
      - [0x{t0:X}, c, main]
      - [0x{t1:X}, data, main_data]
  - [0x{size:X}]
""".format(t0=L["text0"], t1=L["text1"], size=L["size"])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--print", action="store_true", help="only print the layouts")
    a = ap.parse_args()
    rows = []
    exe = os.path.join(ROOT, "dumps/disc1/SLUS_010.30")
    d = open(exe, "rb").read()
    # exe: text from the __main stub before crt0 to the last jr ra of the code image
    w = words(d[0x800:])
    jr = [i for i, x in enumerate(w) if x == JR_RA]
    L = {"sha1": hashlib.sha1(d).hexdigest(), "size": len(d), "text0": 0x157C,
         "text1": 0x262C0, "base": 0x80011000}  # after the BIOS A0/B0/C0 call stubs
    rows.append(("main", "dumps/disc1/SLUS_010.30", L, main_yaml(L)))
    for e in PROGRAMS + OVERLAYS + SMALL:
        p = os.path.join(ROOT, "dumps/fdat/FDAT_%03d.BIN" % e)
        base = PROG_BASE if e in PROGRAMS else OVL_BASE if e in OVERLAYS else VARIANT_BASE[e % 5]
        L = layout(p, base)
        unit = "fdat%03d" % e
        what = "Program" if e in PROGRAMS else "Overlay"
        rows.append((unit, "dumps/fdat/FDAT_%03d.BIN" % e, L, fdat_yaml(unit, e, L, what)))
    for unit, target, L, y in rows:
        print("%-8s base %08X size %6X text %6X-%6X (%5.1f%% text)" % (
            unit, L["base"], L["size"], L["text0"], L["text1"], 100.0 * (L["text1"] - L["text0"]) / L["size"]))
    if a.print:
        return
    os.makedirs(os.path.join(ROOT, "configs/USA"), exist_ok=True)
    for unit, target, L, y in rows:
        open(os.path.join(ROOT, "configs/USA/%s.yaml" % unit), "w", newline="\n").write(y)
        sym = os.path.join(ROOT, "configs/USA/sym.%s.txt" % unit)
        if not os.path.exists(sym):
            open(sym, "w").close()
    with open(os.path.join(ROOT, "configs/USA/units.txt"), "w", newline="\n") as f:
        f.write("# unit  retail-file  vram  sha1  (tools/gen_configs.py)\n")
        for unit, target, L, y in rows:
            f.write("%s %s 0x%08X %s\n" % (unit, target, L["base"], L["sha1"]))


if __name__ == "__main__":
    main()
