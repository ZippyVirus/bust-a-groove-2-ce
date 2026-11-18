"""Which stage nodes own the polygons the GPU drops in the edge bands, and what their meshes are (2026-11-18, read-only).

    drop_owners.py <stage> <tag> [want=12] [gap=1.0] [max_tries=150]

At DrawOTagEnv (8001EB0C) the list is walked (tunnel_prims_walk.polys); a polygon is dropped when it spans more than
1023 x 511 px. Each dropped polygon covering an edge band is mapped to the stage node whose packet block holds it
(node_blocks.blocks); for that node's mesh: primitive counts per type, vertices, seam copy-in/out counts. The packet's
index within its type's run (record k <-> packet k) is reported too. Log: shots/<tag>.json.
"""
import json, struct, sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused
from gpu_survey import CALL, clip_area
from tunnel_prims_walk import polys
import node_blocks

stage, tag = int(sys.argv[1]), sys.argv[2]
want = int(sys.argv[3]) if len(sys.argv) > 3 else 12
gap = float(sys.argv[4]) if len(sys.argv) > 4 else 1.0
tries = int(sys.argv[5]) if len(sys.argv) > 5 else 150
SHOTS = MY / 'shots'
start(stage, ws=True)
call('set_speed', speed=1)
time.sleep(3)
tmp = MY / f'{tag}_tmp.ram'
rows, meshes = [], {}
for t in range(tries):
    if len(rows) >= want:
        break
    time.sleep(gap)
    call('pause'); wait_paused()
    call('breakpoint', action='add', type='execute', address=hex(CALL))
    call('continue'); wait_paused()
    call('breakpoint', action='remove', type='execute', address=hex(CALL))
    regs = call('read_registers')
    head, env = int(regs['a0'], 16), int(regs['a1'], 16) + int(regs['s0'], 16) - 0x18
    call('dump_ram', path=str(tmp))
    ram = tmp.read_bytes()
    w32 = lambda a: struct.unpack_from('<I', ram, a & 0x1FFFFF)[0]
    sp = int.from_bytes(raw(0x8008A2C8, 4), 'little')
    bl = node_blocks.blocks(ram, sp)
    ps, off = polys(ram, head, env)
    hits = []
    for p in ps:
        xs, ys = [v[0] - off[0] for v in p['v']], [v[1] - off[1] for v in p['v']]
        if max(xs) - min(xs) <= 1023 and max(ys) - min(ys) <= 511:
            continue
        tri = list(zip(xs, ys))
        bs = [round(clip_area(tri[:3], x0, 0, x1, 239) + (clip_area([tri[1], tri[3], tri[2]], x0, 0, x1, 239)
                                                         if len(tri) == 4 else 0))
              for x0, x1 in ((0, 63), (64, 447), (448, 511))]
        if bs[0] + bs[2] < 50:
            continue
        i, nd = node_blocks.owner(bl, p['a'])
        info = dict(a=f"{p['a']:08X}", code=f"{p['code']:02X}", obj=i, node=None if nd is None else f'{nd:08X}',
                    xs=xs, ys=ys, bands=bs,
                    clamp=any(abs(x) >= 1023 for x in xs) or any(abs(y) >= 1023 for y in ys))
        if nd is not None:
            mesh = w32(nd + 0x8C)
            cnt = struct.unpack_from('<32h', ram, (mesh + 0xAC) & 0x1FFFFF)
            info['mesh'] = f'{mesh:08X}'
            meshes[f'{mesh:08X}'] = dict(obj=i, node=f'{nd:08X}', types={k: c for k, c in enumerate(cnt) if c},
                                         nverts=w32(mesh + 0x94), ncopy_out=w32(mesh + 0xA4), ncopy_in=w32(mesh + 0xA8),
                                         root=(w32(sp + 0x20) == nd) or None,
                                         sibling=f'{w32(nd + 0x94):08X}', child=f'{w32(nd + 0x98):08X}',
                                         node_type=w32(nd + 0xA0))
        hits.append(info)
    call('continue')
    if hits:
        rows.append(dict(t=t, beat=read(0x8005F7C0, 2), hits=hits))
        print(t, [(h['obj'], h['code'], h['bands'], h['clamp']) for h in hits], flush=True)
tmp.unlink(missing_ok=True)
(SHOTS / f'{tag}.json').write_text(json.dumps(dict(rows=rows, meshes=meshes), indent=1) + '\n')
print(json.dumps(meshes, indent=1))
