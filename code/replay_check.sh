#!/usr/bin/env bash
# Compile the integer certifier at -O0 and -O2, count fused multiply-add and
# hardware square root instructions in both programs, run both, and compare the
# SHA-256 of the two outputs.  Standard output is recorded in replay_record.txt.
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
B="$HERE/build"
mkdir -p "$B"
for level in O0 O2; do
  gcc -std=gnu99 -Wall -Wextra -ffp-contract=off -mno-fma -fno-builtin "-$level" \
    "$HERE/eig_ratio_certifier.c" -o "$B/replay_$level"
  objdump -d --no-show-raw-insn "$B/replay_$level" > "$B/replay_$level.asm"
  fma=$(grep -ciE '\bv?fn?m(add|sub)' "$B/replay_$level.asm" || true)
  root=$(grep -ciE '\bv?r?sqrt[sp][sd]\b|\bfsqrt\b' "$B/replay_$level.asm" || true)
  "$B/replay_$level" > "$B/replay_$level.txt"
  sum=$(sha256sum < "$B/replay_$level.txt" | cut -d' ' -f1)
  echo "-$level FMA=$fma hardware_sqrt=$root output SHA-256 $sum"
  [ "$fma" = 0 ] && [ "$root" = 0 ]
done
cmp "$B/replay_O0.txt" "$B/replay_O2.txt"
cmp "$B/replay_O2.txt" "$HERE/expected_output.txt"
echo "-O0 == -O2, and both equal expected_output.txt"
