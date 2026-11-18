"""Which primitives end exactly at the 4:3 edge (buffer x 64 / 448) with WIDESCREEN on (2026-11-18, read-only).

    edge.py <stage> <tag> [frames=12] [gap=4]

At DrawOTagEnv (the list about to be drawn) RAM is dumped and every polygon walked. A polygon "on the edge" has two
vertices with x in 62..66 (or 446..450) and a vertical extent of at least 40 lines. Each is mapped to the stage node
whose packet block holds it (obj_map.blocks), else "buffer" (packets built per frame: overlay sprites, billboards).
Also logged: the per-object visibility bytes stage[0xC] and the per-node bytes stage[0x14].
"""
import json, struct, sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused
from gpu_survey import CALL
from tunnel_prims_walk import polys
import node_blocks as obj_map

stage_id, tag = int(sys.argv[1]), sys.argv[2]
frames = int(sys.argv[3]) if len(sys.argv) > 3 else 12
gap = float(sys.argv[4]) if len(sys.argv) > 4 else 4
SHOTS = MY / 'shots'; SHOTS.mkdir(exist_ok=True)


def on_edge(xs, ys, e):
    near = [i for i, x in enumerate(xs) if abs(x - e) <= 2]
    if len(near) < 2:
        return False
    yy = [ys[i] for i in near]
    return max(yy) - min(yy) >= 40


start(stage_id, ws=True)
call('set_speed', speed=1)
time.sleep(3)
tmp = MY / f'{tag}_tmp.ram'
rows = []
for f in range(frames):
    time.sleep(gap)
    call('breakpoint', action='add', type='execute', address=hex(CALL))
    wait_paused()
    call('breakpoint', action='remove', type='execute', address=hex(CALL))
    regs = call('read_registers')
    head, env = int(regs['a0'], 16), int(regs['a1'], 16) + int(regs['s0'], 16) - 0x18
    call('dump_ram', path=str(tmp))
    ram = tmp.read_bytes()
    w32 = lambda a: struct.unpack_from('<I', ram, a & 0x1FFFFF)[0]
    sp = int.from_bytes(raw(0x8008A2C8, 4), 'little')
    n_obj = ram[(sp + 1) & 0x1FFFFF]
    objvis = ''.join(str(ram[(w32(sp + 0xC) + i) & 0x1FFFFF]) for i in range(n_obj))
    n_nodes = sum(ram[(w32(sp + 8) + i) & 0x1FFFFF] for i in range(n_obj))
    nodevis = ''.join(str(ram[(w32(sp + 0x14) + i) & 0x1FFFFF]) for i in range(n_nodes))
    bl = obj_map.blocks(ram, sp)
    ps, off = polys(ram, head, env)
    hits = []
    for p in ps:
        xs, ys = [v[0] - off[0] for v in p['v']], [v[1] - off[1] for v in p['v']]
        for e in (64, 448):
            if on_edge(xs, ys, e):
                i, nd = obj_map.owner(bl, p['a'])
                hits.append(dict(edge=e, a=f"{p['a']:08X}", obj=i, node=None if nd is None else f'{nd:08X}',
                                 code=f"{p['code']:02X}", xs=xs, ys=ys, words=p['words']))
    shot = SHOTS / f'{tag}_{f:02d}.png'
    call('take_screenshot', path=str(shot))
    row = dict(f=f, beat=read(0x8005F7C0, 2), kind=ram[sp & 0x1FFFFF], polys=len(ps), objvis=objvis,
               nodevis=nodevis, edge_hits=len(hits), owners=sorted({str(h['obj']) for h in hits}), hits=hits)
    rows.append(row)
    print({k: v for k, v in row.items() if k != 'hits'}, flush=True)
    call('continue')
tmp.unlink(missing_ok=True)
(SHOTS / f'{tag}.json').write_text(json.dumps(rows, indent=1) + '\n')
