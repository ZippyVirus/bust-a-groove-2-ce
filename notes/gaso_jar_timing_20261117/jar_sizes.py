"""Gas-O jar sizes for the BAG2 natives (2026-11-17): model height and girth of each retail dancer.

Poses each native's retail model (BUST2.BIN, P1 costume-1 row from the retail table 80056850) with its basic step
(clip 0), key 0, as tools/clip_ground.py poses a model, and prints the lowest/highest vertex Y, the height and the
largest horizontal distance from the median x/z (radius), with CharDrawParam (retail 80052C7C, the actor scale:
85 = BAG1 128). The jar table in decomp/gaso/overlay/gaso_attack.c takes:
    height = max(BAG1 value, round(0x19A x height x param / (Heat's height x 85)))
    width boost n/16 = ceil(16 x (radius / Heat's radius - 1)), at least 0

    python notes/gaso_jar_timing_20261117/jar_sizes.py
"""
import math, struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import numpy as np
import clip_ground as cg
import bag2anim as anim
import bag2gltf as G
import build_frida_model as f

NAMES = ('Heat Strike Comet Tsutomu Kelly Shorty Pander Kitty-N Hiro Bi-O Capoeira Robo-Z Columbo SushiBoy '
         'Chichi Doi McLoad H-Kong').split()
BAG1 = [0x19A, 0x212, 0x186, 0x186, 0x1A4, 0x15E, 0x186, 0x1B8, 0x1D6, 0x186, 0x186, 0x186, 0x096] + [0x186] * 5


def points(rig, tracks, key):
    n = len(rig.nodes); world = [None] * n; acc = [None] * n
    node_track = {v: t for t, v in rig.track_node.items()}
    for i in rig.order:
        p = rig.nodes[i]['a']
        pw = world[p] if p >= 0 else np.eye(4)
        pacc = acc[p] if p >= 0 else np.ones(3)
        m, R, _, T, a = G.node_local(rig.nodes[i]['xform'], 1.0, pacc)
        t = node_track.get(i)
        if t is not None and t in tracks:
            R = G.rot_matrix(*tracks[t][min(key, len(tracks[t]) - 1)])
        if i == rig.root_node and -1 in tracks:
            T = np.array([(v >> 1) * cg.ROOT_UNIT for v in tracks[-1][min(key, len(tracks[-1]) - 1)]], float)
        L = np.eye(4); L[:3, :3] = R; L[:3, 3] = T
        world[i] = pw @ L; acc[i] = a
    return np.vstack([(H @ world[nd].T)[:, :3] for nd, H in rig.local_verts.items()])


exe = (ROOT / 'extracted/USA/SLUS_011.59').read_bytes()
at = lambda a: a - 0x80010000 + 0x800
rows = struct.unpack_from('<18h', exe, at(0x80056850))
param = list(exe[at(0x80052C7C):at(0x80052C7C) + 18])
retail = f.kids(f.BAG2_BIN.read_bytes())
out = []
for i, (name, row) in enumerate(zip(NAMES, rows)):
    k = f.kids(retail[row])
    rig = cg.Rig(k[0])
    clips, _ = anim.clip_list(k[1])
    pts = points(rig, anim.decode_clip(clips[0])['tracks'], 0)
    lo, hi = pts[:, 1].min(), pts[:, 1].max()
    rad = np.hypot(pts[:, 0] - np.median(pts[:, 0]), pts[:, 2] - np.median(pts[:, 2])).max()
    out.append((name, row, lo, hi, hi - lo, rad, param[i]))
h0, r0 = out[0][4], out[0][5]
print(f'{"id":>2} {"name":9} {"row":>3} {"low":>7} {"high":>7} {"height":>7} {"radius":>7} {"param":>5}  jar')
for i, (name, row, lo, hi, h, r, pa) in enumerate(out):
    height = max(BAG1[i], round(0x19A * h * pa / (h0 * 85)))
    wide = max(0, math.ceil(16 * (r / r0 - 1)))
    print(f'{i:2} {name:9} {row:3} {lo:7.0f} {hi:7.0f} {h:7.0f} {r:7.0f} {pa:5}  0x{height:03X} +{wide}/16')
