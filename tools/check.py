#!/usr/bin/env python3
"""Compare built binaries with the originals: tools/check.py main gl_00 ...

Exits 1 if any binary does not match.
"""

import hashlib
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def main() -> None:
    bad = 0
    names = sys.argv[1:] or sys.exit(__doc__)
    for name in names:
        expected, file = (ROOT / "config" / f"{name}.sha1").read_text().split()
        built = (ROOT / "build" / name / file).read_bytes()
        if hashlib.sha1(built).hexdigest() == expected:
            print(f"  OK    {file}")
            continue
        bad += 1
        orig = (ROOT / "disks/us" / ("" if name == "main" else "overlays") / file).read_bytes()
        diffs = [i for i, (a, b) in enumerate(zip(orig, built)) if a != b]
        print(f"  FAIL  {file}: size {len(built):#x} (original {len(orig):#x}), {len(diffs)} byte(s) differ"
              + (f", first at file offset {diffs[0]:#x}" if diffs else ""))
    print(f"{len(names) - bad} of {len(names)} binaries match the originals byte-for-byte.")
    sys.exit(bool(bad))


if __name__ == "__main__":
    main()
