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


def build(raw):
    data = bytearray(raw)
    title = child(data, 14)
    entries = [child(title, i) for i in range(7)]
    original_colors = list(struct.unpack_from('<16H', entries[2], 20))
    assert list(struct.unpack_from('<16H', entries[3], 20)) == original_colors
    source = Image.open(ROOT / 'tools/assets/title/community_edition.png').convert('RGB')
    # Remove the supplied black border, then deliberately stretch to the full
    # retail logo width. The user requested a wider, tightly tucked subtitle.
    mask = source.convert('L').point(lambda value: 255 if value > 20 else 0)
    source = source.crop(mask.getbbox())
    art = source.resize((ART_WIDTH, ART_HEIGHT), Image.Resampling.LANCZOS)
    # Quantize against the retail palette, never an adaptive palette: adaptive
    # quantization discarded the small green disc highlights after shrinking.
    from tim2png import c16
    palette_image = Image.new('P', (1, 1))
    rgb_palette = [channel for color in original_colors for channel in c16(color)[:3]]
    palette_image.putpalette(rgb_palette + [0] * (768-len(rgb_palette)))
    art = art.quantize(palette=palette_image, dither=Image.Dither.NONE)
    indices = art.tobytes()
    assert max(indices) < 16
    assert 12 in indices, 'Disc shine must retain the retail bright green.'
    canvas = Image.new('P', (312, HEIGHT), 0)
    canvas.paste(art, (ART_X, ART_Y))
    colors = [0] + original_colors[1:]  # Black source background is transparent.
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
                    pixels[y*width+xx] = 16 + canvas.getpixel((left+xx, y))
        clut = original_colors + colors + [0] * (256-32)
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
    changed = [r for i in [2, 3, 4] for r in rects_for_tim(entries[i], i)]
    fixed = [r for i in [1, 5, 6] for r in rects_for_tim(entries[i], i)]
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
