#!/bin/bash
# The shared candidate (BAG2_build/candidate, 6795ecb: candidate + parry reflect + Kitty-N (1G)), task-owned emulator 2397.
cd "$(dirname "$0")"
export BAG2CE_MAIN="$(cd ../.. && pwd)"
export BAG2CE_CANDIDATE="$BAG2CE_MAIN/BAG2_build/candidate"
mkdir -p runtime/candidate
for port in "Hiro (BAG1)" "Hamm"; do
  tag=$(echo "$port" | tr -d ' ()' | tr 'A-Z' 'a-z')
  echo "=== $port"
  timeout 1500 python reflect_rt.py "$port" 3 > "runtime/candidate/$tag.log" 2>&1
  echo "EXIT $? $port"; grep -E "^(PASS|FAIL|ALL PASS|FAILED)" "runtime/candidate/$tag.log"
  cp "runtime/${tag}_results.json" "runtime/candidate/${tag}_results.json" 2>/dev/null
done
echo "ALL DONE"
