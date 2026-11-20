"""Forced look-at cameras around a target on Hamm's stage, each drawn as built and with Exe_FrameUpdateB's flag/range
rejects removed.   orbit.py <tag> tx ty tz dist height yaw0 yaw1 steps
From slot 8 (low.py). Shots shots/<tag>_NN_{built,all}.png, rows in shots/<tag>.json."""
import json, struct, sys
import numpy as np
from low import *
from force import FUB
import relayout as Rl
from abobj import REJECTS, diffpx

def look(eye, target):
    f = target - eye; f /= np.linalg.norm(f)
    up = np.array([0, 1.0, 0])
    d = -(up - up.dot(f) * f); d /= np.linalg.norm(d)
    return np.array([1.6 * np.cross(d, f), d, f])

def put(m, eye):
    t = -(m @ eye)
    b = struct.pack('<9h', *[int(round(v * 4096)) for v in m.flatten()]) + b'\0\0' + struct.pack('<3i', *[int(round(v)) for v in t])
    call('write_memory', address=hex(Rl.linked(0x8005E4D0, drv.EXE)), data=b.hex())

def frame(m, eye, path, nop, orig, bp, settle=3):
    call('load_state', slot=int(__import__('os').environ.get('SLOT', '8')))
    for a in REJECTS:
        call('write_memory', address=hex(a), data='00000000' if nop else orig[a].hex())
    for _ in range(settle):
        call('continue'); wait_paused(); put(m, eye)
    call('breakpoint', action='remove', type='execute', address=bp)
    call('frame_step'); wait_paused()
    shot(path.stem, path.parent)
    v = vis()
    call('breakpoint', action='add', type='execute', address=bp)
    return v

if __name__ == '__main__':
    a = sys.argv[1:]
    tag = a[0]; target = np.array([float(x) for x in a[1:4]]); dist, height = float(a[4]), float(a[5])
    y0, y1, n = float(a[6]), float(a[7]), int(a[8])
    call('load_state', slot=int(__import__('os').environ.get('SLOT', '8')))
    orig = {x: raw(x, 4) for x in REJECTS}
    bp = hex(Rl.linked(FUB, drv.EXE))
    call('breakpoint', action='add', type='execute', address=bp)
    rows = []
    try:
        for k in range(n):
            yaw = np.radians(y0 + (y1 - y0) * k / max(1, n - 1))
            eye = target + np.array([dist * np.sin(yaw), height - target[1], dist * np.cos(yaw)])
            m = look(eye, target)
            pb, pa = MY / 'shots' / f'{tag}_{k:02d}_built.png', MY / 'shots' / f'{tag}_{k:02d}_all.png'
            vb = frame(m, eye, pb, 0, orig, bp)
            va = frame(m, eye, pa, 1, orig, bp)
            rows.append(dict(k=k, yaw=round(float(np.degrees(yaw))), eye=eye.round().tolist(), built=vb, all=va, px=diffpx(pb, pa)))
            print(rows[-1], flush=True)
    finally:
        call('breakpoint', action='remove', type='execute', address=bp)
        for x in REJECTS: call('write_memory', address=hex(x), data=orig[x].hex())
    (MY / 'shots' / f'{tag}.json').write_text(json.dumps(rows, indent=1) + '\n')
