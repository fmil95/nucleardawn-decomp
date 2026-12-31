# Covert Ops: Nuclear Dawn decompilation

Matching decompilation of **Covert Ops: Nuclear Dawn (USA)** for the PlayStation. The build
recreates the executable (`SLUS_011.51`, identical to disc 2's `SLUS_011.57`) and its
30 code overlays byte-for-byte. No game data is included; you need your own disc images.

## Progress

[![Build Status]][actions] [![Code Progress]][progress] [![Function Progress]][progress]

[Build Status]: https://github.com/fmil95/nucleardawn-decomp/actions/workflows/progress_report.yml/badge.svg?branch=main
[actions]: https://github.com/fmil95/nucleardawn-decomp/actions/workflows/progress_report.yml
[Code Progress]: https://fmil95.github.io/nucleardawn-decomp/badges/all_code.svg
[Function Progress]: https://fmil95.github.io/nucleardawn-decomp/badges/all_functions.svg
[progress]: https://fmil95.github.io/nucleardawn-decomp/

| Name | Purpose | Status |
| --- | --- | --- |
| `SLUS_011.51` | Main executable | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/main_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/main_functions.svg) |
| `gl_00` | Inventory, files and map | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_00_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_00_functions.svg) |
| `gl_01` | Options menu | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_01_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_01_functions.svg) |
| `gl_02` | Title menu | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_02_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_02_functions.svg) |
| `gl_03` | Save data and disc change | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_03_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_03_functions.svg) |
| `gl_04` | Car 1 | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_04_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_04_functions.svg) |
| `gl_05` | Car 2 | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_05_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_05_functions.svg) |
| `gl_06` | Car 3 | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_06_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_06_functions.svg) |
| `gl_07` | Car 4 | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_07_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_07_functions.svg) |
| `gl_08` | Car 5 | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_08_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_08_functions.svg) |
| `gl_09` | Car 6 | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_09_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_09_functions.svg) |
| `gl_10` | Car 7 | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_10_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_10_functions.svg) |
| `gl_11` | Car 8 | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_11_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_11_functions.svg) |
| `gl_12` | Car 9 | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_12_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_12_functions.svg) |
| `gl_13` | Car 10 | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_13_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_13_functions.svg) |
| `gl_14` | Car 11 | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_14_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_14_functions.svg) |
| `gl_15` | Car 12 | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_15_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_15_functions.svg) |
| `gl_16` | Car 13 | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_16_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_16_functions.svg) |
| `gl_17` | Car 15 | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_17_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_17_functions.svg) |
| `gl_18` | Freight train | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_18_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_18_functions.svg) |
| `gl_19` | Church | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_19_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_19_functions.svg) |
| `gl_20` | Car 14 and outside the train | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_20_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_20_functions.svg) |
| `gl_21` | Prisoner scene | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_21_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_21_functions.svg) |
| `gl_22` | Missile stage | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_22_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_22_functions.svg) |
| `gl_23` | Boss stage | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_23_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_23_functions.svg) |
| `gl_24` | Flame thrower boss stage | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_24_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_24_functions.svg) |
| `gl_25` | Enemy stage | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_25_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_25_functions.svg) |
| `gl_26` | Falling ceiling boss stage | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_26_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_26_functions.svg) |
| `gl_27` | Wire cutting stage | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_27_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_27_functions.svg) |
| `gl_28` | News texts and movie test | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_28_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_28_functions.svg) |
| `gl_29` | Helicopter stage | ![Code](https://fmil95.github.io/nucleardawn-decomp/badges/gl_29_code.svg) ![Functions](https://fmil95.github.io/nucleardawn-decomp/badges/gl_29_functions.svg) |

The [progress page](https://fmil95.github.io/nucleardawn-decomp/) also has the history. Overlays are parts of the game code that the executable loads from
`GL.DPF` when they are needed, mostly one per car of the train. PsyQ library objects and data are not counted.

## Setup

Debian/Ubuntu packages: `binutils-mipsel-linux-gnu cpp-mipsel-linux-gnu ninja-build python3-venv curl`

Put the raw `.bin` disc images in the project root or `disks/` (one disc is enough), then:

```bash
tools/setup.sh
.venv/bin/python configure.py
ninja
```

`ninja` ends by comparing every binary with the original. `ninja gl_22` builds just one.

## Binaries

| Target | File | Load address |
| --- | --- | --- |
| `main` | `SLUS_011.51` | `0x80012100` |
| `gl_02`, `gl_04`-`gl_20` | `GL.DPF` entries | `0x800D8BC8` |
| `gl_21`-`gl_29` | `GL.DPF` entries, on top of `gl_20` | `0x800E1800` |
| `gl_00` | `GL.DPF` entry | `0x800FF000` |
| `gl_01`, `gl_03` | `GL.DPF` entries | `0x80133000` |

The game keeps these overlay addresses in a table at `0x80012FCC`. Most overlays start with an ID word.
The end of the executable (`boot`) is start-up code that the overlays later overwrite.

## Layout

- `config/<target>.yaml`: splat config; `symbol_addrs.<target>.txt`: names. Overlays also use the names of `main`.
- `src/<target>/`: C++ sources. `asm/`, `linker/` and `build/` are generated.
- `src/enemy/`: enemy classes that several overlays share. The `enemy.cpp` of an overlay includes the ones it uses.
- `include/` mirrors `src/`: the header of `src/main/human.cpp` is `include/main/human.h`, the one of
  `src/gl_05/boss.cpp` is `include/gl_05/boss.h`, and the parts of an enemy (`src/enemy/ezako_a*.inc.cpp`) share
  `include/enemy/ezako_a.h`. Every source has one. Includes always name the folder: `#include "main/human.h"`.
- The headers directly in `include/` are shared and have no source of their own, such as `common.h` (types), `prim.h`
  (drawing primitives) and `game.h`, which collects what the overlays use of the main program.
- `include/psyq/`: headers of the PsyQ SDK, not part of this repository. Copy the `INCLUDE` folder of PsyQ 4.5 there.
- `config/cxx_syms.txt`: mangled names of the C++ methods of `main` that the overlays call.
- `configure.py`: compiler, flags and per-file exceptions (`Target`), such as `-fwritable-strings` for text tables.

The files in `src/main/` are not the original source files. They are the stretches of code between
identified PsyQ library objects (`psyq/*` in `main.yaml`), and some still contain unidentified library code.
Split them in `main.yaml` as real file boundaries become clear, then rerun `configure.py main`.
splat only creates missing source files; it never overwrites existing ones.

## Style

Braces are Allman style: `{`, `}` and `else` stand on lines of their own. One-line function bodies and lists of values
stay on one line. Indentation is 4 spaces.

## Workflow

```bash
.venv/bin/python tools/decompile.py gl_22 func_800E21BC              # m2c first draft
.venv/bin/python tools/permuter.py gl_22 func_800E21BC --run -j8     # decomp-permuter
```

1. Replace the function's `INCLUDE_ASM` with C++ and run `ninja <target>`.
2. If it doesn't match, keep the C++ and also leave its `INCLUDE_ASM` at the end of the same file, with the mangled
   name. The build then compiles the C++, so vtables stay right, and `tools/nonmatching.py` swaps in the original
   instructions. `NON_MATCHING=1 ninja <target>` (after deleting the object file) builds the C++ version instead.
   `tools/permuter.py --help` explains what the permuter needs.
3. `tools/diff.py` compares a built function with the original.
4. `tools/progress.py` prints the progress. A function counts once no source has an `INCLUDE_ASM` for it, so only push
   code that `ninja` reports as matching. If functions that are still assembly were renamed or moved to another file, run
   `tools/progress.py update` after `ninja` and commit `config/functions.txt`, which has the size of every function.

Rules for matching: no `register`, `volatile` or inline assembly unless the original most likely had it. Only `goto`,
static inlines and `do { } while (0)` may be used to steer the compiler.

Unnamed functions sit in an `extern "C"` block so that `func_XXXXXXXX` stays unmangled. To turn one into a
class member, move it out of the block and put its mangled name in `symbol_addrs`,
e.g. `Update__5Enemy = 0x800E21BC; // type:func`.

## Compiler

GCC 2.8.0, `-O2 -G0 -fno-exceptions -fno-rtti`, with maspsx emulating ASPSX 2.86.

- 2.8.1 gives the same code except for structs of bytes passed in registers (`DiscDrive::func_80050D38`); 2.7.2, 2.91.66 and 2.95.2 did not match.
- ASPSX 2.81 and 2.86 also gave the same result, so the exact version is unconfirmed.
- `main/sound_driver` has checked divisions (`break 7`), unlike all other code, so it is assembled with
  `--expand-div`. It is plain C and may come from a different toolchain.
- A jump table is aligned to 8 bytes in `.rodata`, which often shows where a source file begins.
- `tools/vtables.py` moves each vtable behind the code of its class for some files. The original compiler did this and
  the reason is not known.
- `tools/dmpsx.py` replaces the GTE placeholders of `inline_c.h` with the real commands, like DMPSX of the SDK.
- `tools/order.py` writes the out-of-line copies of inline functions in the order given by `config/inline_order.txt`.
  The original order depends on how the headers were organized, which is not known.
