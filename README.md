# Covert Ops: Nuclear Dawn decompilation

Matching decompilation of **Covert Ops: Nuclear Dawn (USA)** for the PlayStation. The build
recreates the executable (`SLUS_011.51`, identical to disc 2's `SLUS_011.57`) and its
30 code overlays byte-for-byte. No game data is included; you need your own disc images.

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
- `src/<target>/`: C++ sources, one header per source file. `asm/`, `linker/` and `build/` are generated.
- `src/enemy/`: enemy classes that several overlays share. The `enemy.cpp` of an overlay includes the ones it uses;
  their declarations are in `include/ezako_*.h`.
- `include/`: types of the main program (`game.h`), of the stages (`stage.h`) and of the enemies (`enemy.h`).
- `include/psyq/`: headers of the PsyQ SDK, not part of this repository. Copy the `INCLUDE` folder of PsyQ 4.5 there.
- `config/cxx_syms.txt`: mangled names of the C++ methods of `main` that the overlays call.
- `configure.py`: compiler, flags and per-file exceptions (`Target`), such as `-fwritable-strings` for text tables.

The files in `src/main/` are not the original source files. They are the stretches of code between
identified PsyQ library objects (`psyq/*` in `main.yaml`), and some still contain unidentified library code.
Split them in `main.yaml` as real file boundaries become clear, then rerun `configure.py main`.
splat only creates missing source files; it never overwrites existing ones.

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

Rules for matching: no `register`, `volatile` or inline assembly unless the original most likely had it. Only `goto`,
static inlines and `do { } while (0)` may be used to steer the compiler.

Unnamed functions sit in an `extern "C"` block so that `func_XXXXXXXX` stays unmangled. To turn one into a
class member, move it out of the block and put its mangled name in `symbol_addrs`,
e.g. `Update__5Enemy = 0x800E21BC; // type:func`.

## Compiler

GCC 2.8.1, `-O2 -G0 -fno-exceptions -fno-rtti`, with maspsx emulating ASPSX 2.86.

- 2.8.0 and 2.8.1 gave the same code for all functions tried; 2.7.2, 2.91.66 and 2.95.2 did not match.
- ASPSX 2.81 and 2.86 also gave the same result, so the exact version is unconfirmed.
- `main/main_80021AB4` has checked divisions (`break 7`), unlike all other code. It may come from a different
  toolchain (a sound driver); none of its functions has been matched yet.
- A jump table is aligned to 8 bytes in `.rodata`, which often shows where a source file begins.
- `tools/vtables.py` moves each vtable behind the code of its class for some files. The original compiler did this and
  the reason is not known.
- `tools/dmpsx.py` replaces the GTE placeholders of `inline_c.h` with the real commands, like DMPSX of the SDK.
- `tools/order.py` writes the out-of-line copies of inline functions in the order given by `config/inline_order.txt`.
  The original order depends on how the headers were organized, which is not known.
