"""Add the supplied CE artwork after guarded patches, preserving retail logo pixels.

Only the title DFS is rebuilt. Append it to DF2 so other entries and all patch
offsets stay stable. The larger logo follows the existing title animation.
"""
from pathlib import Path
import struct

from PIL import Image
from bag2icons import child, overlaps, rects_for_tim
from bust2inv import table

ROOT = Path(__file__).resolve().parents[1]
ART_WIDTH, ART_HEIGHT = 311, 24
ART_X, ART_Y = 0, 50
HEIGHT = ART_Y + ART_HEIGHT
# 8-bit CLUT layout: 0..15 retail logo colours, 16..31 the old CE copy of them, 32 transparent (0x0000, also the
# fill of the added rows), ART_BASE.. the art's own palette (at most 255 - ART_BASE + 1 colours).
TRANSPARENT, ART_BASE = 32, 32
ART_COLORS = 200


def smooth_art(retail_colors):
    """The COMMUNITY EDITION strip without jagged edges (user request 2026-11-26, preview approved the same day).
    Before: LANCZOS to 311 x 24, then forced onto the 16 retail colours without dither (stair-stepped edges, the
    source's black outline lost to the transparent index). Now: the source is area-averaged (box filter on
    premultiplied alpha), so every texel is the true coverage blend of the pixels under it; a texel at least half
    covered is kept, its colour composited over black (the art's own outline: a dark black outline, clear outside
    it); the result gets an adaptive
    palette (median cut, no dither) of up to ART_COLORS colours in the 8-bit CLUT's free entries. Texels on the PS1
    are opaque or clear, so the silhouette edge is the 50 % coverage line. Returns (P image of art indices relative
    to ART_BASE, index 0 = clear; the 15-bit colours for CLUT ART_BASE + 1 ..)."""
    import numpy as np
    from tim2png import c16
    source = Image.open(ROOT / 'tools/assets/title/community_edition.png').convert('RGBA')
    # Crop to the art (its black outline included), then deliberately stretch to the full retail logo width. The
    # user requested a wider, tightly tucked subtitle. Until 2026-11-26 the crop used the bright pixels only, which
    # cut the outline off the outer edges (user: "the left edge of the C in the CE logo is cut off a bit").
    source = source.crop(source.getchannel('A').point(lambda value: 255 if value > 0 else 0).getbbox())
    a = np.asarray(source).astype(np.float64) / 255
    # Coverage is the source's own alpha, its black outline included (user, 2026-11-26: "it needs dark black
    # outlines, but it shouldnt have a dark blue background"): the outline stays opaque black, everything outside it
    # is clear. Area average of premultiplied colour = each texel's colours composited over black.
    pm = np.dstack([a[..., :3] * a[..., 3:4], a[..., 3]])
    big = Image.fromarray((np.clip(pm, 0, 1) * 255).round().astype(np.uint8), 'RGBA')
    small = np.asarray(big.resize((ART_WIDTH, ART_HEIGHT), Image.Resampling.BOX)).astype(np.float64) / 255
    keep = small[..., 3] >= 0.5
    rgb8 = (np.clip(small[..., :3], 0, 1) * 255).round().astype(np.uint8)
    q = Image.fromarray(rgb8).quantize(colors=ART_COLORS, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    idx = np.array(q)
    used = sorted(set(idx[keep].tolist()))
    assert len(used) <= 255 - ART_BASE
    remap = {old: new + 1 for new, old in enumerate(used)}
    pal = np.array(q.getpalette()[:3 * 256], np.uint8).reshape(-1, 3)
    colors = []
    for old in used:
        r, g, b = (int(c) >> 3 for c in pal[old])
        colors.append((r | g << 5 | b << 10) or 0x0421)    # 0x0000 would be clear: darkest opaque grey instead
    out = np.zeros((ART_HEIGHT, ART_WIDTH), np.uint8)
    for old, new in remap.items():
        out[(idx == old) & keep] = new
    # The disc's shine must keep a bright green close to the retail one (median cut once lost it with 16 colours).
    shine = c16(retail_colors[12])[:3]
    near = min(sum((c16(c)[k] - shine[k]) ** 2 for k in range(3)) for c in colors)
    assert near <= 3 * 24 ** 2, 'Disc shine must retain a bright green near the retail one.'
    image = Image.fromarray(out, 'P')
    return image, colors


def build(raw):
    data = bytearray(raw)
    title = child(data, 14)
    entries = [child(title, i) for i in range(7)]
    original_colors = list(struct.unpack_from('<16H', entries[2], 20))
    assert list(struct.unpack_from('<16H', entries[3], 20)) == original_colors
    art, art_colors = smooth_art(original_colors)
    canvas = Image.new('P', (312, HEIGHT), TRANSPARENT - ART_BASE)
    canvas.paste(art, (ART_X, ART_Y))
    colors = [0] + original_colors[1:]  # CLUT 16..31 as before (unused by the art since 2026-11-26).
    for index, left, width, x, cy in [(2, 0, 176, 768, 498), (3, 176, 136, 640, 499)]:
        old = entries[index]
        assert struct.unpack_from('<I', old, 4)[0] == 8
        original_colors = list(struct.unpack_from('<16H', old, 20))
        # Original texels and all 16 palette entries survive byte-for-byte.
        pixels = bytearray([32]) * (width * HEIGHT)  # True transparent added area.
        old_width = 176 if index == 2 else 136
        original = [v for b in old[64:] for v in (b & 15, b >> 4)]
        for y in range(50):
            pixels[y*width:(y+1)*width] = bytes(original[y*old_width:(y+1)*old_width])
        for y in range(ART_Y, HEIGHT):
            for xx in range(width):
                if ART_X <= left+xx < ART_X + ART_WIDTH:
                    pixels[y*width+xx] = ART_BASE + canvas.getpixel((left+xx, y))
        clut = original_colors + colors + [0] + art_colors
        clut += [0] * (256-len(clut))
        assert len(clut) == 256 and clut[TRANSPARENT] == 0
        entries[index] = (struct.pack('<II', 16, 9) +
                          struct.pack('<I4H', 524, 0, cy, 256, 1) +
                          struct.pack('<256H', *clut) +
                          struct.pack('<I4H', 12+len(pixels), x, 120, width//2, HEIGHT) + pixels)
    # The right 8-bit panel uses four words previously occupied by PRESS START.
    # Move that TIM into the now-vacant retail right-logo location.
    prompt = bytearray(entries[4])
    struct.pack_into('<HH', prompt, 56, 517, 195)
    entries[4] = bytes(prompt)
    # Assert all title/common uploads are disjoint, excluding retail aliases
    # in other banks, which are deliberately reused by their own modes.
    others = []
    for bank in [0, 7, 8]:
        package = child(data, bank)
        for i in range(len(table(package))):
            tim = child(package, i)
            if tim[:4] == b'\x10\0\0\0':
                others.extend(rects_for_tim(tim, i))
    # NEW CE 2026-11-27: the 1 PLAYER MODE box and its descriptions (tools/title_mode_box.py), children 7 and 8,
    # uploaded by Title_Init (decomp/options/readable/title_menu.c); they join the disjointness check below.
    from title_mode_box import append_children
    entries = append_children(entries)
    changed = [r for i in [2, 3, 4, 7, 8] for r in rects_for_tim(entries[i], i)]
    fixed = [r for i in [1, 5, 6] for r in rects_for_tim(entries[i], i)]
    # The mode textures must also stay clear of the font sheet's CLUT rows and bank 8 (resident with the title).
    assert all(r['x'] >= 640 for i in (7, 8) for r in rects_for_tim(entries[i], i))
    for i, rect in enumerate(changed):
        if rect['index'] == 4 and rect['kind'] == 'clut':
            continue  # Unchanged retail palette aliases bank 8 in other modes.
        assert not any(overlaps(rect, r) for r in others+fixed+changed[:i]), rect
    dfs = bytearray(b'DFS_' + struct.pack('<I', len(entries)) + bytes(8*len(entries)))
    for i, entry in enumerate(entries):
        dfs.extend(bytes((-len(dfs)) % 4))
        struct.pack_into('<II', dfs, 8+i*8, len(dfs), len(entry))
        dfs.extend(entry)
    data.extend(bytes((-len(data)) % 2048))
    struct.pack_into('<II', data, 8+14*8, len(data), len(dfs))
    data.extend(dfs)
    # Extend both the settled sprite and both animated title draw paths.
    overlay_offset = table(data)[2][0] + 12
    for address in [0x800991DC, 0x8009A264, 0x8009A3C0]:
        offset = overlay_offset + address - 0x8008F6C0
        assert struct.unpack_from('<H', data, offset)[0] == 50
        struct.pack_into('<H', data, offset, HEIGHT)
    return bytes(data)
