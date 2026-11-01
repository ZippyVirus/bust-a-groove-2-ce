#!/bin/bash
# Stop this task's private emulation, rebuild the isolated image, report honestly.
cd "$(dirname "$0")/../.." || exit 9
export BAG2CE_MAIN="$(pwd -W)" PYTHONIOENCODING=utf-8
OUT="$BAG2CE_MAIN/BAG2_build/tests/command-bar-fill-fix"
python - <<'PY'
import sys
sys.path[:0] = ['notes/command_bar_fill_20261101', 'tools']
import mcp_client
with mcp_client.NativeMCP() as c:
    c.call('shutdown_system', dict(save_resume_state=False))
    print('private emulator', mcp_client.CLIENT['url'], 'shut down')
PY
for i in $(seq 1 25); do
  python tools/ce_build.py build --experiment community --out "$OUT" > BAG2_build/build.log 2>&1
  rc=$?
  [ $rc -eq 0 ] && break
  grep -q "is busy" BAG2_build/build.log || break
  sleep 20
done
echo "attempts=$i build_exit=$rc"
[ $rc -eq 0 ] || { grep -E "^(FAIL|ERROR)|Error" BAG2_build/build.log | cut -c1-200 | tail -12; exit $rc; }
tail -2 BAG2_build/build.log | cut -c1-160
head -2 BAG2_build/tests/command-bar-fill-fix/BUILD.json
