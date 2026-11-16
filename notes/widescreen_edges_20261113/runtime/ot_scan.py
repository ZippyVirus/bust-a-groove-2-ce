"""Parse a captured ordering table (e2_ot.py) fully: per-polygon xy bounds, GPU-limit and wedge-coverage tests.
usage: ot_scan.py <stem> [px py]   (px,py: buffer-space point, printed with every polygon whose triangle contains it)"""
import sys, json, struct
from pathlib import Path
stem = Path(sys.argv[1]); ram = stem.with_suffix('.ram').read_bytes(); regs = json.loads(stem.with_suffix('.regs.json').read_text())
W = lambda a: struct.unpack_from('<I', ram, a & 0x1FFFFF)[0]
def s16(v): return v - 0x10000 if v & 0x8000 else v
head = int(regs['a0'], 16)
PLEN = {0x20:4,0x24:7,0x30:6,0x34:9,0x28:5,0x2C:9,0x38:8,0x3C:12}
def vtx(cmd):
    g = cmd & 0x10; t = cmd & 4; n = 4 if cmd & 8 else 3
    idx = 1; out = []
    for i in range(n):
        if i and g: idx += 1
        out.append(idx); idx += 1 + (1 if t else 0)
    return out
polys = []; addr = head; seen = 0
while seen < 300000:
    seen += 1; tag = W(addr); size = tag >> 24
    w = [W(addr+4+4*i) for i in range(size)]; off = 0
    while off < size:
        cmd = w[off] >> 24
        c = cmd & ~3 if 0x20 <= cmd < 0x40 else cmd
        if c in PLEN:
            pl = PLEN[c]; pw = w[off:off+pl]
            vs = [(s16(pw[i] & 0xFFFF), s16(pw[i] >> 16)) for i in vtx(c)]
            polys.append(dict(addr=hex(addr), cmd=c, v=vs, tex=bool(c & 4), size=size, semi=bool(cmd & 2)))
            off += pl
        else:
            off += 1
    nxt = tag & 0xFFFFFF
    if nxt == 0xFFFFFF: break
    addr = nxt | 0x80000000
print('polys', len(polys))
def bbox(p):
    xs = [v[0] for v in p['v']]; ys = [v[1] for v in p['v']]; return min(xs), max(xs), min(ys), max(ys)
big = [p for p in polys if (bbox(p)[1]-bbox(p)[0] > 1023) or (bbox(p)[3]-bbox(p)[2] > 511)]
sat = [p for p in polys if any(abs(x) >= 1023 or abs(y) >= 1023 for x, y in p['v'])]
print('GPU-limit (w>1023 or h>511):', len(big)); print('vertex |xy|>=1023 (GTE saturated):', len(sat))
for p in big[:20]: print('  big', p['addr'], hex(p['cmd']), p['v'])
def inside(pt, tri):
    (x, y) = pt; s = 0
    for i in range(3):
        a, b = tri[i], tri[(i+1) % 3]; d = (b[0]-a[0])*(y-a[1])-(b[1]-a[1])*(x-a[0]); s += (d > 0) - (d < 0)
    return abs(s) == 3 or (s in (2,-2) and False)
if len(sys.argv) > 3:
    pt = (int(sys.argv[2]), int(sys.argv[3]))
    for oy in (0, 240):
        hits = []
        for p in polys:
            v = p['v']; tris = [v[:3]] + ([[v[1], v[2], v[3]]] if len(v) == 4 else [])
            if any(inside((pt[0], pt[1]+oy), t) for t in tris): hits.append(p)
        print('point', pt, 'y+', oy, 'covered by', len(hits))
        for p in hits[-6:]: print('   ', p['addr'], hex(p['cmd']), p['v'])
json.dump(polys, open(stem.with_suffix('.polys.json'), 'w'))
