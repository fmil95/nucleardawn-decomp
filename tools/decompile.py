#!/usr/bin/env python3
"""First-pass decompilation of one function with m2c.

    .venv/bin/python tools/decompile.py gl_22 func_800E1914
    .venv/bin/python tools/decompile.py main func_8001CE8C --no-context

m2c gets include/common.h as context. It does not understand C++ syntax, so keep
classes out of that header (or behind #ifndef M2CTX). Unknown options are passed
on to m2c.
"""

import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def find_asm(target: str, func: str) -> Path:
    hits = [p for p in (ROOT / "asm" / target).rglob(f"{func}.s")]
    if not hits:
        sys.exit(f"decompile: no asm/{target}/**/{func}.s (run configure.py?)")
    return hits[0]


def main() -> None:
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    flags = [a for a in sys.argv[1:] if a.startswith("--")]
    if len(args) != 2:
        sys.exit(__doc__)
    asm = find_asm(*args)
    cmd = [sys.executable, "tools/m2c/m2c.py", "-t", "mipsel-gcc-c", "--pointer-style", "left"]
    # Jump tables live in the target's separate rodata file
    files = [str(asm)]
    if "jtbl_" in asm.read_text():
        files += [str(p) for p in (ROOT / "asm" / args[0] / "data").glob("*rodata*.s")]
    with tempfile.TemporaryDirectory() as tmp:
        if "--no-context" in flags:
            flags.remove("--no-context")
        else:
            ctx = Path(tmp) / "ctx.c"
            ctx.write_text(subprocess.run(
                ["mipsel-linux-gnu-cpp", "-P", "-undef", "-nostdinc", "-Iinclude", "-DM2CTX", "include/common.h"],
                cwd=ROOT, check=True, capture_output=True, text=True).stdout)
            cmd += ["--context", str(ctx)]
        sys.exit(subprocess.run(cmd + flags + files, cwd=ROOT).returncode)


if __name__ == "__main__":
    main()
