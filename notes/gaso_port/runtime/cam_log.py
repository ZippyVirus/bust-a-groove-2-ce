"""Log the rendered camera pose per frame (eye 8005E538, target 8005E4A8, roll 8005E560, Studio
addresses) with the XA clock, first-beat time, beat, game type and flow step.

    python cam_log.py NAME FRAMES [--step N] [--from CLOCK]

Run with the emulator already where logging should start; it pauses and frame-steps
(no RAM writes, no input), then resumes. Writes NAME.json next to this script.
"""
import json, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from drv import *

name, count = sys.argv[1], int(sys.argv[2])
step = int(sys.argv[sys.argv.index('--step') + 1]) if '--step' in sys.argv else 1
if '--from' in sys.argv:                  # run until the XA clock reaches this value (after a reset to 0)
    start = int(sys.argv[sys.argv.index('--from') + 1])
    end = time.monotonic() + 120
    while not (0 < read(0x8008A354, 4, True) and read(0x8005FB5A, 2, True) > 0
               and read(0x8008A354, 4, True) >= start):
        if time.monotonic() > end:
            raise RuntimeError('clock timeout')
        time.sleep(.05)
call('pause')
rows = []
for i in range(count):
    b = raw(0x8005E4A8, 0x1740)
    g = lambda a, n=4: int.from_bytes(b[a - 0x8005E4A8:a - 0x8005E4A8 + n], 'little', signed=True)
    eye = tuple(g(0x8005E538 + 4 * k) for k in range(3))
    tgt = tuple(g(0x8005E4A8 + 4 * k) for k in range(3))
    rows.append(dict(i=i, clock=read(0x8008A354, 4, True), first=g(0x8005FB5A, 2), beat=g(0x8005FBDA, 2),
                     flow=g(0x8005E7BC), type=g(0x8005E6A4, 2), attack=g(0x8005E525, 1),
                     eye=eye, target=tgt, roll=g(0x8005E560)))
    for _ in range(step):
        call('frame_step')
call('continue')
(HERE/'fixes'/f'{name}.json').write_text(json.dumps(rows))
prev = None
for r in rows:
    pose = r['eye'] + r['target']
    d = None if prev is None else max(abs(a - b) for a, b in zip(pose, prev))
    prev = pose
    print(r['i'], r['clock'], r['first'], r['beat'], r['flow'], r['eye'], r['target'], d)
