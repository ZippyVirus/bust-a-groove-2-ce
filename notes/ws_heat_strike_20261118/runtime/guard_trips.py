"""How often Heat's clipper is stopped by its frame-time guard (2026-11-18).

    guard_trips.py <tag> <limit> [frames=60] [gap=1.5]

Built image; the guard constant patched (801E7300). Per sampled frame: stop at CE_NearClip_Stage, then at every guard
check (801E7308, the bnez on its sltu; v0 = 0 means late) until the function returns. Counts frames where the
guard stopped it and the beat, so the song sections it affects show.
"""
import json, sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused

tag, limit = sys.argv[1], int(sys.argv[2])
frames = int(sys.argv[3]) if len(sys.argv) > 3 else 60
gap = float(sys.argv[4]) if len(sys.argv) > 4 else 1.5
STAGE, CHECK = 0x801E71DC, 0x801E7308       # 801E7308: bnez on the guard's sltu (v0 = 0: late)
start(0, ws=True)
call('pause')
assert int.from_bytes(rt(0x801E7300, 4), 'little') >> 16 == 0x3405
call('write_memory', address='0x801e7300', data=(0x34050000 | (limit + 1)).to_bytes(4, 'little').hex())
call('set_speed', speed=1)
call('continue')
rows = []
for f in range(frames):
    time.sleep(gap)
    call('pause'); wait_paused()
    call('breakpoint', action='add', type='execute', address=hex(STAGE))
    call('continue'); wait_paused()
    call('breakpoint', action='remove', type='execute', address=hex(STAGE))
    ra = int(call('read_registers')['ra'], 16)
    tripped = False
    objects = 0
    for a in (CHECK, ra):
        call('breakpoint', action='add', type='execute', address=hex(a))
    while True:
        call('continue'); wait_paused()
        r = call('read_registers')
        if int(r['pc'], 16) != CHECK:
            break
        objects += 1
        if int(r['v0'], 16) == 0:          # sltu elapsed < limit + 1 failed: the guard stops the walk here
            tripped = True
    for a in (CHECK, ra):
        call('breakpoint', action='remove', type='execute', address=hex(a))
    rows.append(dict(beat=read(0x8005F7C0, 2), tripped=tripped, objects_checked=objects))
    call('continue')
n = sum(r['tripped'] for r in rows)
print(dict(tag=tag, limit=limit, frames=len(rows), tripped=n, beats=[r['beat'] for r in rows if r['tripped']]))
(MY / 'shots' / f'{tag}.json').write_text(json.dumps(rows, indent=1) + '\n')
