#!/usr/bin/env bash
# Final cold-boot series (2026-11-28) on robocam3, then the base candidate's Fever on stage 25 for comparison.
cd "$(dirname "$0")"
W="C:/Bust a Groove 2 CE/.claude/worktrees/interesting-allen-fa8843/BAG2_build"
run() { tag="$1"; shift; echo "=== $tag $*"; END_P1_KEYS="$KEYS" timeout 900 python end_rec.py ce "$1" "$2" "$3" "${P}_$tag" "$4" "$5" > "out_${P}_$tag.log" 2>&1; echo "exit $?"; grep -v "'t'" "out_${P}_$tag.log" | cut -c1-200; }
export BAG2CE_CANDIDATE="$W/tests/robocam3"; P=fix3
export END_SECONDS=18 END_PROBE=801de99c,801df2d4
KEYS=   run s25_tiny_wins  22 11 25 30000 10000
KEYS=   run s25_giant_wins 22 11 25 10000 30000
KEYS=L1 run s25_two_giants 11 11 25 30000 10000
KEYS=   run s25_no_giant    0  2 25 30000 10000
unset END_PROBE
KEYS=   run s11_columbo    12 11 11 38130 6870
KEYS=L1 run s11_two_giants 11 11 11 30000 10000
export BAG2CE_CANDIDATE="$W/candidate"; P=base
KEYS=   run s25_tiny_wins  22 11 25 30000 10000
