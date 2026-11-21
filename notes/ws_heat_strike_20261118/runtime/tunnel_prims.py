"""Which polygons the GPU drops in Shorty's tunnel (2026-11-16, read-only).

    tunnel_prims.py <tag> [frames=40] [gap=1.0]

During steps 11..14 it stops at Game_Main's DrawOTagEnv call (8001EB0C; the list about to be drawn), dumps RAM and
walks every polygon of the list. A polygon is dropped by the PS1 GPU when its vertices span more than 1023 pixels
across or 511 down; a vertex at the GTE's x/y clamp (+-1024 after the offset) is a sign of a near-plane vertex.
Per frame: polygons drawn, dropped polygons and which of them would cover the 4:3 picture (buffer x 64..447) or the
edge bands; the dropped ones' vertices, packet address and colour/texture words are kept in <tag>.json.
"""
import json, struct, sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused
from gpu_survey import s11, clip_area, CALL

tag = sys.argv[1]
frames = int(sys.argv[2]) if len(sys.argv) > 2 else 40
gap = float(sys.argv[3]) if len(sys.argv) > 3 else 1.0
OUT = MY / 'shots'; OUT.mkdir(exist_ok=True)


def polys(ram, head, env):
    w32 = lambda a: struct.unpack_from('<I', ram, a & 0x1FFFFF)[0]
    cx, cy, cw, ch, ox, oy = struct.unpack_from('<6h', ram, env & 0x1FFFFF)
    off = [ox, oy]
    out, a, seen = [], head, 0
    while seen < 200000:
        seen += 1
        tag_ = w32(a); n = tag_ >> 24
        words = [w32(a + 4 + 4 * i) for i in range(n)]
        i = 0
        while i < n:
            c = words[i] >> 24
            if 0x20 <= c < 0x40:
                quad, tex, shade = c & 8, c & 4, c & 0x10
                nv = 4 if quad else 3
                size = 1 + nv * (1 + (1 if tex else 0) + (1 if shade else 0)) - (1 if shade else 0)
                if i + size > n:
                    break
                vs, k = [], i
                for v in range(nv):
                    if shade and v:
                        k += 1
                    k += 1
                    vs.append((s11(words[k]) + off[0], s11(words[k] >> 16) + off[1]))
                    if tex:
                        k += 1
                out.append(dict(a=a, code=c, v=vs, words=[f'{x:08X}' for x in words[i:i + size]]))
                i += size
            elif c == 0xE5:
                off = [s11(words[i]), s11(words[i] >> 11)]; i += 1
            else:
                i += 1
        nxt = tag_ & 0xFFFFFF
        if nxt == 0xFFFFFF:
            break
        a = 0x80000000 | nxt
    return out, (ox, oy)


start(5, ws=True); call('set_speed', speed=1)
while not rt(0x801E67D8, 1)[0]:
    time.sleep(.2)
tmp = MY / f'{tag}_tmp.ram'
rows = []
for f in range(frames):
    if not rt(0x801E67D8, 1)[0]:
        break
    call('breakpoint', action='add', type='execute', address=hex(CALL))
    wait_paused()
    call('breakpoint', action='remove', type='execute', address=hex(CALL))
    regs = call('read_registers')
    head, env = int(regs['a0'], 16), int(regs['a1'], 16) + int(regs['s0'], 16) - 0x18
    call('dump_ram', path=str(tmp))
    ps, off = polys(tmp.read_bytes(), head, env)
    dropped = []
    for p in ps:
        xs, ys = [v[0] - off[0] for v in p['v']], [v[1] - off[1] for v in p['v']]
        wide, tall = max(xs) - min(xs) > 1023, max(ys) - min(ys) > 511
        clamp = any(abs(x) >= 1023 for x in xs) or any(abs(y) >= 1023 for y in ys)
        if wide or tall:
            tri = [(x, y) for x, y in zip(xs, ys)]
            bands = [round(clip_area(tri[:3], x0, 0, x1, 239) + (clip_area([tri[1], tri[3], tri[2]], x0, 0, x1, 239)
                                                                 if len(tri) == 4 else 0))
                     for x0, x1 in ((0, 63), (64, 447), (448, 511))]
            dropped.append(dict(p, wide=wide, tall=tall, clamp=clamp, xs=xs, ys=ys, bands=bands))
    row = dict(f=f, step=rt(0x801E4365, 1)[0], polys=len(ps), dropped=len(dropped),
               dropped_px=[sum(d['bands'][i] for d in dropped) for i in range(3)], detail=dropped)
    rows.append(row)
    print({k: v for k, v in row.items() if k != 'detail'}, flush=True)
    call('continue')
    time.sleep(gap)
tmp.unlink(missing_ok=True)
(OUT / f'{tag}.json').write_text(json.dumps(rows, indent=1) + '\n')
