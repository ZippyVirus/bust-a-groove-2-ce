"""Use the supplied Tengoku Mix outlines in the offline Lettering Studio."""
import base64
import hashlib
import math
from pathlib import Path


FONT_PATH = Path(__file__).resolve().parents[1] / 'fonts/Tengoku Mix Font/TengokuMix-Regular.ttf'


def native_pixels(text, font, width, height, fill=True, options=False):
    """Rasterize Studio contours at the final game size, never enlarge a TIM."""
    import aggdraw
    import numpy as np
    from PIL import Image
    from bag2font_vectors import layout, transform_path, quantize
    items, left, top, w, h = layout(text, font)
    ratio = min(width / w, height / h)
    sx, sy = (width / w, height / h) if fill else (ratio, ratio)
    ox, oy = (width - w * sx) / 2, (height - h * sy) / 2
    if options:
        sx,sy=font['options_metrics']['scale_x'],font['options_metrics']['scale_y']
        ox=oy=0
    masks = []
    for key in ('path', 'border_path'):
        mask = Image.new('L', (width * 4, height * 4))
        draw = aggdraw.Draw(mask)
        for char, x, y in items:
            path = transform_path(font['glyphs'][char][key],
                                  (sx * 4, 0, 0, sy * 4,
                                   (ox + (x-left) * sx) * 4, (oy + (y-top) * sy) * 4))
            draw.symbol((0, 0), aggdraw.Symbol(path), aggdraw.Brush(255))
        draw.flush()
        # The browser averages each 4x4 coverage block before palette quantizing.
        average = np.asarray(mask, dtype=float).reshape(height, 4, width, 4).mean((1, 3))
        masks.append(Image.fromarray(np.rint(average).astype('uint8')))
    if not options:return quantize(*masks)
    return options_quantize(*masks)


def options_quantize(fill,border):
    """Retail Options: index 9 is the red outline, 15 the pale fill.

    The character-select quantizer uses index 5 for its outline. Reusing that
    role with the Options CLUT changes the visible colors despite equal CLUTs.
    """
    import numpy as np
    f=np.asarray(fill,dtype=float)/255;b=np.asarray(border,dtype=float)/255
    ink=9+np.rint(f*6).astype('uint8')
    edge=4+np.rint(b*5).astype('uint8')
    return np.where(b<.08,0,np.where(f>.02,ink,edge)).astype('uint8')


def options_font(base):
    """Calibrate at retail OPTION MODE's 208x20 visible / 220x25 draw size."""
    from bag2font_vectors import layout
    # At the calibrated output scale this matches the retail outline's
    # 2px median and 3px 90th-percentile distance from the pale fill.
    font=studio_font({**base,'outline':5})
    _,_,_,w,h=layout('OPTION MODE',font)
    font['options_metrics']={'scale_x':208/w,'scale_y':20/h,
        'reference':'OPTION MODE','visible_width':208,'visible_height':20,
        'draw_height':25,'right_padding':12,'outline_index':9,'fill_index':15}
    return font


def options_pixels(text,font):
    import math
    from bag2font_vectors import layout
    _,_,_,w,_=layout(text,font)
    width=math.ceil(w*font['options_metrics']['scale_x'])+12
    return native_pixels(text,font,width,25,options=True)


def studio_font(base):
    import pathops
    from fontTools.ttLib import TTFont
    from fontTools.pens.boundsPen import BoundsPen
    from fontTools.pens.svgPathPen import SVGPathPen
    from fontTools.pens.transformPen import TransformPen

    raw = FONT_PATH.read_bytes()
    with TTFont(FONT_PATH) as face:
        cmap = face.getBestCmap()
        glyph_set = face.getGlyphSet()
        cap = BoundsPen(glyph_set)
        glyph_set[cmap[ord('H')]].draw(cap)
        scale = 26 / (cap.bounds[3] - cap.bounds[1])
        glyphs = {}
        for code, name in sorted(cmap.items()):
            char = chr(code)
            if char.isspace() or not char.isprintable():
                continue
            bounds = BoundsPen(glyph_set)
            glyph_set[name].draw(bounds)
            if bounds.bounds is None:
                continue
            x0, y0, x1, y1 = bounds.bounds
            pen = SVGPathPen(glyph_set)
            glyph_set[name].draw(TransformPen(pen, (scale, 0, 0, -scale, -x0 * scale, y1 * scale)))
            # Resolve the round stroke into a filled union once. Browser strokes
            # can leave tiny inverse loops when the stroke closes a small counter.
            fill = pathops.Path()
            glyph_set[name].draw(TransformPen(fill.getPen(), (scale, 0, 0, -scale, -x0 * scale, y1 * scale)))
            fill.simplify()
            # A counter narrower than the stroke diameter is completely covered
            # by dilation. Close it before stroking to avoid inverse stroke loops.
            # Keep the original yellow fill path, including every font counter.
            border_fill = pathops.Path()
            for contour in fill.contours:
                bx0, by0, bx1, by1 = contour.bounds
                if contour.clockwise and min(bx1 - bx0, by1 - by0) <= base['outline'] * 2:
                    continue
                border_fill.addPath(contour)
            stroke = pathops.Path()
            stroke.addPath(border_fill)
            stroke.stroke(base['outline'] * 2, pathops.LineCap.ROUND_CAP,
                          pathops.LineJoin.ROUND_JOIN, 4)
            stroke.convertConicsToQuads(0.01)
            border = pathops.op(border_fill, stroke, pathops.PathOp.UNION)
            # Remove subpixel inverse loops left by the stroke tessellator.
            # Larger surviving counters remain part of the border silhouette.
            clean_border = pathops.Path()
            for contour in border.contours:
                if contour.clockwise and contour.area < 0.05:
                    continue
                clean_border.addPath(contour)
            border_pen = SVGPathPen(None)
            clean_border.draw(border_pen)
            glyphs[char] = {
                'path': pen.getCommands(), 'width': (x1 - x0) * scale,
                'border_path': border_pen.getCommands(),
                'height': (y1 - y0) * scale, 'y': base['baseline'] - y1 * scale,
                'advance': face['hmtx'][name][0] * scale,
                'provenance': {'kind': 'custom_font', 'note': 'Tengoku Mix font outline.'},
            }
        space = face['hmtx'][cmap[ord(' ')]][0] * scale
        line_height = math.ceil((face['hhea'].ascent - face['hhea'].descent) * scale)
    return {
        **base, 'family': 'Tengoku Mix', 'glyphs': glyphs,
        'description': 'Custom Tengoku Mix contours with the game texture palette.',
        'rendering': 'Font outlines, supersampling, native palette quantization.',
        'space': space, 'line_height': line_height, 'kerning': {},
        'source_font': FONT_PATH.relative_to(FONT_PATH.parents[2]).as_posix(),
        'source_font_sha256': hashlib.sha256(raw).hexdigest(),
        'download_url': 'data:font/ttf;base64,' + base64.b64encode(raw).decode('ascii'),
    }
