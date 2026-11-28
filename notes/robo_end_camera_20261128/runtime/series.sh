#!/usr/bin/env bash
# Cold-boot series on one test image (2026-11-28): result shots on stage 25 and stage 11, one and two giants.
# usage: series.sh IMAGE_DIR PREFIX
cd "$(dirname "$0")"
export BAG2CE_CANDIDATE="$1"; P="$2"
export END_SECONDS=18 END_PROBE=801de99c,801df2d4
run() { tag="$1"; shift; echo "=== $tag $*"; END_P1_KEYS="$KEYS" timeout 900 python end_rec.py ce "$1" "$2" "$3" "${P}_$tag" "$4" "$5" > "out_${P}_$tag.log" 2>&1; echo "exit $?"; grep -v "'t'" "out_${P}_$tag.log" | cut -c1-200; }
KEYS=   run s25_tiny_wins  22 11 25 30000 10000
KEYS=   run s25_giant_wins 22 11 25 10000 30000
KEYS=L1 run s25_two_giants 11 11 25 30000 10000
KEYS=   run s25_no_giant    0  2 25 30000 10000
unset END_PROBE
KEYS=   run s11_columbo    12 11 11 38130 6870
KEYS=L1 run s11_two_giants 11 11 11 30000 10000
