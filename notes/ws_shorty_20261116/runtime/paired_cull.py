"""Paired frame cost of the edge cull on one stage (2026-11-16): the same frames from one saved state, run with this
branch's CE_WsCullFlag (as built) and with the f861399 version (every stage) written back into RAM.

    paired_cull.py <stage> <tag> [frames=240] [samples=3]

Accurate CPU (a never-hit breakpoint runs the debug interpreter). Game_Main's rand() in its GPU wait (8001EBC0) is
removed in both arms, so arms with different timing still build the same frames. Per frame: CPU ticks (game timer)
and the number of stage objects drawn (stage[0xC]). Output shots/paired_<tag>.json.
"""
import json, struct, subprocess, sys, time, statistics
from sboot import *

stage, tag = int(sys.argv[1]), sys.argv[2]
frames = int(sys.argv[3]) if len(sys.argv) > 3 else 240
samples = int(sys.argv[4]) if len(sys.argv) > 4 else 3
OLD = json.loads(subprocess.check_output(['git', '-C', str(MY.parents[2]), 'show',
                                          'HEAD:decomp/widescreen/resident.json']))['slots']['.ws_cull']
old = bytes.fromhex(OLD['code']); old += bytes(120 - len(old))
SH = 0x14A0
LO = 0x8005E68C + SH


def run_arm(code):
    call('load_state', slot=8)
    if code is not None:
        call('write_memory', address='0x8004bd18', data=code.hex())
    sp = int.from_bytes(raw(0x8008A2C8, 4), 'little')
    n = rt(sp + 1, 1)[0]; vis = int.from_bytes(rt(sp + 0xC, 4), 'little')
    rows, last = [], None
    while len(rows) < frames:
        call('frame_step')
        b = rt(LO, 0x44)
        f = lambda a: struct.unpack_from('<i', b, a - 0x8005E68C)[0]
        fr = f(0x8005E6C4)
        if fr != last:
            rows.append((fr, f(0x8005E6A8), sum(rt(vis, n))))
            last = fr
    return rows


start(stage, ws=True)
call('set_speed', speed=1)
new = rt(0x8004BD18, 120)
out = []
for k in range(samples):
    time.sleep(8)
    call('pause')
    assert rt(0x8001EBC0, 4) == bytes.fromhex('772d010c')
    call('write_memory', address=hex(0x8001EBC0), data='00000000')
    call('breakpoint', action='add', type='execute', address='0x80010000')
    call('save_state', slot=8)
    a = run_arm(None)
    b = run_arm(old)
    call('load_state', slot=8)
    call('write_memory', address='0x8004bd18', data=new.hex())
    call('write_memory', address=hex(0x8001EBC0), data='772d010c')
    call('breakpoint', action='remove', type='execute', address='0x80010000')
    pairs = [(x, y) for x, y in zip(a, b) if x[0] == y[0]]
    d = [y[1] - x[1] for x, y in pairs]
    r = dict(k=k, frames=len(pairs), cpu_new=round(statistics.mean(x[1] for x, _ in pairs)),
             cpu_old=round(statistics.mean(y[1] for _, y in pairs)), old_minus_new_median=statistics.median(d),
             old_minus_new_mean=round(statistics.mean(d)), vis_new=round(statistics.mean(x[2] for x, _ in pairs), 2),
             vis_old=round(statistics.mean(y[2] for _, y in pairs), 2),
             over_137k_new=sum(1 for x, _ in pairs if x[1] > 137000), over_137k_old=sum(1 for _, y in pairs if y[1] > 137000))
    out.append(r); print(r, flush=True)
    call('continue')
(MY / 'shots' / f'paired_{tag}.json').write_text(json.dumps(out, indent=1) + '\n')
