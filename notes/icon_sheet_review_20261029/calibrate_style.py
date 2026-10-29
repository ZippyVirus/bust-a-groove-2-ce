"""Inspect candidate stroke treatment alongside the actual retail symbols."""
from PIL import Image, ImageDraw
from refine_sheet import refined_tile, make
from prepare_sheet import ROOT, BASE, REFERENCES, box

variants = [('original 23-27', None, None), ('radius 0 gamma .7', 0, .7),
            ('radius 1 gamma .8', 1, .8), ('radius 2 gamma .7', 2, .7),
            ('radius 1 gamma .6', 1, .6), ('radius 2 gamma .9', 2, .9)]
canvas = Image.new('RGBA', (370, 34 * len(variants)), '#232323')
draw = ImageDraw.Draw(canvas)
for row, (name, radius, gamma) in enumerate(variants):
    draw.text((2, row*34+8), name, fill='white')
    for col, (s, d) in enumerate(REFERENCES.items()):
        im = BASE.crop(box(d)) if radius is None else refined_tile(s, radius, gamma)
        canvas.alpha_composite(im, (140+col*46, row*34))
canvas.resize((1110, 612), Image.Resampling.NEAREST).save(ROOT / 'style_calibration.png')

out = Image.new('RGBA', (370, 34*len(variants)), '#232323')
draw = ImageDraw.Draw(out)
for row, (name, radius, gamma) in enumerate(variants):
    draw.text((2, row*34+8), name, fill='white')
    if radius is None:
        continue
    for col, s in enumerate([20,19,8,12,23]):
        out.alpha_composite(refined_tile(s,radius,gamma), (140+col*46,row*34))
out.resize((1110, 612), Image.Resampling.NEAREST).save(ROOT / 'new_icon_calibration.png')
