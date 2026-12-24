#!/usr/bin/env bash
# Compile the integer certifier into code/build/ and run it.
# Its standard output must equal expected_output.txt.
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$HERE/build"
gcc -std=gnu99 -Wall -Wextra -ffp-contract=off -mno-fma -fno-builtin -O2 \
  "$HERE/eig_ratio_certifier.c" -o "$HERE/build/certifier"
"$HERE/build/certifier"
