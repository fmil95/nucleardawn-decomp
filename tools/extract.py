#!/usr/bin/env python3
"""Extract the executable and the code overlays from the disc images.

    .venv/bin/python tools/extract.py [--all]

Reads the raw (MODE2/2352) .bin images in the project root or disks/ and writes

    disks/us/SLUS_011.51         the executable (identical on both discs)
    disks/us/GL.DPF              the archive holding the overlays
    disks/us/overlays/gl_NN.bin  GL.DPF entries that contain code

--all additionally extracts every other DPF/DAT file of the disc to disks/us/.
Nothing here is ever committed.
"""

from __future__ import annotations

import argparse
import hashlib
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "disks" / "us"

SECTOR = 2352
USER = 2048
EXE_SHA1 = "0cb78c1e23bf6b754b226deb7fdc2a4307fd1b77"
EXE_NAMES = {"SLUS_011.51", "SLUS_011.57"}
NUM_OVERLAYS = 30  # GL.DPF entries 0-29 are code, the rest is data


class Disc:
    def __init__(self, path: Path) -> None:
        self.f = path.open("rb")
        self.files: dict[str, tuple[int, int]] = {}
        pvd = self.sector(16)
        if pvd[1:6] != b"CD001":
            sys.exit(f"extract: {path} is not a raw MODE2/2352 image")
        self._walk(*struct.unpack("<I4xI", pvd[156 + 2:156 + 14]), "")

    def sector(self, lba: int) -> bytes:
        self.f.seek(lba * SECTOR + 24)
        return self.f.read(USER)

    def read(self, lba: int, size: int) -> bytes:
        self.f.seek(lba * SECTOR)
        n = (size + USER - 1) // USER
        raw = self.f.read(n * SECTOR)
        return b"".join(raw[i * SECTOR + 24:i * SECTOR + 24 + USER] for i in range(n))[:size]

    def _walk(self, lba: int, size: int, prefix: str) -> None:
        data = self.read(lba, size)
        for block in range(0, len(data), USER):
            o = block
            while o < block + USER and data[o]:
                rec = data[o:o + data[o]]
                o += data[o]
                name = rec[33:33 + rec[32]]
                if name in (b"\0", b"\1"):
                    continue
                child, length = struct.unpack("<I4xI", rec[2:14])
                path = f"{prefix}{name.decode('ascii').split(';')[0]}"
                if rec[25] & 2:
                    self._walk(child, length, path + "/")
                else:
                    self.files[path] = (child, length)

    def file(self, name: str) -> bytes:
        return self.read(*self.files[name])


def dpf_entries(data: bytes) -> list[bytes]:
    """PAK archive: magic, entry count, alignment, header size, (offset, size)[]"""
    magic, count = struct.unpack_from("<4sI", data)
    if magic != b"PAK\0":
        sys.exit("extract: bad DPF magic")
    table = [struct.unpack_from("<II", data, 16 + 8 * i) for i in range(count)]
    return [data[o:o + s] for o, s in table]


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--all", action="store_true", help="also extract all other data archives")
    args = ap.parse_args()

    images = sorted(p for d in (ROOT, ROOT / "disks") if d.is_dir() for p in d.glob("*.bin"))
    disc = None
    for image in images:
        d = Disc(image)
        exe_name = next((n for n in d.files if n in EXE_NAMES), None)
        if exe_name is None:
            continue
        ok = hashlib.sha1(d.file(exe_name)).hexdigest() == EXE_SHA1
        print(f"{image.name}: {exe_name} {'OK' if ok else 'UNEXPECTED SHA1'}")
        if ok and (disc is None or exe_name == "SLUS_011.51"):
            disc, name = d, exe_name
    if disc is None:
        sys.exit("extract: no usable disc image (*.bin) in the project root or disks/")

    (OUT / "overlays").mkdir(parents=True, exist_ok=True)
    (OUT / "SLUS_011.51").write_bytes(disc.file(name))
    gl = disc.file("TRAIN/DATA/GL.DPF")
    (OUT / "GL.DPF").write_bytes(gl)
    for i, entry in enumerate(dpf_entries(gl)[:NUM_OVERLAYS]):
        (OUT / "overlays" / f"gl_{i:02}.bin").write_bytes(entry)
    if args.all:
        for path in disc.files:
            if path.endswith((".DPF", ".DAT")):
                (OUT / Path(path).name).write_bytes(disc.file(path))
    print(f"extracted the executable and {NUM_OVERLAYS} overlays to {OUT.relative_to(ROOT)}/")


if __name__ == "__main__":
    main()
