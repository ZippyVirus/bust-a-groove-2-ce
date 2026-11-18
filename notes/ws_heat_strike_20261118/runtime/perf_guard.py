"""Frame cost of Heat's stage with the clipper's frame-time guard set by a RAM patch (2026-11-18).

    perf_guard.py <tag> <limit|off> [seconds=100]

Built image (BAG2CE_CANDIDATE). After the match starts: limit = the guard constant (801E7300 `li a1, limit + 1`,
FRAME_LIMIT in near_clip.c); off = the hook set back to retail (801E51F4 = jal 801DC2D4: no clipper). Then perf.py's
measurement: accurate CPU (a never-hit breakpoint), the game's own frame timers, frames over 2 vblanks = slow.
"""
import json, statistics, struct, sys, time
from sboot import *
SH = 0x14A0
GUARD, HOOK, RETAIL = 0x801E7300, 0x801E51F4, 0x0C0770B5
tag, limit = sys.argv[1], sys.argv[2]
secs = float(sys.argv[3]) if len(sys.argv) > 3 else 100
start(0, ws=True)
call('pause')
assert int.from_bytes(rt(GUARD, 4), 'little') >> 16 == 0x3405, rt(GUARD, 4).hex()
if limit == 'off':
    call('write_memory', address=hex(HOOK), data=RETAIL.to_bytes(4, 'little').hex())
else:
    call('write_memory', address=hex(GUARD), data=(0x34050000 | (int(limit) + 1)).to_bytes(4, 'little').hex())
call('set_speed', speed=1)
call('breakpoint', action='add', type='execute', address='0x80010000')
LO = 0x8005E68C + SH
call('continue')
seen = {}
t0 = time.monotonic()
while time.monotonic() - t0 < secs:
    b = rt(LO, 0x44)
    f = lambda a: struct.unpack_from('<i', b, a - 0x8005E68C)[0]
    fr = f(0x8005E6C4)
    if fr not in seen:
        seen[fr] = (f(0x8005E6A8), f(0x8005E6BC))
call('breakpoint', action='remove', type='execute', address='0x80010000')
call('pause')
rows = [v for k, v in sorted(seen.items())][2:]
cpu = [r[0] for r in rows]
q = lambda x, p: sorted(x)[int(len(x) * p)]
r = dict(tag=tag, limit=limit, frames=len(rows), cpu_mean=round(statistics.mean(cpu)), cpu_p95=q(cpu, .95),
         cpu_max=max(cpu), slow=sum(1 for v in rows if v[1] > 2),
         slow_pct=round(100 * sum(1 for v in rows if v[1] > 2) / len(rows), 2))
print(r, flush=True)
(MY / f'perf_{tag}.json').write_text(json.dumps(dict(summary=r, rows=rows)) + '\n')
call('continue')
