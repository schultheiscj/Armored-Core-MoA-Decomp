#!/usr/bin/env python3
"""Port matched C to its twins inside MOA: the same body in other units, still INCLUDE_ASM there.

    venv/Scripts/python.exe tools/mtwins.py SRC_UNIT [FUNC ...] [--to UNIT ...] [--dry]

The five battle programs (fdat207-211) carry one engine and the overlays share code, so a body matched
once usually exists in several units. Functions are compared on their objects (tools/xport.py: objdump
-dr, relocated operands masked, branches function-relative), so the source side may be C and the target
asm. The aligned relocations map every symbol the C names to the twin's address (tools/portlib.py names
it, adding a c_syms entry where needed); the declarations come from the source unit's header (and
include/main.h) renamed, and the source header's AC1 type includes come along. Each target unit is built
and only ports that keep its SHA-1 stay. With no FUNC, every C function of SRC_UNIT is tried.
"""
import argparse
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import cstmt  # noqa: E402
import portlib  # noqa: E402
import xport  # noqa: E402

ADDRNAME = re.compile(r"\b(?:func|D|jtbl)_[0-9A-F]{8}\w*")


def c_body(unit, func):
    """The definition of func in src/<unit>/<unit>.c with the comment directly above it."""
    s = portlib.open(os.path.join(ROOT, "src", unit, unit + ".c"), encoding="utf-8").read()
    m = re.search(r"^(?![ \t/*])[^\n;{}#()=]*\b%s\([^;{]*\)(?:\n[ \t]+[^;{}()\n]*;)*\s*\{" % re.escape(func), s, re.M)
    if not m:
        return None
    i, depth = m.end(), 1
    while depth:
        depth += {"{": 1, "}": -1}.get(s[i], 0)
        i += 1
    start = m.start()
    k = s.rfind("/*", 0, start)
    if k != -1 and s[k:start].rstrip().endswith("*/") and s[k:start].count("*/") == 1 and "}" not in s[k:start] \
            and s[k:start].count("\n") <= 3:
        start = k
    # #define lines placed right before it (a ported AC1 body's macros) and their #undefs after
    pre = re.search(r"((?:#define [^\n]*\n)+)$", s[:start])
    if pre:
        start = pre.start()
        post = re.match(r"\s*((?:#undef [^\n]*\n)+)", s[i:])
        if post:
            i += post.end()
    # a JTBL_PAD() after it pads the jump tables it owns (make_port also offers the port without it)
    pad = re.match(r"\s*\nJTBL_PAD\(\);[ \t]*(?=\n)", s[i:])
    if pad:
        i += pad.end()
    return s[start:i]


def decl_map(unit):
    d = {}
    # only src/main/main.c includes main.h: another unit's declarations of exe symbols are in its own header
    hs = [os.path.join(ROOT, "include", unit + ".h")]
    if unit == "main":
        hs.append(os.path.join(ROOT, "include", "main.h"))
    for h in hs:
        for kind, st in cstmt.statements(portlib.open(h, encoding="utf-8").read()):
            if kind != "decl":
                continue
            names = cstmt.declared_names(st)
            if len(names) == 1 and names[0] not in d:
                d[names[0]] = re.sub(r"\s+", " ", cstmt._strip(st)).strip()
    return d


def type_defs(unit):
    """typedef name -> definition text, for the types the unit's own header defines (not the AC1 ones)."""
    d = {}
    for kind, st in cstmt.statements(portlib.open(os.path.join(ROOT, "include", unit + ".h"), encoding="utf-8").read()):
        if kind != "type":
            continue
        core = cstmt._strip(st)
        m = re.search(r"\}\s*(\w+)\s*;\s*$", core) or re.match(r"typedef\s+.*?\b(\w+)\s*;\s*$", core, re.S)
        if m:
            # the text from `typedef` on, field comments kept (a comment above it stays the target's own)
            t = re.search(r"^typedef\b", st, re.M)
            d[m.group(1)] = (st[t.start():] if t else core).strip() + "\n"
    return d


def needed_types(texts, defs):
    """Definitions (dependencies first) of the unit-defined types the declaration texts use."""
    out, seen = [], set()

    def visit(name):
        if name in seen or name not in defs:
            return
        seen.add(name)
        for ident in re.findall(r"\b\w+\b", defs[name]):
            if ident != name:
                visit(ident)
        out.append((name, defs[name]))
    for t in texts:
        for ident in re.findall(r"\b\w+\b", t):
            visit(ident)
    return out


def type_includes(unit):
    h = portlib.open(os.path.join(ROOT, "include", unit + ".h"), encoding="utf-8").read()
    return re.findall(r'#include "ac1/(\w+)\.h"', h)


def make_port(src, fname, ssyms, dst, dname, dsyms, decls, types, tdefs):
    body = c_body(src, fname)
    if body is None:
        return None, "no C body"
    mapping = {fname: dname}
    csyms = {}
    targets = {}
    for es, ed in zip(ssyms, dsyms):
        sa, adda = es[0], es[1]
        sb, addb = ed[0], ed[1]
        if sa.startswith(".") or sb.startswith("."):
            continue
        # a %hi can serve several %lo offsets (CSE shares the lui): map through LO16 and jumps only
        if "HI16" in (es[2:3] + ed[2:3]):
            continue
        a_src = portlib.addr_of(src, sa)
        base = portlib.addr_of(dst, sb)
        if base is None:
            return None, "no address for %s" % sb
        t = base + addb - adda
        if targets.setdefault(sa, t) != t:
            return None, "%s maps to two addresses" % sa
        if sa == fname:
            continue
        # a symbol of the exe keeps its name in every unit
        if a_src is not None and portlib.EXE_LO <= a_src < portlib.EXE_HI and a_src == t:
            mapping[sa] = sa
            continue
        name, entry = portlib.name_for(dst, t, sb.startswith("func_") and adda == 0 and addb == 0, like=sa)
        mapping[sa] = name
        if entry:
            csyms[name] = entry
    new = portlib.rename(body, mapping)
    left = set(ADDRNAME.findall(portlib.strip_comments(new))) - set(mapping.values())
    if left:
        return None, "unmapped " + ",".join(sorted(left)[:3])
    out_decls = []
    for sa, n in mapping.items():
        if sa in decls:
            d = portlib.rename(decls[sa], mapping)
            if set(ADDRNAME.findall(d)) - set(mapping.values()):
                return None, "declaration of %s names other symbols" % sa
            out_decls.append((dst, n, d))
    p = portlib.Port(dst, dname, new, out_decls, csyms, types=None)
    p.type_list = types
    p.type_defs = needed_types([d for _, _, d in out_decls] + [new], tdefs)
    nopad = re.sub(r"\s*\nJTBL_PAD\(\);[ \t]*$", "", new.rstrip())
    if nopad != new.rstrip():
        alt = portlib.Port(dst, dname, nopad, out_decls, csyms, types=None)
        alt.type_list, alt.type_defs = p.type_list, p.type_defs
        p.alt = alt
    return p, None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src")
    ap.add_argument("funcs", nargs="*")
    ap.add_argument("--to", nargs="*", default=None)
    ap.add_argument("--dry", action="store_true")
    ap.add_argument("--sync-types", action="store_true",
                    help="replace a target header's older copy of a typedef the port uses with the source's")
    ap.add_argument("--keep-types", nargs="*", default=[], metavar="TYPE",
                    help="with --sync-types: typedefs that differ per unit (MRender), left as the target has them")
    ap.add_argument("--no-ac1", action="store_true",
                    help="don't add the source header's include/ac1/*.h includes to the targets (shared hand types)")
    ap.add_argument("--no-src-build", action="store_true",
                    help="read SRC_UNIT's existing objects (another session owns it: don't build it)")
    a = ap.parse_args()
    targets = a.to or [u for u in portlib.UNITS if u != a.src]
    ok, out = (True, "") if a.no_src_build else portlib.build_ok(a.src)
    if not ok:
        sys.exit("%s does not build OK:\n%s" % (a.src, out[-800:]))
    left_src = xport.asm_left(a.src)
    sfuncs = {n: v for n, v in xport.moa_funcs(a.src).items()
              if n not in left_src and (not a.funcs or n in a.funcs)}
    by = {}
    for n, (norm, syms, cnt) in sfuncs.items():
        if cnt > 2:   # empty bodies are splat's own C everywhere
            by.setdefault(norm, (n, syms))
    decls = decl_map(a.src)
    types = [] if a.no_ac1 else type_includes(a.src)
    tdefs = type_defs(a.src)
    total = 0
    for dst in targets:
        ok, out = portlib.build_ok(dst)
        if not ok:
            print("%s does not build OK now; skipped" % dst)
            continue
        portlib._symcache.pop(dst, None)
        left = xport.asm_left(dst)
        ports, skipped = [], []
        for dname, (norm, dsyms, cnt) in sorted(xport.moa_funcs(dst).items()):
            if dname not in left or norm not in by:
                continue
            fname, ssyms = by[norm]
            p, why = make_port(a.src, fname, ssyms, dst, dname, dsyms, decls, types, tdefs)
            if p:
                for q in (p, getattr(p, "alt", None)):
                    if q is not None:
                        q.sync_types, q.keep_types = a.sync_types, set(a.keep_types)
                ports.append(p)
            else:
                skipped.append((dname, fname, why))
        for d, f, why in skipped[:8]:
            print("  skip %s %s (from %s): %s" % (dst, d, f, why))
        if not ports:
            continue
        if a.dry:
            print("%s: %d ports" % (dst, len(ports)))
            continue
        kept = portlib.batch(dst, ports)
        print("%s: ported %d of %d" % (dst, len(kept), len(ports)))
        total += len(kept)
    print("total %d" % total)


if __name__ == "__main__":
    main()
