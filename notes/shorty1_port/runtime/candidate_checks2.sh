#!/bin/sh
# Candidate with the Burger Dog floor fix merged (2026-11-10): his checks and a regression subset.
#   sh candidate_checks2.sh > candidate/run2.log 2>&1
cd "$(dirname "$0")"
export SHORTY1_MCP_URL=http://127.0.0.1:2373/mcp KELLY1_MCP_URL=http://127.0.0.1:2373/mcp BDOG_MCP_URL=http://127.0.0.1:2373/mcp DUCKSTATION_MCP_URL=http://127.0.0.1:2373/mcp
export BAG2CE_CANDIDATE="C:/Bust a Groove 2 CE/BAG2_build/candidate"
run() { echo "=== $*"; python "$@"; }
( cd ../../bdog_port/runtime && run float/verify.py cand_hamm && run float/verify.py cand_native 0 && run bdog_rt.py rostervs; run bdog_rt.py roster1p )
run shorty_rt.py rosterdebug
run shorty_rt.py roster1p
run shorty_rt.py rostervs
run shorty_rt.py natives
run columbo_full.py
run feverend.py
run kelly_tracks.py
run kelly_hair.py
run shorty_rt.py ports
run bonus_combined.py shorty1 hamm kelly1
