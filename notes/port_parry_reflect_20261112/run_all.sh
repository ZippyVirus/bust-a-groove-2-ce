#!/bin/bash
# Every port in turn on the task-owned emulator (port 2397); one log + results JSON per port in runtime/.
cd "$(dirname "$0")"
export BAG2CE_MAIN="$(cd ../.. && pwd)"
for port in "Hamm" "Burger Dog" "Gas-O" "Heat (BAG1)" "Strike (BAG1)" "Kelly (BAG1)" "Shorty (BAG1)" "Pinky" "Frida"; do
  tag=$(echo "$port" | tr -d ' ()' | tr 'A-Z' 'a-z')
  echo "=== $port" 
  timeout 1500 python reflect_rt.py "$port" 3 > "runtime/$tag.log" 2>&1
  echo "EXIT $? $port"
  grep -E "^(PASS|FAIL|ALL PASS|FAILED)" "runtime/$tag.log"
done
echo "ALL PORTS DONE"
