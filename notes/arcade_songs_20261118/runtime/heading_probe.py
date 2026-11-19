"""Read the select's heading sprite (SelectUiSprites[3]: 'Stage Select' / 'Character Select', 208x20 each) and its
texels/CLUT from VRAM while the select is up (2026-11-19, the SOUNDTRACK heading). NEW CE probe; prints the record and
writes heading_probe.json (index rows of the stage heading, CLUT words) beside this file."""
import json, struct, sys
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'tools'))
from duckstation_http import NativeMCP
import numpy as np
from PIL import Image

SPRITES = 0x80096970 - 7 * 0x30          # SelectUiSprites (select_soundtrack.c: [7] at 80096970)
with NativeMCP('http://127.0.0.1:2491/mcp', timeout=60) as m:
    def call(tool, **a):
        r = m.call(tool, a)
        t = r['content'][0].get('text', '')
        try:
            return json.loads(t)
        except Exception:
            return t
    rec = bytes.fromhex(call('read_memory', address=hex(SPRITES + 3 * 0x30), size=0x30)['data'])
    u, v = rec[0x0E], rec[0x0F]
    w, h, clut, tpage = struct.unpack_from('<hhHH', rec, 0x10)
    px, py = (tpage & 15) * 64, (tpage >> 4 & 1) * 256
    depth = tpage >> 7 & 3
    print(dict(u=u, v=v, w=w, h=h, clut=hex(clut), tpage=hex(tpage), page_xy=(px, py), depth=depth))
    cx, cy = (clut & 0x3F) * 16, clut >> 6
    words = 208 // 4 if depth == 0 else 208 // 2
    r = call('read_vram_raw', x=px + u // (4 if depth == 0 else 2), y=py + v, width=words, height=40) \
        if False else None
    out = dict(u=u, v=v, w=w, h=h, clut=clut, tpage=tpage, page=[px, py], depth=depth, clut_xy=[cx, cy])
    for name, rect in (('pixels', (px + u // (4 if depth == 0 else 2), py + v, words, 40)), ('clut', (cx, cy, 16, 1))):
        res = call('read_vram_region', x=rect[0], y=rect[1], width=rect[2], height=rect[3])
        out[name + '_png'] = res.get('output_path') if isinstance(res, dict) else str(res)
    print(out)
    (ME / 'heading_probe.json').write_text(json.dumps(out, indent=1) + '\n')
