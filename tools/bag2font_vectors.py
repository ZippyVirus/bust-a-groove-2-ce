"""Source-audited, curve-based revision of the BAG2 lettering pack.

Tracing dependencies are needed only when rebuilding the pack. Ordinary texture
assembly uses the high-resolution coverage caches and Pillow/NumPy.
"""
import io
import json
import math
import re
import string
import xml.etree.ElementTree as ET
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageOps

SCALE = 8
NAME_VS = [61, 81, 59, 85, 65, 79, 75, 67, 63, 51, 53, 77, 57, 83, 55, 73, 71, 69]
NAMES = ['Heat', 'Strike', 'Comet', 'Tsutomu', 'Kelly', 'Shorty', 'Pander', 'Kitty-N', 'Hiro', 'Bi-O',
         'Capoeira', 'Robo-Z Gold', 'Columbo', 'Sushi Boy', 'Chichi & Sally', 'Michael Doi', 'McLoad', 'Hustle Kong']


def transform_path(path, matrix):
    from fontTools.svgLib.path import parse_path
    from fontTools.pens.basePen import BasePen
    from fontTools.pens.transformPen import TransformPen
    class ExplicitPen(BasePen):
        def __init__(self): super().__init__(None); self.parts=[]
        def point(self,p): return ' '.join(f'{v:.4f}' for v in p)
        def _moveTo(self,p): self.parts.append('M'+self.point(p))
        def _lineTo(self,p): self.parts.append('L'+self.point(p))
        def _curveToOne(self,a,b,c): self.parts.append('C'+self.point(a)+' '+self.point(b)+' '+self.point(c))
        def _qCurveToOne(self,a,b): self.parts.append('Q'+self.point(a)+' '+self.point(b))
        def _closePath(self): self.parts.append('Z')
        def _endPath(self): pass
    pen = ExplicitPen(); parse_path(path, TransformPen(pen, matrix))
    return ''.join(pen.parts)


def bounds(path):
    from fontTools.svgLib.path import parse_path
    from fontTools.pens.boundsPen import BoundsPen
    pen = BoundsPen(None); parse_path(path, pen)
    return pen.bounds


def normalize(path, height):
    x0, y0, x1, y1 = bounds(path)
    ratio = height / (y1 - y0)
    path = transform_path(path, (ratio, 0, 0, ratio, -x0 * ratio, -y0 * ratio))
    return path, math.ceil((x1 - x0) * ratio), math.ceil(height)


def trace(coverage):
    import vtracer
    # Interpolate the retail AA ramp before tracing, rather than enlarging a
    # thresholded binary mask. 0.3 source pixels suppresses stair-step noise.
    source = ImageOps.expand(coverage, 2, fill=0)
    source = source.resize((source.width * 4, source.height * 4), Image.Resampling.BICUBIC)
    source = source.filter(ImageFilter.GaussianBlur(1.2))
    buffer = io.BytesIO(); ImageOps.invert(source).convert('RGB').save(buffer, format='PNG')
    svg = vtracer.convert_raw_image_to_svg(buffer.getvalue(), img_format='png', colormode='binary', mode='spline',
                                         filter_speckle=0, corner_threshold=85, length_threshold=6,
                                         splice_threshold=55, path_precision=3)
    paths = []
    for node in ET.fromstring(svg).iter():
        if node.tag.endswith('path') and node.get('d', '').strip():
            shift = re.search(r'translate\(([-\d.]+)[, ]+([-\d.]+)\)', node.get('transform', ''))
            x, y = map(float, shift.groups()) if shift else (0, 0)
            paths.append(transform_path(node.get('d'), (0.25, 0, 0, 0.25, x / 4 - 2, y / 4 - 2)))
    if not paths:
        raise ValueError('No letter contour found in source crop')
    return ''.join(paths)


def coverage_from_source(image, ink, component_count, api):
    a = np.asarray(image.convert('RGBA')).astype(float)
    if ink == 'yellow':
        low, high = np.array([189, 66, 49]), np.array([247, 247, 0])
    elif ink == 'green':
        low, high = np.array([0, 75, 0]), np.array([230, 255, 0])
    else:
        low, high = np.array([70, 100, 130]), np.array([235, 247, 255])
    axis = high - low
    coverage = np.clip(((a[:, :, :3] - low) @ axis) / (axis @ axis), 0, 1)
    coverage[a[:, :, 3] == 0] = 0
    selected = api.components(Image.fromarray((coverage >= .2).astype('uint8') * 255), component_count)
    # Preserve the AA fringe belonging to selected components, not neighboring ink.
    selected = np.asarray(selected.filter(ImageFilter.MaxFilter(3))) > 0
    return Image.fromarray(np.round(coverage * selected * 255).astype('uint8'))


def raster_path(path, width, height, outline, scale=SCALE):
    import aggdraw
    pad = math.ceil(outline + 1)
    scaled = transform_path(path, (scale, 0, 0, scale, pad * scale, pad * scale))
    size = ((width + pad * 2) * scale, (height + pad * 2) * scale)
    fill = Image.new('L', size); draw = aggdraw.Draw(fill)
    draw.symbol((0, 0), aggdraw.Symbol(scaled), aggdraw.Brush(255)); draw.flush()
    # A round offset union avoids both square dilation and unbounded miter spikes.
    a=np.asarray(fill); result=a.copy(); radius=outline*scale
    offsets={(round(math.cos(t*math.pi/16)*radius),round(math.sin(t*math.pi/16)*radius)) for t in range(32)}
    for dx,dy in offsets:
        sx,sy=max(0,-dx),max(0,-dy);tx,ty=max(0,dx),max(0,dy)
        w,h=size[0]-abs(dx),size[1]-abs(dy)
        result[ty:ty+h,tx:tx+w]=np.maximum(result[ty:ty+h,tx:tx+w],a[sy:sy+h,sx:sx+w])
    border=Image.fromarray(result)
    return fill, border, pad


def build(out, api):
    recipe = json.loads(api.RECIPE.read_text()); archive = (api.ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
    entries = api.children(archive); select = api.children(entries[13])
    out.mkdir(parents=True, exist_ok=True); (out / 'glyphs').mkdir(exist_ok=True); refs = out / 'references'; refs.mkdir(exist_ok=True)
    source_images = {}; audit = []; reference_words = []
    for name_id, name in enumerate(NAMES):
        record = 0x7E80C - 0x8008F6C0 + 0x80096B00 + name_id * 8
        import struct
        u, v, w, h, texture = struct.unpack_from('<4BH', archive, record)
        im = api.tim2png.tim_to_images(select[41 + texture])[0].crop((u, v, u + w, v + h))
        source_images[name_id] = im
        im.save(refs / f'select_{name_id:02}.png')
        vs = api.tim2png.tim_to_images(api.children(entries[NAME_VS[name_id]])[4])[0]
        vs.save(refs / f'vs_{name_id:02}.png')
        audit.append({'name': name, 'select': [13, 41 + texture], 'select_rectangle': [u, v, w, h], 'vs': [NAME_VS[name_id], 4]})
        reference_words.append((name, im, vs))
    options = api.tim2png.tim_to_images(api.children(entries[11])[1])[0]
    options.save(refs / 'options_menu.png')
    for k in (3, 8):
        api.tim2png.tim_to_images(api.children(entries[8])[k])[0].save(refs / f'gameplay_{k}.png')
    paths, provenance, specs = {}, {}, {**recipe['glyphs'], **recipe['constructed']}
    for char, spec in recipe['glyphs'].items():
        if 'name' in spec:
            image = source_images[spec['name']]
            source = {'entry': 13, 'name_record': spec['name'], 'other_reference': [NAME_VS[spec['name']], 4]}
        else:
            image = api.tim2png.tim_to_images(api.children(entries[spec['entry']])[spec['child']])[0]
            source = {'entry': spec['entry'], 'child': spec['child']}
        crop = image.crop(tuple(spec['rect']))
        crop.save(refs / f'crop_u{ord(char):04X}.png')
        coverage = coverage_from_source(crop, spec.get('ink', 'yellow'), spec.get('components', 1), api)
        try:
            path, width, height = normalize(trace(coverage), spec['height'])
        except ValueError as error:
            raise ValueError(f'Glyph {char} ({source}, {spec["rect"]}): {error}') from error
        paths[char] = path
        provenance[char] = {'kind': 'retail_shape', **source, 'crop': spec['rect'],
                            'note': 'Curves traced from original retail coverage/shading; original crop included in references.'}
    # Reconstruct absent shapes using the source's curved bowls, tapered wedges
    # and irregular terminals. These are project drawings, never original claims.
    constructed = {
        'J': 'M2 1 Q13-2 25 1 Q29 4 22 6 L8 6 Z M17 9 L25 8 L21 21 Q18 29 7 28 Q-1 26 1 20 L7 15 L6 22 Q11 26 14 20 Z',
        'X': 'M0 2 Q5-1 12 2 L18 11 L27 0 L35 2 L24 15 L36 27 L22 24 L16 19 L5 29 L0 24 L10 13 Z',
        '?': 'M1 7 Q3-1 14 1 Q25 1 23 10 Q22 13 14 17 L10 22 L6 20 Q6 14 14 10 Q19 5 12 5 Q6 4 5 10 Z M6 25 Q10 23 13 25 L11 29 L5 28 Z',
        '.': 'M1 1 Q4-1 7 2 L5 6 L0 5 Z',
        ',': 'M1 1 Q4-1 8 2 Q7 8 0 11 L3 6 L0 5 Z',
        ':': 'M1 1 Q4-1 7 2 L5 6 L0 5 Z M1 12 Q4 10 7 13 L5 17 L0 16 Z',
        "'": 'M1 1 Q5-1 8 1 L3 10 L0 9 Z',
        '1': 'M3 4 L16 0 L11 25 L5 27 L7 8 L0 9 Z',
        '2': 'M0 7 Q1 0 12 0 Q24 1 22 9 Q20 15 8 20 L22 18 L19 26 L0 25 L2 18 Q17 10 16 7 Q12 3 6 9 Z',
        '6': 'M20 0 L13 7 Q7 7 6 14 Q19 8 22 17 Q24 26 11 27 Q-1 27 1 14 Q3 4 20 0 Z M7 18 Q5 24 12 23 Q18 21 14 18 Q11 16 7 18 Z',
        '7': 'M0 1 L25 0 L19 7 Q13 17 10 27 L3 25 Q7 13 15 7 L1 8 Z',
        '8': 'M4 4 Q9-1 18 2 Q25 5 19 13 Q27 18 20 25 Q12 30 3 25 Q-3 21 4 13 Q-2 9 4 4 Z M8 6 Q5 10 12 11 Q19 9 16 6 Q12 4 8 6 Z M8 16 Q3 21 11 23 Q20 24 17 18 Q15 15 8 16 Z',
        '9': 'M2 4 Q7-1 17 2 Q26 6 20 18 L9 28 L3 26 L13 18 Q-2 20 0 10 Z M7 6 Q2 13 10 14 Q18 15 18 8 Q13 4 7 6 Z',
    }
    paths['Q'] = paths['O'] + transform_path('M0 0 Q8 2 15 13 L6 10 L-4 1 Z', (1, 0, 0, 1, 21, 11))
    paths['0'] = normalize(paths['O'], 25)[0]
    for char, path in constructed.items():
        paths[char] = normalize(path, recipe['constructed'].get(char, {}).get('height', 26))[0]
    for char in ['Q', '0', *constructed]:
        provenance[char] = {'kind': 'reconstructed', 'basis': 'Retail O/I/S/R bowls, slant, wedges and terminal proportions.',
                            'note': 'Project reconstruction informed by multiple original name/menu specimens.'}
    for char in string.ascii_lowercase:
        if char not in paths:
            parent = char.upper(); paths[char] = paths[parent]
            specs[char] = dict(specs.get(parent, {})); provenance[char] = {**provenance[parent], 'shared_shape_with': parent}
    _, palette, _, _ = api.read_tim(select[41])
    metrics = {}
    for char, path in paths.items():
        spec = specs.get(char, {})
        path, width, height = normalize(path, bounds(path)[3] - bounds(path)[1])
        fill, border, pad = raster_path(path, width, height, recipe['outline'])
        prefix = f'glyphs/u{ord(char):04X}'
        fill.save(out / (prefix + '.png')); border.save(out / (prefix + '_border.png'))
        (out / (prefix + '.svg')).write_text(f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="{-pad} {-pad} {width+2*pad} {height+2*pad}"><path d="{path}" fill="#f7f700" stroke="#bd4231" stroke-width="{recipe["outline"]*2}" stroke-linejoin="round" paint-order="stroke fill"/></svg>')
        y = recipe['baseline'] - height + spec.get('descender', 0) - spec.get('raise', 0)
        metrics[char] = {'file': prefix + '.png', 'border_file': prefix + '_border.png', 'path': path, 'width': width,
                         'height': height, 'y': y, 'advance': width + 1.5, 'pad': pad, 'cache_scale': SCALE,
                         'provenance': provenance[char]}
    manifest = {**{k: recipe[k] for k in ('family', 'description', 'line_height', 'baseline', 'space', 'kerning')},
                'version': 2, 'outline': recipe['outline'], 'palette': palette, 'source_sha256': __import__('hashlib').sha256(archive).hexdigest(),
                'glyphs': metrics, 'source_audit': audit, 'rendering': 'Curve contours, source AA coverage, supersampling, native palette quantization.'}
    (out / 'font.json').write_text(json.dumps(manifest, indent=2) + '\n')
    # Original texture evidence stays unchanged, visibly separate from the new rendering.
    row_heights=[max(a.height,b.height)*2+30 for _,a,b in reference_words]
    canvas = Image.new('RGB', (1000, 55+sum(row_heights)+options.height*2), (30, 39, 50)); draw = ImageDraw.Draw(canvas)
    draw.text((16, 8), 'ORIGINAL GAME TEXTURES: character select / VS screens', fill='white')
    y=35
    for i, (name, select_im, vs_im) in enumerate(reference_words):
        draw.text((10, y + 20), name, fill='white')
        for x, im in ((190, select_im), (600, vs_im)):
            im = im.resize((im.width * 2, im.height * 2), Image.Resampling.BICUBIC)
            canvas.paste(im, (x, y), im)
        y+=row_heights[i]
    small = options.resize((options.width * 2, options.height * 2), Image.Resampling.BICUBIC)
    canvas.paste(small, (190, y), small)
    canvas.save(out / 'source_reference_sheet.png')
    return manifest


def layout(text, font, tracking=0, line_gap=0):
    text = text.replace('’', "'").replace('–', '-')
    unknown = sorted(set(text) - set(font['glyphs']) - {' ', '\n'})
    if unknown:
        raise ValueError(f'Unsupported characters: {unknown}')
    items = []; rows=[]
    for row, line in enumerate(text.split('\n')):
        x = 0; previous = ''; line_items=[]
        for char in line:
            if char == ' ': x += font['space']; previous = ''; continue
            g = font['glyphs'][char]; x += font['kerning'].get((previous + char).upper(), 0)
            line_items.append((char, x, g['y']))
            x += g['advance'] + tracking; previous = char
        rows.append(line_items)
    widest=max((max(x+font['glyphs'][c]['width'] for c,x,y in row) for row in rows if row),default=0)
    cursor=0
    for row in rows:
        if not row: cursor+=font['line_height']+line_gap; continue
        width=max(x+font['glyphs'][c]['width'] for c,x,y in row)
        top=min(y for c,x,y in row);bottom=max(y+font['glyphs'][c]['height'] for c,x,y in row)
        items.extend((c,x+(widest-width)/2,y-top+cursor) for c,x,y in row)
        cursor+=bottom-top+2+line_gap
    if not items: raise ValueError('Text must contain at least one visible glyph')
    pad = math.ceil(font['outline'] + 1)
    left = min(x for _, x, y in items) - pad; top = min(y for _, x, y in items) - pad
    width = math.ceil(max(x + font['glyphs'][c]['width'] for c, x, y in items) + pad - left)
    height = math.ceil(max(y + font['glyphs'][c]['height'] for c, x, y in items) + pad - top)
    return items, left, top, width, height


def render_masks(text, font, out, tracking=0, line_gap=0):
    items, left, top, width, height = layout(text, font, tracking, line_gap)
    fill = Image.new('L', (width * SCALE, height * SCALE)); border = fill.copy()
    for char, x, y in items:
        g = font['glyphs'][char]
        position = (round((x - left - g['pad']) * SCALE), round((y - top - g['pad']) * SCALE))
        for dest, key in ((fill, 'file'), (border, 'border_file')):
            tile = Image.open(out / g[key]).convert('L'); layer = Image.new('L', dest.size); layer.paste(tile, position)
            dest.paste(Image.fromarray(np.maximum(np.asarray(dest), np.asarray(layer))))
    return fill, border


def quantize(fill, border):
    # Retain the retail intermediate ramp instead of binary fill vs outline.
    f = np.asarray(fill).astype(float) / 255; b = np.asarray(border).astype(float) / 255
    levels = np.array([0, 0, 0, 0, 0, 0, 0, .14, .28, .38, .50, .64, .77, .88, .97, 1.0])
    choices = np.array([5, 7, 8, 9, 10, 11, 12, 13, 14, 15])
    result = choices[np.abs(f[:, :, None] - levels[choices]).argmin(axis=2)].astype('uint8')
    result[b < .3] = 0
    return result


def indexed_text(text, font, out, size=None, canvas=None, tracking=0, line_gap=0):
    fill, border = render_masks(text, font, out, tracking, line_gap)
    w, h = fill.width / SCALE, fill.height / SCALE
    if size:
        ratio = min(size[0] / w, size[1] / h); w, h = max(1, math.floor(w * ratio)), max(1, math.floor(h * ratio))
    shape = (math.ceil(w), math.ceil(h))
    fill = fill.resize(shape, Image.Resampling.LANCZOS); border = border.resize(shape, Image.Resampling.LANCZOS)
    result = quantize(fill, border)
    if canvas:
        if result.shape[1] > canvas[0] or result.shape[0] > canvas[1]: raise ValueError('Text does not fit canvas')
        dest = np.zeros((canvas[1], canvas[0]), np.uint8); x=(canvas[0]-result.shape[1])//2; y=(canvas[1]-result.shape[0])//2
        dest[y:y+result.shape[0], x:x+result.shape[1]] = result; result = dest
    return result


def svg_text(text, font, size=None, canvas=None, tracking=0, line_gap=0):
    items, left, top, w, h = layout(text, font, tracking, line_gap)
    scale = min(size[0] / w, size[1] / h) if size else 1
    width, height = canvas or (math.ceil(w * scale), math.ceil(h * scale))
    ox, oy = (width - w * scale) / 2, (height - h * scale) / 2
    paths = ''.join(f'<path d="{font["glyphs"][c]["path"]}" transform="translate({x-left} {y-top})"/>' for c,x,y in items)
    return f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" viewBox="0 0 {width} {height}"><g transform="translate({ox} {oy}) scale({scale})"><g fill="#bd4231" stroke="#bd4231" stroke-width="{font["outline"]*2}" stroke-linejoin="round" stroke-linecap="round">{paths}</g><g fill="#f7f700">{paths}</g></g></svg>'
