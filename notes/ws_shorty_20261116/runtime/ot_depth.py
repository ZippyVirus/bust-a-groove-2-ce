"""Where in the ordering table the GPU-oversized polygons sit (2026-11-17, read-only, polygon split design).

    ot_depth.py <tag> [frames=30] [gap=1.0] [stage=5]

Like tunnel_prims.py, but walks the list from DrawOTagEnv's head and remembers the last ordering-table entry passed
(entries are the 0x1001 words below the head), so each polygon gets its OT index. Per frame: total packets and
polygons, polygons per OT band, and the index / triangle test of every oversized one (per GPU triangle: v0v1v2 and
v1v2v3 for quads; dropped when dx >= 1024 or dy >= 512, DuckStation's rule).
"""
import json, struct, sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused
from gpu_survey import s11, CALL

tag = sys.argv[1]
frames = int(sys.argv[2]) if len(sys.argv) > 2 else 30
gap = float(sys.argv[3]) if len(sys.argv) > 3 else 1.0
stage = int(sys.argv[4]) if len(sys.argv) > 4 else 5
OUT = MY / 'shots'; OUT.mkdir(exist_ok=True)


def big(t):
    xs, ys = [v[0] for v in t], [v[1] for v in t]
    return max(xs) - min(xs) >= 1024 or max(ys) - min(ys) >= 512


def walk(ram, head):
    w32 = lambda a: struct.unpack_from('<I', ram, a & 0x1FFFFF)[0]
    lo = head - 0x1000 * 4
    a, idx, seen = head, None, 0
    pk = pol = 0
    bands = [0] * 9
    over = []
    while seen < 300000:
        seen += 1
        t = w32(a); n = t >> 24
        if lo <= a <= head:
            idx = (a - lo) // 4
        if n:
            pk += 1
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
                        vs.append((s11(words[k]), s11(words[k] >> 16)))
                        if tex:
                            k += 1
                    pol += 1
                    bands[min(idx // 512, 8) if idx is not None else 8] += 1
                    tris = [vs[0:3]] + ([vs[1:4]] if quad else [])
                    b = [big(tr) for tr in tris]
                    if any(b):
                        clamp = any(abs(x) >= 1023 or abs(y) >= 1023 for x, y in vs)
                        over.append(dict(a=a, idx=idx, code=c, n=n, v=vs, tri=b, clamp=clamp))
                    i += size
                else:
                    i += 1
        nxt = t & 0xFFFFFF
        if nxt == 0xFFFFFF:
            break
        a = 0x80000000 | nxt
    return pk, pol, bands, over


if __name__ == '__main__':
    start(stage, ws=True); call('set_speed', speed=1)
    time.sleep(4)
    tmp = MY / f'{tag}_tmp.ram'
    rows = []
    for f in range(frames):
        call('breakpoint', action='add', type='execute', address=hex(CALL))
        wait_paused()
        call('breakpoint', action='remove', type='execute', address=hex(CALL))
        regs = call('read_registers')
        head = int(regs['a0'], 16)
        call('dump_ram', path=str(tmp))
        pk, pol, bands, over = walk(tmp.read_bytes(), head)
        step = rt(0x801E4365, 1)[0] if stage == 5 else None
        row = dict(f=f, step=step, packets=pk, polys=pol, bands=bands, over=len(over),
                   over_noclamp=sum(1 for o in over if not o['clamp']),
                   idx=sorted(o['idx'] for o in over), detail=over)
        rows.append(row)
        print({k: v for k, v in row.items() if k != 'detail'}, flush=True)
        call('continue')
        time.sleep(gap)
    tmp.unlink(missing_ok=True)
    (OUT / f'{tag}.json').write_text(json.dumps(rows, indent=1) + '\n')
