#!/bin/bash
# The merged candidate test image (candidate-20261110 + parry reflect), task-owned emulator 2397.
cd "$(dirname "$0")"
export BAG2CE_MAIN="$(cd ../.. && pwd)"
export BAG2CE_CANDIDATE="$BAG2CE_MAIN/BAG2_build/tests/candidate-reflect-20261113"
mkdir -p runtime/merged
for port in "Hiro (BAG1)" "Hamm" "Frida" "Gas-O"; do
  tag=$(echo "$port" | tr -d ' ()' | tr 'A-Z' 'a-z')
  echo "=== $port"
  timeout 1500 python reflect_rt.py "$port" 3 > "runtime/merged/$tag.log" 2>&1
  echo "EXIT $? $port"; grep -E "^(PASS|FAIL|ALL PASS|FAILED)" "runtime/merged/$tag.log"
  cp "runtime/${tag}_results.json" "runtime/merged/${tag}_results.json" 2>/dev/null
done
timeout 400 python campaign_rt.py 8 2 > runtime/merged/campaign.log 2>&1; echo "EXIT $? campaign"; tail -1 runtime/merged/campaign.log
echo "ALL DONE"
