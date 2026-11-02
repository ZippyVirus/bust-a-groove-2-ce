"""Walk a captured ordering table (ot_capture.py) and summarise primitives.

Reports, per OT bucket range, counts of GP0 primitive kinds and their screen-x
extents, so 2D (HUD/menu) packets can be told apart from projected 3D packets.
Usage: python ot_walk.py <stem> [--dump BUCKET_LO BUCKET_HI]
"""
import json
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

stem = Path(sys.argv[1])
ram = stem.with_suffix('.ram').read_bytes()
regs = json.loads(stem.with_suffix('.regs.json').read_text())
head = int(regs['a0'], 16)
OT_BASE = head - 0x3FFC  # OT[0]; OT[-1] (head - 0x4000) links to the top table


def word(addr):
    return struct.unpack_from('<I', ram, addr & 0x1FFFFF)[0]


def kind(cmd):
    if 0x20 <= cmd < 0x40:
        gouraud, quad, tex = cmd & 0x10, cmd & 0x08, cmd & 0x04
        return ('G' if gouraud else 'F') + ('T' if tex else '') + ('4' if quad else '3')
    if 0x40 <= cmd < 0x60:
        return 'LINE'
    if 0x60 <= cmd < 0x80:
        return {0: 'TILE', 1: 'TILE1', 2: 'TILE8', 3: 'TILE16'}[(cmd >> 3) & 3] if not cmd & 4 else \
            {0: 'SPRT', 1: 'SPRT1', 2: 'SPRT8', 3: 'SPRT16'}[(cmd >> 3) & 3]
    if cmd == 0x02:
        return 'FILL'
    if 0xE1 <= cmd <= 0xE6:
        return 'ENV%02X' % cmd
    if 0x80 <= cmd < 0xA0:
        return 'VRAMCOPY'
    return 'CMD%02X' % cmd


def xs(words, cmd):
    """Screen-x of every vertex (sign-extended 11 bit)."""
    def sx(w):
        v = w & 0x7FF
        return v - 0x800 if v & 0x400 else v
    k = kind(cmd)
    out = []
    if 0x20 <= cmd < 0x40:
        n = 4 if cmd & 8 else 3
        stride = 1 + (1 if cmd & 4 else 0) + (1 if cmd & 0x10 else 0)
        # vertex 0 follows the command word; gouraud colours precede later vertices
        idx = 1
        for i in range(n):
            if i and cmd & 0x10:
                idx += 1
            out.append(sx(words[idx]))
            idx += 1 + (1 if cmd & 4 else 0)
    elif k.startswith(('TILE', 'SPRT')):
        x = sx(words[1])
        w = None
        if k in ('TILE', 'SPRT'):
            w = words[3 if k == 'SPRT' else 2] & 0x3FF
        else:
            w = {'1': 1, '8': 8, '6': 16}[k[-1]]
        out = [x, x + w]
    elif k == 'LINE':
        out = [sx(words[1]), sx(words[3 if cmd & 0x10 else 2])]
    return out


nodes = []
addr = head
visited = 0
bucket = None
while visited < 200000:
    visited += 1
    a = addr & 0x1FFFFF
    if OT_BASE - 4 <= (addr | 0x80000000) <= OT_BASE + 0x3FFC and ((addr | 0x80000000) - OT_BASE) % 4 == 0:
        bucket = ((addr | 0x80000000) - OT_BASE) // 4
    tag = word(a)
    size = tag >> 24
    words = [word(a + 4 + 4 * i) for i in range(size)]
    off = 0
    while off < size:
        cmd = words[off] >> 24
        k = kind(cmd)
        plen = {'F3': 4, 'FT3': 7, 'G3': 6, 'GT3': 9, 'F4': 5, 'FT4': 9, 'G4': 8, 'GT4': 12,
                'TILE': 3, 'SPRT': 4, 'TILE1': 2, 'TILE8': 2, 'TILE16': 2, 'SPRT1': 3,
                'SPRT8': 3, 'SPRT16': 3, 'FILL': 3, 'LINE': 3}.get(k, 1)
        if k == 'LINE' and cmd & 0x10:
            plen = 4
        nodes.append({'addr': hex(a | 0x80000000), 'bucket': bucket, 'kind': k,
                      'cmd': cmd, 'x': xs(words[off:off + plen], cmd),
                      'words': [hex(w) for w in words[off:off + plen]]})
        off += plen
    nxt = tag & 0xFFFFFF
    if nxt == 0xFFFFFF:
        break
    addr = nxt

by = defaultdict(Counter)
ext = defaultdict(lambda: [9999, -9999])
for n in nodes:
    b = n['bucket']
    grp = 'top' if b is None else ('b%04d' % b if b < 16 else 'b%04d+' % (b // 256 * 256))
    by[grp][n['kind']] += 1
    for x in n['x']:
        ext[grp][0] = min(ext[grp][0], x)
        ext[grp][1] = max(ext[grp][1], x)
print('nodes', len(nodes), 'OT base', hex(OT_BASE))
for grp in sorted(by, key=lambda g: (g == 'top', g)):
    print(grp, dict(by[grp]), 'x', ext[grp])
if '--dump' in sys.argv:
    lo, hi = int(sys.argv[-2]), int(sys.argv[-1])
    for n in nodes:
        if n['bucket'] is not None and lo <= n['bucket'] <= hi:
            print(n['bucket'], n['addr'], n['kind'], n['x'], ' '.join(n['words']))
stem.with_suffix('.nodes.json').write_text(json.dumps(nodes))
