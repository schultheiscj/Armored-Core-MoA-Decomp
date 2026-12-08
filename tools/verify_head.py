#!/usr/bin/env python3
"""Check that a commit builds byte-identical, in a separate worktree (the shared tree is busy with sessions).

    venv/Scripts/python.exe tools/verify_head.py [WORKTREE] [--rev REV] [--no-split]

WORKTREE (default ../MOA-verify) is a `git worktree` of this repo whose dumps/ and venv/ are junctions to this
tree's (made once: `git worktree add --detach ../MOA-verify` and `mklink /J`). The worktree is moved to REV
(default this tree's HEAD), splat regenerates asm/ and linkers/ for every unit (in parallel), and
tools/build_ac.py builds all units. Prints the build's non-OK lines and `N/M units OK`.
"""
import argparse
import concurrent.futures as cf
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("worktree", nargs="?", default=os.path.join(os.path.dirname(ROOT), "MOA-verify"))
    ap.add_argument("--rev", default=None)
    ap.add_argument("--no-split", action="store_true")
    a = ap.parse_args()
    wt = os.path.abspath(a.worktree)
    rev = a.rev or subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=ROOT, text=True).strip()
    subprocess.check_call(["git", "checkout", "-q", "--detach", rev], cwd=wt)
    py = os.path.join(wt, "venv", "Scripts", "python.exe")
    env = dict(os.environ, PYTHONUTF8="1")
    units = [l.split()[0] for l in open(os.path.join(wt, "configs", "USA", "units.txt")) if l.strip() and not l.startswith("#")]
    if not a.no_split:
        def split(u):
            r = subprocess.run([py, "-m", "splat", "split", os.path.join("configs", "USA", u + ".yaml")],
                               cwd=wt, capture_output=True, text=True, env=env)
            return u, r.returncode
        with cf.ThreadPoolExecutor(max_workers=8) as ex:
            bad = [u for u, rc in ex.map(split, units) if rc]
        if bad:
            print("splat failed:", " ".join(bad))
    r = subprocess.run([py, os.path.join("tools", "build_ac.py")], cwd=wt, capture_output=True, text=True, env=env)
    ok = sum(1 for l in r.stdout.splitlines() if l.endswith(": OK"))
    for l in r.stdout.splitlines():
        if not l.endswith(": OK"):
            print(l)
    print("%s: %d/%d units OK" % (rev[:8], ok, len(units)))
    return 0 if ok == len(units) else 1


if __name__ == "__main__":
    sys.exit(main())
