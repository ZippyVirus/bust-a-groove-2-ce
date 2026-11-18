"""Paired frame cost of Heat's clipper per guard limit (2026-11-18): the same frames from one saved state per arm.

    paired_guard.py <tag> [frames=200] [samples=4] [gap=10] [arms=off,56000,48000,40000]

Built image (BAG2CE_CANDIDATE). Accurate CPU (a never-hit breakpoint runs the debug interpreter). Game_Main's rand()
in its GPU wait (8001EBC0) is removed in every arm, so arms build the same frames until one of them loses a vblank
(after that the game advances by 3 and the content drifts a little). Arms: off = the hook set back to retail (no
clipper), a number = the guard's FRAME_LIMIT (801E7300 `li a1, limit + 1`). Per frame: CPU ticks (the game's timer
8005E6A8) and vblanks (8005E6BC; > 2 = a slow, 20 fps frame). Samples start at the opening (3 s in) and every `gap`
seconds after. Output shots/paired_<tag>.json.
"""
import json, statistics, struct, sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused

tag = sys.argv[1]
frames = int(sys.argv[2]) if len(sys.argv) > 2 else 200
samples = int(sys.argv[3]) if len(sys.argv) > 3 else 4
gap = float(sys.argv[4]) if len(sys.argv) > 4 else 10
arms = (sys.argv[5] if len(sys.argv) > 5 else 'off,56000,48000,40000').split(',')
SH = 0x14A0
LO = 0x8005E68C + SH
GUARD, HOOK, RETAIL = 0x801E7300, 0x801E51F4, 0x0C0770B5


def run_arm(arm, guard, hook):
    call('load_state', slot=8)
    if arm == 'off':
        call('write_memory', address=hex(HOOK), data=RETAIL.to_bytes(4, 'little').hex())
    else:
        call('write_memory', address=hex(GUARD), data=(0x34050000 | (int(arm) + 1)).to_bytes(4, 'little').hex())
    rows, last = [], None
    while len(rows) < frames:
        call('frame_step'); wait_paused()
        b = rt(LO, 0x44)
        f = lambda a: struct.unpack_from('<i', b, a - 0x8005E68C)[0]
        fr = f(0x8005E6C4)
        if fr != last:
            rows.append((fr, f(0x8005E6A8), f(0x8005E6BC)))
            last = fr
    call('write_memory', address=hex(GUARD), data=guard.hex())
    call('write_memory', address=hex(HOOK), data=hook.hex())
    return rows


start(0, ws=True)
call('set_speed', speed=1)
guard, hook = rt(GUARD, 4), rt(HOOK, 4)
out = []
for k in range(samples):
    time.sleep(3 if k == 0 else gap)
    call('pause'); wait_paused()
    assert rt(0x8001EBC0, 4) == bytes.fromhex('772d010c')
    call('write_memory', address=hex(0x8001EBC0), data='00000000')
    call('breakpoint', action='add', type='execute', address='0x80010000')
    call('save_state', slot=8)
    beat = read(0x8005F7C0, 2)
    res = {a: run_arm(a, guard, hook) for a in arms}
    call('load_state', slot=8)
    call('write_memory', address=hex(0x8001EBC0), data='772d010c')
    call('breakpoint', action='remove', type='execute', address='0x80010000')
    r = dict(k=k, beat=beat)
    for a, rows in res.items():
        cpu = [x[1] for x in rows]
        r[a] = dict(cpu_mean=round(statistics.mean(cpu)), cpu_max=max(cpu), slow=sum(1 for x in rows if x[2] > 2))
    out.append(dict(r, frames={a: rows for a, rows in res.items()}))
    print(r, flush=True)
    call('continue')
tot = {a: dict(slow=sum(o[a]['slow'] for o in out), cpu_mean=round(statistics.mean(o[a]['cpu_mean'] for o in out)),
               cpu_max=max(o[a]['cpu_max'] for o in out)) for a in arms}
print('total', tot)
(MY / 'shots' / f'paired_{tag}.json').write_text(json.dumps(out) + '\n')
