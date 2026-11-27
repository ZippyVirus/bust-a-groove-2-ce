"""Kitty-N (1G)'s floor tiles in play (NEW CE 2026-11-27): which tiles of the 18 x 16 grid BAG1's packets mark absent
(ordering depth +0x1E = 0, skipped by BAG1 801E1BE0 and by the clipper alike). VERSUS Heat v Kitty-N on stage 23,
read 5 s after the dancing starts from the packet pointer 801E4BC0, display buffer 0."""
import json, struct, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.argv = sys.argv[:1] + ['_holes']
import floor_ab as F
drv, T = F.drv, F.T
with F.Game() as g:
    g.prepare_stage(0, 7, 23)
drv.call('set_speed', speed=1)
T.wait_dancing()
time.sleep(5)
drv.call('pause')
ptr = struct.unpack('<I', drv.rt(0x801E4BC0, 4))[0]
data = b''.join(drv.rt(ptr + o, 0x800) for o in range(0, 11520, 0x800))[:11520]
drv.call('continue')
rows = [''.join('#' if struct.unpack_from('<H', data, (r * 18 + c) * 40 + 0x1E)[0] else '.' for c in range(18))
        for r in range(16)]
(HERE / 'kitty_holes.json').write_text(json.dumps(dict(disc=T.ENV['disc'], packets=hex(ptr), state=drv.read(0x8005E7B4),
                                                       rows=rows), indent=1))
for r, line in enumerate(rows):
    print(f'row {r:2d} z {-5760 + 640 * r:6d} {line}')
