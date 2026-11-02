"""Same match, same camera: flip WIDESCREEN between frames on Bi-O's stage and capture pairs, to see if the panorama covers the wider view.
Candidate, 2346. The bit is set in RAM only. The picture is kept at the console's 4:3 for OFF and stretched to 16:9 for both to compare coverage."""
import json, sys, time
from pathlib import Path
from PIL import Image
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[1]; OUT = HERE/'ws'
sys.path[:0] = [str(ROOT/'tools'), str(ROOT/'notes/four_beat_guidance_20261030/candidate')]
import mcp_client, runtime
runtime.OUT = OUT; runtime.IMAGE = ROOT/'BAG2_build/candidate'
FLAG = 0x8005495D
base = None
def pic(n):
    for _ in range(40):
        try:
            m = Image.open(OUT/f'{n}.png').convert('RGB'); break
        except OSError: time.sleep(.05)
    W, H = m.size; a = H*4//3; return m.crop(((W-a)//2, 0, (W+a)//2, H))
pairs = []
with mcp_client.NativeMCP('http://127.0.0.1:2346/mcp') as c:
    h = runtime.Harness(c)
    h.cold_boot((0, 0), two=True, stage_moves=('Right',)*9)
    base = h.raw(FLAG, 1)[0] & 0x7f
    h.call('set_speed', speed=1); h.call('continue'); end = time.monotonic()+50
    while not h.v(0x8005FC06, 1):
        assert time.monotonic() < end; time.sleep(.05)
    for k in range(int(sys.argv[1])):
        time.sleep(float(sys.argv[2])); h.call('pause')
        for mode, v in (('off', base), ('on', base | 0x80)):
            h.call('write_memory', address=hex(FLAG), data=f'{v:02x}')
            h.frames(6)
            h.call('take_screenshot', path=str(OUT/f'ab{k:02d}_{mode}.png'))
        h.call('write_memory', address=hex(FLAG), data=f'{base:02x}')
        pairs.append(k); h.call('continue')
    h.call('pause'); st = h.state(); print('stage', st['stage'], flush=True); h.call('continue')
w = 400; hh = 225; s = Image.new('RGB', (w*2, hh*len(pairs)))
for r, k in enumerate(pairs):
    for col, mode in enumerate(('off', 'on')):
        m = pic(f'ab{k:02d}_{mode}'); s.paste(m.resize((w, hh)), (col*w, r*hh))
s.save(OUT/'sheet_bio_ab.png'); print(s.size)
