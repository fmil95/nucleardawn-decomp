#!/usr/bin/env bash
# PsyQ-style compile: cpp -> cc1/cc1plus (PSX gcc) -> maspsx (ASPSX emulation) -> GNU as
# usage: cc.sh <in.c|in.cpp> <out.o> <gcc-dir> <aspsx-version> <G> -- <cflags...>
# MASPSX_FLAGS: extra maspsx options, e.g. --expand-div for checked divisions.
# MOVE_VTABLES=1: put every vtable behind the code of its class (tools/vtables.py).
# MOVE_VTABLES=2: put them before the inline functions at the end of the file.
# MOVE_VTABLES=<function>: put them behind this function.
# NON_MATCHING=1: keep the compiled code of functions that also have an INCLUDE_ASM (tools/nonmatching.py).
# The flag -mtext-rodata (removed here) moves .data to .rodata: text tables that were linked among the read-only data.
# With PREPROCESSED=1 the input is already preprocessed (used by the permuter).
set -euo pipefail
in=$1 out=$2 gcc=$3 aspsx=$4 g=$5; shift 5; [[ ${1-} == -- ]] && shift
text_rodata= flags=()
for flag; do if [[ $flag == -mtext-rodata ]]; then text_rodata=1; else flags+=("$flag"); fi; done
set -- "${flags[@]}"
here=$(cd "$(dirname "$0")" && pwd)

if [[ $in == *.cpp ]]; then
    cc1=$gcc/cc1plus lang=(-D__cplusplus -D_LANGUAGE_C_PLUS_PLUS)
else
    cc1=$gcc/cc1 lang=(-D_LANGUAGE_C -DLANGUAGE_C)
fi

preprocess() {
    if [[ -n ${PREPROCESSED-} ]]; then cat "$in"; return; fi
    mipsel-linux-gnu-cpp -x c -Iinclude -Iinclude/psyq -undef -nostdinc -Wno-endif-labels \
        -D__GNUC__=2 -Dmips -D__mips__ -D__mips -Dpsx -D__psx__ -D__psx -D_PSYQ -D__EXTENSIONS__ -D_MIPSEL -DINCLUDE_ASM_USE_MACRO_INC=1 \
        "${lang[@]}" ${NON_MATCHING:+-DNON_MATCHING} ${CPPFLAGS-} -MMD -MF "$out.d" -MT "$out" "$in"
}

preprocess \
  | "$cc1" -quiet -mcpu=3000 -mgas -msoft-float -fgnu-linker -G"$g" "$@" \
  | if [[ -n $text_rodata ]]; then sed 's/^\t\.data$/\t.rdata/'; else cat; fi \
  | "${PYTHON:-python3}" "$here/dmpsx.py" \
  | "${PYTHON:-python3}" "$here/nonmatching.py" \
  | "${PYTHON:-python3}" "$here/order.py" "$in" \
  | if [[ -n ${MOVE_VTABLES-} ]]; then "${PYTHON:-python3}" "$here/vtables.py" "$in"; else cat; fi \
  | "${PYTHON:-python3}" "$here/maspsx/maspsx.py" --aspsx-version="$aspsx" ${MASPSX_FLAGS-} -G"$g" \
  | mipsel-linux-gnu-as -EL -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -G0 -o "$out"
