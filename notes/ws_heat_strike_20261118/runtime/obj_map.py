"""Which stage objects own the GPU-oversized polygons on Shorty's stage (2026-11-17, read-only).

    obj_map.py <tag> [frames=30] [gap=1.0] [tunnel_only=1]

At DrawOTagEnv: walks the list (ot_depth.walk) and maps every oversized polygon's packet to the stage node whose
packet block holds it (root objects from stage+0x20, next +0x9C; nodes via sibling +0x94 / child +0x98; a type-1
node's packets start at ot[buffer] +0xA8/+0xAC and number sum(mesh->count[32]) at mesh+0xAC). Packets outside
every node block are the frame's packet buffer (overlay sprites, strips). Also counts packets per object.
"""
import json, struct, sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused
from gpu_survey import CALL, clip_area
from ot_depth import walk                       # noqa (ot_depth runs nothing on import? guarded below)

tag = sys.argv[1]
frames = int(sys.argv[2]) if len(sys.argv) > 2 else 30
gap = float(sys.argv[3]) if len(sys.argv) > 3 else 1.0
tunnel_only = int(sys.argv[4]) if len(sys.argv) > 4 else 1
OUT = MY / 'shots'


def blocks(ram, stage):
    w32 = lambda a: struct.unpack_from('<I', ram, a & 0x1FFFFF)[0]
    out = []
    obj, i = w32(stage + 0x20), 0
    while obj and i < 64:
        stack, seen = [obj], 0
        while stack and seen < 2000:
            nd = stack.pop(); seen += 1
            if not nd:
                continue
            if w32(nd + 0xA0) == 1:
                mesh = w32(nd + 0x8C)
                cnt = sum(struct.unpack_from('<32h', ram, (mesh + 0xAC) & 0x1FFFFF))
                for b in range(2):
                    a, k = w32(nd + 0xA8 + 4 * b), 0
                    start = a
                    for _ in range(cnt):
                        a += 4 + 4 * (w32(a) >> 24)
                    out.append((start, a, i, nd, cnt))
            stack += [w32(nd + 0x94), w32(nd + 0x98)]
        obj = w32(obj + 0x9C); i += 1
    return out


def owner(bl, a):
    for s, e, i, nd, cnt in bl:
        if s <= a < e:
            return i, nd
    return None, None


if __name__ == '__main__':
    start(5, ws=True); call('set_speed', speed=1)
    tmp = MY / f'{tag}_tmp.ram'
    rows = []
    while len(rows) < frames:
        if tunnel_only and not rt(0x801E67D8, 1)[0]:
            time.sleep(.3); continue
        call('breakpoint', action='add', type='execute', address=hex(CALL))
        wait_paused()
        call('breakpoint', action='remove', type='execute', address=hex(CALL))
        head = int(call('read_registers')['a0'], 16)
        call('dump_ram', path=str(tmp))
        ram = tmp.read_bytes()
        stage = int.from_bytes(raw(0x8008A2C8, 4), 'little')
        bl = blocks(ram, stage)
        pk, pol, bands, over = walk(ram, head)
        per_obj = {}
        for s, e, i, nd, cnt in bl:
            per_obj[i] = per_obj.get(i, 0) + cnt
        det = []
        for o in over:
            i, nd = owner(bl, o['a'])
            vs = o['v']; tris = [vs[0:3]] + ([vs[1:4]] if len(vs) == 4 else [])
            cov = [sum(round(clip_area(t, x0, 0, x1, 239)) for t, b in zip(tris, o['tri']) if b)
                   for x0, x1 in ((0, 63), (64, 447), (448, 511))]
            det.append(dict(a=o['a'], obj=i, node=nd, code=o['code'], clamp=o['clamp'], cov=cov))
        row = dict(step=rt(0x801E4365, 1)[0], polys=pol, per_obj_packets=per_obj,
                   band_owners=sorted({(d['obj'], d['clamp']) for d in det if d['cov'][0] + d['cov'][2]},
                                      key=str), detail=det)
        rows.append(row)
        print({k: v for k, v in row.items() if k != 'detail'}, flush=True)
        call('continue'); time.sleep(gap)
    tmp.unlink(missing_ok=True)
    (OUT / f'{tag}.json').write_text(json.dumps(rows, indent=1) + '\n')
