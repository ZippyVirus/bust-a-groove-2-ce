"""Consecutive frames from before commands start through two bars, private emulator, test image."""
import json, sys, time
from pathlib import Path
from PIL import Image, ImageDraw
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[1]
sys.path[:0] = [str(HERE), str(ROOT/'tools'), str(ROOT/'notes/four_beat_guidance_20261030/candidate')]
import mcp_client, runtime
OUT = HERE/'shades'; tmp = OUT/'frames'; tmp.mkdir(parents=True, exist_ok=True)
runtime.IMAGE = ROOT/'BAG2_build/tests/integration-flash'; runtime.OUT = OUT
with mcp_client.NativeMCP('http://127.0.0.1:2351/mcp') as c:
    h = runtime.Harness(c); h.cold_boot(0); h.call('continue')
    end = time.monotonic()+40
    while not h.v(0x8005FC06, 1):
        assert time.monotonic() < end; time.sleep(.02)
    h.call('pause')
    bar0 = h.v(0x8005FB74, 2); log = []; i = 0
    while i < 200:
        p = tmp/f'{i:03d}.png'; h.call('take_screenshot', path=str(p)); st = h.state()
        log.append(dict(i=i, clock=st['clock'], bar=st['bar'], beats=st['beats'])); h.frames(1); i += 1
        if h.v(0x8005FB74, 2) >= bar0+8: break
    (OUT/'cycle.json').write_text(json.dumps(log)+'\n')
    ims = [Image.open(tmp/f"{r['i']:03d}.png").convert('RGB') for r in log]
    W, H = ims[0].size; box = (0, int(H*.42), W//2, int(H*.58)); crops = [m.crop(box) for m in ims]
    crops[0].save(OUT/'cycle.webp', save_all=True, append_images=crops[1:], duration=17, loop=0, lossless=True)
    # one bar, every third frame
    sel = crops[::3][:36]; w, hh = sel[0].size
    sheet = Image.new('RGB', (w*2, hh*((len(sel)+1)//2)))
    d = ImageDraw.Draw(sheet)
    for k, cr in enumerate(sel):
        x, y = (k % 2)*w, (k//2)*hh; sheet.paste(cr, (x, y)); r = log[k*3]
        d.text((x+3, y+2), f"clk {r['clock']} b1 {r['clock']-r['beats'][0]:+d}", fill=(255, 255, 0))
    sheet.save(OUT/'cycle_sheet.png'); print(len(log), log[0], log[-1], sheet.size)
    h.call('set_speed', speed=1); h.call('continue')
