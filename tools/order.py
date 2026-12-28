#!/usr/bin/env python3
"""Puts the out-of-line copies of small helper functions in their original order (filter for the output of cc1).

g++ writes them at the end of the file in an order that depends on how the headers were organized,
which is not known. config/inline_order.txt has the order of the files where it matters:

    src/gl_29/tracer.cpp: _._6Tracer LoadVertex__Fii

A name with a ! in front is a copy that nothing calls and that the original does not have."""
import re
import sys
from pathlib import Path

from nonmatching import find

CONFIG = Path(__file__).parent.parent / "config" / "inline_order.txt"


def main() -> None:
    text = sys.stdin.read()
    names = []
    for line in CONFIG.read_text().splitlines() if CONFIG.exists() else []:
        if m := re.match(r"(\S+):\s*(.*)", line):
            if m[1] == sys.argv[1]:
                names = m[2].split()
    if names:
        lines = text.splitlines()
        chunks = find(lines)
        unused = [chunks[name[1:]] for name in names if name[0] == "!" and name[1:] in chunks]
        names = [name for name in names if name in chunks]
        ranges = [chunks[name] for name in names]
        moved = [line for a, b in ranges for line in ["\t.text", *lines[a:b]]]
        skip = {i for a, b in ranges + unused for i in range(a, b)}
        start = min(skip)
        text = "\n".join([*lines[:start], *moved, *(line for i, line in enumerate(lines[start:], start) if i not in skip)]) + "\n"
    sys.stdout.write(text)


if __name__ == "__main__":
    main()
