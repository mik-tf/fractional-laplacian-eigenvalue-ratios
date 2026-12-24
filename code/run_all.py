#!/usr/bin/env python3
"""Rebuild and rerun every computation of the paper.

  1  compile eig_ratio_certifier.c with GCC at -O0 and -O2, run both programs,
     and compare each output byte by byte with expected_output.txt
  2  disassemble both programs and check that they contain no floating-point
     arithmetic, square root, fused multiply-add or x87 instruction
  3  run the exact recheck crosscheck_sturm.py and compare its output with
     expected_crosscheck.txt

Build products go to code/build/.  The last line is ALL PASS or FAILED.
"""
import hashlib
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
BUILD = HERE / "build"
FLAGS = ["-std=gnu99", "-Wall", "-Wextra", "-ffp-contract=off", "-mno-fma", "-fno-builtin"]
FLOATING = re.compile(
    r"^(v?(add|sub|mul|div|sqrt|min|max|cmp\w*|u?comi|round|rcp|rsqrt|hadd|hsub|addsub|dp)"
    r"(ss|sd|ps|pd)|v?cvt\w+|vfn?m\w+|f\w+)$")
ok = True


def check(good, text):
    global ok
    ok = ok and good
    print(("ok    " if good else "FAIL  ") + text, flush=True)


def run(cmd):
    return subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, check=False)


BUILD.mkdir(exist_ok=True)
expected = (HERE / "expected_output.txt").read_bytes()
for level in ("-O0", "-O2"):
    exe = BUILD / ("eig_ratio_certifier" + level)
    made = run(["gcc", *FLAGS, level, str(HERE / "eig_ratio_certifier.c"), "-o", str(exe)])
    check(made.returncode == 0 and not made.stdout, "compile at %s without warnings" % level)
    if made.returncode:
        print(made.stdout.decode(errors="replace"))
        continue
    out = run([str(exe)])
    check(out.returncode == 0 and out.stdout == expected,
          "output at %s equals expected_output.txt, SHA-256 %s"
          % (level, hashlib.sha256(out.stdout).hexdigest()))
    text = run(["objdump", "-d", "--no-show-raw-insn", str(exe)])
    ops = [line.split("\t")[1].split() for line in text.stdout.decode().splitlines()
           if line.count("\t") >= 1]
    ops = [o[0] for o in ops if o]
    bad = sorted({o for o in ops if FLOATING.match(o)})
    check(text.returncode == 0 and len(ops) > 1000 and not bad,
          "no floating-point arithmetic among %d instructions at %s %s"
          % (len(ops), level, " ".join(bad)))

recheck = run([sys.executable, str(HERE / "crosscheck_sturm.py")])
check(recheck.returncode == 0
      and recheck.stdout == (HERE / "expected_crosscheck.txt").read_bytes(),
      "exact recheck by root counts equals expected_crosscheck.txt")
print("ALL PASS" if ok else "FAILED")
sys.exit(0 if ok else 1)
