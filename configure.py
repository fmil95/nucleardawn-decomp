#!/usr/bin/env python3
"""Generate build.ninja for the Covert Ops: Nuclear Dawn decompilation.

    .venv/bin/python configure.py               # split everything + write build.ninja
    .venv/bin/python configure.py main gl_03    # split only these; the build still covers all
    .venv/bin/python configure.py --no-split    # reuse the existing asm/ and linker/ output
    ninja                                       # build everything + verify checksums
    ninja gl_03                                 # one binary

Targets: main (SLUS_011.51) and gl_00 ... gl_29 (code overlays in GL.DPF).
"""

from __future__ import annotations

import argparse
import os
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parent
PYTHON = sys.executable
CROSS = "mipsel-linux-gnu-"
MACROS = "include/macro.inc include/labels.inc include/gte_macros.inc"


@dataclass
class Target:
    name: str
    original: str                 # path under disks/us/
    gcc: str = "2.8.0"            # tools/gcc-<version> (decompals/old-gcc)
    aspsx: str = "2.86"           # ASPSX version emulated by maspsx
    g: int = 0                    # -G: the game code does not use $gp
    cflags: list[str] = field(default_factory=lambda: ["-O2"])
    cxxflags: list[str] = field(default_factory=lambda: ["-fno-exceptions", "-fno-rtti"])
    # Extra flags for single sources (path under src/ without the extension)
    file_cflags: dict[str, list[str]] = field(default_factory=dict)
    # Sources whose divisions check for zero/overflow (break 7 / break 6)
    expand_div: frozenset[str] = frozenset()


TARGETS = {"main": Target("main", "SLUS_011.51", expand_div=frozenset({"main/sound_driver"}))}
TARGETS |= {n: Target(n, f"overlays/{n}.bin") for n in (f"gl_{i:02}" for i in range(30))}
# Text tables: every string stays next to its table in .data, never merged
for _n, _file in (("gl_04", "message"), ("gl_04", "place"), ("gl_28", "text"),
                 ("gl_17", "item_message"), ("gl_17", "message"), ("gl_17", "place"),
                 ("gl_10", "message"), ("gl_10", "place"),
                 ("gl_06", "talk"), ("gl_06", "message"), ("gl_06", "place_name"),
                 ("gl_12", "timer_text"), ("gl_12", "message"), ("gl_12", "place")):
    TARGETS[_n].file_cflags[f"{_n}/{_file}"] = ["-fwritable-strings"]
# The same, but linked among the read-only data
for _n, _file in (("main", "card_messages"), ("main", "place_messages"),
                 ("gl_05", "talk"), ("gl_05", "message"), ("gl_05", "place"),
                 ("gl_13", "talk"), ("gl_13", "screen_text"), ("gl_13", "message"), ("gl_13", "place"),
                 ("gl_07", "talk"), ("gl_07", "screen_text"), ("gl_07", "message"), ("gl_07", "place"),
                 ("gl_19", "talk"), ("gl_19", "message"), ("gl_19", "place"),
                 ("gl_08", "talk"), ("gl_08", "message"), ("gl_16", "guard_talk"), ("gl_16", "mail"), ("gl_16", "message"), ("gl_16", "place"),
                 ("gl_11", "talk"), ("gl_11", "message"), ("gl_11", "place"),
                 ("gl_15", "talk"), ("gl_15", "writer_text"), ("gl_15", "message"), ("gl_15", "place"), ("gl_14", "message"), ("gl_14", "place"), ("gl_09", "talk"), ("gl_09", "message"),
                 ("gl_18", "talk"), ("gl_18", "message"), ("gl_18", "place"),
                 ("gl_20", "place"), ("gl_00", "map_names"), ("gl_00", "texts"), ("gl_00", "talks"), ("gl_27", "wire_text")):
    TARGETS[_n].file_cflags[f"{_n}/{_file}"] = ["-fwritable-strings", "-mtext-rodata"]


def run_splat(t: Target) -> str:
    # asm/<target> is fully generated; drop files left over from an older split
    shutil.rmtree(ROOT / "asm" / t.name, ignore_errors=True)
    r = subprocess.run([PYTHON, "-m", "splat", "split", f"{t.name}.yaml"], cwd=ROOT / "config",
                       capture_output=True, text=True)
    if r.returncode:
        return f"{t.name}:\n{r.stdout}\n{r.stderr}"
    return ""


def wrap_new_sources(before: set[Path]) -> None:
    """Give C++ files that splat just created C linkage, so that unnamed
    functions (func_XXXXXXXX) keep their names. Existing files are not touched."""
    for path in set((ROOT / "src").rglob("*.cpp")) - before:
        include, body = path.read_text().split("\n", 1)
        path.write_text(f'{include}\n\nextern "C" {{\n{body.rstrip()}\n\n}} // extern "C"\n')


# Sources whose .rodata the original linker put in the main executable
MAIN_RODATA = {"gl_08/rope": 0x80017CA4}


def move_main_rodata(t: Target) -> None:
    """These sections are only there for the addresses: main has their contents."""
    path = ROOT / "linker" / f"{t.name}.ld"
    ld = path.read_text()
    for source, address in MAIN_RODATA.items():
        line = f"        build/{t.name}/src/{source}.o(.rodata);\n"
        if source.startswith(t.name + "/") and f".main_rodata {address:#x}" not in ld:
            ld = ld.replace(line, "").replace("    /DISCARD/ :", f"    .main_rodata {address:#x} (NOLOAD) : SUBALIGN(4)\n    {{\n{line}    }}\n\n    /DISCARD/ :")
            path.write_text(ld)


def patch_ld(t: Target) -> None:
    """Place each NOLOAD bss right after its segment, like psylink does.

    Without an explicit address ld rounds it up to the 16-byte alignment GNU
    as gives .bss, which would shift every bss symbol.
    """
    path = ROOT / "linker" / f"{t.name}.ld"
    ld = path.read_text()
    patched = re.sub(r"^(\s*)\.(\w+)_bss \(NOLOAD\)", r"\1.\2_bss ADDR(.\2) + SIZEOF(.\2) (NOLOAD)", ld, flags=re.M)
    # The .bss of each source file starts at a multiple of 8
    patched = re.sub(r"(\.gl_\w+_bss .*SUBALIGN\()4\)", r"\g<1>8)", patched)
    # splat leaves the pad segment empty; SLUS_011.51 stores main's bss as zeros
    patched = patched.replace("__romPos += SIZEOF(.bss_fill);", "__romPos += SIZEOF(.main_bss);")
    if patched != ld:
        path.write_text(patched)


# Tables that the original kept right after the code, with its alignment
CODE_ALIGNED = {"gl_00/text_table"}


def align_data(t: Target) -> None:
    """The original linker aligned the data sections of every overlay source to
    8 bytes (code to 4); splat only knows one alignment for a whole segment."""
    if t.name == "main":
        return
    config = (ROOT / "config" / f"{t.name}.yaml").read_text()
    owned = set(re.findall(r"^\s*- \[\w+, (\.(?:rodata|data)), (\S+)\]", config, flags=re.M))
    path = ROOT / "linker" / f"{t.name}.ld"
    ld = path.read_text()
    align = "        . = ALIGN(8);\n"
    patched = re.sub(r"^ *build/\S+?/src/(\S+)\.o\((\.(?:rodata|data))\);\n",
                     lambda m: (align if (m[2], m[1]) in owned and m[1] not in CODE_ALIGNED else "") + m[0],
                     ld.replace(align, ""), flags=re.M)
    if re.search(r"^\s*- .*\.bss\b", config, flags=re.M):
        end = f"        {t.name}_DATA_END = .;\n"
        patched = patched.replace(end, align + end)
    if patched != ld:
        path.write_text(patched)


def objects_from_ld(t: Target) -> list[tuple[str, str]]:
    """(object, source) pairs referenced by splat's linker script."""
    prefix = f"build/{t.name}/"
    pairs = {}
    for obj in re.findall(r"(build/\S+?\.o)\(", (ROOT / "linker" / f"{t.name}.ld").read_text()):
        stem = obj[len(prefix):-len(".o")]
        src = next((stem + e for e in (".s", ".c", ".cpp") if (ROOT / (stem + e)).is_file()), None)
        if src is None:
            sys.exit(f"configure: cannot find a source for {obj}")
        pairs[obj] = src
    return sorted(pairs.items())


def write_ninja(targets: list[Target]) -> None:
    out: list[str] = []
    w = out.append
    w(f"""# Generated by configure.py - do not edit
ninja_required_version = 1.10
python = {PYTHON}
cross = {CROSS}

rule as
  command = ${{cross}}as -EL -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -O1 -G0 -o $out $in
  description = AS $in

rule cc
  command = PYTHON=$python MASPSX_FLAGS=$maspsx_flags MOVE_VTABLES=$move_vtables tools/cc.sh $in $out $gccdir $aspsx $g -- $cflags
  depfile = $out.d
  deps = gcc
  description = CC $in

rule ld
  command = ${{cross}}ld -EL -nostdlib --no-check-sections -Map $out.map -T $ldscript -T $syms -o $out
  description = LD $out

rule link_syms
  command = $python tools/link_syms.py $target $out $in
  description = SYMS $out

rule objcopy
  command = ${{cross}}objcopy -O binary --gap-fill 0x00 --pad-to $end $in $out
  description = OBJCOPY $out

# Never writes $out, so every `ninja` run reports the current state.
rule check
  command = $python tools/check.py $names
  description = CHECK
  pool = console

rule configure
  command = $python configure.py --no-split
  generator = 1
  description = CONFIGURE

""")
    bins = []
    for t in targets:
        w(f"# ---- {t.name} ----\n")
        objs = []
        for obj, src in objects_from_ld(t):
            objs.append(obj)
            if src.endswith(".s"):
                w(f"build {obj}: as {src} | {MACROS}\n")
                continue
            rel = Path(src).relative_to("src").with_suffix("")
            # INCLUDE_ASM pulls in .s files that the C preprocessor never sees
            inc = sorted(str(p.relative_to(ROOT)) for d in ("nonmatchings", "matchings")
                         for p in (ROOT / "asm" / t.name / d / rel).glob("*.s"))
            w(f"build {obj}: cc {src} | tools/cc.sh tools/dmpsx.py tools/nonmatching.py tools/order.py config/inline_order.txt tools/vtables.py tools/commons.py tools/maspsx/maspsx.py {MACROS} {' '.join(inc)}\n"
              f"  gccdir = tools/gcc-{t.gcc}\n  aspsx = {t.aspsx}\n  g = {t.g}\n"
              f"  cflags = {' '.join(t.cflags + (t.cxxflags if src.endswith('.cpp') else []) + t.file_cflags.get(str(rel), []))}\n"
              + ("  maspsx_flags = --expand-div\n" if str(rel) in t.expand_div else "")
              + ("  move_vtables = 2\n" if str(rel) == "main/human" else "")
              + ("  move_vtables = func_80063160__8Scenario\n" if str(rel) == "main/scenario" else "")
              + ("  move_vtables = 1\n" if str(rel).endswith(("/enemy", "/enemy1", "/enemy2", "/enemy3", "/enemy4", "/boss")) else ""))
        ld = f"linker/{t.name}.ld"
        elf, binary = f"build/{t.name}/{t.name}.elf", f"build/{t.name}/{Path(t.original).name}"
        size = (ROOT / "disks/us" / t.original).stat().st_size
        syms = f"build/{t.name}/syms.ld"
        w(f"build {syms}: link_syms {' '.join(objs)} | tools/link_syms.py config/cxx_syms.txt "
          f"{' '.join(sorted({f'config/symbol_addrs.{n}.txt' for n in ('main', t.name)}))}\n  target = {t.name}\n")
        w(f"build {elf}: ld {' '.join(objs)} | {ld} {syms}\n  ldscript = {ld}\n  syms = {syms}\n")
        w(f"build {binary}: objcopy {elf}\n  end = {size:#x}\n")
        w(f"build check_{t.name}: check {binary} | config/{t.name}.sha1 tools/check.py\n  names = {t.name}\n")
        w(f"build {t.name}: phony check_{t.name}\n\n")
        bins.append(binary)
    w(f"build check: check {' '.join(bins)} | {' '.join(f'config/{t.name}.sha1' for t in targets)} tools/check.py\n"
      f"  names = {' '.join(t.name for t in targets)}\n\n")
    w(f"build build.ninja: configure | configure.py {' '.join(f'linker/{t.name}.ld' for t in targets)}\n\n")
    w("default check\n")
    (ROOT / "build.ninja").write_text("".join(out))


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("targets", nargs="*", help="targets to split again (default: all)")
    ap.add_argument("--no-split", action="store_true", help="don't run splat")
    ap.add_argument("-j", type=int, default=max(1, (os.cpu_count() or 2) // 2), help="parallel splat runs")
    args = ap.parse_args()
    if unknown := [n for n in args.targets if n not in TARGETS]:
        ap.error(f"unknown target(s): {', '.join(unknown)}")
    for t in TARGETS.values():
        if not (ROOT / "disks/us" / t.original).is_file():
            sys.exit(f"configure: missing disks/us/{t.original} (run tools/extract.py)")

    if not args.no_split:
        todo = [TARGETS[n] for n in args.targets or TARGETS]
        sources = set((ROOT / "src").rglob("*.c*"))
        with ThreadPoolExecutor(args.j) as pool:
            errors = [e for e in pool.map(run_splat, todo) if e]
        wrap_new_sources(sources)
        if errors:
            sys.exit("configure: splat failed\n" + "\n".join(errors))
        print(f"configure: split {len(todo)} target(s)")
    if missing := [n for n in TARGETS if not (ROOT / "linker" / f"{n}.ld").is_file()]:
        sys.exit(f"configure: not split yet: {', '.join(missing)}")
    for t in TARGETS.values():
        patch_ld(t)
        align_data(t)
        move_main_rodata(t)
    write_ninja(list(TARGETS.values()))
    print("configure: wrote build.ninja, now run `ninja`")


if __name__ == "__main__":
    main()
