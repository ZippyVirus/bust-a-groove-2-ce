"""The RANDOM cell's name (NEW CE, 2026-11-22, user: "The Random character name should be in the Tengoku Mix font, generated
from the project site").

Rendered by the Lettering Studio's own renderer (tools/lettering_font.py studio_font / native_pixels: the supplied
Tengoku Mix TTF, BAG2_build/generated/typeface/BAG2_Lettering_Studio.html uses the same contours) with the Studio's
character-select one-line preset: 176 x 34, Fill available area, the retail Character select palette (entry 13 child 41,
the name sheets' CLUT, so the command-mode rows tint it as they tint every name). Written as a 4-bit TIM without CLUT for
VRAM words (960, 420): texture page 31 at u 0, v 164, under the ROBO-Z name image (v 136..163) in rows every select leaves
empty (notes/versus_cpu_20261120/runtime/vram_vs.py; the SOUNDTRACK screen's vram_map). Committed with its metadata
(*.tim is git-ignored: git add -f) so a build needs no font tooling; tools/select_soundtrack.py art_layout uploads it
through the HUD pack's art child (the preloader runs in the ONE PLAYER and VERSUS selects since 2026-11-22).

    python tools/random_name_art.py          # needs fontTools, skia-pathops, aggdraw (pip)
"""
import hashlib
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
TIM = ROOT / 'tools/assets/select/random_name.tim'
META = ROOT / 'tools/assets/select/random_name.json'
TEXT, WIDTH, HEIGHT = 'Random', 176, 34     # 'RANDOM' until 2026-11-22 (user: "Only the R in random should be capitalized")
XY = (960, 420)                                    # VRAM words: page 31 (960, 256), v 164


def close_seams(pixels):
    """Close the font's hairline joins (user 2026-11-22: "The Random title has a little slit on the a"): where a stroke
    meets another (the a's hook and its stem, the d's bowl and its stem) the Tengoku Mix contours leave a gap thinner
    than a pixel, which the 34-row raster shows as a 1-pixel darker column inside the yellow fill. A fill pixel (ink
    7..15) between two bright fill pixels (13..15) takes the darker of the two; then the pixel above it, if it is darker
    than both of its own neighbours (the seam's anti-aliased top), takes their average."""
    import numpy as np
    p = pixels.astype(int)
    left, right = np.roll(p, 1, 1), np.roll(p, -1, 1)
    seam = (p >= 7) & (p < 13) & (left >= 13) & (right >= 13)
    p[seam] = np.minimum(left, right)[seam]
    top = np.roll(seam, -1, 0) & ~seam & (p >= 7) & (p < np.minimum(left, right))
    p[top] = ((left + right) // 2)[top]
    return p.astype(pixels.dtype)


def render():
    import numpy as np
    import bag2font as font
    from lettering_font import FONT_PATH, native_pixels, studio_font
    manifest = json.loads((ROOT / 'BAG2_build/generated/typeface/font.json').read_text())
    pixels = close_seams(native_pixels(TEXT, studio_font(manifest), WIDTH, HEIGHT, fill=True))
    palette = font.lettering_palettes()['select']
    packed = (pixels[:, ::2] | (pixels[:, 1::2] << 4)).astype(np.uint8).tobytes()
    tim = struct.pack('<II', 16, 0) + struct.pack('<I4H', 12 + len(packed), XY[0], XY[1], WIDTH // 4, HEIGHT) + packed
    meta = dict(preset='select-one-line', palette='select', palette_words=list(palette), outline=manifest['outline'],
                fit='fill', font_family='Tengoku Mix', source_font=str(FONT_PATH.relative_to(ROOT)).replace('\\', '/'),
                source_font_sha256=hashlib.sha256(FONT_PATH.read_bytes()).hexdigest(), text=TEXT, width=WIDTH,
                height=HEIGHT, bpp=4, image_xy_vram_words=list(XY), clut_xy=None)
    return tim, meta


def texture():
    """(VRAM rect, texel bytes) of the committed TIM."""
    tim = TIM.read_bytes()
    tag, flag = struct.unpack_from('<II', tim)
    _, x, y, w, h = struct.unpack_from('<I4H', tim, 8)
    if (tag, flag, (x, y, w, h)) != (16, 0, (*XY, WIDTH // 4, HEIGHT)) or len(tim) != 20 + 2 * w * h:
        raise ValueError('random_name.tim must be the 176x34 4-bit TIM for VRAM (960, 420): run tools/random_name_art.py')
    return (x, y, w, h), tim[20:]


if __name__ == '__main__':
    tim, meta = render()
    TIM.write_bytes(tim)
    META.write_text(json.dumps(meta, indent=2) + '\n', encoding='utf-8', newline='\n')
    print(f'{TIM.relative_to(ROOT)}: {len(tim)} bytes')
