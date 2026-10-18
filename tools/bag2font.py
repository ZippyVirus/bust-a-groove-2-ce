"""Build an editable BAG2 display font and assemble text as PNG / PS1 4bpp TIM.

Retail inputs are read-only. Outputs default to BAG2_build/generated/typeface.
See docs/BAG2_DISPLAY_TYPEFACE.md for recipes, provenance and import instructions.
"""
from __future__ import annotations

import argparse
import base64
from collections import deque
import hashlib
import io
import json
from pathlib import Path
import struct
import string
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_OUT = ROOT / 'BAG2_build/generated/typeface'
RECIPE = ROOT / 'tools/font_assets/bag2_display.json'
sys.path.insert(0, str(ROOT / 'tools'))
import bpe
import tim2png


def children(data):
    if data[:4] == b'BPE_':
        data = bpe.decompress(data)
    if data[:4] not in (b'DFS_', b'DF2_'):
        raise ValueError('Expected a DFS_/DF2_ archive')
    count = struct.unpack_from('<I', data, 4)[0]
    return [data[o:o + n] for o, n in struct.iter_unpack('<II', data[8:8 + count * 8])]


def read_tim(data, fallback_palette=None):
    magic, flags = struct.unpack_from('<II', data)
    if magic != 16 or flags not in (0, 8):
        raise ValueError('Expected a 4bpp TIM (flags=0 or 8)')
    if flags == 8:
        size, cx, cy, cw, ch = struct.unpack_from('<I4H', data, 8)
        if cw != 16 or ch < 1:
            raise ValueError('Expected 16 colors per CLUT row')
        palette = list(struct.unpack_from('<16H', data, 20)); at = 8 + size
    else:
        if fallback_palette is None:
            raise ValueError('A no-CLUT TIM needs the resident font palette')
        palette = list(fallback_palette); cx, cy = 0, 0; at = 8
    image_size, x, y, words, height = struct.unpack_from('<I4H', data, at)
    raw = np.frombuffer(data[at + 12:at + image_size], dtype=np.uint8).reshape(height, words * 2)
    pixels = np.empty((height, words * 4), dtype=np.uint8)
    pixels[:, ::2], pixels[:, 1::2] = raw & 15, raw >> 4
    return pixels, palette, (x, y), (cx, cy)


def rgba(pixels, palette):
    return Image.fromarray(np.asarray([tim2png.c16(c) for c in palette], dtype=np.uint8)[pixels])


def components(mask, count=1):
    """Keep principal ink components, discarding neighboring letters at crop edges."""
    a = np.asarray(mask) > 0
    seen = np.zeros_like(a)
    groups = []
    for y, x in zip(*np.nonzero(a)):
        if seen[y, x]:
            continue
        q = deque([(int(x), int(y))]); seen[y, x] = True; group = []
        while q:
            xx, yy = q.popleft(); group.append((xx, yy))
            for dy in (-1, 0, 1):
                for dx in (-1, 0, 1):
                    nx, ny = xx + dx, yy + dy
                    if 0 <= nx < a.shape[1] and 0 <= ny < a.shape[0] and a[ny, nx] and not seen[ny, nx]:
                        seen[ny, nx] = True; q.append((nx, ny))
        groups.append(group)
    result = np.zeros(a.shape, dtype=np.uint8)
    for group in sorted(groups, key=len, reverse=True)[:count]:
        for x, y in group:
            result[y, x] = 255
    return Image.fromarray(result)


def fit_height(mask, height):
    box = mask.getbbox()
    if box is None:
        raise ValueError('Empty glyph crop')
    mask = mask.crop(box)
    width = max(1, round(mask.width * height / mask.height))
    return mask.resize((width, height), Image.Resampling.NEAREST)


def digit_mask(char):
    # Original project artwork. Angular polygon digits, explicitly not retail crops.
    paths = {
        'a': [(3, 0), (20, 1), (16, 5), (5, 5)],
        'b': [(17, 3), (22, 1), (20, 13), (15, 13)],
        'c': [(15, 14), (20, 13), (18, 26), (13, 22)],
        'd': [(3, 21), (17, 21), (18, 26), (0, 25)],
        'e': [(2, 14), (7, 13), (5, 23), (0, 25)],
        'f': [(4, 2), (9, 4), (7, 13), (2, 13)],
        'g': [(4, 10), (18, 10), (17, 15), (2, 15)],
    }
    segments = {'0': 'ab cdef'.replace(' ', ''), '1': 'bc', '2': 'abged', '3': 'abgcd',
                '4': 'fgbc', '5': 'afgcd', '6': 'afgecd', '7': 'abc', '8': 'abcdefg', '9': 'abfgcd'}
    im = Image.new('L', (23, 27)); d = ImageDraw.Draw(im)
    for segment in segments[char]:
        d.polygon(paths[segment], fill=255)
    return im.crop(im.getbbox())


def build_glyphs(out):
    recipe = json.loads(RECIPE.read_text())
    archive_path = ROOT / 'extracted/USA/BUST2.BIN'
    archive = archive_path.read_bytes()
    entries = children(archive)
    select = children(entries[13])
    overlay_offset = 0x7E80C - 0x8008F6C0
    masks, provenance = {}, {}
    for char, spec in recipe['glyphs'].items():
        if 'name' in spec:
            record = overlay_offset + 0x80096B00 + spec['name'] * 8
            u, v, w, h, texture = struct.unpack_from('<4BH', archive, record)
            tim = select[41 + texture]
            image = tim2png.tim_to_images(tim)[0].crop((u, v, u + w, v + h))
            source = {'entry': 13, 'child': 41 + texture, 'name_record': spec['name'], 'name_uv': [u, v, w, h]}
        else:
            tim = children(entries[spec['entry']])[spec['child']]
            image = tim2png.tim_to_images(tim)[0]
            source = {'entry': spec['entry'], 'child': spec['child']}
        a = np.asarray(image.crop(tuple(spec['rect'])))
        r, g, b, alpha = [a[:, :, n].astype(int) for n in range(4)]
        ink = spec.get('ink', 'yellow')
        if ink == 'yellow':
            keep = (r >= 220) & (g >= 150) & (b < 80)
        elif ink == 'green':
            keep = (r >= 135) & (g >= 170) & (b < 100)
        else:
            keep = (r >= 170) & (g >= 185) & (b >= 195)
        mask = components(Image.fromarray(((keep & (alpha > 0)) * 255).astype(np.uint8)), spec.get('components', 1))
        masks[char] = fit_height(mask, spec['height'])
        provenance[char] = {'kind': 'retail_shape', **source, 'crop': spec['rect'],
                            'note': 'Isolated fill, scaled and re-outlined; not a byte-identical original glyph.'}
    for char, spec in recipe['constructed'].items():
        if 'base' in spec:
            base = fit_height(masks[spec['base']], spec['height'])
            tail = [(round(x * base.width), round(y * base.height)) for x, y in spec['tail']]
            mask = Image.new('L', (max(base.width, max(x for x, y in tail) + 1), max(base.height, max(y for x, y in tail) + 1)))
            mask.paste(base, (0, 0))
            ImageDraw.Draw(mask).polygon(tail, fill=255)
        else:
            mask = Image.new('L', (spec['width'] + 1, spec['height'] + 1))
            d = ImageDraw.Draw(mask)
            for polygon in spec['polygons']:
                d.polygon(polygon, fill=255)
        masks[char] = mask.crop(mask.getbbox())
        provenance[char] = {'kind': 'reconstructed', 'note': spec['basis']}
    for char in string.digits:
        masks[char] = digit_mask(char)
        provenance[char] = {'kind': 'reconstructed', 'note': 'New angular polygon digit; not a retail glyph.'}
    specs = {**recipe['glyphs'], **recipe['constructed']}
    lower_heights = {'f': 23, 'g': 22, 'j': 23, 'q': 22, 'x': 20, 'z': 20}
    for char in string.ascii_lowercase:
        if char in masks:
            continue
        parent = char.upper()
        masks[char] = masks[parent].copy()
        specs[char] = dict(specs.get(parent, {}))
        if char in lower_heights:
            masks[char] = fit_height(masks[char], lower_heights[char])
        provenance[char] = {**provenance[parent], 'shared_shape_with': parent}
    out.mkdir(parents=True, exist_ok=True)
    glyph_dir = out / 'glyphs'; glyph_dir.mkdir(exist_ok=True)
    metrics = {}
    for char, mask in masks.items():
        spec = specs.get(char, {})
        filename = f'u{ord(char):04X}.png'
        mask.save(glyph_dir / filename)
        y = recipe['baseline'] - mask.height + spec.get('descender', 0) - spec.get('raise', 0)
        metrics[char] = {'file': f'glyphs/{filename}', 'width': mask.width, 'height': mask.height,
                         'y': y, 'advance': mask.width + recipe['tracking'], 'provenance': provenance[char]}
    _, palette, _, _ = read_tim(select[41])
    manifest = {**{k: recipe[k] for k in ('family', 'description', 'line_height', 'baseline', 'outline', 'space', 'kerning')},
                'source_sha256': hashlib.sha256(archive).hexdigest(), 'palette': palette,
                'case': 'Mixed-case display alphabet. Several cases share a shape; see each glyph provenance.',
                'glyphs': metrics}
    (out / 'font.json').write_text(json.dumps(manifest, indent=2) + '\n')
    make_atlas(out, manifest)
    return manifest


def load_font(out):
    return json.loads((out / 'font.json').read_text())


def render_masks(text, font, out, tracking=0, line_gap=0):
    text = text.replace('’', "'").replace('–', '-')
    unsupported = sorted(set(text) - set(font['glyphs']) - {' ', '\n'})
    if unsupported:
        raise ValueError(f'Unsupported characters: {unsupported}. Add glyphs to font.json; no fallback substitution is used.')
    placements = []; max_x = 0
    for row, line in enumerate(text.split('\n')):
        x = 0; previous = None
        for char in line:
            if char == ' ':
                x += font['space']; previous = None; continue
            glyph = font['glyphs'][char]
            x += font['kerning'].get(((previous or '') + char).upper(), 0)
            placements.append((char, x, row * (font['line_height'] + line_gap) + glyph['y']))
            x += glyph['advance'] + tracking; previous = char
        max_x = max(max_x, x)
    if not placements:
        raise ValueError('Text must contain at least one visible glyph')
    pad = font['outline'] + 2
    min_x = min(0, min(x for _, x, _ in placements)); min_y = min(0, min(y for _, _, y in placements))
    width = max(max_x, max(x + font['glyphs'][c]['width'] for c, x, _ in placements)) - min_x + pad * 2
    height = max(y + font['glyphs'][c]['height'] for c, _, y in placements) - min_y + pad * 2
    fill = Image.new('L', (max(1, width), max(1, height)))
    for char, x, y in placements:
        glyph = Image.open(out / font['glyphs'][char]['file']).convert('L')
        layer = Image.new('L', fill.size); layer.paste(glyph, (x - min_x + pad, y - min_y + pad))
        fill = Image.fromarray(np.maximum(np.asarray(fill), np.asarray(layer)))
    border = fill.filter(ImageFilter.MaxFilter(font['outline'] * 2 + 1))
    box = border.getbbox()
    return fill.crop(box), border.crop(box)


def indexed_text(text, font, out, size=None, canvas=None, tracking=0, line_gap=0):
    fill, border = render_masks(text, font, out, tracking, line_gap)
    if size:
        ratio = min(size[0] / fill.width, size[1] / fill.height)
        shape = (max(1, int(fill.width * ratio)), max(1, int(fill.height * ratio)))
        fill = fill.resize(shape, Image.Resampling.NEAREST)
        border = border.resize(shape, Image.Resampling.NEAREST)
    pixels = np.where(np.asarray(fill) > 0, 15, np.where(np.asarray(border) > 0, 5, 0)).astype(np.uint8)
    if canvas:
        if pixels.shape[1] > canvas[0] or pixels.shape[0] > canvas[1]:
            raise ValueError('Text does not fit canvas. Use --fit to scale it deliberately.')
        dest = np.zeros((canvas[1], canvas[0]), dtype=np.uint8)
        x, y = (canvas[0] - pixels.shape[1]) // 2, (canvas[1] - pixels.shape[0]) // 2
        dest[y:y + pixels.shape[0], x:x + pixels.shape[1]] = pixels; pixels = dest
    return pixels


def write_outputs(stem, pixels, palette, xy=(0, 0), clut=(0, 0), template=None, text=None, no_clut=False):
    stem.parent.mkdir(parents=True, exist_ok=True)
    original_width = pixels.shape[1]
    if pixels.shape[1] % 4:
        pixels = np.pad(pixels, ((0, 0), (0, 4 - pixels.shape[1] % 4)))
    h, w = pixels.shape
    packed = (pixels[:, ::2] | (pixels[:, 1::2] << 4)).astype(np.uint8).tobytes()
    if template:
        old_pixels, old_palette, xy, clut = read_tim(template, palette)
        if old_pixels.shape != pixels.shape:
            raise ValueError(f'Template requires {old_pixels.shape[1]}x{old_pixels.shape[0]} pixels')
        # Remap our three used colors into the existing palette. Preserve all TIM metadata.
        if 0 not in old_palette:
            raise ValueError('Template has no transparent CLUT entry')
        rgb = [np.array(tim2png.c16(c)[:3], dtype=int) for c in old_palette]
        mapping = {0: old_palette.index(0)}
        for index in (5, 15):
            if old_palette[index] == palette[index]:
                mapping[index] = index
                continue
            if palette[index] in old_palette:
                mapping[index] = old_palette.index(palette[index])
                continue
            wanted = np.array(tim2png.c16(palette[index])[:3], dtype=int)
            choices = [(int(np.sum((color - wanted) ** 2)) + (1000000 if (old_palette[j] ^ palette[index]) & 0x8000 else 0), j)
                       for j, color in enumerate(rgb) if old_palette[j] != 0]
            if not choices:
                raise ValueError('Template has no opaque colors')
            mapping[index] = min(choices)[1]
        if mapping[5] == mapping[15]:
            raise ValueError('Template palette cannot distinguish fill and outline')
        pixels = np.asarray([mapping.get(i, i) for i in range(16)], dtype=np.uint8)[pixels]
        packed = (pixels[:, ::2] | (pixels[:, 1::2] << 4)).astype(np.uint8).tobytes()
        has_clut = struct.unpack_from('<I', template, 4)[0] == 8
        at = (8 + struct.unpack_from('<I', template, 8)[0] if has_clut else 8) + 12
        tim = template[:at] + packed + template[at + len(packed):]
        palette = old_palette
    else:
        if not (0 <= xy[0] and xy[0] + w // 4 <= 1024 and 0 <= xy[1] and xy[1] + h <= 512):
            raise ValueError('TIM image rectangle is outside VRAM')
        if clut[0] % 16 or not (0 <= clut[0] <= 1008 and 0 <= clut[1] < 512):
            raise ValueError('CLUT x must be 16-word aligned and fit VRAM')
        has_clut = not no_clut
        tim = struct.pack('<II', 16, 8 if has_clut else 0)
        if has_clut:
            tim += struct.pack('<I4H16H', 44, *clut, 16, 1, *palette)
        tim += struct.pack('<I4H', len(packed) + 12, *xy, w // 4, h) + packed
    rgba(pixels, palette).save(stem.with_suffix('.png'))
    stem.with_suffix('.tim').write_bytes(tim)
    stem.with_suffix('.4bpp').write_bytes(packed)
    manifest = {'text': text, 'width': w, 'content_width': original_width, 'height': h, 'bpp': 4,
                'image_xy_vram_words': xy, 'clut_xy': clut if has_clut else None, 'tim_bytes': len(tim),
                'uses_existing_template': template is not None, 'sha256': hashlib.sha256(tim).hexdigest()}
    stem.with_suffix('.json').write_text(json.dumps(manifest, indent=2) + '\n')
    return tim


def make_atlas(out, font):
    cell_w = max(g['width'] for g in font['glyphs'].values()) + 10
    cell_h = font['line_height'] + 8
    order = list(string.ascii_uppercase + string.ascii_lowercase + string.digits + '&-!?.,:\'')
    atlas = Image.new('RGBA', (cell_w * 8, cell_h * ((len(order) + 7) // 8)))
    preview = Image.new('RGB', atlas.size, (32, 40, 55)); d = ImageDraw.Draw(preview)
    records = {}
    for i, char in enumerate(order):
        g = font['glyphs'][char]; mask = Image.open(out / g['file']).convert('L')
        tile = Image.new('L', (cell_w, cell_h)); tile.paste(mask, (4, max(3, g['y'] + 3)))
        border = tile.filter(ImageFilter.MaxFilter(font['outline'] * 2 + 1))
        pix = np.where(np.asarray(tile) > 0, 15, np.where(np.asarray(border) > 0, 5, 0)).astype(np.uint8)
        im = rgba(pix, font['palette']); xy = (i % 8 * cell_w, i // 8 * cell_h)
        atlas.alpha_composite(im, xy); preview.paste(im, xy, im)
        source = g['provenance']['kind']; d.text((xy[0] + 3, xy[1] + cell_h - 11), char + (' *' if source == 'reconstructed' else ''), fill=(190, 200, 210))
        records[char] = {'cell': [*xy, cell_w, cell_h], **g}
    atlas.save(out / 'glyph_atlas.png')
    preview.resize((preview.width * 2, preview.height * 2), Image.Resampling.NEAREST).save(out / 'glyph_sheet.png')
    (out / 'glyph_atlas.json').write_text(json.dumps(records, indent=2) + '\n')


def make_fonts(out, font):
    from fontTools.fontBuilder import FontBuilder
    from fontTools.pens.ttGlyphPen import TTGlyphPen
    from fontTools.colorLib.builder import buildCOLR, buildCPAL
    from fontTools.feaLib.builder import addOpenTypeFeaturesFromString
    from fontTools.ttLib import TTFont

    order = ['.notdef', 'space'] + [f'uni{ord(c):04X}' for c in font['glyphs']]
    cmap = {32: 'space', **{ord(c): f'uni{ord(c):04X}' for c in font['glyphs']}}
    scale, pad = 25, font['outline'] + 1
    outlines, metrics = {}, {}

    def pen_mask(mask, y_offset):
        # Horizontal pixel runs become adjacent contours. No external vectorizer.
        pen = TTGlyphPen(None); a = np.asarray(mask) > 0
        for y, row in enumerate(a):
            starts = np.flatnonzero(row & ~np.r_[False, row[:-1]])
            ends = np.flatnonzero(row & ~np.r_[row[1:], False]) + 1
            for x1, x2 in zip(starts, ends):
                left, right = int(x1) * scale, int(x2) * scale
                bottom = (font['baseline'] - y_offset - y - 1) * scale
                pen.moveTo((left, bottom)); pen.lineTo((left, bottom + scale))
                pen.lineTo((right, bottom + scale)); pen.lineTo((right, bottom)); pen.closePath()
        return pen.glyph()

    empty = TTGlyphPen(None).glyph(); outlines['space'] = empty
    # Visible missing-glyph box rather than a silent fallback letter.
    missing = Image.new('L', (20, 26)); ImageDraw.Draw(missing).rectangle((1, 1, 18, 24), outline=255, width=2)
    outlines['.notdef'] = pen_mask(missing, 3)
    metrics['.notdef'] = (24 * scale, 0); metrics['space'] = (font['space'] * scale, 0)
    layers = {}
    for char, g in font['glyphs'].items():
        name = f'uni{ord(char):04X}'
        ink = Image.open(out / g['file']).convert('L')
        full = Image.new('L', (ink.width + 2 * pad, ink.height + 2 * pad)); full.paste(ink, (pad, pad))
        outlines[name] = pen_mask(full, g['y'] - pad)
        border_name = name + '.border'; order.append(border_name)
        outlines[border_name] = pen_mask(full.filter(ImageFilter.MaxFilter(font['outline'] * 2 + 1)), g['y'] - pad)
        metrics[name] = metrics[border_name] = ((g['advance']) * scale, pad * scale)
        # CPAL outline first, ink second. Both use the same advance/origin.
        layers[name] = [(border_name, 0), (name + '.ink', 1)]
        order.append(name + '.ink'); outlines[name + '.ink'] = outlines[name]; metrics[name + '.ink'] = metrics[name]
    fb = FontBuilder(1000, isTTF=True)
    fb.setupGlyphOrder(order); fb.setupCharacterMap(cmap); fb.setupGlyf(outlines)
    fb.setupHorizontalMetrics(metrics); fb.setupHorizontalHeader(ascent=900, descent=-250)
    fb.setupNameTable({'familyName': font['family'], 'styleName': 'Regular', 'uniqueFontIdentifier': 'BAG2DisplayCE-1.0',
                       'fullName': font['family'] + ' Regular', 'psName': 'BAG2DisplayCE-Regular',
                       'version': 'Version 1.0', 'description': font['description']})
    fb.setupOS2(sTypoAscender=900, sTypoDescender=-250, usWinAscent=1000, usWinDescent=300)
    fb.setupPost(); fb.setupMaxp()
    pairs = '\n'.join(f'pos uni{ord(a):04X} uni{ord(b):04X} {value * scale};'
                      for pair, value in font['kerning'].items()
                      for a in {pair[0], pair[0].lower()} for b in {pair[1], pair[1].lower()})
    addOpenTypeFeaturesFromString(fb.font, 'feature kern {\n' + pairs + '\n} kern;')
    regular = out / 'BAG2DisplayCE-Regular.ttf'; fb.save(regular)
    color = TTFont(regular)
    color['COLR'] = buildCOLR(layers, version=0, glyphMap=color.getReverseGlyphMap())
    color['CPAL'] = buildCPAL([[(189 / 255, 66 / 255, 49 / 255, 1.0), (247 / 255, 247 / 255, 0, 1.0)]])
    # Separate family avoids a collision when both fonts are installed.
    for name_id, value in [(1, font['family'] + ' Color'), (4, font['family'] + ' Color'), (6, 'BAG2DisplayCE-Color'), (3, 'BAG2DisplayCEColor-1.0')]:
        color['name'].setName(value, name_id, 3, 1, 0x409)
        color['name'].setName(value, name_id, 1, 0, 0)
    color.save(out / 'BAG2DisplayCE-Color.ttf')
    lines = [('BAG2DisplayCE-Regular.ttf', False), ('BAG2DisplayCE-Color.ttf', True)]
    text = 'Options  Frida  Chichi & Sally'
    rasterizers = [ImageFont.truetype(str(out / name), 72) for name, _ in lines]
    width = max(round(f.getlength(text)) for f in rasterizers) + 50
    preview = Image.new('RGBA', (width, 300), (30, 40, 50, 255)); draw = ImageDraw.Draw(preview)
    for i, ((name, colored), rasterizer) in enumerate(zip(lines, rasterizers)):
        draw.text((20, 10 + i * 150), name, fill='white')
        draw.text((20, 35 + i * 150), text, font=rasterizer, fill=(247, 247, 0), embedded_color=colored)
    preview.save(out / 'font_editor_preview.png')


def make_samples(out, font):
    samples = [('options', 'Options'), ('frida', 'Frida'), ('community_edition', 'Community\nEdition'),
               ('chichi_sally', 'Chichi\n&\nSally'), ('new_words', 'GROOVE MIX!\nJAZZ QUEST\n0123456789')]
    panels = []
    for name, text in samples:
        pixels = indexed_text(text, font, out)
        write_outputs(out / 'samples' / name, pixels, font['palette'], text=text)
        im = rgba(pixels, font['palette'])
        ratio = min(3, 840 / im.width)
        im = im.resize((round(im.width * ratio), round(im.height * ratio)), Image.Resampling.NEAREST)
        panel = Image.new('RGB', (900, im.height + 65), (28, 36, 48))
        panel.paste(im, (30, 45), im); ImageDraw.Draw(panel).text((30, 14), text.replace('\n', ' / '), fill=(200, 210, 220))
        panels.append(panel)
    sheet = Image.new('RGB', (900, sum(p.height for p in panels)), (28, 36, 48))
    y = 0
    for panel in panels:
        sheet.paste(panel, (0, y)); y += panel.height
    sheet.save(out / 'specimen.png')


def make_studio(out, font):
    data = json.loads(json.dumps(font))
    for g in data['glyphs'].values():
        mask = Image.open(out / g['file']).convert('L')
        im = Image.new('RGBA', mask.size, (247, 247, 0, 0)); im.putalpha(mask)
        buffer = io.BytesIO(); im.save(buffer, format='PNG')
        g['image'] = 'data:image/png;base64,' + base64.b64encode(buffer.getvalue()).decode('ascii')
    html = (ROOT / 'tools/font_assets/text_studio.html').read_text(encoding='utf-8')
    (out / 'BAG2_Lettering_Studio.html').write_text(html.replace('__FONT_DATA__', json.dumps(data)), encoding='utf-8')


def dimensions(text):
    try:
        w, h = map(int, text.lower().split('x'))
        if w < 1 or h < 1:
            raise ValueError()
        return w, h
    except ValueError:
        raise argparse.ArgumentTypeError('Use WIDTHxHEIGHT, with positive integers')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--font-dir', type=Path, default=DEFAULT_OUT)
    sub = parser.add_subparsers(dest='command', required=True)
    build = sub.add_parser('build', help='Extract glyphs, generate fonts, atlas and examples')
    build.add_argument('--no-ttf', action='store_true')
    render = sub.add_parser('render', help='Assemble text without modifying the disc')
    render.add_argument('text', help='Text; literal \\n is accepted for line breaks')
    render.add_argument('--out', type=Path, required=True, help='Output basename for PNG/TIM/raw/JSON')
    render.add_argument('--fit', type=dimensions, help='Fit text proportionally inside this rectangle')
    render.add_argument('--canvas', type=dimensions, help='Center text in a fixed-size canvas')
    render.add_argument('--tracking', type=int, default=0, help='Extra pixels between letters')
    render.add_argument('--line-gap', type=int, default=0)
    render.add_argument('--image-xy', nargs=2, type=int, default=(0, 0), metavar=('X', 'Y'))
    render.add_argument('--clut-xy', nargs=2, type=int, default=(0, 0), metavar=('X', 'Y'))
    render.add_argument('--template', type=Path, help='Existing 4bpp TIM: retain dimensions, CLUT and upload coordinates')
    render.add_argument('--no-clut', action='store_true', help='Use the resident game palette; required for the Frida select label loader')
    args = parser.parse_args()
    try:
        if args.font_dir.resolve().is_relative_to(ROOT / 'extracted'):
            raise ValueError('Font outputs under extracted/ are prohibited')
        if args.command == 'build':
            font = build_glyphs(args.font_dir)
            if not args.no_ttf:
                make_fonts(args.font_dir, font)
            make_samples(args.font_dir, font)
            make_studio(args.font_dir, font)
            guide = ROOT / 'docs/BAG2_DISPLAY_TYPEFACE.md'
            (args.font_dir / 'README.md').write_text(guide.read_text(encoding='utf-8'), encoding='utf-8')
            print(f'Built {len(font["glyphs"])} glyphs, atlas, fonts and specimens: {args.font_dir}')
        else:
            font = load_font(args.font_dir)
            template = args.template.read_bytes() if args.template else None
            canvas, fit = args.canvas, args.fit
            if template:
                if args.no_clut and struct.unpack_from('<I', template, 4)[0] == 8:
                    raise ValueError('--no-clut conflicts with a template that contains a CLUT')
                pixels, _, _, _ = read_tim(template, font['palette'])
                required = (pixels.shape[1], pixels.shape[0])
                if canvas and canvas != required:
                    raise ValueError('--canvas must match template dimensions')
                canvas = required; fit = fit or required
            text = args.text.replace('\\n', '\n')
            pixels = indexed_text(text, font, args.font_dir, fit, canvas, args.tracking, args.line_gap)
            if args.out.resolve().is_relative_to(ROOT / 'extracted'):
                raise ValueError('Outputs under extracted/ are prohibited')
            write_outputs(args.out, pixels, font['palette'], args.image_xy, args.clut_xy, template, text, args.no_clut)
            print(f'Wrote PNG, TIM, packed pixels and metadata: {args.out}')
    except (ValueError, FileNotFoundError) as error:
        parser.exit(2, f'Error: {error}\n')


if __name__ == '__main__':
    main()
