"""Dump the attack-stock frames of HUD sheet 0 and their palette rows (Phase 1 step 13, plan 3.5/5.7).

Cold boot, Debug Stage Select match, then read g_HudSprites[0] and [6] and the VRAM under the stock
sprite: the three frames (u + 0, 28, 54; 23 x 14 texels, P1 drawn from u + 2), each rendered with
palette rows 0..15 of g_HudSprites[6].clut. Writes runtime/shots/hud_stock_frames.png (scaled x6) and
hud_stock.json (records, CLUT rows, per-frame opaque columns).

    python hud_sheet.py
"""
import json, os, struct, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('COMBAT_MCP_URL', 'http://127.0.0.1:2433/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests/combat-rebalance'))
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
from css import *            # noqa: F401,F403
import drv
HERE = Path(__file__).resolve().parent


def vram(x, y, w, h):
    r = drv.call('read_vram_region', x=x, y=y, width=w, height=h, format='raw')
    return Path(r['output_path']).read_bytes()


def sprite(n):
    b = drv.raw(0x80055FCC + 48 * n, 48)
    u, v = b[0x0E], b[0x0F]
    w, h, clut, tpage = struct.unpack_from('<hhHH', b, 0x10)
    return dict(u=u, v=v, w=w, h=h, clut=clut, tpage=tpage)


def rgb(c):
    return ((c & 31) * 255 // 31, (c >> 5 & 31) * 255 // 31, (c >> 10 & 31) * 255 // 31, 0 if c == 0 else 255)


def main():
    boot(speed=2)
    drv.debug_stage(0, obj=None, p1_cpu=80)
    for _ in range(120):
        if drv.read(0x8005E7BC, 4) == 3:
            break
        time.sleep(.5)
    time.sleep(3)
    s0, s6 = sprite(0), sprite(6)
    mode = s0['tpage'] >> 7 & 3
    bx, by = (s0['tpage'] & 15) * 64, (s0['tpage'] >> 4 & 1) * 256
    u0, v0 = s0['u'], (s0['v'] - 84) & 0xFF
    assert mode == 0, f'stock sheet is not 4-bit (mode {mode})'
    words = vram(bx + u0 // 4, by + v0, 21, 14)          # 84 texels across, covering frames 0, 28, 54
    texels = []
    for row in range(14):
        line = []
        for k in range(21):
            w = struct.unpack_from('<H', words, (row * 21 + k) * 2)[0]
            line += [w & 15, w >> 4 & 15, w >> 8 & 15, w >> 12]
        texels.append(line[u0 % 4:u0 % 4 + 80])
    cx, cy = (s6['clut'] & 63) * 16, s6['clut'] >> 6
    rows = []
    for r in range(16):
        c = vram(cx, cy + r, 16, 1)
        rows.append([struct.unpack_from('<H', c, 2 * i)[0] for i in range(16)])
    frames = {}
    for name, fu in (('two', 0), ('one', 28), ('none', 54)):
        cols = [x for x in range(23) if any(texels[y][fu + 2 + x] for y in range(14))]
        frames[name] = dict(u=fu, opaque_columns=cols,
                            texels=[texels[y][fu + 2:fu + 25] for y in range(14)])
    out = dict(sprite0=s0, sprite6=s6, clut_rows=rows, frames=frames)
    (HERE / 'hud_stock.json').write_text(json.dumps(out, indent=1) + '\n')
    try:
        from PIL import Image
        scale = 6
        img = Image.new('RGBA', ((23 * 3 + 8) * scale, 16 * 15 * scale), (40, 40, 40, 255))
        for r in range(16):
            for fi, name in enumerate(('two', 'one', 'none')):
                t = frames[name]['texels']
                for y in range(14):
                    for x in range(23):
                        col = rgb(rows[r][t[y][x]])
                        if col[3]:
                            for dy in range(scale):
                                for dx in range(scale):
                                    img.putpixel(((fi * 27 + x) * scale + dx, (r * 15 + y) * scale + dy), col)
        img.save(HERE / 'shots/hud_stock_frames.png')
    except ImportError:
        print('PIL missing: no PNG')
    print(json.dumps({k: v['opaque_columns'] for k, v in frames.items()}))
    print('sprite0', s0, 'sprite6', s6)


main()
