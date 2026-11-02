#!/bin/bash
# Full combined regression on the private emulator (2351) against the test image. Never touches 2346.
cd "$(dirname "$0")/../.." || exit 9
export PYTHONIOENCODING=utf-8
D=notes/integration_flash_20261101
python $D/guidance_runtime.py > $D/guidance.log 2>&1; echo "guidance exit=$?"
grep -E "^PASS" $D/guidance.log | cut -c1-30
for c in release1p release2p frida1p practice danceview pool debug challenger mirror; do
  python $D/select_runtime.py $c > $D/select_$c.log 2>&1; rc=$?
  echo "select $c exit=$rc $(tail -1 $D/select_$c.log | cut -c1-90)"
done
