#!/usr/bin/env bash
# One command from a fresh checkout to a verified build:
#   tools/setup.sh        when the venv or toolchain is missing
#   tools/extract_elf.py  when baserom/jp/ is missing (disc at baserom/sta_jp.iso)
#   tools/split.py        when asm/ is missing
#   tools/gen_ninja.py + ninja
#
# It links retail's bytes and checks the ROM SHA-1.
set -euo pipefail
cd "$(dirname "$0")"
for a in "$@"; do
    if [[ $a == --matching ]]; then
        echo "build.sh: --matching is gone: matching is the only build" >&2
        exit 2
    fi
done
[[ -x .venv/bin/python && -x tools/cc/binutils-2.10-ee/bin/ld ]] || tools/setup.sh
[[ -f baserom/jp/sta.rom ]] || .venv/bin/python tools/extract_elf.py "$@"
[[ -d asm ]] || .venv/bin/python tools/split.py
.venv/bin/python tools/gen_ninja.py
exec .venv/bin/ninja
