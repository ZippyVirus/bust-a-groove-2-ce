"""Every model block in a BUST2.BIN: does each type-1 mesh's stored bounding box (+0xF0 min, +0xF8 max) contain its
vertices, and does it have seam copy tables? CE_MeshBoxCull trusts the box for stage meshes (Stage_DrawNode path).
usage: scan_bounds.py <BUST2.BIN> [first entry] [last entry]"""
import sys, struct
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import bag2gltf as G, bag2model as M

data = open(sys.argv[1], 'rb').read()
lo_e = int(sys.argv[2]) if len(sys.argv) > 2 else 0
hi_e = int(sys.argv[3]) if len(sys.argv) > 3 else 100000
rows = []; G.inv.walk(data, '', rows)
worst = {}
for p, k, s, b in rows:
    parts = p.split('/')
    if len(parts) != 3 or b is None or not parts[1].isdigit() or not lo_e <= int(parts[1]) <= hi_e:
        continue
    try:
        n = struct.unpack_from('<i', b, 0)[0]
        if not 0 < n < 400:
            continue
        r = M.parse_model(b)
    except Exception:
        continue
    nodes = r[0] if isinstance(r, tuple) else r
    meshes = [(i, nd['mesh']) for i, nd in enumerate(nodes) if nd.get('mesh') and nd['mesh'].get('type') == 1]
    if not meshes:
        continue
    out = seams = prims = 0; exceed = 0
    for i, m in meshes:
        vs = m['verts']
        if not vs:
            continue
        bmin, bmax = m['bbox'][0][:3], m['bbox'][1][:3]
        e = max(max(bmin[j] - min(v[j] for v in vs), max(v[j] for v in vs) - bmax[j]) for j in range(3))
        if e > 0:
            out += 1; exceed = max(exceed, e)
        if m['copy_out'] or m['copy_in']:
            seams += 1
    print(f'{p:12} nodes {len(nodes):3} meshes {len(meshes):3} box smaller than vertices: {out:3} (worst {exceed} units)  with seam tables: {seams}')
