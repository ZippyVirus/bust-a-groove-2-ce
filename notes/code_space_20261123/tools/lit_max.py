import sys, struct, json
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]   # repository root
sys.path.insert(0, str(ROOT / 'tools'))
import bag2gltf as G, bag2model as M
data = open(sys.argv[1], 'rb').read()
rows = []; G.inv.walk(data, '', rows)
res = []
for p, k, s, b in rows:
    if b is None or len(b) < 8: continue
    try:
        n = struct.unpack_from('<i', b, 0)[0]
        if not 0 < n < 400: continue
        r = M.parse_model(b)
    except Exception:
        continue
    nodes = r[0] if isinstance(r, tuple) else r
    meshes = [nd['mesh'] for nd in nodes if nd.get('mesh') and nd['mesh'].get('type') == 1]
    if not meshes: continue
    top = max(m['x98'] + sum(len(ns) for col, ns in m['normal_groups']) for m in meshes)
    res.append((top, p, len(meshes)))
res.sort(reverse=True)
print('models', len(res))
for r in res[:20]: print(r)
