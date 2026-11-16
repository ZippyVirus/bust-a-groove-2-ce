"""Evaluate cull rules on bbox_survey.py data with the GTE model: share of drawn stage primitives each rule would skip.
  mesh    CE_MeshBoxCull as built: per mesh, never a mesh with seam tables
  group   as mesh, and an object whose meshes include seam tables is skipped when ALL its drawn meshes are off the
          picture beyond one common side
  chain   as mesh; a mesh with copy-in also needs every earlier copy-out mesh of its object beyond the same side
          (its seam vertices come from them); a copy-out mesh that is off the picture skips only its renderers
usage: rules.py bbox_<tag>.json [...]"""
import sys, json
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[3] / 'tools'))
from test_mesh_draw_skip import rtps
GUARD = 16


def sides(m, f):
    rot = [m['rot'][0:3], m['rot'][3:6], m['rot'][6:9]]
    s = 15
    for k in range(7, -1, -1):
        c = [m['hi'][i] if k >> i & 1 else m['lo'][i] for i in range(3)]
        sx, sy, sz = rtps(rot, m['tr'], c, h=f['H'], ofx=f['OFX'], ofy=f['OFY'])
        if sz >= 0x8000:
            return 0
        s &= (sx < -GUARD) | (sx >= 512 + GUARD) << 1 | (sy < -GUARD) << 2 | (sy >= 240 + GUARD) << 3
        if not s:
            break
    return s


for path in sys.argv[1:]:
    frames = json.load(open(path))
    tot = mesh = group = chain = seam_tot = 0; per = []
    for f in frames:
        objs = {}
        for m in f['meshes']:
            objs.setdefault(m['obj'], []).append((m, sides(m, f)))
        t = a = b = c = 0
        for ms in objs.values():
            g = 15
            for m, s in ms:
                e = s & g if m['seams'][1] else s
                if m['seams'][0]: g &= s
                if e: c += m['prims']
            has_seams = any(m['seams'][0] or m['seams'][1] for m, s in ms)
            common = 15
            for m, s in ms: common &= s
            for m, s in ms:
                t += m['prims']
                seam = m['seams'][0] or m['seams'][1]
                seam_tot += m['prims'] if seam else 0
                if s and not seam: a += m['prims']
                if (common if has_seams else s): b += m['prims']
        tot += t; mesh += a; group += b; chain += c; per.append((t, a, b, c))
    print(f"{Path(path).name}: frames {len(frames)}  prims drawn {tot}  in seam meshes {100*seam_tot/tot:.1f}%  "
          f"skipped by mesh rule {100*mesh/tot:.1f}%  by group rule {100*group/tot:.1f}%  by chain rule {100*chain/tot:.1f}%  OFX/OFY {frames[0]['OFX']>>16},{frames[0]['OFY']>>16} H {frames[0]['H']}")
    heavy = sorted(per, reverse=True)[:max(1, len(per)//4)]
    print(f"   heaviest quarter of frames: mesh rule {100*sum(x[1] for x in heavy)/sum(x[0] for x in heavy):.1f}%  group rule {100*sum(x[2] for x in heavy)/sum(x[0] for x in heavy):.1f}%  chain rule {100*sum(x[3] for x in heavy)/sum(x[0] for x in heavy):.1f}%")
