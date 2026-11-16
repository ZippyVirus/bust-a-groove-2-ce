"""seams.py <BUST2.BIN> <entry> <item>: per node, primitives and seam copy tables (out/in) of a stage model."""
import sys, struct
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import bag2gltf as G, bag2model as M
rows = []; G.inv.walk(open(sys.argv[1], 'rb').read(), '', rows)
b = next(b for p, k, s, b in rows if p == f'/{sys.argv[2]}/{sys.argv[3]}')
r = M.parse_model(b); nodes = r[0] if isinstance(r, tuple) else r
tot = seam = 0
for i, nd in enumerate(nodes):
    m = nd.get('mesh')
    if not m or m.get('type') != 1: continue
    n = sum(len(v) for v in m['prims'].values()); tot += n
    if m['copy_out'] or m['copy_in']:
        seam += n
        print(i, 'parent', nd['a'], 'prims', n, 'out', len(m['copy_out']), 'in', len(m['copy_in']))
print('prims', tot, 'in meshes with seam tables', seam)
