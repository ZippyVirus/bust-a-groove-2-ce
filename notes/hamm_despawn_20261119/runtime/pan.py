"""Cameras at a fixed eye panning by yaw (burger stack drifting to the picture's left edge), built vs all admitted.
    pan.py <tag> ex ey ez pitch_deg "yaw1,yaw2,..."   (yaw 0 looks toward -z)"""
import sys, json
import numpy as np
from orbit import *
a = sys.argv[1:]
tag = a[0]; eye = np.array([float(x) for x in a[1:4]]); pitch = np.radians(float(a[4]))
yaws = [float(x) for x in a[5].split(',')]
call('load_state', slot=int(__import__('os').environ.get('SLOT', '8')))
orig = {x: raw(x, 4) for x in REJECTS}
bp = hex(Rl.linked(FUB, drv.EXE))
call('breakpoint', action='add', type='execute', address=bp)
rows = []
try:
    for k, yw in enumerate(yaws):
        y = np.radians(yw)
        d = np.array([-np.sin(y) * np.cos(pitch), np.sin(pitch), -np.cos(y) * np.cos(pitch)])
        m = look(eye, eye + d * 1000)
        pb, pa = MY / 'shots' / f'{tag}_{k:02d}_built.png', MY / 'shots' / f'{tag}_{k:02d}_all.png'
        vb = frame(m, eye, pb, 0, orig, bp); va = frame(m, eye, pa, 1, orig, bp)
        rows.append(dict(k=k, yaw=yw, built=vb, all=va, px=diffpx(pb, pa))); print(rows[-1], flush=True)
finally:
    call('breakpoint', action='remove', type='execute', address=bp)
    for x in REJECTS: call('write_memory', address=hex(x), data=orig[x].hex())
(MY / 'shots' / f'{tag}.json').write_text(json.dumps(rows, indent=1) + '\n')
