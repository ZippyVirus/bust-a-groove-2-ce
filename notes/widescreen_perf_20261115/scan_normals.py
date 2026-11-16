"""Does any stage mesh use lit-normal indices outside its own range of the model-wide table, and if so, whose?
Skipping a mesh's lighting pass leaves its range of the table (base +0x98, one entry per normal of its groups) as the
last draw left it. That only matters to a mesh that reads those entries. The table lives in the per-object work area
(Stage_DrawNodeList's frame), so a reader in ANOTHER root object reads what an earlier object's draw left on the stack.
usage: scan_normals.py <BUST2.BIN> [first entry] [last entry]"""
import sys, struct, json
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import bag2gltf as G, bag2model as M
PT = {int(k): v for k, v in json.load(open(ROOT / 'tools/bag2_primtable.json')).items()}

data = open(sys.argv[1], 'rb').read()
lo_e = int(sys.argv[2]) if len(sys.argv) > 2 else 0
hi_e = int(sys.argv[3]) if len(sys.argv) > 3 else 100000
rows = []; G.inv.walk(data, '', rows)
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

    def root(i):
        while nodes[i]['a'] >= 0: i = nodes[i]['a']
        return i
    ranges = {i: (m['x98'], m['x98'] + sum(len(ns) for col, ns in m['normal_groups'])) for i, m in meshes}
    single = sum(1 for i, nd in enumerate(nodes) if nd['a'] < 0 and nd['c'] < 0)
    report = []
    for i, m in meshes:
        lo, hi = ranges[i]
        owners = {}
        for kind, recs in m['prims'].items():
            for rec in recs:
                for c in PT[kind]['corners']:
                    for key in ('col', 'ocol'):
                        col = c.get(key)
                        if col and col[0] == 'N':
                            ni = (int.from_bytes(rec[col[1]:col[1] + 4], 'little') >> col[2]) & 0xFFFF
                            if not lo <= ni < hi:
                                o = next((j for j, (a, z) in ranges.items() if a <= ni < z), None)
                                owners[o] = owners.get(o, 0) + 1
        for o, cnt in owners.items():
            where = 'nobody' if o is None else ('same object' if root(o) == root(i) else f'OTHER OBJECT (root {root(o)})')
            report.append(f'mesh {i} (root {root(i)}) reads {cnt} normals of mesh {o}: {where}')
    cross = [x for x in report if 'OTHER' in x or 'nobody' in x]
    print(f'{p:10} meshes {len(meshes):3} single-node objects {single:3}  foreign-normal uses: {len(report)}, across objects or unowned: {len(cross)}')
    for x in cross: print('     ', x)
