"""The score panel's digits (HUD sheet 0 at v - 0x70, 16 x 5 texels each, sheet order 1..9, 0; drawn with
g_HudSprites[4].clut) rendered through each of the 16 CLUT rows of that block (NEW CE 2026-11-23: the score feedback
popups need a neutral palette to tint; the native row is green, which a tint cannot turn gold or violet).
Needs a match on screen (HUD loaded); starts one with the harness if none is. Writes runtime/digit_palettes.png (x6)
and digit_palettes.json (each row's 16 colours).

    python notes/combat_rebalance_20261117/runtime/digit_palettes.py
"""
import json, struct, sys
from pathlib import Path
from PIL import Image
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
drv = T.drv


def vram(x, y, w, h):
    r = drv.call('read_vram_region', x=x, y=y, width=w, height=h, format='raw')
    return Path(r['output_path']).read_bytes()


def sprite(n):
    b = drv.raw(0x80055FCC + 48 * n, 48)
    w, h, clut, tpage = struct.unpack_from('<hhHH', b, 0x10)
    return dict(u=b[0x0E], v=b[0x0F], clut=clut, tpage=tpage)


def rgb(c):
    return ((c & 31) * 255 // 31, (c >> 5 & 31) * 255 // 31, (c >> 10 & 31) * 255 // 31, 0 if c == 0 else 255)


def main():
    if drv.call('get_status')['state'] != 'running' or drv.read(0x8005E7BC, 4) != 3:
        T.harness_match(0, 7, [100, 100])
        T.wait_dancing()
    s0, s4 = sprite(0), sprite(4)
    bx, by = (s0['tpage'] & 15) * 64, (s0['tpage'] >> 4 & 1) * 256
    u0, v0 = s0['u'], (s0['v'] - 0x70) & 0xFF
    words = vram(bx + u0 // 4, by + v0, 40 + 1, 5)          # 160 texels across (10 digits x 16) + slack
    tex = []
    for row in range(5):
        line = []
        for k in range(41):
            w = struct.unpack_from('<H', words, (row * 41 + k) * 2)[0]
            line += [w & 15, w >> 4 & 15, w >> 8 & 15, w >> 12]
        tex.append(line[u0 % 4:u0 % 4 + 160])
    cx, cy = (s4['clut'] & 63) * 16, s4['clut'] >> 6
    out, pal = Image.new('RGBA', (160, 16 * 7), (40, 40, 40, 255)), {}
    for r in range(16):
        c = vram(cx, cy + r, 16, 1)
        cols = [rgb(struct.unpack_from('<H', c, 2 * i)[0]) for i in range(16)]
        pal[r] = cols
        for y in range(5):
            for x in range(160):
                col = cols[tex[y][x]]
                if col[3]:
                    out.putpixel((x, r * 7 + y), col)
    out.resize((160 * 6, 16 * 7 * 6), Image.NEAREST).save(HERE / 'digit_palettes.png')
    (HERE / 'digit_palettes.json').write_text(json.dumps(dict(sheet0=s0, sprite4=s4, rows=pal), indent=1))
    print('clut', hex(s4['clut']), 'rows 0..15 written')


if __name__ == '__main__':
    main()
