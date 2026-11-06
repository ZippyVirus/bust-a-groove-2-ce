"""List byte-identical rows of retail BUST2.BIN (and the built candidate's prelink, if present)."""
import struct, sys, hashlib, collections
from pathlib import Path
ROOT = Path(__file__).resolve().parents[4]

def rows(p):
    b = p.read_bytes()
    n = struct.unpack_from('<I', b, 4)[0]
    return [b[o:o + s] for o, s in (struct.unpack_from('<II', b, 8 + 8 * i) for i in range(n))]

for p in [ROOT / 'extracted/USA/BUST2.BIN'] + [Path(a) for a in sys.argv[1:]]:
    r = rows(p)
    groups = collections.defaultdict(list)
    for i, x in enumerate(r):
        groups[hashlib.sha1(x).hexdigest()].append(i)
    print(p, len(r), 'rows')
    for g in sorted(groups.values()):
        if len(g) > 1:
            print('  identical:', g, 'size', len(r[g[0]]), r[g[0]][:4])
