import sys, struct, importlib.util, collections
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[3] / 'tools'))
import bust2inv as inv
import overlays as ov
data = open(sys.argv[1], 'rb').read()
rows = []; inv.walk(data, '', rows)
res = collections.defaultdict(list)
for path, k, n, b in rows:
    if k != 'DBI_' or path.count('/') < 2: continue
    body, bss = struct.unpack_from('<II', b, 4)
    W = ov.words(b[12:12+body])
    # base by jal votes in the high window
    base, score, nj = ov.detect_base(b[12:12+body], lo=0x801C0000, hi=0x80200000)
    if base is None: continue
    res[base].append((path, body, bss, base + body + bss))
for base in sorted(res):
    L = res[base]
    if len(L) < 2: continue
    mx = max(L, key=lambda r: r[3])
    print(f'base {base:08X}: {len(L)} overlays, max end {mx[3]:08X} ({mx[0]} body {mx[1]} bss {mx[2]})')
    for r in sorted(L, key=lambda r: -r[3])[:6]:
        print(f'    {r[0]:14s} body {r[1]:6d} bss {r[2]:6d} end {r[3]:08X}')
