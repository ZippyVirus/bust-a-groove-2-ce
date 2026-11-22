"""Round 3 (2026-11-22) baseline: empty VRAM on the VERSUS select (choosing and stage select), 8-word x 4-row blocks
over x 0..1023, y 0..511, so the CPU LEVEL box art, the digit strip and the CPU tag go where nothing is drawn from.
NEW CE driver; own DuckStation (MCP 2517), cold boot, controller 1 only. Output vram_vs.json + vram_vs_*.txt."""
import json, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
import drv
from drv import read, tap, call, boot, wait
from PIL import Image


def vmap(tag):
    r = call('read_vram_region', x=0, y=0, width=1024, height=512)
    img = Image.open(r['output_path']).convert('RGBA')
    px = img.load()
    rows = []
    for by in range(0, 512, 4):
        rows.append(''.join('.' if all(px[bx + i, by + j][:3] == (0, 0, 0) for i in range(8) for j in range(4)) else '#'
                            for bx in range(0, 1024, 8)))
    (ME / f'vram_vs_{tag}.txt').write_text('\n'.join(rows) + '\n')
    img.save(ME / f'vram_vs_{tag}.png')
    return rows


boot(speed=3)
tap('Down', .4)
tap('Cross', 1.5)
wait(0x8005E7B4, 13, 20)
time.sleep(2)
call('set_speed', speed=1)
out = {'choosing': vmap('choosing')}
tap('Cross', .8); tap('Cross', 1.0); tap('Cross', .8); tap('Cross', 1.5)
time.sleep(2)
out['stage'] = vmap('stage')
(ME / 'vram_vs.json').write_text(json.dumps(out, indent=0) + '\n')
print('ok')
