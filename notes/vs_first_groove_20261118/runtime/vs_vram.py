"""US VS screen probe (NEW CE test driver, 2026-11-18): does the select's 1st Groove texture (VRAM words 960,376,
33x16) survive into the VS screen's two drawn frames, and what are the name sprites' texture records?

Cold boot, VS mode by real pad input, P1 Robo-Z (1G) v P2 Kelly (1G); break on the P1 portrait helper (8004A940, run
when the VS screen starts), step frames, read VRAM and the name records 80056398 (P1) / 80056488 (P2).

    set FIX_IMAGE=../candidate; python vs_vram.py
"""
import json, os, struct, sys, time
from pathlib import Path
MINE = Path(__file__).resolve().parent
ROOT = MINE.parents[2]
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2421/mcp')
os.environ['BAG2CE_CANDIDATE'] = str(ROOT / 'BAG2_build/tests' / os.environ.get('FIX_IMAGE', '../candidate'))
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
from css import *            # noqa
import drv
SH = MINE / 'shots'; SH.mkdir(exist_ok=True)
TIM = (ROOT / 'tools/assets/select/first_groove.tim').read_bytes()


def tim_pixels():
    """4bpp TIM without CLUT: header 8, pixel block length 4, rect 8, then data."""
    flags = struct.unpack_from('<I', TIM, 4)[0]
    at = 8
    if flags & 8:
        at += struct.unpack_from('<I', TIM, at)[0]
    n, x, y, w, h = struct.unpack_from('<I4H', TIM, at)
    return (x, y, w, h), TIM[at + 12:at + n]


def vram(x, y, w, h):
    r = drv.call('read_vram_region', x=x, y=y, width=w, height=h, format='raw')
    return r


def pick(side, obj, presses):
    choose(obj, side=side)
    for _ in range(presses):
        tap('R1', .5, side)
    tap('Cross', 1.0, side)
    tap('Cross', 1.0, side)


rect, pixels = tim_pixels()
print('TIM rect', rect, len(pixels))
boot(speed=2)
two_player()
pick(0, 11, 2)
pick(1, 4, 2)
for _ in range(20):
    if read(SELECT) == 3:
        break
    time.sleep(.3)
time.sleep(1.5)
call('breakpoint', action='clear')
call('breakpoint', action='add', type='execute', address='0x8004a940')
for _ in range(10):
    tap('Cross', .6)
    if call('get_status')['state'] == 'paused':
        break
end = time.monotonic() + 30
while call('get_status')['state'] != 'paused' and time.monotonic() < end:
    time.sleep(.1)
call('breakpoint', action='clear')
out = dict(paused=call('get_status')['state'])
before = vram(*rect)
out['at_start'] = before if isinstance(before, (str, dict)) else str(before)[:200]
for k in range(4):
    call('frame_step'); call('wait_for_pause')
    out[f'frame{k}'] = vram(*rect)
    drv.shot(f'vs_step{k}', SH)
out['name_records'] = {hex(a): list(raw(a, 12)) for a in (0x80056398, 0x80056488, 0x80056368, 0x80056338)}
call('continue')
(MINE / 'vs_vram.json').write_text(json.dumps(out, indent=1, default=str))
print(json.dumps({k: (v if k == 'name_records' or k == 'paused' else str(v)[:300]) for k, v in out.items()}, indent=1))
