"""Fixed forced camera, many consecutive frames (the stage animation runs): vis of objects + origin of 1..7.
    series.py <tag> ex ey ez pitch yaw nframes [shot_every]"""
import sys, struct
import numpy as np
from orbit import *
a = sys.argv[1:]
tag = a[0]; eye = np.array([float(x) for x in a[1:4]]); pitch, yw = np.radians(float(a[4])), np.radians(float(a[5]))
n = int(a[6]); every = int(a[7]) if len(a) > 7 else 4
d = np.array([-np.sin(yw) * np.cos(pitch), np.sin(pitch), -np.cos(yw) * np.cos(pitch)])
m = look(eye, eye + d * 1000)
call('load_state', slot=int(__import__('os').environ.get('SLOT', '8')))
bp = hex(Rl.linked(FUB, drv.EXE))
call('breakpoint', action='add', type='execute', address=bp)
try:
    for k in range(n):
        call('continue'); wait_paused(); put(m, eye)
        sp = int.from_bytes(raw(0x8008A2C8, 4), 'little')
        mats = int.from_bytes(rt(sp + 0x28, 4), 'little')
        ys = [struct.unpack_from('<h', rt(mats + 32 * i + 0x18, 2))[0] for i in range(1, 8)]
        v = vis()
        print(k, v[:9], ys, flush=True)
        if k % every == 0:
            call('breakpoint', action='remove', type='execute', address=bp)
            call('frame_step'); wait_paused(); shot(f'{tag}_{k // every:02d}', MY / 'shots')
            call('breakpoint', action='add', type='execute', address=bp)
finally:
    call('breakpoint', action='remove', type='execute', address=bp)
