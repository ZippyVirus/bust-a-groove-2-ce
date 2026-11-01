"""Record consecutive native frames across two bars on the private emulator, cropped to the row."""
import json, sys, time
from pathlib import Path
from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path[:0] = [str(HERE), str(ROOT / 'tools'), str(ROOT / 'notes/four_beat_guidance_20261030')]
import mcp_client, runtime

name, mode = sys.argv[1], int(sys.argv[2]) if len(sys.argv) > 2 else 0
OUT = HERE / 'evidence'
tmp = OUT / 'cycle_tmp'
tmp.mkdir(parents=True, exist_ok=True)
runtime.IMAGE = ROOT / 'BAG2_build/tests/command-bar-fill-fix'
runtime.OUT = OUT
with mcp_client.NativeMCP() as c:
    h = runtime.Harness(c)
    h.cold_boot(mode)
    h.call('continue')
    end = time.monotonic() + 40
    while not h.v(0x8005FC06, 1) or h.v(0x8005FB74, 2) < 8:
        assert time.monotonic() < end
        time.sleep(.05)
    h.call('pause')
    bar = h.v(0x8005FB74, 2)
    while h.v(0x8005FB74, 2) == bar:
        h.frames(1)
    frames, log = [], []
    bar = h.v(0x8005FB74, 2)
    seen = 0
    i = 0
    while seen < 2 and i < 260:
        p = tmp / f'{name}_{i:03d}.png'
        h.call('take_screenshot', path=str(p))
        st = h.state()
        log.append(dict(i=i, clock=st['clock'], bar=st['bar'], beats=st['beats']))
        frames.append(p)
        h.frames(1)
        i += 1
        if h.v(0x8005FB74, 2) != bar:
            bar = h.v(0x8005FB74, 2)
            seen += 1
    (OUT / f'{name}_cycle.json').write_text(json.dumps(log) + '\n')
    ims = [Image.open(f).convert('RGB') for f in frames]
    W, H = ims[0].size
    box = (0, int(H * .40), W, int(H * .60))
    crops = [m.crop(box) for m in ims]
    crops[0].save(OUT / f'{name}_cycle.webp', save_all=True, append_images=crops[1:], duration=17, loop=0, lossless=True)
    print(name, len(frames), 'frames', log[0], log[-1])
    n = 12
    idx = [int(k * (len(crops) - 1) / (n - 1)) for k in range(n)]
    sheet = Image.new('RGB', (W, (box[3] - box[1]) * n))
    for k, j in enumerate(idx):
        sheet.paste(crops[j], (0, k * (box[3] - box[1])))
    sheet.save(OUT / f'{name}_cycle_sheet.png')
    h.call('set_speed', speed=1)
    h.call('continue')
