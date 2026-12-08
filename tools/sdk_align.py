#!/usr/bin/env python3
"""Name MOA's Psy-Q library functions from AC1's, and map AC1's library addresses to MOA's.

    venv/Scripts/python.exe tools/sdk_align.py [--ac1 ../Armored Core] [--port ../moa-enhanced]
        [--map docs/status/sdk_addrmap.txt] [--summary] [--port-report] [--report] [--dump OUT.txt]

AC1's configs/USA/psyq_funcs.txt names its library functions (identified by signature: Psy-Q 3.7, libsnd 3.5), and
its FDAT_201 holds libpress (AC1_LIBPRESS). MOA links a later Psy-Q: most of its library functions are AC1's
recompiled, rewritten or new. Each of MOA's library functions (configs/USA/sdk_funcs.txt: crt0, the exe from
0x800176F4, fdat206's libpress) is read from the dumps and split where splat merged a run of BIOS stubs with the
function after them (func_800176F4 holds _bu_init, _card_info, _card_load and _card_clear); AC1's are split the
same way. Then, in passes:

  exact    identical instructions with the relocated fields masked (jump targets, `lui` immediates, the low halves
           used through a `lui`'d register, carried through `addu` for table[i], or through $gp), the same size.
  order    link order. Psy-Q links an OBJ's functions in sequence and the libraries in nearly the same order in
           both games: a monotonic alignment (dynamic programming) of MOA's functions with AC1's maximises the
           summed similarity above FLOOR, exact twins weighing most. Three rounds, each scoring calls by the names
           and globals by the data map the round before found. Then the gaps between aligned pairs with a lower
           floor, then runs still unaligned against the unused AC1 functions within WINDOW places (an OBJ linked a
           little earlier or later than in AC1).
  fuzzy    no link-order twin: the most similar AC1 function anywhere, by a clear margin (a second MOA function
           like an AC1 function already taken is "a variant of" it, unnamed).
  bios     a BIOS call stub (`li t2, 0xA0/0xB0/0xC0; jr t2; li t1, N`) AC1 does not have, named from the table.
  known    named by hand (KNOWN: callers' argument lists in the game's C, strings, BIOS calls, link order); RANGES
           gives the libraries AC1 does not link (libcomb, libpad, libmcx) to what stays unnamed inside them.

Similarity: the Dice coefficient of two operation multisets, an operation being what an instruction does with its
registers left out (opcode, immediate, memory offset, shift amount, GTE command, callee by name, global by MOA
address; register moves, nops, address halves and the frame's save slots ignored). 1.00 = the same operations in
another register allocation or schedule ("regs"); below it the bodies differ ("changed").

Writes configs/USA/psyq_funcs.txt (symbol address lib obj psyq-name how score # note). --map writes the AC1 -> MOA
address map: first every 0x80xxxxxx constant in the PC port's translated libraries (psyq/libsnd.c, libspu.c,
libgte.c, etc.c, libc.c, libpress_vlc.c), then every data and function pair. --summary prints docs/status/sdk.md's
per-library table; --port-report lists the port's translated functions with their MOA twins and what differs
(difference(): offsets, constants, calls, globals). Reads both executables and the FDAT files from the local dumps
(game data, never written).
"""
import argparse
import bisect
import collections
import difflib
import glob
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LOADS = set(range(0x20, 0x27))
STORES = {0x28, 0x29, 0x2A, 0x2B, 0x2E}
LOHALF = {0x08, 0x09, 0x0D} | LOADS | STORES | {0x32, 0x3A}
RAM_LO, RAM_HI = 0x80000000, 0x80200000     # a hi/lo pair outside it builds a constant, not an address

# BIOS function tables (psx-spx "BIOS Function Summary"), the calls Psy-Q's libapi/libc/libcard/libcd stubs make.
BIOS = {
    0xA0: {0x00: "open", 0x01: "lseek", 0x02: "read", 0x03: "write", 0x04: "close", 0x05: "ioctl",
           0x06: "exit", 0x07: "isatty", 0x08: "getc", 0x09: "putc", 0x0A: "todigit", 0x0B: "atof",
           0x0C: "strtoul", 0x0D: "strtol", 0x0E: "abs", 0x0F: "labs", 0x10: "atoi", 0x11: "atol",
           0x12: "atob", 0x13: "setjmp", 0x14: "longjmp", 0x15: "strcat", 0x16: "strncat", 0x17: "strcmp",
           0x18: "strncmp", 0x19: "strcpy", 0x1A: "strncpy", 0x1B: "strlen", 0x1C: "index", 0x1D: "rindex",
           0x1E: "strchr", 0x1F: "strrchr", 0x20: "strpbrk", 0x21: "strspn", 0x22: "strcspn",
           0x23: "strtok", 0x24: "strstr", 0x25: "toupper", 0x26: "tolower", 0x27: "bcopy", 0x28: "bzero",
           0x29: "bcmp", 0x2A: "memcpy", 0x2B: "memset", 0x2C: "memmove", 0x2D: "memcmp", 0x2E: "memchr",
           0x2F: "rand", 0x30: "srand", 0x31: "qsort", 0x32: "strtod", 0x33: "malloc", 0x34: "free",
           0x35: "lsearch", 0x36: "bsearch", 0x37: "calloc", 0x38: "realloc", 0x39: "InitHeap",
           0x3A: "_exit", 0x3B: "getchar", 0x3C: "putchar", 0x3D: "gets", 0x3E: "puts", 0x3F: "printf",
           0x40: "SystemErrorUnresolvedException", 0x41: "LoadTest", 0x42: "Load", 0x43: "Exec",
           0x44: "FlushCache", 0x45: "init_a0_b0_c0_vectors", 0x46: "GPU_dw", 0x47: "gpu_send_dma",
           0x48: "SendGP1Command", 0x49: "GPU_cw", 0x4A: "GPU_cwp", 0x4B: "send_gpu_linked_list",
           0x4C: "gpu_abort_dma", 0x4D: "GetGPUStatus", 0x4E: "gpu_sync", 0x51: "LoadExec",
           0x54: "_96_init", 0x55: "_bu_init", 0x56: "_96_remove", 0x5B: "dev_tty_init",
           0x5C: "dev_tty_open", 0x5D: "dev_tty_in_out", 0x5E: "dev_tty_ioctl", 0x5F: "dev_cd_open",
           0x60: "dev_cd_read", 0x61: "dev_cd_close", 0x62: "dev_cd_firstfile", 0x63: "dev_cd_nextfile",
           0x64: "dev_cd_chdir", 0x65: "dev_card_open", 0x66: "dev_card_read", 0x67: "dev_card_write",
           0x68: "dev_card_close", 0x69: "dev_card_firstfile", 0x6A: "dev_card_nextfile",
           0x6B: "dev_card_erase", 0x6C: "dev_card_undelete", 0x6D: "dev_card_format",
           0x6E: "dev_card_rename", 0x70: "_bu_init", 0x71: "_96_init", 0x72: "_96_remove",
           0x78: "CdAsyncSeekL", 0x7C: "CdAsyncGetStatus", 0x7E: "CdAsyncReadSector",
           0x81: "CdAsyncSetMode", 0x90: "CdromIoIrqFunc1", 0x91: "CdromDmaIrqFunc1",
           0x92: "CdromIoIrqFunc2", 0x93: "CdromDmaIrqFunc2", 0x94: "CdromGetInt5errCode",
           0x95: "CdInitSubFunc", 0x96: "AddCDROMDevice", 0x97: "AddMemCardDevice",
           0x98: "AddDuartTtyDevice", 0x99: "AddDummyTtyDevice", 0x9C: "SetConf", 0x9D: "GetConf",
           0x9E: "SetCdromIrqAutoAbort", 0x9F: "SetMemSize", 0xA0: "WarmBoot", 0xA1: "SystemErrorBootOrDiskFailure",
           0xA2: "EnqueueCdIntr", 0xA3: "DequeueCdIntr", 0xA4: "CdGetLbn", 0xA5: "CdReadSector",
           0xA6: "CdGetStatus", 0xA7: "bu_callback_okay", 0xA8: "bu_callback_err_write",
           0xA9: "bu_callback_err_busy", 0xAA: "bu_callback_err_eject", 0xAB: "_card_info",
           0xAC: "_card_load", 0xAD: "_card_auto", 0xAE: "bu_callback_err_prev_write",
           0xAF: "card_write_test", 0xB2: "ioabort_raw", 0xB4: "GetSystemInfo"},
    0xB0: {0x00: "alloc_kernel_memory", 0x01: "free_kernel_memory", 0x02: "init_timer", 0x03: "get_timer",
           0x04: "enable_timer_irq", 0x05: "disable_timer_irq", 0x06: "restart_timer", 0x07: "DeliverEvent",
           0x08: "OpenEvent", 0x09: "CloseEvent", 0x0A: "WaitEvent", 0x0B: "TestEvent", 0x0C: "EnableEvent",
           0x0D: "DisableEvent", 0x0E: "OpenThread", 0x0F: "CloseThread", 0x10: "ChangeThread",
           0x12: "InitPAD2", 0x13: "StartPAD2", 0x14: "StopPAD2", 0x15: "PAD_init2",
           0x16: "PAD_dr", 0x17: "ReturnFromException", 0x18: "ResetEntryInt",
           0x19: "HookEntryInt", 0x20: "UnDeliverEvent", 0x32: "open", 0x33: "lseek",
           0x34: "read", 0x35: "write", 0x36: "close", 0x37: "ioctl", 0x38: "exit", 0x39: "isatty",
           0x3A: "getc", 0x3B: "putc", 0x3C: "getchar", 0x3D: "putchar", 0x3E: "gets", 0x3F: "puts",
           0x40: "cd", 0x41: "format", 0x42: "firstfile", 0x43: "nextfile", 0x44: "rename", 0x45: "erase",
           0x46: "undelete", 0x47: "AddDrv", 0x48: "DelDrv", 0x49: "PrintInstalledDevices",
           0x4A: "InitCARD2", 0x4B: "StartCARD2", 0x4C: "StopCARD2", 0x4D: "_card_info_subfunc",
           0x4E: "_card_write", 0x4F: "_card_read", 0x50: "_new_card", 0x51: "Krom2RawAdd",
           0x53: "set_ioabort_handler", 0x54: "_get_errno", 0x55: "_get_error", 0x56: "GetC0Table",
           0x57: "GetB0Table", 0x58: "_card_chan", 0x59: "testdevice", 0x5B: "ChangeClearPAD",
           0x5C: "_card_status", 0x5D: "_card_wait"},
    0xC0: {0x00: "EnqueueTimerAndVblankIrqs", 0x01: "EnqueueSyscallHandler", 0x02: "SysEnqIntRP",
           0x03: "SysDeqIntRP", 0x04: "get_free_EvCB_slot", 0x05: "get_free_TCB_slot",
           0x06: "ExceptionHandler", 0x07: "InstallExceptionHandlers", 0x08: "SysInitMemory",
           0x09: "SysInitKernelVariables", 0x0A: "ChangeClearRCnt", 0x0B: "SystemError", 0x0C: "InitDefInt",
           0x0D: "SetIrqAutoAck", 0x12: "InstallDevices", 0x13: "FlushStdInOutPut", 0x15: "tty_cdevinput",
           0x16: "tty_cdevscan", 0x17: "tty_circgetc", 0x18: "tty_circputc", 0x19: "ioabort",
           0x1A: "set_card_find_mode", 0x1B: "KernelRedirect", 0x1C: "AdjustA0Table", 0x1D: "get_card_find_mode"},
}

# Psy-Q functions the similarity passes cannot name (AC1 does not link them, or MOA's version is too far from
# AC1's), named by hand from their callers in the game's C (argument lists, return-value use), the BIOS calls and
# library functions they reach, and their place in the link order. A name ending in '?' is a guess (the evidence
# fits it, nothing confirms it). Address: (lib, obj, psyq-name, note).
KNOWN = {
    0x80011D84: ("2mbyte", "2MBYTE", "__SN_ENTRY_POINT", "crt0: clears .bss, sets sp/gp and the heap, calls main"),
    0x800181FC: ("libcd", "SYS", "CdGetSector2", "Psy-Q 4.x: calls CD_getsector2, returns its result == 0"),
    0x80019974: ("libcd", "BIOS", "CD_getsector2", "CdGetSector2's worker, a CD_getsector variant"),
    0x8001BE90: ("libcd", "?", "-", "DMACallback(3, f): the stream library's own CdDataCallback (StUnSetRing)"),
    0x80021624: ("libsnd", "SSVOL", "_SsSndSetVol", "4.x inlines the work into all three; AC1's SSVOL order"),
    0x800216B4: ("libsnd", "SSVOL", "SsSeqSetVol", "game: SsSeqSetVol(seq, voll, volr)"),
    0x8002171C: ("libsnd", "SSVOL", "SsSepSetVol", "4 arguments, as _SsSndSetVol"),
    0x80021A04: ("libsnd", "UT_AKO", "SsUtAllKeyOff", "game: SsUtAllKeyOff(0); AC1's UT_AKO place, rewritten"),
    0x80024CB4: ("libspu", "?", "SpuSetReverbVoice", "_SpuSetAnyVoice(on, bits, 0xCC, 0xCD): the reverb-on registers"),
    0x80024CE4: ("libspu", "?", "SpuSetKey", "writes KON/KOFF (0x188-0x18E) and _spu_keystat; _SsVmFlush calls it"),
    0x80024EA4: ("libspu", "?", "SpuGetVoiceEnvelope", "reads voice register 0xC (ENVX) into *arg1"),
    0x80028DE4: ("libgte", "?", "-", "two data words between FOG_02 and MSC00, not code"),
    0x8002B6D4: ("libapi", "?", "firstfile", "C wrapper over the B0:42 stub; game: firstfile(name, &dir) == &dir"),
    0x8002B974: ("libapi", "?", "-", "the BIOS B0:42 firstfile stub, reached only through firstfile (func_8002B6D4)"),
    0x8002BD84: ("libapi", "PATCH", "_remove_ChgclrPAD?", "after _patch_pad, called by InitPAD/PAD_init"),
    0x8002BDF4: ("libapi", "?", "InitHeap3?", "game: (heap, size); AC1 links InitHeap2/malloc2/free2 instead"),
    0x8002BE54: ("libapi", "?", "malloc3?", "game: p = malloc3(size)"),
    0x8002BF04: ("libapi", "?", "free3?", "game: free3(p)"),
    0x8002F0F0: ("libgpu", "?", "-", "a DMA callback the four functions before it install (calls DMACallback)"),
    0x8002F154: ("libgpu", "PRIM", "AddPrim", "after the GPU_cw stub; two arguments (a2 is written first), not AddPrims; "
                 "game: AddPrim(ot, p)"),
    0x8002F1D4: ("libcomb", "?", "AddCOMB", "EnterCriticalSection, AddDrv(the \"sio\" DCB at 0x8003E85C), Exit; game: AddCOMB()"),
    0x8002F218: ("libcomb", "?", "DelCOMB", "DelDrv(\"sio\")"),
    0x8002F264: ("libcomb", "?", "-", "empty function (game C in the decomp)"),
    0x8002F7CC: ("libcomb", "?", "_comb_control", "game: _comb_control(1, 3, 2073600) (baud rate), (0, 0, 0) & 0x80 (status)"),
    0x8001ABB4: ("libcd", "CDREAD", "CdRead", "game: while (CdRead(n, buf, 0x80) == 0), then CdReadSync(1, 0); "
                 "rewritten since AC1's (0.49)"),
    0x80030344: ("libpad", "?", "PadStartCom", "game: after PadInitDirect/PadSetAct; enqueues libpad's VSync handler"),
    0x80030364: ("libpad", "?", "PadStopCom?", "the inverse of PadStartCom's handler set-up"),
    0x800303D0: ("libpad", "?", "PadGetState", "game: PadGetState(port << 4), compared with 6 (stable) and 2"),
    0x80030594: ("libpad", "?", "PadInfoAct", "game: PadInfoAct(port << 4, -1, 0) = the number of actuators (2 = DualShock)"),
    0x80030710: ("libpad", "?", "PadSetActAlign", "game: while (PadSetActAlign(port << 4, align) == 0)"),
    0x80030790: ("libpad", "?", "PadSetAct", "game: PadSetAct(port, act, 4)"),
    0x800327C4: ("libpad", "?", "PadInitDirect", "game: PadInitDirect(buf1, buf2); installs seven state callbacks"),
    0x800333B4: ("libmcx", "?", "McxStartCom?", "main() calls it after _bu_init; enqueues a VSync-priority handler pair "
                 "(0x8003E99C) and clears RCnt3"),
    0x80033424: ("libmcx", "?", "McxStopCom?", "the inverse of func_800333B4"),
    0x80033B50: ("libmcx", "?", "McxSync", "game: McxSync(0, &cmd, &result), result 0 done, 2 retry"),
    0x800356F8: ("libmcx", "?", "McxShowTrans", "game: McxShowTrans(port, 1, 10) after a successful sync"),
    0x80035828: ("libmcx", "?", "McxHideTrans", "game: McxHideTrans(port), the twin of the McxShowTrans path"),
    0x80035C78: ("libmcx", "?", "McxCardType?", "game: while (X(port) == 0) before McxSync; one-argument async request"),
    0x800CB204: ("libpress", "LIBPRESS", "timeout", "prints less than AC1's (0x7C vs 0x130 bytes)"),
}

# Address ranges of libraries AC1 does not link, for the functions inside them nothing names (start, end, lib).
RANGES = [
    (0x8002F1D4, 0x80030304, "libcomb"),     # AddCOMB .. the "sio" driver (its DCB at 0x8003E85C)
    (0x80030324, 0x800333B4, "libpad"),      # PadStartCom .. PadInitDirect and its state callbacks
    (0x800333B4, 0x80036724, "libmcx"),      # McxStartCom? .. the McxXxx requests and their callbacks
]


LABEL = re.compile(r"^\s*(glabel|dlabel|endlabel|enddlabel)\s+(\w+)")
WORD = re.compile(r"^\s*/\*\s*[0-9A-F]+\s+([0-9A-F]{8})\s")


def functions(asm_root, names=None):
    """{addr: (name, size)} from splat's per-function asm files: every `glabel`, and every `dlabel` in `names`
    (splat emits a function it cannot disassemble, a BIOS stub with data after it or crt0, as data words). The
    address is the label's first word, the size runs to its end label (the rodata in front is skipped)."""
    out = {}
    for p in glob.glob(os.path.join(asm_root, "**", "*.s"), recursive=True):
        cur = None
        for line in open(p, encoding="utf-8", errors="replace"):
            m = LABEL.match(line)
            if m:
                kind, name = m.groups()
                if kind in ("glabel", "dlabel"):
                    if cur and cur[0] != name and cur[1] is not None:
                        out.setdefault(cur[1], (cur[0], cur[2] - cur[1]))
                    if kind == "glabel" or (names is not None and name in names):
                        if not (cur and cur[0] == name):
                            cur = [name, None, None]
                    else:
                        cur = None
                elif cur and cur[0] == name and cur[1] is not None:
                    out[cur[1]] = (name, cur[2] - cur[1])
                    cur = None
                continue
            if cur:
                w = WORD.match(line)
                if w:
                    a = int(w.group(1), 16)
                    if cur[1] is None:
                        cur[1] = a
                    cur[2] = a + 4
        if cur and cur[1] is not None:
            out.setdefault(cur[1], (cur[0], cur[2] - cur[1]))
    return out


class Image:
    """A PS-X EXE (base from its header) or a raw program file loaded at `base`."""

    def __init__(self, path, base=None):
        self.data = open(path, "rb").read()
        if base is None:
            self.base, self.off = struct.unpack_from("<I", self.data, 0x18)[0], 0x800
        else:
            self.base, self.off = base, 0

    def words(self, addr, size):
        return list(struct.unpack_from("<%dI" % (size // 4), self.data, addr - self.base + self.off))

    def bytes(self, addr, n):
        o = addr - self.base + self.off
        return self.data[o:o + n] if 0 <= o < len(self.data) else b""


def s16(x):
    return x - 0x10000 if x & 0x8000 else x


def writes(w):
    """The general register an instruction writes (0 = none)."""
    op, rs, rt, rd, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 0x3F
    if op == 0:
        return 0 if fn in (8, 0x0C, 0x0D, 0x11, 0x13, 0x18, 0x19, 0x1A, 0x1B) else rd
    if op == 3:
        return 31
    if op == 1:
        return 31 if rt in (0x10, 0x11) else 0
    if 0x08 <= op <= 0x0F or op in LOADS:
        return rt
    if op in (0x10, 0x12) and rs in (0, 2):
        return rt
    return 0


class Func:
    """One function: its masked body, relocations, opcode tokens and operation multiset."""

    def __init__(self, unit, name, addr, size, words):
        self.unit, self.name, self.addr, self.size, self.words = unit, name, addr, size, words
        self.masked, self.rel, self.tok, self.ops = [], [], [], []
        self.calls = []                      # (index, target)
        hi = {}
        end = addr + size
        for i, w in enumerate(words):
            op, rs, rt, imm, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF, w & 0x3F
            m, r = w, None
            if op in (2, 3):
                m = w & 0xFC000000
                tgt = ((w & 0x3FFFFFF) << 2) | (addr & 0xF0000000)
                r = ("code", tgt)
                if op == 3:
                    self.calls.append((i, tgt))
                elif not addr <= tgt < end:
                    self.calls.append((i, tgt))  # a tail jump
                else:
                    r = None
            elif op == 0x0F:
                m = w & 0xFFFF0000
            elif op in LOHALF and (rs in hi or rs == 28):
                m = w & 0xFFFF0000
                if rs in hi:
                    v = (hi[rs] + (imm if op == 0x0D else s16(imm))) & 0xFFFFFFFF
                    r = ("data", v) if RAM_LO <= v < RAM_HI else None   # else a constant built in two halves
                else:
                    r = ("gp", s16(imm))
            self.masked.append(m)
            if r:
                self.rel.append((i, r[0], r[1]))
            wr = writes(w)
            if op == 0x0F:
                hi[rt] = imm << 16
            elif wr:
                # `addu rd, hi, index` keeps the high half for an indexed low-half access (table[i])
                carry = None
                if op == 0 and fn == 0x21 and (rs in hi) != (rt in hi):
                    carry = hi[rs] if rs in hi else hi[rt]
                hi.pop(wr, None)
                if carry is not None:
                    hi[wr] = carry
            self.tok.append(token(w))
            o = operation(w, r)
            if o is not None:
                self.ops.append(o)
        self.masked = tuple(self.masked)
        self.bios = None
        if size >= 12 and (words[0] & 0xFFFF0000) == 0x240A0000 and words[1] == 0x01400008 and \
                (words[2] & 0xFFFF0000) == 0x24090000:
            self.bios = (words[0] & 0xFFFF, words[2] & 0xFFFF)

    def opset(self, names=None):
        """The operation multiset, call targets replaced by names (a dict addr -> name) where known."""
        c = collections.Counter()
        for o in self.ops:
            if o[0] == "call":
                o = ("call", names.get(o[1], "?") if names else "?")
            c[o] += 1
        return c


def token(w):
    op = w >> 26
    if w == 0:
        return "nop"
    if op == 0:
        return "r%02x" % (w & 0x3F)
    if op == 1:
        return "ri%02x" % ((w >> 16) & 31)
    if op == 0x12:
        return "c2_%x" % ((w & 0x3F) if w & (1 << 25) else ((w >> 21) & 31))
    return "o%02x" % op


def operation(w, r):
    """What an instruction does, registers left out (None: an allocation artifact)."""
    op, rs, rt, rd, imm, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 0xFFFF, w & 0x3F
    if w == 0:
        return None
    if op == 0:
        if fn in (0x21, 0x25) and (rt == 0 or rs == 0):
            return None                      # move
        if fn in (0, 2, 3):
            return ("r", fn, (w >> 6) & 31)
        if fn == 8:
            return ("jr", rs == 31)
        return ("r", fn)
    if op in (2, 3):
        if r and r[0] == "code":
            return ("call", r[1]) if op == 3 else ("tail", 0)
        return ("j",)
    if op in (1, 4, 5, 6, 7):
        return ("b", op, rt if op == 1 else (rt == 0))
    if op == 0x0F:
        return None if r is not None or 0x8000 <= imm < 0x8100 else ("lui", imm)   # an address half: the low half carries it
    if r is not None:
        return ("rel", op, r[0])
    if rs == 29 and (op in LOADS or op in STORES or op == 0x09):
        return ("sp", op)                    # frame size and save slots follow the saved-register set
    if op == 0x12:
        return ("c2", w & 0x1FFFFFF) if w & (1 << 25) else ("c2m", rs, rd)
    if op in (0x32, 0x3A):
        return ("c2ls", op, rt, imm)
    return ("i", op, imm)


def similarity(a, b):
    """Dice coefficient of two Counters."""
    n = sum(a.values()) + sum(b.values())
    return 2.0 * sum((a & b).values()) / n if n else 1.0


def is_stub(w, i):
    return i + 2 < len(w) and (w[i] & 0xFFFF0000) == 0x240A0000 and w[i + 1] == 0x01400008 and         (w[i + 2] & 0xFFFF0000) == 0x24090000


def split(unit, name, addr, words):
    """One splat function as the functions it holds. splat does not end a function at a BIOS stub's `jr t2`, so
    a run of stubs and the C function after them come out as one (func_800176F4: _bu_init, _card_info,
    _card_load, _card_clear). Each stub is 12 bytes; the nop after it is padding; a remnant of under three words
    without a return (the 0x25xx7350 words after some stubs) is data, not a function."""
    cuts = [i for i in range(len(words)) if is_stub(words, i)]
    if not cuts or cuts == [0] and all(x == 0 for x in words[3:4]) and len(words) <= 4:
        return [Func(unit, name, addr, len(words) * 4, words)]
    pieces, starts = [], ([0] if cuts[0] else []) + cuts
    for k, i in enumerate(starts):
        end = starts[k + 1] if k + 1 < len(starts) else len(words)
        if is_stub(words, i):
            pieces.append((i, words[i:i + 3]))
            j = i + 3
            while j < end and words[j] == 0:
                j += 1
            if j < end:
                pieces.append((j, words[j:end]))
        else:
            pieces.append((i, words[i:end]))
    out = []
    for i, w in pieces:
        if len(w) < 3 and 0x03E00008 not in w and not is_stub(w, 0):
            continue
        f = Func(unit, name if i == 0 else "func_%08X" % (addr + 4 * i), addr + 4 * i, len(w) * 4, w)
        f.parent = name if i else None
        out.append(f)
    return out


def load_moa(root):
    """MOA's library functions in configs/USA/sdk_funcs.txt order: [Func] (merged stubs split)."""
    exe = Image(os.path.join(root, "dumps", "disc1", "SLUS_010.30"))
    f206 = Image(os.path.join(root, "dumps", "fdat", "FDAT_206.BIN"), 0x80050DD8)
    syms = [l.split()[0] for l in open(os.path.join(root, "configs", "USA", "sdk_funcs.txt"), encoding="utf-8")
            if l.strip() and not l.startswith("#")]
    names = {s.split(":")[-1] for s in syms}
    main = {n: (a, s) for a, (n, s) in functions(os.path.join(root, "asm", "USA", "main"), names).items()}
    u206 = {n: (a, s) for a, (n, s) in functions(os.path.join(root, "asm", "USA", "fdat206"), names).items()}
    out = []
    for sym in syms:
        unit, name = sym.split(":") if ":" in sym else ("main", sym)
        tab, img = (u206, f206) if unit == "fdat206" else (main, exe)
        if name not in tab:
            print("no asm for", sym, file=sys.stderr)
            continue
        a, s = tab[name]
        out.extend(split(unit, name, a, img.words(a, s)))
    return out, exe, f206


# AC1's libpress, in FDAT_201 (loaded at 0x8004ADA0): LIBPRESS.OBJ (C, matched in AC1's src/fdat201/fdat201.c,
# named from its comments and the library's order) and VLC.OBJ (src/fdat201/hasm/libpress/). The last entry ends
# the one before it.
AC1_LIBPRESS = [(0x800B4E84, "DecDCTReset"), (0x800B4EBC, "DecDCTGetEnv"), (0x800B4F48, "DecDCTPutEnv"),
                (0x800B4FE4, "DecDCTBufSize"), (0x800B4FF0, "DecDCTin"), (0x800B506C, "DecDCTout"),
                (0x800B508C, "DecDCTinSync"), (0x800B50C8, "DecDCToutSync"), (0x800B5104, "DecDCTinCallback"),
                (0x800B5128, "DecDCToutCallback"), (0x800B514C, "MDEC_reset"), (0x800B5248, "MDEC_in"),
                (0x800B52DC, "MDEC_out"), (0x800B536C, "MDEC_in_sync"), (0x800B5404, "MDEC_out_sync"),
                (0x800B549C, "MDEC_status"), (0x800B54B4, "timeout"), (0x800B55E4, "DecDCTvlcSize"),
                (0x800B5618, "DecDCTvlc"), (0x800B5958, None)]
AC1_LIBPRESS_OBJ = {"DecDCTvlcSize": "VLC", "DecDCTvlc": "VLC"}


# AC1's unsigned gaps (lib '?' in its psyq_funcs.txt) as ac-enhanced's psyq/libsnd.c and libspu.c name them.
AC1_ALIAS = {"func_8001C3CC": ("libspu", "S_INI", "SpuInit"),
             "func_8001DDC0": ("libsnd", "DE_15", "_SsSetNrpnVabAttr15"),
             "func_8001DE0C": ("libsnd", "DE_17", "_SsSetNrpnVabAttr17"),
             "func_8001DE30": ("libsnd", "DE_18", "_SsSetNrpnVabAttr18"),
             "func_8001DE54": ("libsnd", "DE_19", "_SsSetNrpnVabAttr19"),
             "func_8001FB30": ("libsnd", "?", "-"),
             "func_800228C4": ("libsnd", "UT_ROFF", "SsUtReverbOff"),
             "func_800228E4": ("libsnd", "UT_RON", "SsUtReverbOn"),
             "SpuRead": ("libspu", "S_W", "SpuWrite")}    # AC1's signature label; the body is SpuWrite (_spu_write)


def load_ac1(ac1):
    """AC1's named library functions: ([Func] of the exe by address, [Func] of libpress), with .lib .obj .pname."""
    exe = Image(os.path.join(ac1, "dumps", "disc", "SCUS_941.82"))
    rows = [l.split() for l in open(os.path.join(ac1, "configs", "USA", "psyq_funcs.txt"), encoding="utf-8")
            if not l.startswith("#")]
    rows = [f for f in rows if len(f) >= 5 and f[1].startswith("0x")]
    funcs = functions(os.path.join(ac1, "asm", "USA", "main"), {f[0] for f in rows})
    named = {int(f[1], 16): f for f in rows}
    starts = sorted(named)
    out = []
    for addr, (name, size) in sorted(funcs.items()):
        inside = [x for x in starts[bisect.bisect_left(starts, addr):bisect.bisect_left(starts, addr + size)]]
        if not inside:
            continue
        # split as MOA's (stubs), then cut at every named start inside a piece
        for p in split("main", name, addr, exe.words(addr, size)):
            cuts = [p.addr] + [x for x in inside if p.addr < x < p.addr + p.size] + [p.addr + p.size]
            for lo, hi in zip(cuts, cuts[1:]):
                w = exe.words(lo, hi - lo)
                fn = Func("main", named[lo][0] if lo in named else "func_%08X" % lo, lo, hi - lo, w)                     if (lo, hi) != (p.addr, p.addr + p.size) else p
                if lo in named:
                    f = named[lo]
                    fn.name = f[0]
                    fn.lib, fn.obj, fn.pname = AC1_ALIAS.get(f[0], (f[2], f[3], f[4]))
                elif fn.bios:
                    k = bisect.bisect_right(starts, lo) - 1
                    fn.lib, fn.obj = (named[starts[k]][2] if k >= 0 else "libapi"), "-"   # its own OBJ, unnamed
                    fn.pname = BIOS.get(fn.bios[0], {}).get(fn.bios[1], "-")
                else:
                    continue
                out.append(fn)
    missing = set(starts) - {f.addr for f in out}
    for a in sorted(missing):
        print("AC1: no asm for", named[a][0], file=sys.stderr)
    out.sort(key=lambda f: f.addr)
    f201 = Image(os.path.join(ac1, "dumps", "fdat", "FDAT_201.BIN"), 0x8004ADA0)
    press = []
    for (a, n), (b, _) in zip(AC1_LIBPRESS, AC1_LIBPRESS[1:]):
        fn = Func("fdat201", n, a, b - a, f201.words(a, b - a))
        fn.lib, fn.obj, fn.pname = "libpress", AC1_LIBPRESS_OBJ.get(n, "LIBPRESS"), n
        press.append(fn)
    return out, press, exe


def label(f):
    """A name for an AC1 function: its Psy-Q name, or its symbol for a static."""
    return f.pname if f.pname != "-" else f.name


# ---- matching ------------------------------------------------------------------------------------------------

class Ctx:
    """What the passes know: names[MOA addr] = AC1 Func, and the AC1 -> MOA data map they imply. Operation
    multisets with call targets as AC1 names and data references as MOA addresses, comparable across games."""

    def __init__(self, ac1):
        self.ac1_by_addr = {f.addr: f for f in ac1}
        self.names = {}
        self.data = {}
        self.moa_data = set()

    def twin_of(self, addr):
        """The AC1 function paired with MOA's function at addr (alignment, fuzzy or a hand name), or None."""
        r = self.result.get(addr)
        return r[0] if r else getattr(self, "twin", {}).get(addr)

    def ops_moa(self, m):
        c = collections.Counter()
        for o in m.ops:
            if o[0] == "call":
                t = self.names.get(o[1])
                o = ("call", label(t) if t else "?m")
            c[o] += 1
        for i, kind, v in m.rel:
            if kind == "data" and v in self.moa_data:
                c[("ref", v)] += 1
        return c

    def ops_ac1(self, a):
        c = collections.Counter()
        for o in a.ops:
            if o[0] == "call":
                t = self.ac1_by_addr.get(o[1])
                o = ("call", label(t) if t else "?a")
            c[o] += 1
        for i, kind, v in a.rel:
            if kind == "data" and v in self.data:
                c[("ref", self.data[v])] += 1
        return c


EXACT = 3.0
FLOOR = 0.6         # the alignment's similarity floor
GAP_FLOOR = 0.4     # inside a gap between aligned pairs
WINDOW = 8          # how far (in AC1 functions) a still unaligned run may look past its neighbours' twins


def score_matrix(ctx, ms, acs):
    """{(i, j): score} for the plausible pairs: EXACT + similarity for an exact masked twin, else the operation
    similarity (sizes within a factor of 2, similarity 0.45 and up)."""
    mo = [ctx.ops_moa(m) for m in ms]
    ao = [ctx.ops_ac1(a) for a in acs]
    out = {}
    for i, m in enumerate(ms):
        for j, a in enumerate(acs):
            if m.masked == a.masked:
                out[(i, j)] = EXACT + similarity(mo[i], ao[j])
                continue
            if not 0.5 <= a.size / m.size <= 2.0:
                continue
            s = similarity(mo[i], ao[j])
            if s >= 0.45:
                out[(i, j)] = s
    return out


def align(n, k, scores, floor):
    """Link order: the monotonic pairing of n MOA functions with k AC1 functions (both in address order) that
    maximises the summed (score - floor) of its pairs. Returns {i: j}."""
    gain = collections.defaultdict(dict)
    for (i, j), s in scores.items():
        if s > floor:
            gain[i][j] = s - floor
    prev = [0.0] * (k + 1)
    back = []
    for i in range(1, n + 1):
        cur = [0.0] * (k + 1)
        bk = bytearray(k + 1)
        g = gain.get(i - 1, {})
        for j in range(1, k + 1):
            best, how = prev[j], 1            # MOA i has no twin
            if cur[j - 1] > best:
                best, how = cur[j - 1], 2     # AC1 j has no twin
            x = g.get(j - 1)
            if x is not None and prev[j - 1] + x > best:
                best, how = prev[j - 1] + x, 3
            cur[j], bk[j] = best, how
        back.append(bk)
        prev = cur
    pairs, i, j = {}, n, k
    while i > 0 and j > 0:
        how = back[i - 1][j]
        if how == 3:
            pairs[i - 1] = j - 1
            i, j = i - 1, j - 1
        elif how == 1:
            i -= 1
        else:
            j -= 1
    return pairs


def reloc_pairs(m, a):
    """The (AC1 value, MOA value, kind) pairs of two aligned functions' relocations: in order when the kinds and
    opcodes line up, else at the instructions difflib aligns (opcode sequences, registers left out)."""
    ka = [(k, a.words[i] >> 26) for i, k, v in a.rel]
    km = [(k, m.words[i] >> 26) for i, k, v in m.rel]
    if ka == km:
        return [(va, vm, k) for (ia, k, va), (im, _k, vm) in zip(a.rel, m.rel)]
    ra = {i: (k, v) for i, k, v in a.rel}
    rm = {i: (k, v) for i, k, v in m.rel}
    out = []
    sm = difflib.SequenceMatcher(None, a.tok, m.tok, autojunk=False)
    for blk in sm.get_matching_blocks():
        for t in range(blk.size):
            x, y = ra.get(blk.a + t), rm.get(blk.b + t)
            if x and y and x[0] == y[0] and a.words[blk.a + t] >> 26 == m.words[blk.b + t] >> 26:
                out.append((x[1], y[1], x[0]))
    return out


def data_votes(pairs):
    """AC1 data address -> Counter of MOA addresses, from [(MOA Func, AC1 Func, weight)]."""
    votes = collections.defaultdict(collections.Counter)
    for m, a, w in pairs:
        for va, vm, k in reloc_pairs(m, a):
            if k == "data":
                votes[va][vm] += w
    return votes


def match(moa, ac1, press):
    """Link-order alignment in rounds (each round's names and data pairs sharpen the next one's scores), then
    the best candidate anywhere for what stayed unaligned. Returns (rows, ctx, fuzzy)."""
    ac1_lib = [f for f in ac1 if f.lib != "2mbyte"]
    segments = [(sorted((m for m in moa if m.unit == "main" and m.addr >= 0x800176F4), key=lambda f: f.addr),
                 ac1_lib),
                (sorted((m for m in moa if m.unit == "fdat206"), key=lambda f: f.addr), press)]
    ctx = Ctx(ac1 + press)
    by_addr = {m.addr: m for m in moa}
    result = {}
    for rnd in range(3):
        result = {}
        for ms, acs in segments:
            sc = score_matrix(ctx, ms, acs)
            for i, j in align(len(ms), len(acs), sc, FLOOR).items():
                result[ms[i].addr] = (acs[j], sc[(i, j)])
        ctx.names = {ad: f for ad, (f, s) in result.items() if s >= 0.75}
        conf = [(by_addr[ad], f, 3 if s >= EXACT else 1) for ad, (f, s) in result.items() if s >= 0.85]
        votes = data_votes(conf)
        ctx.data = {va: c.most_common(1)[0][0] for va, c in votes.items()}
        ctx.moa_data = set(ctx.data.values())
    # gaps between aligned pairs: the same alignment inside each gap with a lower floor (the link order already
    # pins both ends, so weaker similarity is enough)
    for ms, acs in segments:
        sc = score_matrix(ctx, ms, acs)
        pos = {f.addr: k for k, f in enumerate(acs)}
        anchors = [(-1, -1)] + sorted((i, pos[result[m.addr][0].addr]) for i, m in enumerate(ms)
                                      if m.addr in result) + [(len(ms), len(acs))]
        for (i0, j0), (i1, j1) in zip(anchors, anchors[1:]):
            if i1 - i0 < 2 or j1 - j0 < 2:
                continue
            sub = {(i - i0 - 1, j - j0 - 1): v for (i, j), v in sc.items() if i0 < i < i1 and j0 < j < j1}
            for i, j in align(i1 - i0 - 1, j1 - j0 - 1, sub, GAP_FLOOR).items():
                result[ms[i + i0 + 1].addr] = (acs[j + j0 + 1], sub[(i, j)])
        # runs still unaligned: the unused AC1 functions within WINDOW places of the run's neighbours' twins, so
        # that an OBJ linked a few places earlier or later than in AC1 (libsnd's VM_ALOC2..VM_F now come before
        # libspu's S_SNV/S_SAV) still pairs up
        used = {id(f) for f, s in result.values()}
        aligned = [i for i, m in enumerate(ms) if m.addr in result]
        i = 0
        while i < len(ms):
            if ms[i].addr in result:
                i += 1
                continue
            k = i
            while k < len(ms) and ms[k].addr not in result:
                k += 1
            before = [a for a in aligned if a < i]
            after = [a for a in aligned if a >= k]
            lo = pos[result[ms[before[-1]].addr][0].addr] - WINDOW if before else 0
            hi = pos[result[ms[after[0]].addr][0].addr] + WINDOW if after else len(acs)
            cand = [j for j in range(max(lo, 0), min(hi, len(acs))) if id(acs[j]) not in used]
            sub = {(a - i, b): sc[(a, cand[b])] for a in range(i, k) for b in range(len(cand)) if (a, cand[b]) in sc}
            for a, b in align(k - i, len(cand), sub, GAP_FLOOR).items():
                result[ms[a + i].addr] = (acs[cand[b]], sub[(a, b)])
                used.add(id(acs[cand[b]]))
            i = k
    ctx.result = result

    allac = ac1_lib + press
    ao = [(f, ctx.ops_ac1(f)) for f in allac]
    fuzzy = {}
    for m in moa:
        mo = ctx.ops_moa(m)
        fuzzy[m.addr] = sorted(((similarity(mo, fo), f) for f, fo in ao if 0.5 <= f.size / m.size <= 2.0),
                               key=lambda x: -x[0])[:3]
    ctx.twin = {}
    by_label = {label(f): f for f in allac}
    taken_labels = {label(f) for ad, (f, s_) in result.items() if ad not in KNOWN}   # AC1 twins a hand name keeps
    taken = {f.addr: m for m, (f, sc_) in ((by_addr[ad], v) for ad, v in result.items())}
    taken = {k: v.name for k, v in taken.items()}
    rows = []
    for m in moa:
        r = result.get(m.addr)
        how, lib, obj, pname, score, note = "?", "?", "?", "?", 0.0, ""
        if r:
            f, s = r
            lib, obj, pname = f.lib, f.obj, f.pname
            if pname == "-":
                note = "AC1 " + f.name
            score = s - EXACT if s >= EXACT else s
            how = "exact" if s >= EXACT else ("regs" if s >= 0.999 else "changed" if s > FLOOR else "order")
        elif fuzzy[m.addr] and fuzzy[m.addr][0][0] >= 0.8:
            (s1, f1), rest = fuzzy[m.addr][0], fuzzy[m.addr][1:]
            if not rest or s1 - rest[0][0] >= 0.05:
                lib, obj, score, how = f1.lib, f1.obj, s1, "fuzzy"
                if f1.addr in taken:
                    pname, note = "?", "a variant of %s (%s's AC1 twin)" % (label(f1), taken[f1.addr])
                else:
                    pname = f1.pname
                    note = "AC1 " + f1.name if pname == "-" else ""
                    ctx.twin[m.addr] = f1
        if m.bios and how in ("?", "fuzzy", "changed"):
            tbl, num = m.bios
            how, lib, obj, pname, score = "bios", "libapi", "-", BIOS.get(tbl, {}).get(num, "?"), 1.0
        if m.bios:
            note = ("BIOS %X:%02X " % m.bios + note).strip()
        if m.addr in KNOWN:
            lib, obj, pname, n = KNOWN[m.addr]
            note = (n + "; " + note if note else n) if n else note
            how = "known"
            ctx.twin.pop(m.addr, None)
            ctx.result.pop(m.addr, None)
            score = 0.0
            if pname in by_label and pname not in taken_labels:
                ctx.twin[m.addr] = by_label[pname]          # a hand name AC1 also has: its twin for the map
                score = similarity(ctx.ops_moa(m), ctx.ops_ac1(by_label[pname]))
        rows.append([m, how, lib, obj, pname, score, note])
    # a function nothing named takes its library from a hand range, or from its neighbours when both are in one
    for k, r in enumerate(rows):
        m = r[0]
        if r[4] == "?":
            for lo, hi, lib in RANGES:
                if lo <= m.addr < hi:
                    r[2], r[3] = lib, "?"
        if r[2] != "?":
            continue
        if r[2] != "?":
            continue
        prev = next((x for x in reversed(rows[:k]) if x[2] != "?" and x[0].unit == m.unit), None)
        nxt = next((x for x in rows[k + 1:] if x[2] != "?" and x[0].unit == m.unit), None)
        if prev and nxt and prev[2] == nxt[2]:
            r[2] = prev[2]
            if prev[3] == nxt[3]:
                r[3] = prev[3]
    return [tuple(r) for r in rows], ctx, fuzzy


HEADER = """# Psy-Q library functions in SLUS_010.30 and FDAT_206 (configs/USA/sdk_funcs.txt), named by tools/sdk_align.py
# from AC1's configs/USA/psyq_funcs.txt (Psy-Q 3.7, libsnd 3.5) and AC1's libpress (FDAT_201). docs/status/sdk.md
# has the summary. Columns: symbol  address  lib  obj  psyq-name  how  score  [# note]
#   psyq-name '-' = a static (the note names AC1's symbol for it), '?' = not identified.
#   how: exact   identical to the AC1 function with the relocated fields masked
#        regs    the same operations (opcodes, immediates, offsets, calls, data references) in another register
#                allocation or instruction order: the same source, recompiled
#        changed aligned by link order with an AC1 function it differs from (similarity above 0.6)
#        order   aligned only inside a gap between aligned pairs, on weaker similarity (0.4-0.6): a guess
#        fuzzy   no link-order twin: the most similar AC1 function anywhere, by a clear margin
#        bios    a BIOS call stub (li t2, table; jr t2; li t1, number), named from the BIOS table
#        known   named by hand from strings, BIOS calls, callers and link order (KNOWN in tools/sdk_align.py)
#        ?       not identified
#   score: operation similarity to the AC1 function it is paired with (1.00 = the same operations; 0 = none)
"""


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--ac1", default=os.path.join(os.path.dirname(ROOT), "Armored Core"))
    ap.add_argument("--map", help="write the AC1 -> MOA address pairs here")
    ap.add_argument("--report", action="store_true", help="list the functions not identified")
    ap.add_argument("--dump", help="write every function's three most similar AC1 functions here")
    ap.add_argument("--port", default=os.path.join(os.path.dirname(ROOT), "moa-enhanced"),
                    help="the PC port, whose psyq/ libraries' AC1 addresses --map maps first")
    ap.add_argument("--summary", action="store_true",
                    help="print the per-library table (Markdown) and the game-called functions still unnamed")
    ap.add_argument("--port-report", action="store_true",
                    help="list the port's translated library functions with their MOA twins and how they differ")
    a = ap.parse_args()

    moa, exe, f206 = load_moa(ROOT)
    ac1, press, ac1exe = load_ac1(a.ac1)
    rows, ctx, fuzzy = match(moa, ac1, press)

    out = os.path.join(ROOT, "configs", "USA", "psyq_funcs.txt")
    with open(out, "w", encoding="utf-8", newline="\n") as fh:
        fh.write(HEADER)
        for m, how, lib, obj, pname, score, note in rows:
            sym = m.name if m.unit == "main" else m.unit + ":" + m.name
            fh.write("%-22s 0x%08X %-8s %-10s %-24s %-7s %4.2f%s\n" % (sym, m.addr, lib, obj, pname, how, score,
                                                                     "  # " + note if note else ""))
    cnt = collections.Counter(r[1] for r in rows)
    print("MOA library functions: %d; %s" % (len(rows), ", ".join("%s %d" % kv for kv in cnt.most_common())))
    libs = collections.Counter(r[2] for r in rows)
    print("by library:", ", ".join("%s %d" % kv for kv in libs.most_common()))
    if a.report:
        for m, how, lib, obj, pname, score, note in rows:
            if how == "?":
                print("  ? %s 0x%08X size 0x%X" % (m.name, m.addr, m.size))
    if a.dump:
        with open(a.dump, "w", encoding="utf-8", newline="\n") as fh:
            for m, how, lib, obj, pname, score, note in rows:
                fh.write("%s %08X %4X %-9s %-24s %-7s %.2f | %s\n" % (
                    m.name, m.addr, m.size, obj, pname, how, score,
                    " ".join("%s(%s)%.2f" % (label(f), f.obj, s) for s, f in fuzzy.get(m.addr, []))))
    if a.map:
        write_map(a.map, rows, ctx, a.port)
    if a.port_report:
        port_report(rows, ctx, a.port)
    if a.summary:
        summary(rows)
    return 0


DEF = re.compile(r"^[A-Za-z_][\w \*]*?[ \*](\w+)\(([^;]*)$")


GAME_CALL = re.compile(r"\bfunc_8[0-9A-F]{7}\b")


def game_called(rows):
    """The library functions the game's C calls or takes the address of (src/**/*.c, INCLUDE_ASM lines left out)."""
    syms = {m.name for m, *_ in rows}
    out = set()
    for p in glob.glob(os.path.join(ROOT, "src", "**", "*.c"), recursive=True):
        for line in open(p, encoding="utf-8", errors="replace"):
            if "INCLUDE_ASM" not in line and "INCLUDE_RODATA" not in line:
                out.update(n for n in GAME_CALL.findall(line) if n in syms)
    return out


def summary(rows, out=sys.stdout):
    """The per-library table of docs/status/sdk.md (Markdown), then the game-called functions without a sure name."""
    called = game_called(rows)
    libs = collections.defaultdict(collections.Counter)
    scores = collections.defaultdict(list)
    for m, how, lib, obj, pname, score, note in rows:
        c = libs[lib]
        c["all"] += 1
        c[how] += 1
        c["called"] += m.name in called
        if pname == "?":
            c["unnamed"] += 1
        elif pname.endswith("?"):
            c["guess"] += 1
        if how == "changed":
            scores[lib].append(score)
    out.write("| lib | functions | game-called | exact | regs | changed (mean similarity) | order/fuzzy | bios | "
              "known | name a guess | unnamed |\n|---|---|---|---|---|---|---|---|---|---|---|\n")
    tot = collections.Counter()
    for lib in sorted(libs, key=lambda k: (k == "?", -libs[k]["all"])):
        c = libs[lib]
        tot.update(c)
        mean = " (%.2f)" % (sum(scores[lib]) / len(scores[lib])) if scores[lib] else ""
        out.write("| %s | %d | %d | %d | %d | %d%s | %d | %d | %d | %d | %d |\n" % (
            lib, c["all"], c["called"], c["exact"], c["regs"], c["changed"], mean, c["order"] + c["fuzzy"],
            c["bios"], c["known"], c["guess"], c["unnamed"]))
    c = tot
    out.write("| total | %d | %d | %d | %d | %d | %d | %d | %d | %d | %d |\n" % (
        c["all"], c["called"], c["exact"], c["regs"], c["changed"], c["order"] + c["fuzzy"], c["bios"], c["known"],
        c["guess"], c["unnamed"]))
    out.write("\ngame-called without a sure name (%d game-called in all):\n" % len(called))
    for m, how, lib, obj, pname, score, note in rows:
        if m.name in called and (pname in ("?", "-") or pname.endswith("?") or how in ("order", "fuzzy")):
            out.write("  %s %s %s %s %s\n" % (m.name, lib, pname, how, note))


def difference(m, a, ctx):
    """What separates MOA's m from AC1's a, by kind of operation (the symmetric difference of their operation
    multisets): mem (load/store offsets through a pointer: struct layout), const (immediates, shifts, GTE ops),
    call (callees by name), ref (globals, through the data map), flow (branches, jumps, register operations:
    mostly the compiler). Returns (verdict, Counter): same (only flow differs), layout (offsets, little else),
    logic (calls, globals or constants differ)."""
    d = (ctx.ops_moa(m) - ctx.ops_ac1(a)) + (ctx.ops_ac1(a) - ctx.ops_moa(m))
    kinds = collections.Counter()
    for o, n in d.items():
        if o[0] == "i" and (o[1] in LOADS or o[1] in STORES):
            kinds["mem"] += n
        elif o[0] in ("i", "lui", "c2", "c2m", "c2ls") or o[0] == "r" and len(o) == 3:
            kinds["const"] += n
        elif o[0] in ("call", "tail"):
            kinds["call"] += n
        elif o[0] in ("ref", "rel"):
            kinds["ref"] += n
        else:
            kinds["flow"] += n
    if not (kinds["mem"] or kinds["const"] or kinds["call"] or kinds["ref"]):
        return "same", kinds
    if not kinds["call"] and kinds["ref"] <= 1 and kinds["const"] <= 2:
        return "layout", kinds
    return "logic", kinds


def port_report(rows, ctx, port, out=sys.stdout):
    """For each function the port translated from AC1's libraries (psyq/libsnd.c, libspu.c, libgte.c,
    libpress_vlc.c): its MOA twin and how far MOA's version is from AC1's. Returns {file: Counter(how)}."""
    by_twin = {}
    for m, how, lib, obj, pname, score, note in rows:
        a = ctx.twin_of(m.addr)
        if a is not None:
            by_twin.setdefault(a.addr, (m, how, score))
    ac1 = {}
    for f in ctx.ac1_by_addr.values():
        ac1.setdefault(label(f), f)
        ac1.setdefault(f.name, f)
        ac1.setdefault("func_%08X" % f.addr, f)
        ac1.setdefault("func_%08X" % (f.addr + 4), f)    # libpress_vlc.c's DecDCTvlcSize is past its size word
    summary = {}
    for fn in ("libsnd.c", "libspu.c", "libgte.c", "libpress_vlc.c"):
        p = os.path.join(port, "psyq", fn)
        if not os.path.exists(p):
            continue
        names = []
        for line in open(p, encoding="utf-8", errors="replace"):
            mm = DEF.match(line)
            if mm and not line.startswith(("static inline", "typedef")) and mm.group(1) not in names:
                names.append(mm.group(1))
        cnt = collections.Counter()
        out.write("\n%s\n" % fn)
        for n in names:
            a = ac1.get(n)
            if a is None:
                continue                         # a helper of the port's own
            m = by_twin.get(a.addr)
            if m is None:
                cnt["no MOA twin"] += 1
                out.write("  %-28s AC1 0x%08X  MOA -          (no twin found)\n" % (n, a.addr))
                continue
            how = m[1]
            verdict, kinds = ("same", {}) if how == "exact" else difference(m[0], a, ctx)
            cnt[verdict] += 1
            out.write("  %-28s AC1 0x%08X  MOA 0x%08X %-7s %.2f  %-6s %s\n" % (
                n, a.addr, m[0].addr, how, m[2], verdict,
                " ".join("%s%d" % kv for kv in sorted(kinds.items()) if kv[1])))
        summary[fn] = cnt
        out.write("  = %s\n" % ", ".join("%s %d" % kv for kv in cnt.most_common()))
    return summary


PAIR_WEIGHT = {"exact": 4, "regs": 3, "changed": 1, "order": 0.5, "known": 0.5, "fuzzy": 1}


def address_pairs(rows, ctx):
    """AC1 -> MOA pairs: ({AC1 data address: (MOA address, votes, total votes, [AC1 functions])},
    {AC1 function address: (MOA address, how)}). Data pairs come from the relocations of every aligned pair
    (exact twins line up one to one; other pairs through reloc_pairs), weighted by how sure the pairing is;
    the MOA address with the most weight wins."""
    votes = collections.defaultdict(collections.Counter)
    users = collections.defaultdict(set)
    code = {}
    for m, how, lib, obj, pname, score, note in rows:
        a = ctx.twin_of(m.addr)
        if not a or how not in PAIR_WEIGHT:
            continue
        code[a.addr] = (m.addr, how)
        w = PAIR_WEIGHT[how] * (1 if how != "changed" or score >= 0.85 else 0.5)
        for va, vm, k in reloc_pairs(m, a):
            if k == "data":
                votes[va][vm] += w
                users[va].add(label(a))
    # residue: per aligned pair, the AC1 targets still unmapped and the MOA targets nothing claims, by access width;
    # one of each in a width pairs up (vmNoiseOn's one `lw` of libsnd's SPU pointer, where the bodies differ too
    # much for the instruction alignment)
    best = {va: c.most_common(1)[0][0] for va, c in votes.items()}
    claimed = set(best.values())
    width = {0x23: "w", 0x2B: "w", 0x21: "h", 0x25: "h", 0x29: "h", 0x20: "b", 0x24: "b", 0x28: "b", 0x09: "a",
             0x0D: "a"}
    for m, how, lib, obj, pname, score, note in rows:
        a = ctx.twin_of(m.addr)
        if not a or how not in PAIR_WEIGHT:
            continue
        ua, um = collections.defaultdict(set), collections.defaultdict(set)
        for i, k, v in a.rel:
            if k == "data" and v not in best:
                ua[width.get(a.words[i] >> 26, "?")].add(v)
        for i, k, v in m.rel:
            if k == "data" and v not in claimed:
                um[width.get(m.words[i] >> 26, "?")].add(v)
        for g in ua:
            if len(ua[g]) == 1 and len(um.get(g, ())) == 1:
                va, vm = next(iter(ua[g])), next(iter(um[g]))
                votes[va][vm] += 0.5
                users[va].add(label(a) + "*")
    data = {}
    for va, c in votes.items():
        vm, n = c.most_common(1)[0]
        data[va] = (vm, n, sum(c.values()), sorted(users[va]))
    return data, code


PORT_FILES = ["libsnd.c", "libspu.c", "libgte.c", "etc.c", "libc.c", "libpress_vlc.c"]
ADDR = re.compile(r"0x(80[0-9A-Fa-f]{6})u?\b")


def port_refs(port):
    """{AC1 address: (file, line text)} for every 0x80xxxxxx constant in the port's translated libraries."""
    out = {}
    for fn in PORT_FILES:
        p = os.path.join(port, "psyq", fn)
        if not os.path.exists(p):
            continue
        for line in open(p, encoding="utf-8", errors="replace"):
            for m in ADDR.finditer(line):
                v = int(m.group(1), 16)
                if v in (0x80000000,) or v & 3 and v & 1:
                    continue
                out.setdefault(v, (fn, line.strip()))
    return out


def ref_name(text):
    m = re.match(r"#define\s+(\w+)", text)
    if m:
        return m.group(1)
    m = re.search(r"/\*\s*(.*?)\s*(\*/|$)", text)
    return (m.group(1) if m else text)[:70]


def write_map(path, rows, ctx, port):
    data, code = address_pairs(rows, ctx)
    moa_by_ac1_func = {}
    ac1_funcs = sorted(ctx.ac1_by_addr.values(), key=lambda f: f.addr)
    keys = sorted(data)
    lines, unmapped = [], []
    refs = port_refs(port) if port else {}
    for v in sorted(refs):
        fn, text = refs[v]
        name = ref_name(text)
        if v in code:
            vm, how = code[v]
            f = ctx.ac1_by_addr[v]
            lines.append("0x%08X 0x%08X %s (%s; code: %s, %s)" % (v, vm, name, fn, label(f), how))
            continue
        if v in data:
            vm, n, tot, users = data[v]
            sure = "" if n == tot else "  [%g of %g votes]" % (n, tot)
            lines.append("0x%08X 0x%08X %s (%s; reloc in %s)%s" % (v, vm, name, fn, ",".join(users[:3]), sure))
            continue
        # inside a function (an alternate entry or a label): the same offset into its MOA twin
        k = bisect.bisect_right([f.addr for f in ac1_funcs], v) - 1
        if k >= 0 and ac1_funcs[k].addr < v < ac1_funcs[k].addr + ac1_funcs[k].size and ac1_funcs[k].addr in code:
            f = ac1_funcs[k]
            vm, how = code[f.addr]
            exact = how == "exact"
            lines.append("0x%08X 0x%08X %s (%s; +0x%X into %s, %s)%s" % (
                v, vm + v - f.addr, name, fn, v - f.addr, label(f), how, "" if exact else "  [CHECK: bodies differ]"))
            continue
        # a member of a mapped object: the same offset from the nearest mapped address below
        # only where the mapped addresses on both sides move by the same delta (the object kept its layout)
        k = bisect.bisect_right(keys, v) - 1
        if 0 <= k < len(keys) - 1 and v - keys[k] < 0x400:
            b, nxt = keys[k], keys[k + 1]
            if data[nxt][0] - nxt == data[b][0] - b:
                lines.append("0x%08X 0x%08X %s (%s; +0x%X from 0x%08X, as 0x%08X)" % (
                    v, data[b][0] + v - b, name, fn, v - b, b, nxt))
                continue
        if fn == "etc.c" and not 0x80030000 <= v < 0x80040000:
            lines.append("0x%08X -          %s (%s)  [game data, not library state: map it from the decomp's "
                         "symbols]" % (v, name, fn))
            continue
        unmapped.append(v)
        hint = ""
        if 0 <= k < len(keys):
            hint = ": nearest mapped below 0x%08X -> 0x%08X (+0x%X)" % (keys[k], data[keys[k]][0], v - keys[k])
        lines.append("0x%08X ?          %s (%s)  [UNMAPPED%s]" % (v, name, fn, hint))
    with open(path, "w", encoding="utf-8", newline="\n") as fh:
        fh.write(MAP_HEADER)
        if refs:
            fh.write("\n# ---- the addresses the port's translated libraries use (%s) ----\n" % ", ".join(PORT_FILES))
            for l in lines:
                fh.write(l + "\n")
        fh.write("\n# ---- every data pair the aligned functions' relocations give ----\n")
        for v in keys:
            vm, n, tot, users = data[v]
            fh.write("0x%08X 0x%08X data (%s)%s\n" % (v, vm, ",".join(users[:4]),
                                                    "" if n == tot else "  [%g of %g votes]" % (n, tot)))
        fh.write("\n# ---- every aligned function ----\n")
        for v in sorted(code):
            vm, how = code[v]
            fh.write("0x%08X 0x%08X %s (%s)\n" % (v, vm, label(ctx.ac1_by_addr[v]), how))
    print("map: %d port references (%d unmapped), %d data pairs, %d function pairs -> %s" % (
        len(refs), len(unmapped), len(data), len(code), path))
    return unmapped


MAP_HEADER = """# AC1 -> MOA addresses for the Psy-Q library code and state, written by tools/sdk_align.py --map.
# Columns: AC1 address, MOA address, name and where it comes from:
#   reloc in F    both games' twin functions F load or store it at the same relocation (votes: exact twins 4,
#                 register-only twins 3, changed twins 1 or 0.5; a split vote is shown)
#   code          the function's own address (its MOA twin, with how sure the pairing is)
#   +0xN into F   a label inside function F (the same offset in MOA's F; CHECK when the bodies differ)
#   +0xN from A   a member of an object whose base A is mapped (CHECK when the objects around it moved apart)
#   UNMAPPED      nothing in the aligned functions reaches it: map it by hand (see docs/status/sdk.md)
"""


if __name__ == "__main__":
    sys.exit(main())
