"""The C and u of the CPU emblem (NEW CE, 2026-11-22, user: "remember that the 2p should say CPU on its cursor on its
portrait. Remember to use Tengoku mix to generate it. Only the C should be capitalized, and it should be in the same
font. You can reuse the the lowercase p in 2p").

The portrait emblems (BUST2.BIN entry 13 child 2, SelectUiSprites[1]: 96x28 4-bit "1p" / "2p", yellow letters with a
black outline on a red / blue streak, CLUT 512,481) say "Cpu" while their side is the VERSUS CPU: one lettering for
both sides (a Tengoku Mix "C", the retail 2p emblem's "p", a Tengoku Mix "u", tools/versus_level_art.py emblem_word())
on each side's streak with its old letters taken out (emblems(); since 2026-11-22 evening, user: "The p on the player 1
cursor appears differently, and the positioning of the letters is completely different between the first and second
players cpu cursor. As well, some pixels can be seen between the C and p on the second cursor"). The two letters are rendered here by the Lettering Studio's renderer
(tools/lettering_font.py studio_font / native_pixels, the supplied Tengoku Mix TTF, Fill available area) and mapped onto
the emblem's own inks (outline -> 15 black, the fill's coverage ramp -> the yellow ramp 10..13), then committed as
tools/assets/select/cpu_emblem_glyphs.json so a build needs no font tooling.

    python tools/cpu_emblem_art.py           # needs fontTools, skia-pathops, aggdraw (pip)
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
GLYPHS = ROOT / 'tools/assets/select/cpu_emblem_glyphs.json'
SIZES = {'C': (30, 20), 'u': (24, 16)}             # the render boxes: the digit's footprint, the p's bowl


def render():
    import numpy as np
    from lettering_font import studio_font, native_pixels
    font = studio_font(json.loads((ROOT / 'BAG2_build/generated/typeface/font.json').read_text()))
    out = {}
    for ch, (w, h) in SIZES.items():
        g = native_pixels(ch, font, w, h, fill=True)
        e = np.zeros(g.shape, np.uint8)
        e[(g >= 1) & (g <= 6)] = 15                 # the outline -> the emblem's black
        for lo, ink in ((7, 10), (9, 11), (11, 12), (13, 13)):
            e[g >= lo] = ink                        # the fill's ramp -> the emblem's yellow ramp
        out[ch] = [''.join('%X' % v for v in row) for row in e]
    return out


def glyphs():
    """{'C': rows, 'u': rows} of emblem palette indices (hex digits, 0 = clear)."""
    import numpy as np
    doc = json.loads(GLYPHS.read_text())
    return {k: np.array([[int(c, 16) for c in row] for row in v], np.uint8) for k, v in doc['glyphs'].items()}


if __name__ == '__main__':
    import hashlib
    from lettering_font import FONT_PATH
    doc = dict(text='Cpu (C and u; the p is the retail emblem\'s)', font_family='Tengoku Mix', fit='fill',
               source_font=str(FONT_PATH.relative_to(ROOT)).replace('\\', '/'),
               source_font_sha256=hashlib.sha256(FONT_PATH.read_bytes()).hexdigest(), boxes=SIZES, glyphs=render())
    GLYPHS.write_text(json.dumps(doc, indent=1) + '\n', encoding='utf-8', newline='\n')
    print(f'{GLYPHS.relative_to(ROOT)} written')
