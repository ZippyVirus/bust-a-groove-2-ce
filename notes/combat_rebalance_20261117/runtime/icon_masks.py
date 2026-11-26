"""The command-row button icons' silhouettes from VRAM (NEW CE 2026-11-22, for the forbidden input's outline glow).
Loads a match, dumps VRAM, and for each of the 8 buttons (Triangle, Circle, Cross, Square, Up, Right, Down, Left;
the trap module's Icon table: u, v relative to HUD sheet 0 unless bit 7 of the third byte, CLUT sheet and row) decodes
the 21 x 13 icon through its CLUT: a texel is opaque when its CLUT colour is not 0x0000. Prints each mask and the
per-row span (first, last opaque column; 255 for an empty row) the module's table holds.

    python notes/combat_rebalance_20261117/runtime/icon_masks.py
Writes runtime/icon_masks.json.
"""
import json, struct, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
drv = T.drv
ICON = [(0xB6, 0x4D, 0x80 | 4, 0x0E), (0xD8, 0x40, 3, 0), (0x80, 0x4D, 3, 0), (0xCC, 0x4D, 0x80 | 4, 0x0E),
        (0xAC, 0x40, 9, 0), (0x80, 0x40, 9, 3), (0xC2, 0x40, 9, 1), (0x96, 0x40, 9, 2)]
NAMES = ['Triangle', 'Circle', 'Cross', 'Square', 'Up', 'Right', 'Down', 'Left']


def sprite(i):
    raw = drv.raw(0x80055FCC + 48 * i, 48)
    u, v = raw[14], raw[15]
    clut, tpage = struct.unpack_from('<HH', raw, 20)
    return u, v, clut, tpage


def main():
    T.harness_match(0, 7, [None, 40])
    T.wait_dancing()
    path = drv.call('dump_vram', format='bin')['path']
    vram = Path(path).read_bytes()
    px = lambda x, y: struct.unpack_from('<H', vram, 2 * (y * 1024 + x))[0]
    u0, v0, _, tpage = sprite(0)
    bx, by, depth = (tpage & 15) * 64, (tpage >> 4 & 1) * 256, tpage >> 7 & 3
    out = {}
    for k, (u, v, sheet, row) in enumerate(ICON):
        if not sheet & 0x80:
            u, v = u + u0, v + v0
        clut = sprite(sheet & 15)[2] + row * 0x40
        cx, cy = (clut & 0x3F) * 16, clut >> 6
        mask = []
        for y in range(13):
            line = ''
            for x in range(21):
                uu, vv = (u + x) & 0xFF, (v + y) & 0xFF
                if depth == 0:
                    word = px(bx + uu // 4, by + vv)
                    idx = word >> (4 * (uu & 3)) & 15
                else:
                    word = px(bx + uu // 2, by + vv)
                    idx = word >> (8 * (uu & 1)) & 255
                line += '#' if px(cx + idx, cy) else '.'
            mask.append(line)
        spans = [(l.index('#'), l.rindex('#')) if '#' in l else (255, 255) for l in mask]
        out[NAMES[k]] = dict(mask=mask, spans=spans)
        print(NAMES[k]); print('\n'.join(mask)); print(spans)
    (HERE / 'icon_masks.json').write_text(json.dumps(dict(tpage=tpage, depth=depth, icons=out), indent=1))


if __name__ == '__main__':
    main()
