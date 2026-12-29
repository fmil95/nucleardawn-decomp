#!/usr/bin/env python3
"""Uses the original assembly of functions that do not match yet (filter for the output of cc1).

When a file has both the C++ code of a function and its INCLUDE_ASM, the code is compiled, so that
the vtables and the other output that depends on it stay right, and then its instructions are
replaced with the INCLUDE_ASM. Files without such a pair pass unchanged.
With NON_MATCHING=1 in the environment the compiled code stays, to work on it."""
import os
import re
import sys

HACK = "__maspsx_include_asm_hack_"


CONSTANT = re.compile(r"\s*(\.(rdata|align|ascii|byte|space|text|file)\b|\$LC\d+:|$)")


def find(lines: list[str]) -> dict[str, tuple[int, int]]:
    """First and last line of each function, with the strings it uses, which come before it."""
    chunks = {}
    start = 0
    for i, line in enumerate(lines):
        if m := re.match(r"\s*\.ent\s+(\S+)", line):
            start = i
            while start and (CONSTANT.match(lines[start - 1]) or re.match(rf"\s*\.globl\s+{re.escape(m[1])}$", lines[start - 1])):
                start -= 1
        elif m := re.match(r"\s*\.end\s+(\S+)", line):
            chunks[m[1]] = (start, i + 1)
    return chunks


def without_tables(lines: list[str], defined: set[str]) -> list[str]:
    """splat puts the vtables and tables a function uses into its file; the compiled code has them already, so a copy without them is used."""
    result = []
    for line in lines:
        m = re.match(r'\s*\.include\s+"(?:\.\./)*(asm/[^"]+)"', line)
        if m and os.path.exists(m[1]):
            with open(m[1]) as file:
                text = file.read()
            tables = [name for name in re.findall(r"^dlabel (\S+)$", text, re.M) if name.startswith("_vt.") or name in defined]
            if tables:
                for name in map(re.escape, tables):
                    text = re.sub(rf"^nonmatching {name}$.*?^enddlabel {name}$", "", text, flags=re.M | re.S)
                with open(m[1][:-2] + ".text.s", "w") as file:
                    file.write(text)
                line = line.replace('.s"', '.text.s"')
        result.append(line)
    return result


def main() -> None:
    lines = sys.stdin.read().splitlines()
    defined = {m[1] for line in lines if (m := re.match(r"([A-Za-z_]\w*):$", line))}
    chunks = find(lines)
    skip: set[int] = set()
    replace: dict[int, list[str]] = {}
    for name, (a, b) in chunks.items():
        if not name.startswith(HACK):
            continue
        real = name[len(HACK):]
        if real not in chunks and real.endswith("__Fv"):
            real = real[:-4]
        if real not in chunks:
            continue
        if os.environ.get("NON_MATCHING"):  # keep the compiled code
            skip.update(range(a, b))
            continue
        c, d = chunks[real]
        new = ["\t.text", *without_tables(lines[a:b], defined)]
        aligns = re.findall(r"\.rdata\s+\.align\s+(\d)", "\n".join(lines[c:d]))
        if aligns[:1] == ["3"]:  # a jump table comes first
            new = ["\t.rdata", "\t.align\t3", *new]
        replace[c] = new
        replace[a] = ["\t.text"]
        skip.update(range(a, b), range(c, d))
    for i, line in enumerate(lines):
        for new in replace.get(i, ()):
            print(new)
        if i not in skip:
            print(line)


if __name__ == "__main__":
    main()
