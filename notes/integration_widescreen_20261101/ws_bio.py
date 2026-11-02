"""Bi-O's stage with WIDESCREEN ON on the candidate, 2346: sample a whole match, stretched as a 16:9 screen shows it."""
import json, sys, time
from pathlib import Path
from PIL import Image
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[1]; OUT = HERE/'ws'
sys.path[:0] = [str(ROOT/'tools'), str(ROOT/'notes/four_beat_guidance_20261030/candidate')]
import mcp_client, runtime
runtime.OUT = OUT; runtime.IMAGE = ROOT/'BAG2_build/candidate'
FLAG = 0x8005495D
names = []
with mcp_client.NativeMCP('http://127.0.0.1:2346/mcp') as c:
    h = runtime.Harness(c)
    h.cold_boot((0, 0), two=True, stage_moves=('Right',)*9)
    h.call('write_memory', address=hex(FLAG), data='%02x' % (h.raw(FLAG, 1)[0] | 0x80))
    st = h.state(); print('stage', st['stage'], 'flag', hex(h.raw(FLAG, 1)[0]), flush=True)
    h.call('set_speed', speed=2); h.call('continue')
    time.sleep(6)
    for i in range(16):
        n = f'bio_{i:02d}'; p = OUT/f'{n}.png'; h.call('take_screenshot', path=str(p)); names.append(n)
        time.sleep(2.5)
    h.call('set_speed', speed=1); print('state', h.v(0x8005E7B4), flush=True)
ims = []
for n in names:
    for _ in range(40):
        try:
            m = Image.open(OUT/f'{n}.png').convert('RGB'); break
        except OSError: time.sleep(.05)
    W, H = m.size; a = H*4//3; ims.append(m.crop(((W-a)//2, 0, (W+a)//2, H)).resize((H*16//9, H)))
w = 320; hh = ims[0].size[1]*w//ims[0].size[0]; s = Image.new('RGB', (w*3, hh*5))
for k, m in enumerate(ims[:15]): s.paste(m.resize((w, hh)), ((k % 3)*w, (k//3)*hh))
s.save(OUT/'sheet_bio.png')
