# Armored Core: Master of Arena Decompilation

> **Built on [Wyrelade](https://github.com/Wyrelade)'s work.** This project would not exist without
> [Wyrelade/Armored-Core-Decomp](https://github.com/Wyrelade/Armored-Core-Decomp), the Armored Core decomp that
> worked out the toolchain, the build system, the splat setup and the matching workflow this repo runs on. Its
> types and matched C (through [our fork](https://github.com/schultheiscj/Armored-Core-Decomp)) were the starting
> point wherever Master of Arena reuses Armored Core's code. Thank you, Wyrelade.

![matched](docs/badges/matched.svg)
![build](docs/badges/build.svg)
![platform](docs/badges/platform.svg)

A **matching decompilation** of *Armored Core: Master of Arena* (FromSoftware, 1999) for the Sony PlayStation.

Every function of the game's own code is written in C that, compiled with the period-correct toolchain, produces
files **byte-identical** to the originals on the disc.

| Item | Value |
|---|---|
| Platform | PlayStation (PSX / PS1) |
| Discs (USA) | `SLUS-01030` (disc 1), `SLUS-01081` (disc 2) |
| Main executable | `SLUS_010.30`, SHA-1 `a96ad7b9cd6b43cf2e17065ed18c5b68c19d6f2f` (190464 bytes), loaded at `0x80011000` |
| Programs | `GG/COM/FDAT.T` entries 206-211, loaded one at a time at `0x80050DD8` |
| Stage overlays | 21 code entries in `FDAT.T` (0-95, every fifth, and 200), loaded at `0x800A0DD0` |
| Small code entries | 52 more `FDAT.T` entries (100-197) |
| Compiler | `CC1PSX` GCC 2.8.1 (SN32 BUILD 4.0.0010) + ASPSX 2.56 (through maspsx) |
| License (project code) | CC0 1.0 |

> **You must own the game.** This repository contains no ROMs, disc images, disassembly or copyrighted assets.
> `rom/ dumps/ asm/ linkers/ assets/ build/` are made from *your own* disc and are gitignored. Obtain a legal dump
> of your own disc.

## Status

Matching is done. All 80 code units (the executable, the six programs, 21 stage overlays and 52 small entries) build
**byte-identical** from C, and every function of the game's own code is C: no hand-written assembly is left.

The two discs carry the same code: the executable is one file under two names (`SLUS_010.30`, `SLUS_010.81`), and
`GG/COM/FDAT.T` is byte-identical. Only `SYSTEM.CNF` and the 4-byte disc number in `GG/COM/CD.DAT` differ, so every
unit is built from disc 1. The game reads that number at startup (`func_80058B04` in `FDAT_206`), and the menus offer
different modes on each disc and ask for the other disc when a mode needs it: the split between the discs is made by
code, not by data.

### Progress by component

| Component | Units | Functions | Matched | Progress |
|---|---:|---:|---:|---|
| **Main executable** (`SLUS_010.30`, game code) | 1 | 144 | 144 | `▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰` 100.00% |
| **Programs** (`FDAT.T` 206-211) | 6 | 4350 | 4350 | `▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰` 100.00% |
| &nbsp;&nbsp;└ `FDAT_206` | | 1284 | 1284 | `▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰` 100.00% |
| &nbsp;&nbsp;└ `FDAT_207` | | 626 | 626 | `▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰` 100.00% |
| &nbsp;&nbsp;└ `FDAT_208` | | 590 | 590 | `▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰` 100.00% |
| &nbsp;&nbsp;└ `FDAT_209` | | 589 | 589 | `▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰` 100.00% |
| &nbsp;&nbsp;└ `FDAT_210` | | 673 | 673 | `▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰` 100.00% |
| &nbsp;&nbsp;└ `FDAT_211` | | 588 | 588 | `▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰` 100.00% |
| **Stage overlays** (`FDAT.T` 0-95, 200) | 21 | 1632 | 1632 | `▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰` 100.00% |
| **Small code entries** (`FDAT.T` 100-197) | 52 | 342 | 342 | `▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰` 100.00% |
| Psy-Q libraries (`configs/USA/sdk_funcs.txt`, kept as asm, not counted) | | 661 | | |
| **Total** | 80 | 6468 | 6468 | `▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰` 100.00% |

That is 2,590,404 bytes of code. Counts come from `tools/progress.py`: a function is done when its unit's C no longer
includes it as assembly. Sony's Psy-Q library code (661 functions: 643 in the executable, plus libpress in
`FDAT_206`) is identified by signature, stays as assembly and is left out of the counts, as in the Armored Core decomp.

## Findings

**Where the code lives.** As in Armored Core, almost all game code is in `GG/COM/FDAT.T`, a FromSoftware `.T`
archive (`u16 count`, then `count + 1` sector offsets; `tools/acdisc.py` unpacks it). The six programs share one
slot at the end of the executable's `.bss` and replace each other. Stage `k` owns entries `5k` to `5k + 4`: the
battle program's loader reads a code entry into its overlay area and the stage's data entry after it.

**Compiler.** Master of Arena moved to a newer compiler than Armored Core: **GCC 2.8.1 (SN32 BUILD 4.0.0010)**, not
PsyQ 4.0's 2.7.2. `tools/compiler_probe/probe.py` reproduces the comparison: 2.8.1 SN matches all 8 probe functions,
2.7.2 matches 2. The executable's game code is compiled `-G8`; the programs and overlays `-G0`.

## Layout

| Path | What |
|------|------|
| `src/` / `include/` | decompiled C and headers |
| `configs/` | splat configs, symbol maps, `units.txt` (unit, retail file, load address, SHA-1) |
| `tools/` | compilers, maspsx, m2c, decomp-permuter, asm-differ, mkpsxiso, build and matching scripts |
| `docs/badges/` | the badges at the top of this README |

## Quick start

Supply your own Armored Core: Master of Arena (USA) disc image. If it is ECM-compressed, decode it first
(`tools/unecm.c`, any C compiler):

```
gcc -O2 -o unecm tools/unecm.c
./unecm "moa_d1.bin.ecm" rom/disc1/moa_d1.bin
tools/windows/mkpsxiso/dumpsxiso.exe -pt -x dumps/disc1 -s rom/disc1/moa_d1.xml rom/disc1/moa_d1.bin

python3 -m venv venv                                       # venv\Scripts on Windows
pip install -r requirements.txt
python3 tools/acdisc.py dumps/disc1/GG/COM/FDAT.T --out dumps/fdat   # unpack FDAT.T
for c in configs/USA/*.yaml; do python3 -m splat split "$c"; done  # regenerate asm/ and linkers/
python3 tools/build_ac.py                                  # expect 80x ": OK"
```

`tools/build_ac.py` compiles `src/**/*.c` through `CC1PSX` and maspsx, assembles the split asm, links each unit with
its splat linker script and checks the SHA-1 against your disc's files:

```
build/USA/out/SLUS_010.30: OK
build/USA/out/FDAT_206.BIN: OK
...
```

`tools/make_disc.py` then packs the rebuilt binaries into a bootable disc image under `build/` (never committed) and
compares it with your original.

## Credits

**[Wyrelade](https://github.com/Wyrelade)**, whose [Armored Core decomp](https://github.com/Wyrelade/Armored-Core-Decomp)
this project grew out of: the toolchain, build system, scripts and the C it shares with Master of Arena.

Toolchain lineage through that project: the Digimon World 2 and Parasite Eve 2 decomps,
[decompals/old-gcc](https://github.com/decompals/old-gcc) and the PsyQ SDK archives;
[splat](https://github.com/ethteck/splat), [m2c](https://github.com/matt-kempster/m2c),
[maspsx](https://github.com/mkst/maspsx), [decomp-permuter](https://github.com/simonlindholm/decomp-permuter),
[asm-differ](https://github.com/simonlindholm/asm-differ), [mkpsxiso](https://github.com/Lameguy64/mkpsxiso).

Matched with AI assistance (Claude Code). Nothing counts as matched unless the build reproduces the retail bytes.
