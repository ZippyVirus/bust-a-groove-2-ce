"""Dump BAG1 Strike's node 28 (the prop of hand code 0x450) in the JP and USA models: vertices, prims."""
import struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
import bag1conv, bag2model
from extract import kids
from model_diff import nodes_of
for region in ('BAG1_JPN', 'BAG1_USA'):
    m = kids((ROOT / 'extracted' / region / 'PLAYER2/P_STRIA2.DFS').read_bytes())[0]
    t, body, xf, tbl = nodes_of(m)[28]
    conv = bag1conv.convert(m)
    nodes, order, end = bag2model.parse_model(conv)
    mesh = nodes[28]['mesh']
    vs = mesh['verts']
    print(region, 'xform', struct.unpack('<10i', xf))
    print('  verts', vs)
    xs, ys, zs = zip(*vs)
    print('  bbox x', min(xs), max(xs), 'y', min(ys), max(ys), 'z', min(zs), max(zs))
    for k, ps in mesh['prims'].items():
        print('  list', k, 'size', bag2model.PRIM_SIZE[k], 'n', len(ps))
        for p in ps:
            print('    ', p.hex(' '))
    print('  groups', [(c.hex(), len(g)) for c, g in mesh['normal_groups']])
