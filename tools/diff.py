#!/usr/bin/env python3
"""Compare compiled functions with the original code.

    .venv/bin/python tools/diff.py gl_22                      # status of every compiled function
    .venv/bin/python tools/diff.py gl_22 func_800E21BC        # side-by-side diff

Works on the object files, so one wrong function does not hide the others.
Run ninja first (a failing checksum is fine). Relocated fields are ignored.
"""

import bisect
import difflib
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def sh(*args) -> str:
    return subprocess.run([str(a) for a in args], capture_output=True, text=True, check=True).stdout


def load_target(name: str):
    """original bytes, [(file start, vram)] and symbol addresses"""
    text = (ROOT / "config" / f"{name}.yaml").read_text()
    data = (ROOT / re.search(r"target_path: (\S+)", text)[1]).read_bytes()
    segs = [(int(a, 16), int(b, 16)) for a, b in re.findall(r"^    start: (\w+)\n    vram: (\w+)", text, re.M)]
    syms = {}
    for f in ("symbol_addrs.main.txt", "cxx_syms.txt", f"symbol_addrs.{name}.txt"):
        for n, a in re.findall(r"^(\S+) = (0x\w+);", (ROOT / "config" / f).read_text(), re.M):
            syms[n] = int(a, 16)
    return data, segs, syms


def disasm(words: list[int], tmp: Path) -> list[str]:
    tmp.write_bytes(struct.pack(f"<{len(words)}I", *words))
    out = sh("mipsel-linux-gnu-objdump", "-D", "-z", "-b", "binary", "-m", "mips:3000", "-EL", tmp)
    return [re.sub(r"\s+", " ", l.split("\t", 2)[2]) for l in out.splitlines() if re.match(r"\s+[0-9a-f]+:\t", l)]


def main() -> None:
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    target, wanted = sys.argv[1], sys.argv[2:]
    data, segs, addrs = load_target(target)
    tmp = ROOT / "build" / "diff.bin"
    bad = total = 0
    for obj in sorted((ROOT / "build" / target / "src").rglob("*.o")):
        sh("mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text", obj, tmp)
        code = tmp.read_bytes()
        relocs = {}
        for off, kind in re.findall(r"^([0-9a-f]{8}) (R_MIPS_\w+)", sh("mipsel-linux-gnu-objdump", "-r", "-j", ".text", obj), re.M):
            relocs[int(off, 16)] = 0xFC000000 if kind == "R_MIPS_26" else 0 if kind == "R_MIPS_32" else 0xFFFF0000
        table = re.findall(r"^([0-9a-f]{8}) [Tt] (\S+)$", sh("mipsel-linux-gnu-nm", "-n", obj), re.M)
        table = [(int(o, 16), n) for o, n in table if not n.startswith(("__maspsx", "__gnu", "gcc2_", "$", ".")) and ".NON" not in n]
        starts = sorted({o for o, _ in table}) + [len(code)]
        for off, name in table:
            if wanted and not any(name == w or name.startswith(w + "__") for w in wanted):
                continue
            m = re.search(r"_([0-9A-F]{8})(?:__\w+)?$", name)
            vram = addrs.get(name) or (m and int(m[1], 16))
            if not vram:
                print(f"  ?     {name}: no address (add it to config/symbol_addrs.{target}.txt)")
                continue
            seg = max((s for s in segs if s[1] <= vram), key=lambda s: s[1])
            size = starts[bisect.bisect_right(starts, off)] - off
            mine = list(struct.unpack_from(f"<{size // 4}I", code, off))
            pos = vram - seg[1] + seg[0]
            orig = list(struct.unpack_from(f"<{size // 4 + (24 if wanted else 0)}I", data.ljust(pos + size + 96, b"\0"), pos))
            for i in range(len(orig)):
                mask = relocs.get(off + i * 4, 0xFFFFFFFF) if i < len(mine) else 0xFFFFFFFF
                orig[i] &= mask
                if i < len(mine):
                    mine[i] &= mask
            total += 1
            diffs = sum(a != b for a, b in zip(orig, mine))
            bad += diffs > 0
            if not wanted:
                if diffs:
                    print(f"  DIFF  {name}: {diffs} of {len(mine)} instructions")
                continue
            a, b = disasm(orig, tmp), disasm(mine, tmp)
            strip = lambda l: re.sub(r"^(b\w*|j) (.*?)0x[0-9a-f]+$", r"\1 \2<label>", l)
            sm = difflib.SequenceMatcher(None, [strip(x) for x in a], [strip(x) for x in b], autojunk=False)
            print(f"{name}: {'match' if not diffs else str(diffs) + ' differences'}      original | compiled")
            for op, a0, a1, b0, b1 in sm.get_opcodes():
                if op == "equal":
                    if a1 - a0 > 8 and "--full" not in sys.argv:
                        for k in (0, 1, None, a1 - a0 - 2, a1 - a0 - 1):
                            print("      ..." if k is None else f"{(a0 + k) * 4:4x}  {a[a0 + k]:<34} {b[b0 + k]}")
                    else:
                        for k in range(a1 - a0):
                            print(f"{(a0 + k) * 4:4x}  {a[a0 + k]:<34} {b[b0 + k]}")
                else:
                    for k in range(max(a1 - a0, b1 - b0)):
                        l = a[a0 + k] if a0 + k < a1 else ""
                        r = b[b0 + k] if b0 + k < b1 else ""
                        print(f"{(a0 + k) * 4:4x} >{l:<34} {r}")
    if not wanted:
        print(f"{total - bad} of {total} functions match")


if __name__ == "__main__":
    main()
