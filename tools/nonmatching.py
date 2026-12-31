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
NUMBER = re.compile(r"\s*(\.(half|word)\b|#NO_APP)")


def has_tables(lines: list[str]) -> bool:
    """The assembly brings its own copy of the tables of numbers."""
    for line in lines:
        m = re.match(r'\s*\.include\s+"(?:\.\./)*(asm/[^"]+)"', line)
        if m and os.path.exists(m[1]):
            with open(m[1]) as file:
                return bool(re.search(r"^dlabel D_\w+$", file.read(), re.M))
    return False


def find(lines: list[str], numbers: bool = False) -> dict[str, tuple[int, int]]:
    """First and last line of each function, with the strings it uses (and the numbers), which come before it."""
    chunks = {}
    start = 0
    for i, line in enumerate(lines):
        if m := re.match(r"\s*\.ent\s+(\S+)", line):
            start = i
            while start and (CONSTANT.match(lines[start - 1]) or (numbers and NUMBER.match(lines[start - 1])) or re.match(rf"\s*\.globl\s+{re.escape(m[1])}$", lines[start - 1])):
                start -= 1
            # numbers without a label of the compiler belong to the table or vtable before
            while numbers and start < i and NUMBER.match(lines[start]):
                start += 1
            # and so do bytes behind the name of a table, or behind its numbers
            if start and re.match(r"[A-Za-z_]\w*:$|\s*\.(half|word)\b", lines[start - 1]):
                while start < i and (NUMBER.match(lines[start]) or re.match(r"\s*\.(ascii|byte|space)\b", lines[start])):
                    start += 1
        elif m := re.match(r"\s*\.end\s+(\S+)", line):
            chunks[m[1]] = (start, i + 1)
    return chunks


def used_elsewhere(lines: list[str], start: int, end: int) -> list[str]:
    """The strings before a function that other code uses: an inline function comes before it in the source."""
    kept: list[str] = []
    others = None
    for i in range(start, end):
        if re.match(r"\s*\.ent\b", lines[i]):
            break
        if not (m := re.match(r"(\$LC\d+):", lines[i])):
            continue
        if others is None:
            others = "\n".join(lines[:start] + lines[end:])
        if re.search(rf"{re.escape(m[1])}\b", others):
            j = i + 1
            while re.match(r"\s*\.(ascii|byte|space)\b", lines[j]):
                j += 1
            kept += ["\t.rdata", "\t.align\t2", *lines[i:j]]
    return kept


def without_tables(lines: list[str], defined: set[str], all_vtables: bool = True) -> list[str]:
    """splat puts the vtables and tables a function uses into its file; the compiled code has them already, so a copy without them is used."""
    result = []
    for line in lines:
        m = re.match(r'\s*\.include\s+"(?:\.\./)*(asm/[^"]+)"', line)
        if m and os.path.exists(m[1]):
            with open(m[1]) as file:
                text = file.read()
            tables = [name for name in re.findall(r"^dlabel (\S+)$", text, re.M) if (all_vtables and name.startswith("_vt.")) or name in defined]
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
    vtables = {m[1] for line in lines if (m := re.match(r"(_vt\.\w+):$", line))}
    chunks = find(lines)
    with_numbers = find(lines, True)
    skip: set[int] = set()
    replace: dict[int, list[str]] = {}
    for name, (a, b) in chunks.items():
        if not name.startswith(HACK):
            continue
        real = name[len(HACK):]
        if real not in chunks and real.endswith("__Fv"):
            real = real[:-4]
        if real not in chunks:  # not written yet; its file may bring vtables of classes that are
            if vtables:
                lines[a:b] = without_tables(lines[a:b], defined | vtables, False)
            continue
        if os.environ.get("NON_MATCHING"):  # keep the compiled code
            skip.update(range(a, b))
            continue
        # the strings before the INCLUDE_ASM are of inline functions that come later: they stay there
        while not re.match(r"\s*(\.globl|\.ent)\b", lines[a]):
            a += 1
        c, d = (with_numbers if has_tables(lines[a:b]) else chunks)[real]
        new = ["\t.text", *without_tables(lines[a:b], defined)]
        kept = used_elsewhere(lines, c, d)
        aligns = re.findall(r"\.rdata\s+\.align\s+(\d)", "\n".join(lines[c:d]))
        if aligns[:1] == ["3"]:  # a jump table comes first
            new = ["\t.rdata", "\t.align\t3", *new]
        replace[c] = kept + new
        replace[a] = ["\t.text"]
        skip.update(range(a, b), range(c, d))
    for i, line in enumerate(lines):
        for new in replace.get(i, ()):
            print(new)
        if i not in skip:
            print(line)


if __name__ == "__main__":
    main()
