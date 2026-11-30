#!/bin/bash
# mwcc_irodump.sh FILE.c [mwcc flags]: compile FILE.c with a diagnostic copy of mwccps2 3.0b52 that
# writes CodeWarrior's IR optimiser (IRO) log to ./<FILE>.log (in the current directory).
#
# The copy is the stock compiler with one byte changed: file offset 0xD46A8, 00 -> 01, the
# immediate of `mov byte ptr [0x5B7FA7], 0` at 0x4D52A2, which is the IRO log switch that the
# release build always clears. The object it writes is the stock compiler's (never use the copy
# for the build all the same).
#
# The log has, per function, what the passes decide: propagations, common subexpressions, and
# for every loop "Loop includes", exits/tails, the induction variable, why a loop is or is not
# removed (CanRemoveRedundantLoop), and "IRO_DoCommonLoopTransformations:transforming loop with
# header N" for each loop that gets invariant motion / strength reduction / rotation.
# With `#pragma opt_alwaysdumpopts on` at the top of FILE.c it also holds the whole IR (flowgraph
# nodes with their linear IR) after every pass: "Dumping function F after IRO_<pass>".
# The backend's own dumps ("After code selection", "After schedule before", ...) are compiled
# out of this build: only the pass names are left.
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
DIAG=$ROOT/build/mwdiag
if [ ! -f "$DIAG/mwccps2.exe" ]; then
    mkdir -p "$DIAG"
    cp "$ROOT"/tools/cc/mwcps2-3.0b52-030722/* "$DIAG"/
    printf '\x01' | dd of="$DIAG/mwccps2.exe" bs=1 seek=$((0xD46A8)) conv=notrunc status=none
fi
INCS="-I$ROOT/include -I$ROOT/src/game"
for d in "$ROOT"/src/sce/*/; do INCS="$INCS -I${d%/}"; done
F=$1; shift
MWCIncludes=$ROOT/include timeout 600 "$ROOT/tools/cc/wibo" "$DIAG/mwccps2.exe" -c -nostdinc ${OPT:--O4,p} "$@" $INCS \
    -o "/tmp/irodump_$(basename "$F" .c).o" "$F"
echo "wrote $(basename "$F" .c).log"
