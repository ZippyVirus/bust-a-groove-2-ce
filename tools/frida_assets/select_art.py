"""Convert Frida's supplied select artwork to the existing 152x240 8bpp slot."""
import hashlib
import json
from pathlib import Path
import struct

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT / 'tools/assets/frida/select_art.png'
FRIDA_FRAMING = 'reference_crop'
# Source viewport fitted against the user's fourth reference (2087x3637 input).
FRIDA_CROP = (439 / 2087, 26 / 3637, 1398 / 2087, 2419 / 3637)


def convert_art(source, template, framing='contain'):
    """Preserve TIM layout and alpha; optionally frame the top of a larger figure."""
    if (len(template) != 0x90A0 or struct.unpack_from('<III4H', template) !=
            (16, 9, 524, 512, 240, 256, 1) or
            struct.unpack_from('<I4H', template, 0x214) != (36492, 512, 0, 76, 240)):
        raise ValueError('Expected the fixed 152x240 Frida character-select TIM layout')
    image = Image.open(source).convert('RGBA')
    visible = image.getchannel('A').point(lambda a: 255 if a >= 128 else 0).getbbox()
    if visible is None:
        raise ValueError('Frida select artwork has no visible pixels')
    # Authored top-left framing retains the canvas origin and transparent margins.
    if framing == 'reference_crop':
        width, height = image.size
        image = image.crop(tuple(round(v * (width if i % 2 == 0 else height))
                                 for i, v in enumerate(FRIDA_CROP)))
    elif framing != 'top_left_150':
        image = image.crop(visible)
    if framing == 'reference_crop':
        scale = 240 / image.height
    elif framing == 'contain':
        scale = min(152 / image.width, 240 / image.height)
    elif framing == 'top_left_150':
        scale = 240 / image.height
    elif framing == 'upper_body':
        # Match the roster's close portraits: enlarge to 1.5 panel widths,
        # keep the top, and let the lower body fall outside the viewport.
        scale = max(228 / image.width, 240 / image.height)
    else:
        raise ValueError('Unknown select-art framing: ' + framing)
    # BAG2 displays 512x240 at 4:3. A raw texel is 5/8 as wide as it is tall;
    # compensate imported square-pixel artwork so the on-screen shape is kept.
    pixel_aspect = 1.5 if framing == 'top_left_150' else (8 / 5 if framing == 'upper_body' else 1)
    size = (max(1, round(image.width * scale * pixel_aspect)),
            max(1, round(image.height * scale)))
    if framing == 'reference_crop':
        size = (152, 240)
    # Premultiplication keeps hidden white RGB from bleeding onto the outline.
    image = image.convert('RGBa').resize(size, Image.Resampling.LANCZOS).convert('RGBA')
    fitted = Image.new('RGBA', (152, 240))
    origin = (0, 0) if framing in ('top_left_150', 'reference_crop') else (
        (152 - image.width) // 2, 0 if framing == 'upper_body' else 240 - image.height)
    fitted.paste(image, origin)
    rgba = np.asarray(fitted)
    opaque = rgba[:, :, 3] >= 128
    colors = Image.fromarray(rgba[:, :, :3][opaque].reshape(1, -1, 3))
    quantized = colors.quantize(colors=255, method=Image.Quantize.MEDIANCUT,
                               dither=Image.Dither.NONE)
    indices = np.zeros((240, 152), dtype=np.uint8)
    indices[opaque] = np.asarray(quantized).reshape(-1) + 1
    palette = quantized.getpalette()
    clut = [0] * 256
    for index in range(len(palette) // 3):
        r, g, b = palette[index * 3:index * 3 + 3]
        # Opaque near-black, rather than PS1's transparent color word 0.
        clut[index + 1] = (r >> 3) | ((g >> 3) << 5) | ((b >> 3) << 10) or 0x0421
    tim = bytearray(template)
    tim[0x14:0x214] = struct.pack('<256H', *clut)
    tim[0x220:] = indices.tobytes()
    return bytes(tim), fitted


def build_select_art(template, output):
    output = Path(output)
    tim, fitted = convert_art(SOURCE, template, framing=FRIDA_FRAMING)
    output.mkdir(parents=True, exist_ok=True)
    fitted.save(output / 'select_bigart_from_select.png')
    (output / 'select_bigart_from_select.tim').write_bytes(tim)
    from tim2png import tim_to_images
    tim_to_images(tim)[0].save(output / 'select_bigart_from_select_roundtrip.png')
    (output / 'select_art_source.json').write_text(json.dumps({
        'source': SOURCE.relative_to(ROOT).as_posix(),
        'source_sha256': hashlib.sha256(SOURCE.read_bytes()).hexdigest(),
        'tim_sha256': hashlib.sha256(tim).hexdigest(),
        'dimensions': [152, 240], 'fit': 'reference-matched head/torso viewport, top-left, resize to 152x240',
        'source_viewport_fraction': list(FRIDA_CROP),
        'horizontal_stretch_relative_to_vertical': (152 / 959) / (240 / 2393),
        'palette': '255 opaque colors plus transparency',
    }, indent=2) + '\n')
    return tim
