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
- `src/<target>/`: C++ sources. `asm/`, `linker/` and `build/` are generated.
- `configure.py`: compiler, flags and per-file exceptions (`Target`).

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
2. If it doesn't match, keep the C++ in `#ifdef NON_MATCHING` with the `INCLUDE_ASM` in `#else`.
   `tools/permuter.py --help` explains what the permuter needs.

Unnamed functions sit in an `extern "C"` block so that `func_XXXXXXXX` stays unmangled. To turn one into a
class member, move it out of the block and put its mangled name in `symbol_addrs`,
e.g. `Update__5Enemy = 0x800E21BC; // type:func`.

## Compiler

GCC 2.8.1, `-O2 -G0 -fno-exceptions -fno-rtti`, with maspsx emulating ASPSX 2.86.

- 2.8.0 and 2.8.1 gave the same code for all functions tried; 2.7.2, 2.91.66 and 2.95.2 did not match.
- ASPSX 2.81 and 2.86 also gave the same result, so the exact version is unconfirmed.
- `main/main_80021AB4` has checked divisions (`break 7`), unlike all other code. It may come from a different
  toolchain; none of its functions has been matched yet.
