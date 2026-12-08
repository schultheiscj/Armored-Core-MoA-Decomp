#!/usr/bin/env python3
"""Assemble a bootable Armored Core: Master of Arena (USA) disc image from the decomp's rebuilt binaries.

    venv/Scripts/python.exe tools/make_disc.py [--disc 1|2] [--out OUTDIR] [--no-compare]

Run tools/build_ac.py first (80 OK). The disc's layout comes from rom/discN/moa_dN.xml (dumpsxiso's, its sources
under dumps/discN/); the executable (SLUS_010.30 on disc 1, SLUS_010.81 on disc 2: the same bytes) and
GG/COM/FDAT.T are replaced by the build's: build/USA/out/SLUS_010.30 and FDAT.T reassembled from
build/USA/out/FDAT_NNN.BIN (the inverse of tools/acdisc.py; entries the build has no unit for, data and empty ones,
are copied from the original). mkpsxiso writes OUTDIR/moa_rebuilt_dN.bin/.cue (default build/USA/disc, inside the
git-ignored build/: the image is game data and never goes in git); the new image is dumped again and every file
compared with the original dump, and its sectors with rom/discN/moa_dN.bin (raw XA/STR files and the licence differ
only in EDC/ECC bytes, which the originals zero). Prints `RESULT: OK` and exits 0 only if every check passes; load
the .cue in an emulator with your own BIOS. (Adapted from AC1's tools/make_disc.py.)
"""
import argparse
import hashlib
import os
import re
import shutil
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SECTOR = 0x800
EXE = {1: "SLUS_010.30", 2: "SLUS_010.81"}
IMG_ATTR = re.compile(r'image_name="[^"]*" cue_sheet="[^"]*"')


def sha1(path):
    h = hashlib.sha1()
    with open(path, "rb") as f:
        for b in iter(lambda: f.read(1 << 20), b""):
            h.update(b)
    return h.hexdigest()


def raw_equal(p, q):
    """Files dumped as 2336-byte raw sectors: compare subheader and user data, not EDC/ECC."""
    if os.path.getsize(p) != os.path.getsize(q) or os.path.getsize(p) % 2336:
        return False
    with open(p, "rb") as f, open(q, "rb") as g:
        while True:
            x, y = f.read(2336), g.read(2336)
            if not x:
                return True
            end = 2332 if y[2] & 0x20 else 2056
            if x[:end] != y[:end]:
                return False


def rebuild_fdat(orig_path, out_dir, dst):
    """FDAT.T: u16 count, u16 sector[count+1], header padded to sector[0] sectors, then the entries, each a whole
    number of 0x800 sectors. Built entries replace the original's."""
    orig = open(orig_path, "rb").read()
    count = struct.unpack_from("<H", orig, 0)[0]
    sectors = struct.unpack_from("<%dH" % (count + 1), orig, 2)
    blobs, built, copied, empty = [], [], [], []
    for i in range(count):
        a, b = sectors[i] * SECTOR, sectors[i + 1] * SECTOR
        p = os.path.join(out_dir, "FDAT_%03d.BIN" % i)
        if a == b:
            empty.append(i)
            blobs.append(b"")
        elif os.path.exists(p):
            blob = open(p, "rb").read()
            blob += b"\0" * (-len(blob) % SECTOR)
            built.append(i)
            blobs.append(blob)
        else:
            copied.append(i)
            blobs.append(orig[a:b])
    hdr_size = sectors[0] * SECTOR
    table = [sectors[0]]
    for blob in blobs:
        table.append(table[-1] + len(blob) // SECTOR)
    hdr = struct.pack("<H%dH" % (count + 1), count, *table)
    hdr += orig[len(hdr):hdr_size]
    tail = orig[sectors[count] * SECTOR:]
    data = hdr + b"".join(blobs) + tail
    with open(dst, "wb") as f:
        f.write(data)
    return dict(count=count, built=built, copied=copied, empty=empty, same=data == orig, size=len(data))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--disc", type=int, choices=(1, 2), default=1)
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "USA", "disc"))
    ap.add_argument("--no-compare", action="store_true", help="skip the dump-and-compare and sector checks")
    a = ap.parse_args()
    n = a.disc
    out = os.path.abspath(a.out)
    os.makedirs(out, exist_ok=True)
    disc = os.path.join(ROOT, "dumps", "disc%d" % n)
    romdir = os.path.join(ROOT, "rom", "disc%d" % n)
    layout = os.path.join(romdir, "moa_d%d.xml" % n)
    orig_img = os.path.join(romdir, "moa_d%d.bin" % n)
    built = os.path.join(ROOT, "build", "USA", "out")
    mk = os.path.join(ROOT, "tools", "windows", "mkpsxiso")
    name = "moa_rebuilt_d%d" % n

    # 1. the rebuilt executable and FDAT.T, dated like the originals (mkpsxiso dates directory records from them)
    exe_name = EXE[n]
    exe = os.path.join(out, "d%d_%s" % (n, exe_name))
    shutil.copyfile(os.path.join(built, "SLUS_010.30"), exe)
    fdat = os.path.join(out, "d%d_FDAT.T" % n)
    fi = rebuild_fdat(os.path.join(disc, "GG", "COM", "FDAT.T"), built, fdat)
    for new, old in ((exe, os.path.join(disc, exe_name)), (fdat, os.path.join(disc, "GG", "COM", "FDAT.T"))):
        st = os.stat(old)
        os.utime(new, (st.st_atime, st.st_mtime))
    exe_same = sha1(exe) == sha1(os.path.join(disc, exe_name))
    print("%s: from the build, %s" % (exe_name, "identical to the original" if exe_same else "DIFFERS"))
    print("FDAT.T: %d bytes, %d entries: %d from the build, %d copied (data), %d empty: %s"
          % (fi["size"], fi["count"], len(fi["built"]), len(fi["copied"]), len(fi["empty"]),
             "identical to the original" if fi["same"] else "DIFFERS"))

    # 2. layout: absolute sources, the two rebuilt files substituted
    xml = open(layout, encoding="utf-8").read()
    rel_exe = "dumps/disc%d/%s" % (n, exe_name)
    rel_fdat = "dumps/disc%d/GG/COM/FDAT.T" % n

    def fix(m):
        src = os.path.normpath(os.path.join(romdir, m.group(2)))
        rel = os.path.relpath(src, ROOT).replace("\\", "/")
        src = {rel_exe: exe, rel_fdat: fdat}.get(rel, src)
        return m.group(1) + src.replace("\\", "/") + '"'
    xml = re.sub(r'((?:source|file)=")([^"]*)"', fix, xml)
    xml = IMG_ATTR.sub('image_name="%s.bin" cue_sheet="%s.cue"' % (name, name), xml)
    xml_path = os.path.join(out, name + ".xml")
    open(xml_path, "w", encoding="utf-8").write(xml)

    # 3. mkpsxiso
    r = subprocess.run([os.path.join(mk, "mkpsxiso.exe"), "-y", "-q", xml_path], cwd=out)
    if r.returncode:
        print("mkpsxiso failed")
        return 1
    image = os.path.join(out, name + ".bin")
    print("image: %s (%d bytes)" % (image, os.path.getsize(image)))
    print("cue  : %s" % os.path.join(out, name + ".cue"))
    ok = fi["same"] and exe_same
    if a.no_compare:
        print("RESULT: %s (no compare)" % ("OK" if ok else "FAILED"))
        return 0 if ok else 1

    # 4a. dump the new image again and compare every file with the original dump
    chk = os.path.join(out, "check_d%d" % n)
    shutil.rmtree(chk, ignore_errors=True)
    os.makedirs(chk, exist_ok=True)
    r = subprocess.run([os.path.join(mk, "dumpsxiso.exe"), "-x", "disc", "-s", "check.xml", image],
                       cwd=chk, capture_output=True, text=True)
    if r.returncode:
        sys.stderr.write(r.stdout + r.stderr)
        return 1
    raw = {os.path.normpath(os.path.join(romdir, s)) for s in
           re.findall(r'source="([^"]*)" type="mixed"', open(layout, encoding="utf-8").read())}
    raw.add(os.path.normpath(os.path.join(disc, "license_data.dat")))
    bad = cnt = edc = 0
    for dp, _d, files in os.walk(disc):
        for fname in files:
            p = os.path.join(dp, fname)
            q = os.path.join(chk, "disc", os.path.relpath(p, disc))
            cnt += 1
            if not os.path.exists(q):
                bad += 1
                print("  FILE MISSING: %s" % os.path.relpath(p, disc))
            elif sha1(p) != sha1(q):
                if os.path.normpath(p) in raw and raw_equal(p, q):
                    edc += 1
                else:
                    bad += 1
                    print("  FILE DIFFERS: %s" % os.path.relpath(p, disc))
    extra = sum(len(f) for _p, _d, f in os.walk(os.path.join(chk, "disc"))) - cnt
    print("files: %d compared, %d identical, %d equal but for EDC/ECC bytes (raw-sector files), %d differ, "
          "%d extra in the new image" % (cnt, cnt - bad - edc, edc, bad, extra))
    ok = ok and not bad and not extra

    # 4b. sector compare with the original image
    if os.path.exists(orig_img):
        so, sn = os.path.getsize(orig_img), os.path.getsize(image)
        st = dict(same=0, user_diff=0, edc_only=0, sync_hdr=0)
        first = []
        with open(orig_img, "rb") as fo, open(image, "rb") as fn:
            for lba in range(min(so, sn) // 2352):
                x, y = fo.read(2352), fn.read(2352)
                if x == y:
                    st["same"] += 1
                    continue
                end = 2348 if y[18] & 0x20 else 2072
                if x[:16] != y[:16]:
                    st["sync_hdr"] += 1
                    if len(first) < 10:
                        first.append((lba, "sync/header"))
                elif x[16:end] != y[16:end]:
                    st["user_diff"] += 1
                    if len(first) < 10:
                        first.append((lba, "subheader/user data"))
                else:
                    st["edc_only"] += 1
        print("sectors: original %d, new %d; %d identical, %d differ in EDC/ECC only, %d differ in subheader/user "
              "data, %d differ in sync/header" % (so // 2352, sn // 2352, st["same"], st["edc_only"],
                                                  st["user_diff"], st["sync_hdr"]))
        for lba, what in first:
            print("  LBA %d: %s" % (lba, what))
        ok = ok and so == sn and not st["user_diff"] and not st["sync_hdr"]
    print("RESULT: %s" % ("OK" if ok else "FAILED"))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
