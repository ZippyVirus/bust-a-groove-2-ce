#!/bin/bash
# Ending / effect-module checks on the combat tip build (NEW CE helper, 2026-11-26). One emulator, in sequence.
B=BAG2_build/tests/combat-tip; R=notes/combat_ending_check_20261125/runs; T=notes/combat_ending_check_20261125/tools
mkdir -p $R
run() { name=$1; shift; echo "[$(date +%H:%M:%S)] $name"; timeout 2700 python -u "$@" > $R/$name.log 2>&1; echo "[$(date +%H:%M:%S)] $name exit $? $(grep -E 'VERDICT|verdict\"|ENDING DONE' $R/$name.log | tail -2 | tr '\n' ' ' | cut -c1-220)"; }
run ending_heat   $T/ending_probe.py $B $R/ending_heat --minutes 8
run vs_fx         $T/mm_check.py $B $R/vs_fx vs 0 0 7 --cpu-vs --match-seconds 30
run campaign      $T/mm_check.py $B $R/campaign campaign --skip --minutes 40
echo "[$(date +%H:%M:%S)] runs done"
