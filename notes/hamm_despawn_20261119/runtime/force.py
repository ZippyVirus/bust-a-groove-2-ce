"""Force the camera view on Hamm's stage: from slot 8 (low.py), at Exe_FrameUpdateB entry write g_CameraView with a
given rotation (taken from the game at <skip> frames) and the eye moved to height y; screenshot each height.
    force.py <tag> <skip> y1 y2 ... [--dx X --dz Z --pitch P]"""
import struct, sys
import numpy as np
from low import *
import relayout as Rl
FUB = 0x8002F1EC

def put_view(m, eye):
    t = -(m @ eye)
    b = struct.pack('<9h', *[int(round(v * 4096)) for v in m.flatten()]) + b'\0\0' + struct.pack('<3i', *[int(round(v)) for v in t])
    call('write_memory', address=hex(Rl.linked(0x8005E4D0, drv.EXE)), data=b.hex())

def rot_pitch(m, deg):
    a = np.radians(deg); c, s = np.cos(a), np.sin(a)
    return np.array([[1, 0, 0], [0, c, -s], [0, s, c]]) @ m

def run(tag, skip, ys, dx=0, dz=0, pitch=0, settle=3):
    call('load_state', slot=int(__import__('os').environ.get('SLOT', '8')))
    for _ in range(skip):
        call('frame_step'); wait_paused()
    b = raw(0x8005E4D0, 0x20)
    m = np.array(struct.unpack_from('<9h', b, 0), float).reshape(3, 3) / 4096
    t = np.array(struct.unpack_from('<3i', b, 0x14), float)
    e0 = -np.linalg.inv(m) @ t
    m = rot_pitch(m, pitch)
    bp = hex(Rl.linked(FUB, drv.EXE))
    call('breakpoint', action='add', type='execute', address=bp)
    out = []
    try:
        for i, y in enumerate(ys):
            eye = np.array([e0[0] + dx, y, e0[2] + dz])
            for _ in range(settle):
                call('continue'); wait_paused()
                put_view(m, eye)
            call('breakpoint', action='remove', type='execute', address=bp)
            call('frame_step'); wait_paused()        # finish the frame drawn with the forced view
            shot(f'{tag}_{i:02d}', MY / 'shots')
            call('breakpoint', action='add', type='execute', address=bp)
            out.append((i, y, vis())); print(out[-1], flush=True)
    finally:
        call('breakpoint', action='remove', type='execute', address=bp)
    return out

if __name__ == '__main__':
    a = sys.argv[1:]; kw = {}
    while '--' in ''.join(a[-2:-1]) and a[-2].startswith('--'):
        kw[a[-2][2:]] = float(a[-1]); a = a[:-2]
    run(a[0], int(a[1]), [float(v) for v in a[2:]], **kw)
