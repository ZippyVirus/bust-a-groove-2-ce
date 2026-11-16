#!/bin/sh
# Final measurements of the second session (2026-11-15): perf.py, 100 s Debug Stage Select matches, accurate CPU,
# cold boots, stages 2 and 5, WIDESCREEN on and off, two runs each, for one image. Emulator A runs Comet, B Shorty.
#   perf_batch.sh <image dir> <tag prefix>
cd "$(dirname "$0")"
PY=C:/Users/NinSe/AppData/Local/Python/pythoncore-3.14-64/python.exe
export BAG2CE_CANDIDATE="$1"
P=$2
( for run in 1 2; do for ws in 1 0; do $PY perf.py 2 ${P}_s2_ws${ws}_r$run $ws 1 100 >> perf_batch_${P}.log 2>&1; done; done ) &
( export WSPERF_B=1; for run in 1 2; do for ws in 1 0; do $PY perf.py 5 ${P}_s5_ws${ws}_r$run $ws 1 100 >> perf_batch_${P}.log 2>&1; done; done ) &
wait
$PY summarize.py perf_${P}_*.json
