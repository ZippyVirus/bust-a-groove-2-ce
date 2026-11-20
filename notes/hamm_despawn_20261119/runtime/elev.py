"""Forced cameras at several elevations / yaws looking at a target (built only), from slot 8.
    elev.py <tag> tx ty tz dist "h1,h2,..." "yaw1,yaw2,..." """
import sys, json
import numpy as np
from orbit import *
a = sys.argv[1:]
tag = a[0]; target = np.array([float(x) for x in a[1:4]]); dist = float(a[4])
hs = [float(x) for x in a[5].split(',')]; yaws = [float(x) for x in a[6].split(',')]
call('load_state', slot=int(__import__('os').environ.get('SLOT', '8')))
orig = {x: raw(x, 4) for x in REJECTS}
bp = hex(Rl.linked(FUB, drv.EXE))
call('breakpoint', action='add', type='execute', address=bp)
k = 0
try:
    for h in hs:
        for yw in yaws:
            y = np.radians(yw)
            eye = target + np.array([dist * np.sin(y), h - target[1], dist * np.cos(y)])
            frame(look(eye, target), eye, MY / "shots" / f"{tag}_{k:02d}.png", int(__import__("os").environ.get("NOP", "0")), orig, bp)
            print(k, h, yw, flush=True); k += 1
finally:
    call('breakpoint', action='remove', type='execute', address=bp)
