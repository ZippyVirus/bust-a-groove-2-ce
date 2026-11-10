#!/bin/sh
# Combined candidate regressions (2026-11-10), task emulator 2373 on BAG2_build/candidate. Cold boots, private card.
#   sh candidate_checks.sh > candidate/run.log 2>&1
cd "$(dirname "$0")"
export SHORTY1_MCP_URL=http://127.0.0.1:2373/mcp KELLY1_MCP_URL=http://127.0.0.1:2373/mcp DUCKSTATION_MCP_URL=http://127.0.0.1:2373/mcp
export BAG2CE_CANDIDATE="C:/Bust a Groove 2 CE/BAG2_build/candidate"
run() { echo "=== $*"; python "$@"; }
run shorty_rt.py soundtrack
run shorty_rt.py rosterdebug
run shorty_rt.py jpsong
run shorty_rt.py rostervs
run shorty_rt.py roster1p
run shorty_rt.py rostercpu
run shorty_rt.py rostermirror
run shorty_rt.py natives
run feverend.py
run feverend.py jp
run columbo_full.py
run kelly_hair.py
run shorty_rt.py endingxa
run shorty_rt.py ports
run bonus_combined.py shorty1 comet heat1 strike1 kelly1 frida hamm pinky gaso hiro_p2
run kelly_tracks.py
( cd ../../kelly1_port/runtime && run kelly_rt.py rosterdebug; run kelly_rt.py roster1p; run kelly_rt.py rostervs )
