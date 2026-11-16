#!/bin/bash
# Picture-identity audit of the live patch on the reference image: every stage the Debug picker offers.
# usage: audit_all.sh   (from the worktree root; results ab_audit_<tag>.json, logs audit_<tag>.log)
PY=/c/Users/NinSe/AppData/Local/Python/pythoncore-3.14-64/python.exe
R=notes/widescreen_perf_20261115/runtime
run() { $PY $R/ab.py audit $1 $2 $3 $4 $5 > $R/audit_$2.log 2>&1; tail -1 $R/audit_$2.log; }
run 5 s5_ws1_final 1 30 3
run 5 s5_ws0_final 0 16 4
run 2 s2_ws1_final 1 16 4
run 2 s2_ws0_final 0 16 4
for s in 0 1 3 4 6 7 8 9 10 11; do run $s all${s}_ws1 1 8 5; done
for s in 13 14 15 16 17 18 20 21 22 23 24 25; do run $s all${s}_ws1 1 6 5; done
