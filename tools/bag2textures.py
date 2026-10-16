"""bag2textures.py: export every texture (TIM) in BUST2.BIN to PNG, sorted into folders by what the entry is.

Usage:
    python tools\\bag2textures.py <BUST2.BIN> <outdir>
Output:
    <outdir>/<group>/<entry>/<entry>_<sub>[_pNN].png   one PNG per palette row (pNN) for paletted TIMs
    <outdir>/index.csv                                  every TIM: entry, sub-path, size, bpp, VRAM position, palettes
Groups follow BUST2_BIN.md (USA numbering). CLUT-only TIMs (palette but no pixels) are listed in index.csv
but have no PNG. Needs tim2png.py and bust2inv.py next to this file, and Pillow.
"""
import sys, os, struct, csv, importlib.util

here = os.path.dirname(os.path.abspath(__file__))
def mod(name):
    spec = importlib.util.spec_from_file_location(name, os.path.join(here, name + '.py'))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m); return m
inv, t2p = mod('bust2inv'), mod('tim2png')

GROUPS = [(0, 14, 'menus_and_misc'), (15, 50, 'char_data_15-50'), (51, 86, 'char_images_51-86'),
          (87, 122, 'characters_costume1'), (123, 158, 'characters_costume1_models'),
          (159, 194, 'characters_costume2'), (195, 230, 'characters_costume2_models'),
          (231, 245, 'stages'), (246, 251, 'misc_246-251'), (252, 498, 'ending_show'), (499, 500, 'misc_499-500')]
def group(e):
    return next(g for a, b, g in GROUPS if a <= e <= b)

def tim_info(b):
    flags = struct.unpack_from('<I', b, 4)[0]; pos = 8; pal = 0; clut = ''
    if flags & 8:
        ln, cx, cy, cw, ch = struct.unpack_from('<I4H', b, pos); pal = ch; clut = f'{cx},{cy}'; pos += ln
    ln, x, y, w, h = struct.unpack_from('<I4H', b, pos)
    bpp = [4, 8, 16, 24][flags & 3]
    width = {4: w * 4, 8: w * 2, 16: w, 24: w * 2 // 3}[bpp]
    return bpp, width, h, f'{x},{y}', clut, pal

def main(binpath, outdir):
    rows = []
    inv.walk(open(binpath, 'rb').read(), '', rows)
    os.makedirs(outdir, exist_ok=True)
    n_png = n_tim = n_clut = 0
    with open(os.path.join(outdir, 'index.csv'), 'w', newline='') as f:
        wr = csv.writer(f); wr.writerow(['entry', 'path', 'group', 'bpp', 'width', 'height', 'vram_xy', 'clut_xy', 'palettes', 'pngs'])
        for p, k, size, b in rows:
            if k != 'TIM':
                continue
            n_tim += 1
            entry = int(p.strip('/').split('/')[0])
            g = group(entry)
            bpp, width, h, vxy, cxy, pal = tim_info(b)
            name = p.strip('/').replace('/', '_')
            pngs = 0
            if width and h:
                d = os.path.join(outdir, g, f'{entry:03d}'); os.makedirs(d, exist_ok=True)
                imgs = t2p.tim_to_images(b)
                for j, img in enumerate(imgs):
                    img.save(os.path.join(d, name + (f'_p{j:02d}' if len(imgs) > 1 else '') + '.png'))
                pngs = len(imgs); n_png += pngs
            else:
                n_clut += 1
            wr.writerow([entry, p, g, bpp, width, h, vxy, cxy, pal, pngs])
    print(f'{n_tim} TIMs: {n_tim - n_clut} images ({n_png} PNGs incl. palette variants), {n_clut} palette-only')

if __name__ == '__main__':
    if len(sys.argv) != 3:
        print(__doc__)
    else:
        main(sys.argv[1], sys.argv[2])
