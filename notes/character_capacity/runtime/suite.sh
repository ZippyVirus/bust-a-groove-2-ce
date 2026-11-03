#!/bin/bash
# The regression set for an image on the task-owned emulator (never 2346). Cold boots, real pad input.
#   suite.sh IMAGE_DIR LABEL [case ...]    cases: rt:<mode> regress:<case> dir
# Results go to logs/<LABEL>/, one log per case; a summary line per case at the end.
IMG="$1"; LABEL="$2"; shift 2
HERE="/c/Bust A Groove 2 CE/notes/character_capacity/runtime"
OUT="$HERE/logs/$LABEL"; mkdir -p "$OUT"
export STRIKE1_MCP_URL=http://127.0.0.1:2361/mcp DUCKSTATION_MCP_URL=http://127.0.0.1:2361/mcp
export BAG2CE_CANDIDATE="C:/Bust a Groove 2 CE/BAG2_build/tests/$IMG" PYTHONIOENCODING=utf-8
cd "$HERE"
CASES=("$@")
[ ${#CASES[@]} -eq 0 ] && CASES=(dir rt:start1p rt:select1p rt:vs rt:debug rt:rows regress:practice regress:danceview regress:pool regress:challenger regress:mirror regress:frida1p)
for c in "${CASES[@]}"; do
  kind="${c%%:*}"; name="${c#*:}"; log="$OUT/${kind}_${name//,/_}.log"
  case "$kind" in
    rt) timeout 560 python rt.py ${name//,/ } > "$log" 2>&1 ;;
    regress) timeout 420 python regress.py "$name" > "$log" 2>&1 ;;
    dir) timeout 120 python dir_check.py > "$log" 2>&1 ;;
    *) timeout 900 python "$name" > "$log" 2>&1 ;;
  esac
  code=$?
  echo "$c exit=$code pass=$(grep -c '^PASS' "$log") fail=$(grep -c '^FAIL' "$log") $(tail -1 "$log" | cut -c1-110)" | tee -a "$OUT/SUMMARY.txt"
done
sha256sum "/c/Bust A Groove 2 CE/BAG2_build/tests/$IMG/BAG2CE_USA.bin" | tee -a "$OUT/SUMMARY.txt"
