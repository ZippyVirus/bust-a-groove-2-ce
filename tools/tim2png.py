"""tim2png.py: convert PlayStation TIM images to PNG, or dump every TIM inside BUST2.BIN.

TIM layout (standard PS1 format):
    u32 0x10, u32 flags (bits 0-1: 0=4bpp, 1=8bpp, 2=16bpp, 3=24bpp; bit 3: has CLUT)
    [CLUT block: u32 len, u16 x,y,w,h, w*h 16-bit colours]   if bit 3
    image block: u32 len, u16 x,y,w,h (w in 16-bit units), pixel data
16-bit colour = 0bSBBBBBGGGGGRRRRR (5 bits each). Colour 0x0000 is drawn as transparent by the PS1;
it is written transparent here too.

Usage:
    python tools\\tim2png.py file.tim out.png
    python tools\\tim2png.py --dump <BUST2.BIN> <outdir>    every TIM, named by its archive path
Needs: pip install pillow
"""
import sys, os, struct, importlib.util

from PIL import Image


def c16(v):
    r = (v & 31) << 3; g = ((v >> 5) & 31) << 3; b = ((v >> 10) & 31) << 3
    a = 0 if v == 0 else 255
    return (r | r >> 5, g | g >> 5, b | b >> 5, a)


def tim_to_images(b):
    """Returns a list of PIL images (one per CLUT row for paletted images, so all palettes are visible)."""
    flags = struct.unpack_from('<I', b, 4)[0]
    bpp = flags & 3
    pos = 8
    cluts = []
    if flags & 8:
        ln, cx, cy, cw, ch = struct.unpack_from('<I4H', b, pos)
        raw = struct.unpack_from(f'<{cw * ch}H', b, pos + 12)
        cluts = [[c16(v) for v in raw[r * cw:(r + 1) * cw]] for r in range(ch)]
        pos += ln
    ln, x, y, w, h = struct.unpack_from('<I4H', b, pos)
    px = b[pos + 12:pos + 12 + w * h * 2]
    if bpp == 0:
        width = w * 4
        idx = [((byte >> s) & 15) for byte in px for s in (0, 4)]
    elif bpp == 1:
        width = w * 2
        idx = list(px)
    elif bpp == 2:
        img = Image.new('RGBA', (w, h))
        img.putdata([c16(v) for v in struct.unpack_from(f'<{w * h}H', px)])
        return [img]
    else:
        width = w * 2 // 3
        img = Image.frombytes('RGB', (width, h), px[:width * h * 3])
        return [img]
    if not cluts:
        cluts = [[(i * 255 // (15 if bpp == 0 else 255),) * 3 + (255,) for i in range(16 if bpp == 0 else 256)]]
    out = []
    for pal in cluts[:16]:
        img = Image.new('RGBA', (width, h))
        img.putdata([pal[i] if i < len(pal) else (255, 0, 255, 255) for i in idx[:width * h]])
        out.append(img)
    return out


def dump(binpath, outdir):
    here = os.path.dirname(os.path.abspath(__file__))
    spec = importlib.util.spec_from_file_location('inv', os.path.join(here, 'bust2inv.py'))
    inv = importlib.util.module_from_spec(spec); spec.loader.exec_module(inv)
    rows = []
    inv.walk(open(binpath, 'rb').read(), '', rows)
    os.makedirs(outdir, exist_ok=True)
    ok = bad = 0
    for p, k, size, b in rows:
        if k != 'TIM':
            continue
        name = p.strip('/').replace('/', '_')
        try:
            imgs = tim_to_images(b)
            for j, img in enumerate(imgs):
                img.save(os.path.join(outdir, f'{name}' + (f'_pal{j}' if len(imgs) > 1 else '') + '.png'))
            ok += 1
        except Exception as e:
            bad += 1
    print(f'{ok} TIMs converted, {bad} failed, into {outdir}')


if __name__ == '__main__':
    if len(sys.argv) == 4 and sys.argv[1] == '--dump':
        dump(sys.argv[2], sys.argv[3])
    elif len(sys.argv) == 3:
        imgs = tim_to_images(open(sys.argv[1], 'rb').read())
        imgs[0].save(sys.argv[2])
        print('saved', sys.argv[2], f'({len(imgs)} palette(s); first one saved)')
    else:
        print(__doc__)
