"""Which meshes produce Heat's real redraws (2026-11-18, offline on clip_profile.py dumps).

    clip_classes.py <tag>

For every root object the clipper walks (drawn, supported types, no seams, box not quiet), the box class:
  near  a box corner is behind the near plane margin (view z <= H/2 + 16) or projects at/over the +-1000 window
  big   every corner in front and inside the window, the rectangle merely large
and per class: packets scanned, fresh candidates (redrawn) and stale ones. Uses the test reference's functions.
"""
import collections, struct, sys
from pathlib import Path
MY = Path(__file__).resolve().parent
sys.path.insert(0, str(MY.parents[2] / 'tools'))
import test_heat_near_clip as T

tag = sys.argv[1]
SH = 0x14A0
w32 = lambda ram, a: struct.unpack_from('<I', ram, a & 0x1FFFFF)[0]
stats = collections.defaultdict(collections.Counter)
per_obj = collections.defaultdict(collections.Counter)
for path in sorted((MY / 'shots').glob(f'{tag}_*.ram')):
    ram = path.read_bytes()
    h = struct.unpack_from('<i', ram, 0x70324)[0]
    stage = w32(ram, 0x8008A2C8 + SH)
    buf = w32(ram, 0x8006EE90 + SH)
    vis = w32(ram, stage + 0xC)
    obj, i = w32(ram, stage + 0x20), 0
    while obj and i < 64:
        if ram[(vis + i) & 0x1FFFFF] and w32(ram, obj + 0xA0) == 1:
            mesh = w32(ram, obj + 0x8C)
            counts = struct.unpack_from('<32h', ram, (mesh + 0xAC) & 0x1FFFFF)
            types = {t: c for t, c in enumerate(counts) if c}
            if set(types) <= {10, 11, 26, 27} and not w32(ram, mesh + 0xA8):
                rt = [w32(ram, obj + 0x6C + 4 * k) for k in range(8)]
                lo = struct.unpack_from('<3h', ram, (mesh + 0xF0) & 0x1FFFFF)
                hi = struct.unpack_from('<3h', ram, (mesh + 0xF8) & 0x1FFFFF)
                o = dict(rt=rt, box=(lo, hi))
                q = T.box_quiet(o, h)
                if not q:
                    near = False
                    for k in range(8):
                        c = [(hi if k >> b & 1 else lo)[b] for b in range(3)]
                        mac, p = T.gte_rtps(rt, (c[0] & 0xFFFF) | (c[1] & 0xFFFF) << 16, c[2] & 0xFFFF)
                        if mac[2] <= (h >> 1) + 16 or not -1000 <= T.s16(p) <= 1000 or not -1000 <= T.s32(p) >> 16 <= 1000:
                            near = True
                    cls = 'near' if near else 'big'
                    per_obj[i]['walked'] += 1
                    verts = w32(ram, mesh + 4)
                    pkt = w32(ram, obj + 0xA8 + 4 * buf)
                    for t in (10, 11, 26, 27):
                        quad, flat = t & 1, t < 26
                        nv, per = 3 + quad, 2 if flat else 3
                        rec = w32(ram, mesh + 0x14 + 4 * t)
                        for k in range(types.get(t, 0)):
                            words = T.WORDS[t]
                            xy = [w32(ram, pkt + 8 + 4 * per * c) for c in range(nv)]
                            stats[cls]['packets'] += 1
                            per_obj[i]['packets'] += 1
                            cand = any(T.clamped(v) for v in xy) or T.drops(*xy[:3]) or (quad and T.drops(*xy[1:4]))
                            if cand:
                                idx = w32(ram, rec + k * T.STRIDE[t])
                                fresh = True
                                for c in range(nv):
                                    vi = idx >> T.SHIFTS[t][c] & 0xFF
                                    v = struct.unpack_from('<3h', ram, (verts + 8 * vi) & 0x1FFFFF)
                                    _, sxy = T.gte_rtps(rt, (v[0] & 0xFFFF) | (v[1] & 0xFFFF) << 16, v[2] & 0xFFFF)
                                    fresh &= sxy == xy[c]
                                stats[cls]['fresh' if fresh else 'stale'] += 1
                                if fresh:
                                    per_obj[i]['fresh'] += 1
                                if fresh:
                                    stats[cls]['objects_with_fresh'] += 0
                            pkt += 4 * (words + 1)
                    stats[cls]['meshes'] += 1
                else:
                    stats['quiet_' + q]['meshes'] += 1
        obj = w32(ram, obj + 0x9C); i += 1
for k, v in stats.items():
    print(k, dict(v))
for i in sorted(per_obj):
    print('object', i, dict(per_obj[i]))
