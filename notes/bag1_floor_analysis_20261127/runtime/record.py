"""Screenshot BAG1 every INTERVAL s for SECONDS, as contact sheets of 24 (shots/NAME_sheet_N.png)."""
import os, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2433/mcp')
sys.path.insert(0, str(HERE.parents[2] / 'notes/gaso_port/runtime'))
import drv
from PIL import Image, ImageDraw
name, seconds, interval = sys.argv[1], float(sys.argv[2]), float(sys.argv[3])
frames, t0 = [], time.monotonic()
while time.monotonic() - t0 < seconds:
    p = drv.shot(f'_rec', HERE / 'shots')
    im = Image.open(p).convert('RGB')
    im = im.crop((0, im.height * 15 // 100, im.width, im.height * 85 // 100)).resize((320, 230))
    ImageDraw.Draw(im).text((4, 2), f'{time.monotonic() - t0:5.1f}s', fill=(255, 255, 0))
    frames.append(im)
    time.sleep(max(0, interval - 0.3))
for k in range(0, len(frames), 24):
    s = Image.new('RGB', (320 * 6, 230 * 4))
    for i, im in enumerate(frames[k:k + 24]):
        s.paste(im, ((i % 6) * 320, (i // 6) * 230))
    s.save(HERE / 'shots' / f'{name}_sheet_{k // 24}.png')
print(len(frames), 'frames')
