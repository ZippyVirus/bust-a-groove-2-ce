"""SHOW STEALER! art: the user-approved texture from the Lettering Studio export (NEW CE 2026-11-26).

Input: tools/assets/combat/show_stealer_studio.tim (BAG2 Lettering Studio, its own encoder; settings beside it:
preset select-double, Tengoku Mix, outline 5, 180 x 48, 4 bpp, no CLUT; sha256 f55ab6ae...). Its indices: 0 clear,
1..6 outline, 7..14 inner edge, 15 letter.

User choices (2026-11-25 / 26): palette "A" (blue outline, red edge, white letters) "without the red edges" (A1: the
edge entries white), the outline as it is ("normal A1"; thicker variants measured against COOL / CHILLIN' / FREEZE and
not chosen), and "smooth out the harsh pixel edges inside the outlines" with the blend version ("Bottom looks best"):

- the letter mask (indices 7..15) is enlarged 8x, blurred (Gaussian, sigma 0.6 art pixels), thresholded at 1/2 and
  averaged back: a coverage per texel. Only outline/letter texels change; clear texels and the outer silhouette stay.
- coverage < 1/18 -> outline (index 5), > 17/18 -> letter (15), else entries 7..14: an 8-step blue -> white ramp.

Output: tools/assets/combat/show_stealer.tim, the same 180 x 48 image with a CLUT block (the palette below), which
tools/show_stealer.py places on the combo-word sheet. Previews: show_stealer_smooth.png.

    python notes/combat_rebalance_20261117/art/show_stealer_smooth.py
"""
import struct
from pathlib import Path

from PIL import Image, ImageDraw, ImageFilter

ROOT = Path(__file__).resolve().parents[3]
SRC = ROOT / 'tools/assets/combat/show_stealer_studio.tim'
OUT = ROOT / 'tools/assets/combat/show_stealer.tim'
SIGMA, UP = 0.6, 8
BLUE, WHITE = 26883, 32767                       # palette A: outline 1..6, letter 15 (BGR555)

tim = SRC.read_bytes()
assert struct.unpack_from('<II', tim) == (0x10, 0), 'expected the no-CLUT Lettering Studio export'
blen, vx, vy, ww, h = struct.unpack_from('<I4H', tim, 8)
pix = tim[20:8 + blen]
W = ww * 4
idx = [[(pix[r * ww * 2 + c // 2] >> (4 * (c & 1))) & 15 for c in range(W)] for r in range(h)]


def mix(a, b, t):
    ch = lambda w, s: (w >> s) & 31
    return sum(round(ch(a, s) + (ch(b, s) - ch(a, s)) * t) << s for s in (0, 5, 10))


PALETTE = [0] + [BLUE] * 6 + [mix(BLUE, WHITE, (i + 1) / 9) for i in range(8)] + [WHITE]

letter = Image.new('L', (W, h))
letter.putdata([255 if k >= 7 else 0 for row in idx for k in row])
hi = letter.resize((W * UP, h * UP), Image.NEAREST).filter(ImageFilter.GaussianBlur(SIGMA * UP))
hi = hi.point(lambda v: 255 if v >= 128 else 0)
cov = hi.resize((W, h), Image.BOX).load()
out = [[0] * W for _ in range(h)]
for r in range(h):
    for c in range(W):
        if idx[r][c]:
            t = cov[c, r] / 255
            out[r][c] = 5 if t < 1 / 18 else 15 if t > 17 / 18 else 7 + min(7, int((t - 1 / 18) * 9))

clut = struct.pack('<I4H', 12 + 32, 0, 0, 16, 1) + struct.pack('<16H', *PALETTE)
body = bytes(out[r][c] | out[r][c + 1] << 4 for r in range(h) for c in range(0, W, 2))
OUT.write_bytes(struct.pack('<II', 0x10, 8) + clut + struct.pack('<I4H', 12 + len(body), vx, vy, ww, h) + body)


def rgb(w):
    return ((w & 31) * 255 // 31, (w >> 5 & 31) * 255 // 31, (w >> 10 & 31) * 255 // 31)


S = 4
sheet = Image.new('RGB', (2 * (W * S + 20) + 20, h * S + 40), (32, 32, 32))
for j, bg in enumerate(((208, 208, 208), (64, 44, 32))):
    im = Image.new('RGB', (W, h), bg)
    for r in range(h):
        for c in range(W):
            if out[r][c]:
                im.putpixel((c, r), rgb(PALETTE[out[r][c]]))
    sheet.paste(im.resize((W * S, h * S), Image.NEAREST), (20 + j * (W * S + 20), 20))
sheet.save(Path(__file__).with_name('show_stealer_smooth.png'))
print('wrote', OUT)
