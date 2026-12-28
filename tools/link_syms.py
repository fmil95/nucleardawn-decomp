#!/usr/bin/env python3
"""Resolve the symbols a target uses but does not define.

    tools/link_syms.py <target> <out.ld> <object>...

func_XXXXXXXX and D_XXXXXXXX carry their address in the name, also as C++ members
(func_8006AD3C__8Scenario). Everything else must
be in a symbol file listed in config/<target>.yaml or, for C++ functions that other files
still know by their func_ name, in config/cxx_syms.txt.
"""

import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def main() -> None:
    target, out, *objs = sys.argv[1:]
    known = {}
    # The same symbol files splat uses for the target; the target's own one comes last
    lists = re.findall(r"^\s*- (config/symbol_addrs\.\S+)$", (ROOT / "config" / f"{target}.yaml").read_text(), re.M)
    for name in ("config/cxx_syms.txt", *lists):
        for n, a in re.findall(r"^(\S+) = (0x\w+);", (ROOT / name).read_text(), re.M):
            known[n] = int(a, 16)
    # Odd symbols that splat made up for the assembly
    auto = ROOT / "linker" / f"undefined_syms_auto.{target}.txt"
    known.update({n: int(a, 16) for n, a in re.findall(r"^(\S+) = (0x\w+);", auto.read_text(), re.M) if n not in known})
    nm = subprocess.run(["mipsel-linux-gnu-nm", "-g", *objs], check=True, capture_output=True, text=True).stdout
    undefined = set(re.findall(r"^ +U (\S+)$", nm, re.M))
    defined = set(re.findall(r"^[0-9a-f]+ [A-TV-Z] (\S+)$", nm, re.M))
    lines, missing = [], []
    for n in sorted(undefined - defined):
        if n == "_gp" or n.startswith("__maspsx_include_asm_hack"):
            continue
        if m := re.fullmatch(r"(?:func|D|jtbl)_([0-9A-F]{8})(?:__\w+)?", n):
            lines.append(f"{n} = 0x{m[1]};")
        elif n in known:
            lines.append(f'"{n}" = 0x{known[n]:08X};')
        else:
            missing.append(n)
    # Symbols from splat's linker script (e.g. main_BSS_START) resolve themselves
    Path(out).write_text("\n".join(lines) + "\n")
    if missing:
        print(f"link_syms: {target}: not in any symbol file: {' '.join(missing)}", file=sys.stderr)


if __name__ == "__main__":
    main()
