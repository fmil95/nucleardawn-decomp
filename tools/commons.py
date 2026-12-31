#!/usr/bin/env python3
"""Runs maspsx, then packs the common symbols (the globals of C files) at multiples of 4, as the PsyQ linker does.

usage: commons.py <options of maspsx> < in.s > out.s
maspsx aligns them like the static variables, which depends on their size."""
import os
import re
import subprocess
import sys

MASPSX = os.path.join(os.path.dirname(os.path.abspath(__file__)), "maspsx", "maspsx.py")


def main() -> None:
    source = sys.stdin.read()
    commons = {m[1]: int(m[2]) for m in re.finditer(r"^\s*\.comm\s+(\w+),(\d+)", source, re.M)}
    run = subprocess.run([sys.executable, MASPSX, *sys.argv[1:]], input=source, stdout=subprocess.PIPE, text=True)
    if run.returncode:
        sys.exit(run.returncode)
    lines = run.stdout.split("\n")
    out: list[str] = []
    i = 0
    while i < len(lines):
        m = re.match(r"\t\.globl (\w+)$", lines[i])
        if m and m[1] in commons and lines[i + 1] == f"{m[1]}:" and lines[i + 2].startswith("\t.space "):
            if out and re.match(r"\t\.align \d+$", out[-1]):
                out.pop()
            out += ["\t.align 2", lines[i], lines[i + 1], f"\t.space {(commons[m[1]] + 3) & ~3}"]
            i += 3
        else:
            out.append(lines[i])
            i += 1
    sys.stdout.write("\n".join(out))


if __name__ == "__main__":
    main()
