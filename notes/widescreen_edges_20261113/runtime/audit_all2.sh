cd "$(dirname "$0")"
export BAG2CE_CANDIDATE="C:/Bust a Groove 2 CE/BAG2_build/archive/tests/ws-edges-fix2"
for s in 0 1 2 3 4 6 7 8 9 10 11 13 14 15 16 17 18 20 21; do
  python audit.py $s all2_$s 8 7 > audit_all2_$s.log 2>&1 || echo "stage $s failed" >> audit_all2_summary.txt
done
echo done >> audit_all2_summary.txt
