"""Print the lines of a listing between two addresses.  usage: rng.py <listing> <lo> <hi>"""
import sys
lo, hi = int(sys.argv[2], 16), int(sys.argv[3], 16)
for ln in open(sys.argv[1], encoding='utf-8-sig', errors='replace'):
    try:
        a = int(ln[:8], 16)
    except ValueError:
        continue
    if lo <= a < hi:
        sys.stdout.write(ln)

