#!/usr/bin/env bash
# One-time setup: Python venv, tool submodules, PSX gcc 2.8.0, disc extraction.
# Other compilers for experiments: tools/setup.sh 2.8.1 2.7.2 ...
set -euo pipefail
cd "$(dirname "$0")/.."

OLD_GCC=0.17   # https://github.com/decompals/old-gcc/releases

for tool in mipsel-linux-gnu-{as,ld,objcopy,cpp} ninja curl; do
    command -v "$tool" >/dev/null || { echo "missing: $tool (apt install binutils-mipsel-linux-gnu cpp-mipsel-linux-gnu ninja-build curl)"; exit 1; }
done

git submodule update --init
[ -d .venv ] || python3 -m venv .venv
.venv/bin/pip install -q -r requirements.txt

for v in 2.8.0 "$@"; do
    [ -x "tools/gcc-$v/cc1plus" ] && continue
    mkdir -p "tools/gcc-$v"
    curl -sSfL "https://github.com/decompals/old-gcc/releases/download/$OLD_GCC/gcc-$v-psx.tar.gz" \
        | tar xz -C "tools/gcc-$v"
done

.venv/bin/python tools/extract.py
echo "setup done; next: .venv/bin/python configure.py && ninja"
