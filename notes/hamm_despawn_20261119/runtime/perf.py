"""Frame cost of a match from the game's own timers (root counter 2, sysclk/8; two vblanks = 141,500 ticks).
usage: perf.py <stage> <tag> <ws 0|1> <accurate 0|1> [seconds] [speed]
accurate = a never-hit breakpoint, so DuckStation runs its debug interpreter, which charges I-cache misses."""
import sys, json, statistics, struct
from sboot import *
SH = 0x14A0
stage, tag, ws, acc = int(sys.argv[1]), sys.argv[2], int(sys.argv[3]), int(sys.argv[4])
secs = float(sys.argv[5]) if len(sys.argv) > 5 else 90
speed = float(sys.argv[6]) if len(sys.argv) > 6 else 1
start(stage, ws=bool(ws))
import os
for item in filter(None, os.environ.get('PATCH', '').split(',')):
    a, d = item.split('=')
    call('write_memory', address=a, data=d)
if os.environ.get('INJECT_FLOOR'):
    call('pause'); wait_paused() if 'wait_paused' in globals() else None
    sys.path.insert(0, str(MY.parent)); import inject; inject.install(cull=False, floor=True)
    call('continue')
call('pause'); call('set_speed', speed=speed)
if acc: call('breakpoint', action='add', type='execute', address='0x80010000')
sp = int.from_bytes(raw(0x8008A2C8, 4), 'little')
n = rt(sp + 1, 1)[0]; vis = int.from_bytes(rt(sp + 0xC, 4), 'little')
call('continue')
LO = 0x8005E68C + SH
seen = {}; t0 = time.monotonic()
while time.monotonic() - t0 < secs / speed:
    b = rt(LO, 0x44)
    f = lambda a: struct.unpack_from('<i', b, a - 0x8005E68C)[0]
    fr = f(0x8005E6C4)
    if fr not in seen:
        seen[fr] = (f(0x8005E6A8), f(0x8005E6AC), f(0x8005E6B0), f(0x8005E6BC), sum(rt(vis, n)))
if acc: call('breakpoint', action='remove', type='execute', address='0x80010000')
call('pause')
rows = [(k,) + v for k, v in sorted(seen.items())][2:]
cpu = [r[1] for r in rows]; gpu = [r[2] for r in rows]; st = [r[3] for r in rows]; vb = [r[4] for r in rows]; vs = [r[5] for r in rows]
q = lambda x, p: sorted(x)[int(len(x) * p)]
r = dict(tag=tag, stage=stage, ws=ws, accurate=acc, objects=n, frames=len(rows), span=rows[-1][0] - rows[0][0],
         cpu_mean=round(statistics.mean(cpu)), cpu_p95=q(cpu, .95), cpu_max=max(cpu),
         state_mean=round(statistics.mean(st)), gpu_mean=round(statistics.mean(gpu)), gpu_p95=q(gpu, .95), gpu_max=max(gpu),
         vis_mean=round(statistics.mean(vs), 2), slow=sum(1 for v in vb if v > 2), slow_pct=round(100 * sum(1 for v in vb if v > 2) / len(rows), 1),
         ws_flag=rt(FLAG, 1)[0] >> 7)
print(r)
json.dump(dict(summary=r, rows=rows), open(MY / f'perf_{tag}.json', 'w'))
