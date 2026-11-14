"""Frame cost on one stage: the game's own timers (tools/frame_profile.py), sampled while the match runs, debug interpreter on
(never-hit breakpoint) so I-cache misses count. usage: fps.py <stage> <tag> [seconds]   image: env BAG2CE_CANDIDATE"""
import sys, json, statistics
from e0_boot import *
SH = 0x14A0
stage = int(sys.argv[1]); tag = sys.argv[2]; secs = float(sys.argv[3]) if len(sys.argv) > 3 else 90
start(stage)
call('set_speed', speed=2); call('continue')
while not read(0x8005FC06, 1): time.sleep(.3)
call('pause'); call('set_speed', speed=1)
call('breakpoint', action='add', type='execute', address='0x80010000'); call('continue')
seen = {}; t0 = time.monotonic()
while time.monotonic()-t0 < secs:
    b = rt(0x8005E6A8+SH, 0x20)
    fr = int.from_bytes(rt(0x8005E6C4+SH, 4), 'little')
    seen[fr] = (int.from_bytes(b[0:4], 'little'), int.from_bytes(b[0x14:0x18], 'little'))   # cpu, vblanks (E6BC = +0x14)
    time.sleep(.02)
call('breakpoint', action='remove', type='execute', address='0x80010000')
cpu = [v[0] for v in seen.values()]; vb = [v[1] for v in seen.values()]
r = dict(tag=tag, frames=len(seen), cpu_mean=round(statistics.mean(cpu)), cpu_p95=sorted(cpu)[int(len(cpu)*.95)], cpu_max=max(cpu), frames_over_2_vblanks=sum(1 for v in vb if v > 2))
print(r); json.dump(r, open(MY/f'fps_{tag}.json', 'w'))
