"""Shared machinery for porting C bodies into MOA units (tools/xport.py port, tools/mtwins.py).

A port is: the body text (already renamed to MOA names), the declarations it needs (name -> text),
the c_syms entries it needs (name -> `name = ...;`), and the AC1 type header it needs (or None).
apply() writes them into src/<unit>/<unit>.c (replacing the INCLUDE_ASM line), include/<unit>.h (or
include/main.h for the exe's symbols), configs/USA/c_syms.<unit>.txt. batch() applies a list of ports,
builds the unit, and keeps the largest subsets that keep the unit's SHA-1 (bisecting on failure).
"""
import os
import re
import subprocess
import sys

import builtins
import time


def open(path, *args, **kw):  # noqa: A001
    """builtins.open, retried: on Windows a file another session's build (or a scanner) holds fails for a moment
    with EINVAL or EACCES."""
    for i in range(40):
        try:
            return builtins.open(path, *args, **kw)
        except OSError as e:
            if e.errno not in (13, 22) or i == 39:
                raise
            time.sleep(0.25)


ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import build_ac  # noqa: E402

EXE_LO, EXE_HI = 0x80011000, 0x80050DD8   # exe image plus .bss
ADDR_NAME = re.compile(r"^(?:func|D|jtbl)_([0-9A-F]{8})$")


def units():
    out = {}
    for line in open(os.path.join(ROOT, "configs", "USA", "units.txt")):
        f = line.split()
        if f and not f[0].startswith("#"):
            size = os.path.getsize(os.path.join(ROOT, f[1]))
            vram = int(f[2], 16)
            if f[0] == "main":
                vram, size = 0x80011000, size - 0x800
            out[f[0]] = (vram, size)
    return out


UNITS = units()
_symcache = {}


def symtab(unit):
    """(name -> addr, addr -> [names]) of the unit's linked ELF (its own labels and the auto symbols)."""
    if unit not in _symcache:
        syms, _ = build_ac.elf_symbols(os.path.join(ROOT, build_ac.BUILD, unit + ".elf"))
        n2a, a2n = {}, {}
        for name, value, shndx, glob in syms:
            if not glob or shndx == 0 or "." in name:   # splat's `func_X.NON_MATCHING` markers too
                continue
            n2a[name] = value
            a2n.setdefault(value, []).append(name)
        _symcache[unit] = (n2a, a2n)
    return _symcache[unit]


def addr_of(unit, name):
    m = ADDR_NAME.match(name)
    if m:
        return int(m.group(1), 16)
    return symtab(unit)[0].get(name)


def in_unit(unit, addr):
    vram, size = UNITS[unit]
    return vram <= addr < vram + size


def header_for(unit, addr):
    """The header that declares a symbol at addr as seen from unit. Always the unit's own: a ported
    declaration may use the AC1 types that only the unit's header includes (include/main.h is shared)."""
    return unit


SUFFIXED = re.compile(r"^(?:func|D|jtbl)_[0-9A-F]{8}(_\w+)$")


def name_for(unit, addr, func, like=None):
    """MOA's name for addr in unit's view, and a c_syms entry when it needs one (else None).

    like is the source's name for the symbol: a suffixed alias there (`D_XXXXXXXX_s`, a second view of the
    same address with its own type) maps to the target's alias with the same suffix, made if missing.
    Otherwise the plain `D_XXXXXXXX` name wins over an alias at the same address."""
    n2a, a2n = symtab(unit)
    names = a2n.get(addr, [])
    want = "func_" if func else "D_"
    sm = SUFFIXED.match(like or "")
    if sm:
        name = "%s%08X%s" % (want, addr, sm.group(1))
        if name in names:
            return name, None
    else:
        exact = "%s%08X" % (want, addr)
        if exact in names:
            return exact, None
        for n in names:
            if n.startswith(want):
                return n, None
        for n in names:
            if ADDR_NAME.match(n):
                return n, None
        name = exact
    if in_unit(unit, addr):
        # label-relative, so the unit stays shiftable (tools/shift_test.py)
        best = None
        for n, a in n2a.items():
            if a <= addr and in_unit(unit, a) and ADDR_NAME.match(n) and (best is None or a > best[1]):
                best = (n, a)
        if best is None:
            return name, "%s = 0x%08X;" % (name, addr)
        return name, "%s = %s + 0x%X;" % (name, best[0], addr - best[1])
    return name, "%s = 0x%08X;" % (name, addr)


def strip_comments(s):
    s = re.sub(r"/\*.*?\*/", " ", s, flags=re.S)
    return re.sub(r"//[^\n]*", " ", s)


def declared(text, name):
    return re.search(r"\b%s\b" % re.escape(name), strip_comments(text)) is not None


def rename(text, mapping):
    if not mapping:
        return text
    pat = re.compile(r"\b(%s)\b" % "|".join(re.escape(k) for k in sorted(mapping, key=len, reverse=True)))
    return pat.sub(lambda m: mapping[m.group(1)], text)


class Port:
    def __init__(self, unit, func, body, decls, csyms, types=None, note=""):
        self.unit, self.func, self.body = unit, func, body
        self.decls = decls      # [(header unit, name, text)]
        self.csyms = csyms      # {name: entry}
        self.types = types      # AC1 header name ("fdat202") or None
        self.note = note


def paths(unit):
    """The files a port into unit may write (and snapshot()/restore() cover). Only the unit's own: a snapshot
    of a shared header restored after a failed batch would undo another session's edits."""
    return {"c": os.path.join(ROOT, "src", unit, unit + ".c"),
            "h": os.path.join(ROOT, "include", unit + ".h"),
            "csyms": os.path.join(ROOT, "configs", "USA", "c_syms.%s.txt" % unit)}


def snapshot(unit):
    snap = {}
    for k, p in paths(unit).items():
        snap[p] = open(p, encoding="utf-8").read() if os.path.exists(p) else None
    return snap


def restore(snap):
    for p, t in snap.items():
        if t is None:
            if os.path.exists(p):
                os.remove(p)
        else:
            open(p, "w", encoding="utf-8", newline="\n").write(t)


def _insert_decl(path, text):
    h = open(path, encoding="utf-8").read()
    marker = "/* @decls (tools/portlib.py) */\n"
    if marker not in h:
        k = h.rindex("#endif")
        h = h[:k] + marker + "\n" + h[k:]
    k = h.rindex("#endif")
    h = h[:k].rstrip("\n") + "\n" + text.rstrip() + "\n\n" + h[k:]
    open(path, "w", encoding="utf-8", newline="\n").write(h)


def _insert_types(path, ac1):
    h = open(path, encoding="utf-8").read()
    line = '#include "ac1/%s.h"' % ac1
    if line in h:
        return
    k = h.index('#include "common.h"\n') + len('#include "common.h"\n')
    if '#include "main.h"\n' in h:
        k = h.index('#include "main.h"\n') + len('#include "main.h"\n')
    h = h[:k] + line + "  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */\n" + h[k:]
    open(path, "w", encoding="utf-8", newline="\n").write(h)


def definition_proto(src, name):
    """`header;` of an ANSI definition of name in the C text, or None (K&R and absent definitions)."""
    m = re.search(r"^(?![ \t/*#])([^\n;{}#=]*\b%s\([^;{]*\))\s*\{" % re.escape(name), src, re.M)
    if not m:
        return None
    return re.sub(r"\s+", " ", m.group(1)).strip() + ";"


def apply(port):
    p = paths(port.unit)
    src = open(p["c"], encoding="utf-8").read()
    stub = 'INCLUDE_ASM("asm/USA/%s/nonmatchings/%s", %s);' % (port.unit, port.unit, port.func)
    if stub not in src:
        return False
    src = src.replace(stub, port.body.strip(), 1)
    open(p["c"], "w", encoding="utf-8", newline="\n").write(src)
    # a one-line declaration of the function itself (an earlier port's guess) gives way to the definition's
    own = definition_proto(port.body, port.func)
    if own:
        h = open(p["h"], encoding="utf-8").read()
        h2 = re.sub(r"^[^\n;{}#]*\b%s\([^;{}\n]*\);[ \t]*$" % re.escape(port.func), lambda m: own, h, count=1, flags=re.M)
        if h2 != h:
            open(p["h"], "w", encoding="utf-8", newline="\n").write(h2)
    for t in getattr(port, "type_list", None) or ([port.types] if port.types else []):
        _insert_types(p["h"], t)
    for name, text in getattr(port, "type_defs", []):
        h = open(p["h"], encoding="utf-8").read()
        if not re.search(r"\}\s*%s\s*;" % re.escape(name), strip_comments(h)):
            marker = "/* @data */" if "/* @data */" in h else ("/* @decls (tools/portlib.py) */" if "/* @decls" in h else "#endif")
            k = h.index(marker) if marker != "#endif" else h.rindex("#endif")
            h = h[:k] + text.rstrip() + "\n\n" + h[k:]
            open(p["h"], "w", encoding="utf-8", newline="\n").write(h)
        elif getattr(port, "sync_types", False) and name not in getattr(port, "keep_types", ()):
            # the target's older copy of the typedef gives way to the source's (mtwins --sync-types)
            m = re.search(r"typedef\s+(struct|union)\s+%s\s*\{.*?\}\s*%s\s*;" % (re.escape(name), re.escape(name)), h, re.S)
            if m and re.sub(r"\s+", " ", m.group(0)) != re.sub(r"\s+", " ", text.strip()):
                h = h[:m.start()] + text.strip() + h[m.end():]
                open(p["h"], "w", encoding="utf-8", newline="\n").write(h)
    for hunit, name, text in port.decls:
        hp = p["h"]  # header_for() always names the unit itself
        if not declared(open(hp, encoding="utf-8").read(), name):
            own = definition_proto(src, name)   # a function the unit already defines: its own signature
            _insert_decl(hp, own or text)
    if port.csyms:
        have = open(p["csyms"], encoding="utf-8").read() if os.path.exists(p["csyms"]) else ""
        names = set(re.findall(r"^\s*(\w+)\s*=", have, re.M))
        add = [e for n, e in sorted(port.csyms.items()) if n not in names]
        if add:
            open(p["csyms"], "a", encoding="utf-8", newline="\n").write("".join(e + "\n" for e in add))
    return True


def build_ok(unit):
    r = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "build_ac.py"), "--units", unit],
                       cwd=ROOT, capture_output=True, text=True)
    return r.returncode == 0 and ": OK" in r.stdout, r.stdout + r.stderr


def batch(unit, ports, log=print):
    """Apply ports to unit, keeping only those that leave the unit byte-identical. Returns the kept ports."""
    kept = []

    def attempt(group):
        snap = snapshot(unit)
        applied = [pt for pt in group if apply(pt)]
        if not applied:
            restore(snap)
            return
        ok, out = build_ok(unit)
        if ok:
            kept.extend(applied)
            return
        restore(snap)
        if len(applied) == 1:
            alt = getattr(applied[0], "alt", None)
            if alt is not None:   # a second form of the same port (mtwins: without the trailing JTBL_PAD)
                attempt([alt])
                return
            err = [l for l in out.splitlines() if "rror" in l or "MISMATCH" in l or "undefined reference" in l or "conflicting" in l or "redefinition" in l]
            log("  rejected %s %s%s" % (unit, applied[0].func, (": " + err[0][:160]) if err else ""))
            return
        half = len(applied) // 2
        attempt(applied[:half])
        attempt(applied[half:])
    attempt(list(ports))
    if len(kept) != len(ports):
        build_ok(unit)   # a restore after a rejected port leaves the unit unbuilt: later lookups need its objects
    return kept
