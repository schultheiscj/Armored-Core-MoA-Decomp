#!/usr/bin/env python3
"""Install several drafts at once, build the unit once, and report each function.

    venv/Scripts/python.exe tools/setmany.py UNIT FILE [--revert]

FILE holds drafts, each starting with a line `@@ FUNC`; the text up to the next `@@` line is installed in
place of FUNC's INCLUDE_ASM (or its current definition) with tools/setfn.py. The unit is built once and every
function is diffed (tools/funcdiff.py --no-build). With --revert, the drafts that do not match are saved to
FILE.miss.<FUNC>.c and their INCLUDE_ASM is restored (tools/parkfn.py), so the unit is left matching.
Note: a draft that changes the function's size shifts every later function, so a miss can make later
functions look wrong; --revert handles that by re-checking after each restore.
"""
import os
import re
import subprocess
import sys

from retryio import open  # noqa: A001

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PY = sys.executable


def run(*args):
    return subprocess.run([PY] + list(args), cwd=ROOT, capture_output=True, text=True)


def main():
    unit, path = sys.argv[1], sys.argv[2]
    revert = "--revert" in sys.argv
    text = open(path, encoding="utf-8").read()
    parts = re.split(r"^@@ (\w+)[ \t]*\n", text, flags=re.M)
    drafts = [(parts[i], parts[i + 1]) for i in range(1, len(parts), 2)]
    tmp = path + ".one.c"
    for func, body in drafts:
        open(tmp, "w", encoding="utf-8", newline="\n").write(body.strip() + "\n")
        r = run(os.path.join("tools", "setfn.py"), unit, func, tmp)
        if r.returncode:
            print("%s: setfn failed: %s" % (func, (r.stderr or r.stdout).strip()))
    while True:
        r = run(os.path.join("tools", "build_ac.py"), "--units", unit, "--skip-verify")
        if r.returncode or "BUILD FAILED" in r.stdout:
            print(r.stdout.strip())
            print("\n".join(l for l in r.stderr.splitlines() if ".i:" in l or "rror" in l)[-3000:])
            return 2
        missed = []
        for func, _ in drafts:
            d = run(os.path.join("tools", "funcdiff.py"), unit, func, "--no-build")
            line = d.stdout.strip().split("\n")[0] if d.stdout.strip() else d.stderr.strip()
            print(line[:150])
            if not line.startswith("MATCH"):
                missed.append(func)
        if not (revert and missed):
            break
        # restore the first miss only, then re-check: a size change shifts what follows
        func = missed[0]
        run(os.path.join("tools", "parkfn.py"), unit, func, "%s.miss.%s.c" % (path, func))
        print("-- restored INCLUDE_ASM for %s (draft in %s.miss.%s.c)" % (func, path, func))
        drafts = [d for d in drafts if d[0] != func]
    r = run(os.path.join("tools", "build_ac.py"), "--units", unit)
    print(r.stdout.strip())
    return 0


if __name__ == "__main__":
    sys.exit(main())
