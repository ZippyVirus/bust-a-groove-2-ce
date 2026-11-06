"""Render the hand-effect billboard sprite region (frame hook, hand codes 0x514-0x517) from the
model TIM (PLAYER1E DFS child 4), assuming the texture record's CLUT is the TIM's CLUT row 0 (Likely).
B-Dog: u 0, v 0x6D, 64x47, CLUT row +5; Hamm: u 0xD8, v 0xE0, 40x32, CLUT row +9.
Writes notes/bdog_port/effect_*.png (x4). Read-only on extracted/."""
import sys, struct
sys.path.insert(0, 'tools')
from build_frida_model import kids
from PIL import Image
def tim(t):
    fl = struct.unpack_from('<I', t, 4)[0]; p = 8
    sz, cx, cy, cw, ch = struct.unpack_from('<I4H', t, p); clut = t[p+12:p+sz]; p += sz
    sz, x, y, w, h = struct.unpack_from('<I4H', t, p)
    return clut, cw, t[p+12:p+sz], w * 4, h
def c15(v):
    if v == 0: return (0, 0, 0, 0)
    return ((v & 31) * 255 // 31, (v >> 5 & 31) * 255 // 31, (v >> 10 & 31) * 255 // 31, 255)
def render(name, u, v, w, h, row, out):
    t = kids(open(f'extracted/BAG1_USA/PLAYER1E/{name}.DFS', 'rb').read())[4]
    clut, cw, px, W, H = tim(t)
    pal = [c15(struct.unpack_from('<H', clut, (row * cw + i) * 2)[0]) for i in range(16)]
    im = Image.new('RGBA', (w, h))
    for yy in range(h):
        for xx in range(w):
            X, Y = u + xx, v + yy
            b = px[Y * (W // 2) + X // 2]
            im.putpixel((xx, yy), pal[(b >> 4) if X & 1 else (b & 15)])
    im.resize((w * 4, h * 4), Image.NEAREST).save(out)
    full = Image.new('RGBA', (W, H))
    for yy in range(H):
        for xx in range(W):
            b = px[yy * (W // 2) + xx // 2]
            full.putpixel((xx, yy), pal[(b >> 4) if xx & 1 else (b & 15)])
    full.resize((W * 2, H * 2), Image.NEAREST).save(out.replace('.png', '_page.png'))
render('P_SHOPA1', 0, 0x6D, 0x40, 0x2F, 5, 'notes/bdog_port/effect_bdog.png')
render('P_HAM_A1', 0xD8, 0xE0, 0x28, 0x20, 9, 'notes/bdog_port/effect_hamm.png')
