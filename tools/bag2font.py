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
from lettering_font import studio_font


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


def build_glyphs(out):
    from bag2font_vectors import build
    return build(out, sys.modules[__name__])


def load_font(out):
    font = json.loads((out / 'font.json').read_text())
    if font.get('version') != 2:
        raise ValueError('This font pack uses the old pixel renderer. Rebuild the lettering pack first.')
    return font


def render_masks(text, font, out, tracking=0, line_gap=0):
    from bag2font_vectors import render_masks as render
    return render(text, font, out, tracking, line_gap)


def indexed_text(text, font, out, size=None, canvas=None, tracking=0, line_gap=0):
    from bag2font_vectors import indexed_text as render
    return render(text, font, out, size, canvas, tracking, line_gap)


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
        for index in range(1, 16):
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
    from bag2font_vectors import render_masks, SCALE
    order = list(string.ascii_uppercase + string.ascii_lowercase + string.digits + "&-!?.,:'")
    cell_w = max(g['width'] for g in font['glyphs'].values()) * 3 + 24
    cell_h = 125
    atlas = Image.new('RGBA', (cell_w * 8, cell_h * ((len(order) + 7) // 8)))
    preview = Image.new('RGB', atlas.size, (32,40,55)); d=ImageDraw.Draw(preview); records={}
    for i,char in enumerate(order):
        fill,border=render_masks(char,font,out)
        shape=(round(fill.width/SCALE*3),round(fill.height/SCALE*3))
        f=fill.resize(shape,Image.Resampling.LANCZOS); b=border.resize(shape,Image.Resampling.LANCZOS)
        rgba_arr=np.zeros((shape[1],shape[0],4),np.uint8);cov=np.asarray(f,dtype=float)/255
        rgba_arr[:,:,:3]=np.round(np.array([189,66,49])+(np.array([247,247,0])-np.array([189,66,49]))*cov[:,:,None]).astype('uint8')
        rgba_arr[:,:,3]=np.asarray(b); im=Image.fromarray(rgba_arr)
        xy=(i%8*cell_w+8,i//8*cell_h+3);atlas.alpha_composite(im,xy);preview.paste(im,xy,im)
        rebuilt=font['glyphs'][char]['provenance']['kind']=='reconstructed'
        d.text((xy[0],i//8*cell_h+cell_h-16),char+(' *' if rebuilt else ''),fill=(200,210,220))
        records[char]={'cell':[*xy,shape[0],shape[1]],**font['glyphs'][char]}
    atlas.save(out/'glyph_atlas.png');preview.save(out/'glyph_sheet.png')
    (out/'glyph_atlas.json').write_text(json.dumps(records,indent=2)+'\n')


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

    from fontTools.svgLib.path import parse_path
    from fontTools.pens.transformPen import TransformPen
    from fontTools.pens.cu2quPen import Cu2QuPen
    from bag2font_vectors import trace

    def curve_glyph(path, transform):
        pen=TTGlyphPen(None)
        parse_path(path,TransformPen(Cu2QuPen(pen,0.3,reverse_direction=True),transform))
        glyph=pen.glyph();glyph.recalcBounds(None)
        return glyph

    empty=TTGlyphPen(None).glyph();outlines['space']=empty
    missing='M0 0H18V24H0Z M3 3V21H15V3Z'
    outlines['.notdef']=curve_glyph(missing,(25,0,0,-25,0,725))
    metrics['.notdef']=(600,0);metrics['space']=(font['space']*25,0)
    layers={}
    for char,g in font['glyphs'].items():
        name=f'uni{ord(char):04X}';pad=g['pad']
        outlines[name]=curve_glyph(g['path'],(25,0,0,-25,pad*25,(font['baseline']-g['y'])*25))
        border=Image.open(out/g['border_file']).convert('L')
        border=border.resize((round(border.width/g['cache_scale']*2),round(border.height/g['cache_scale']*2)),Image.Resampling.LANCZOS)
        border_name=name+'.border';order.append(border_name)
        outlines[border_name]=curve_glyph(trace(border),(12.5,0,0,-12.5,0,(font['baseline']-g['y']+pad)*25))
        for n in (name,border_name):metrics[n]=(round(g['advance']*25),outlines[n].xMin)
        layers[name]=[(border_name,0),(name+'.ink',1)]
        order.append(name+'.ink');outlines[name+'.ink']=outlines[name];metrics[name+'.ink']=metrics[name]
    fb = FontBuilder(1000, isTTF=True)
    fb.setupGlyphOrder(order); fb.setupCharacterMap(cmap); fb.setupGlyf(outlines)
    fb.setupHorizontalMetrics(metrics); fb.setupHorizontalHeader(ascent=900, descent=-250)
    fb.setupNameTable({'familyName': font['family'], 'styleName': 'Regular', 'uniqueFontIdentifier': 'BAG2DisplayCE-2.0',
                       'fullName': font['family'] + ' Regular', 'psName': 'BAG2DisplayCE-Regular',
                       'version': 'Version 2.0', 'description': font['description']})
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
    for name_id, value in [(1, font['family'] + ' Color'), (4, font['family'] + ' Color'), (6, 'BAG2DisplayCE-Color'), (3, 'BAG2DisplayCEColor-2.0')]:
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
        from bag2font_vectors import render_masks, svg_text, SCALE
        fill,border=render_masks(text,font,out)
        ratio=min(3,840/(fill.width/SCALE))
        shape=(round(fill.width/SCALE*ratio),round(fill.height/SCALE*ratio))
        fill=fill.resize(shape,Image.Resampling.LANCZOS);border=border.resize(shape,Image.Resampling.LANCZOS)
        arr=np.zeros((shape[1],shape[0],4),np.uint8);t=np.asarray(fill,dtype=float)/255
        arr[:,:,:3]=np.round(np.array([189,66,49])+(np.array([247,247,0])-np.array([189,66,49]))*t[:,:,None]).astype('uint8');arr[:,:,3]=np.asarray(border)
        im=Image.fromarray(arr)
        (out/'samples'/name).with_suffix('.svg').write_text(svg_text(text,font),encoding='utf-8')
        im.save((out/'samples'/name).with_name(name+'_smooth').with_suffix('.png'))
        panel = Image.new('RGB', (900, im.height + 65), (28, 36, 48))
        panel.paste(im, (30, 45), im); ImageDraw.Draw(panel).text((30, 14), text.replace('\n', ' / '), fill=(200, 210, 220))
        panels.append(panel)
    sheet = Image.new('RGB', (900, sum(p.height for p in panels)), (28, 36, 48))
    y = 0
    for panel in panels:
        sheet.paste(panel, (0, y)); y += panel.height
    sheet.save(out / 'specimen.png')


def make_studio(out, font):
    data=studio_font(json.loads(json.dumps(font)));data['references']=[]
    from lettering_font import options_font
    options = options_font(font)
    data['options_metrics']=options['options_metrics']
    data['outlines'] = {'select': data['outline'], 'options': options['outline']}
    for char, glyph in data['glyphs'].items():
        glyph['options_border_path'] = options['glyphs'][char]['border_path']
    data['palettes'] = lettering_palettes()
    from bag2font_vectors import NAMES
    for label,filename in [('Options menu','options_menu.png'),('Gameplay messages','gameplay_3.png'),('Game Over','gameplay_8.png')]+[(name+' (character select)', f'select_{i:02}.png') for i,name in enumerate(NAMES)]+[(name+' (VS)',f'vs_{i:02}.png') for i,name in enumerate(NAMES)]:
        raw=(out/'references'/filename).read_bytes()
        data['references'].append({'label':label,'image':'data:image/png;base64,'+base64.b64encode(raw).decode('ascii')})
    html=(ROOT/'tools/font_assets/text_studio.html').read_text(encoding='utf-8')
    (out/'BAG2_Lettering_Studio.html').write_text(html.replace('__FONT_DATA__',json.dumps(data)),encoding='utf-8')


def refresh_studio(out):
    """Rebuild only the Studio page from the current template, reusing the font data already
    embedded in out/BAG2_Lettering_Studio.html (template-only changes; no outline rebuild, so
    skia-pathops is not needed). The data is copied verbatim between `const FONT=` and its `;`."""
    page = (out / 'BAG2_Lettering_Studio.html').read_text(encoding='utf-8')
    start = page.index('const FONT=') + len('const FONT=')
    end = page.index(';\nconst $=', start)
    data = json.loads(page[start:end])
    html = (ROOT / 'tools/font_assets/text_studio.html').read_text(encoding='utf-8')
    (out / 'BAG2_Lettering_Studio.html').write_text(html.replace('__FONT_DATA__', json.dumps(data)), encoding='utf-8')
    return data


def lettering_palettes():
    """Exact retail CLUT rows, with matching index semantics for the AA ramp."""
    entries = children((ROOT / 'extracted/USA/BUST2.BIN').read_bytes())
    return {name: read_tim(children(entries[row])[child])[1]
            for name, row, child in [('select', 13, 41), ('options', 11, 1)]}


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
    sub.add_parser('studio', help='Rebuild only the Lettering Studio page from its template, reusing the embedded font data')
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
            make_atlas(args.font_dir, font)
            make_samples(args.font_dir, font)
            make_studio(args.font_dir, font)
            guide = ROOT / 'docs/BAG2_DISPLAY_TYPEFACE.md'
            (args.font_dir / 'README.md').write_text(guide.read_text(encoding='utf-8'), encoding='utf-8')
            print(f'Built {len(font["glyphs"])} glyphs, atlas, fonts and specimens: {args.font_dir}')
        elif args.command == 'studio':
            refresh_studio(args.font_dir)
            print(f'Rebuilt {args.font_dir / "BAG2_Lettering_Studio.html"} from tools/font_assets/text_studio.html')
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
            from bag2font_vectors import svg_text
            args.out.with_suffix('.svg').write_text(svg_text(text,font,fit,canvas,args.tracking,args.line_gap),encoding='utf-8')
            print(f'Wrote PNG, TIM, packed pixels and metadata: {args.out}')
    except (ValueError, FileNotFoundError) as error:
        parser.exit(2, f'Error: {error}\n')


if __name__ == '__main__':
    main()
