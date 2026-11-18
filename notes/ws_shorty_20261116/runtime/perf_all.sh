#!/bin/sh
# before (current candidate copy) vs after (this branch), WIDESCREEN on, accurate CPU, 100 s
PY=/c/Users/NinSe/AppData/Local/Python/bin/python.exe
for run in 1 2; do
for img in ref new; do
  if [ $img = ref ]; then export BAG2CE_CANDIDATE="C:/workspace/ws-shorty-20261116/BAG2_build/tests/ws-shorty-ref"; else export BAG2CE_CANDIDATE="C:/workspace/ws-shorty-20261116/BAG2_build/tests/ws-shorty"; fi
  for st in 2 5; do
    timeout 400 $PY perf.py $st ${img}_s${st}_r$run 1 1 100 2>&1 | tail -1
  done
done
done
