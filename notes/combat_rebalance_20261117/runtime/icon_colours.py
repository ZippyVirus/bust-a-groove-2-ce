"""The command-row icons' colours from VRAM (NEW CE 2026-11-24, user: a lost score "should be the same red as the Circle
icon"). Uses a match already on screen, or starts one; dumps VRAM and, for each button (icon_masks.py's table), counts
its opaque texels' CLUT colours and prints the most used ones as 8-bit RGB (and the packet modulation that tints the
score digits' white row to that colour: 0x80 = 1.0). Writes runtime/icon_colours.json.

    python notes/combat_rebalance_20261117/runtime/icon_colours.py
"""
import json, struct, sys, time
from collections import Counter
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
from icon_masks import ICON, NAMES, sprite
drv = T.drv


def say(*a):
    print(time.strftime('%H:%M:%S'), *a, flush=True)


def main():
    say('status')
    if drv.call('get_status')['state'] != 'running' or drv.read(0x8005E7BC, 4) != 3:
        say('starting a match')
        T.harness_match(0, 7, [None, 40])
        T.wait_dancing()
    say('dump vram')
    vram = Path(drv.call('dump_vram', format='bin')['path']).read_bytes()
    px = lambda x, y: struct.unpack_from('<H', vram, 2 * (y * 1024 + x))[0]
    u0, v0, _, tpage = sprite(0)
    bx, by, depth = (tpage & 15) * 64, (tpage >> 4 & 1) * 256, tpage >> 7 & 3
    out = {}
    for k, (u, v, sheet, row) in enumerate(ICON):
        if not sheet & 0x80:
            u, v = u + u0, v + v0
        clut = sprite(sheet & 15)[2] + row * 0x40
        cx, cy = (clut & 0x3F) * 16, clut >> 6
        cnt = Counter()
        for y in range(13):
            for x in range(21):
                uu, vv = (u + x) & 0xFF, (v + y) & 0xFF
                word = px(bx + uu // 4, by + vv) if depth == 0 else px(bx + uu // 2, by + vv)
                idx = word >> (4 * (uu & 3)) & 15 if depth == 0 else word >> (8 * (uu & 1)) & 255
                c = px(cx + idx, cy)
                if c:
                    cnt[c] += 1
        top = [((c & 31) * 255 // 31, (c >> 5 & 31) * 255 // 31, (c >> 10 & 31) * 255 // 31, n)
               for c, n in cnt.most_common(4)]
        out[NAMES[k]] = top
        say(NAMES[k], top)
    (HERE / 'icon_colours.json').write_text(json.dumps(out, indent=1))


if __name__ == '__main__':
    main()
