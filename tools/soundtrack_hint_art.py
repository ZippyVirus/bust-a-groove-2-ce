"""The SOUNDTRACK list's controller hint art, lettered from the Options screen's own hint sprites (NEW CE 2026-11-18).

Options draws its prompts from BUST2.BIN entry 11: child 2 (20x42 icon sheet: Cross, Circle, Triangle, 14 rows each, one
CLUT row per icon), child 3 (OK), child 4 (CANCEL), child 11 (EXIT), 8-row words on one CLUT. The SOUNDTRACK list shows
"Square PLAY", or "Square STOP" while the focused song plays, at the variant hint's place (user, 2026-11-18: Square alone
plays and stops; the Triangle icon is still built here but no longer uploaded). PLAY and STOP use the Options letters where
they exist (L, A from CANCEL; T from EXIT; O from OK) and P, Y, S drawn in the same strokes and shade ramp; the Square
icon is the Cross icon's disc with a square drawn in the Cross glyph's shades.

2026-11-19 (user: the VERSUS stage select opens a stage's songs with Select; the game has no Select button graphic, so
one is made): 'sel', the Select button as a slim capsule (the DualShock's) in the icon sheet's disc grey with its rim
shade, on the Square icon's palette; 'tracks', TRACKS in the Options letters (T from EXIT, A and C from CANCEL, K from
OK; R drawn as P with a leg, S drawn). Until round 8 (2026-11-19, user: "TRACKS" instead) it said SONGS (N from CANCEL,
a G drawn from the C).

    python tools/soundtrack_hint_art.py      writes a 4x preview PNG to BAG2_build/generated/select_soundtrack/
"""
from pathlib import Path
import sys

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))


def _kids():
    import bag2font as B
    return B.children(B.children((ROOT / 'extracted/USA/BUST2.BIN').read_bytes())[11])


def _tim(i):
    import bag2font as B
    import struct
    k = _kids()[i]
    px, pal = B.read_tim(k)[:2]
    n = struct.unpack_from('<I', k, 8)[0]
    clut_words = list(struct.unpack_from(f'<{(n - 12) // 2}H', k, 20))      # every CLUT row of the TIM, raw
    return np.asarray(px, np.uint8), clut_words


def _letters(word):
    """Split an 8-row word into glyphs at blank columns."""
    cols = word.any(axis=0)
    out, start = [], None
    for x, on in enumerate(list(cols) + [False]):
        if on and start is None:
            start = x
        elif not on and start is not None:
            out.append(word[:, start:x]); start = None
    return out


def _glyph(rows):
    m = {' ': 0, '8': 8, 'A': 10, 'B': 11, 'C': 12, 'F': 15}
    w = max(map(len, rows))
    return np.array([[m[c] for c in r.ljust(w)] for r in rows], np.uint8)


# Drawn in the Options letters' strokes: stems "FC", curves ramping 8-A-C-F like their O / C / E.
P = _glyph(['FCCCCCCA8 ', 'FC     8CF', 'FC       F', 'FC     8CF', 'FCCCCCCA8 ', 'FC        ', 'FC        ', 'FC        '])
Y = _glyph(['FA       AF', '8FA     AF8', ' 8FA   AF8 ', '  8FCCCF8  ', '    CF     ', '    CF     ', '    CF     ', '    CF     '])
S = _glyph(['  8CFCCCCA8', ' CF8       ', ' CF8       ', '  8ACCCCA8 ', '        8FC', '        8FC', 'A8      8FC', ' 8ACCCCCF8 '])
R = _glyph(['FCCCCCCA8 ', 'FC     8CF', 'FC       F', 'FC     8CF', 'FCCCCCCA8 ', 'FC   AF8  ', 'FC    8FA ', 'FC      FC'])   # P + a leg


def art():
    """{'tri', 'sq': (14x20 indices, CLUT row words), 'play', 'stop': (8xW indices, CLUT row words)}."""
    icons, iclut = _tim(2)
    ok, _ = _tim(3)
    cancel, _ = _tim(4)
    exit_, wclut = _tim(11)
    o, k = _letters(ok)[:2]
    c, a, n, c2, e, l = _letters(cancel)[:6]
    e2, x, i, t = _letters(exit_)[:4]

    def word(glyphs, gap=2):
        h = 8
        w = sum(g.shape[1] for g in glyphs) + gap * (len(glyphs) - 1)
        out, at = np.zeros((h, w), np.uint8), 0
        for g in glyphs:
            out[:, at:at + g.shape[1]] = g; at += g.shape[1] + gap
        return out

    cross, tri = icons[0:14].copy(), icons[28:42].copy()
    sq = cross.copy()
    disc = sq[2, 10]                                         # the disc colour behind the glyph
    glyph_idx = set(np.unique(cross[3:11, 3:17])) - {disc, 0, sq[0, 5], sq[0, 6]}
    for yy in range(2, 12):
        for xx in range(3, 17):
            if sq[yy, xx] in glyph_idx:
                sq[yy, xx] = disc                            # clear the cross
    circle = icons[14:28]                                    # the Circle glyph's shades, drawn as a square of the
    bright, mid = int(circle[7, 3]), int(circle[5, 2])         # Triangle's size with its 2-pixel stroke (E, D)
    for yy in range(3, 11):                                  # 14 x 8 texels: square on screen (select pixels are about
        for xx in range(3, 17):                              # twice as tall as wide), bigger than the first 10 x 8 (user)
            if yy in (3, 10) or xx in (3, 4, 15, 16):
                sq[yy, xx] = bright if yy in (3, 10) or xx in (3, 16) else mid
    rows = [iclut[r * 16:(r + 1) * 16] for r in range(3)]
    sel = np.zeros_like(sq)                                  # the Select button: a capsule 16 x 6 in the 20 x 14 cell
    rim, fill = int(cross[4, 0]), int(sq[2, 10])             # the disc's rim shade (its left edge) and its grey
    for yy in range(4, 10):
        for xx in range(2, 18):
            end = yy in (4, 9)
            if end and xx in (2, 17):
                continue                                     # rounded ends
            sel[yy, xx] = rim if end or xx in (2, 17) else fill
    return dict(tri=(tri, rows[2]), sq=(sq, rows[1]), play=(word([P, l, a, Y]), wclut[:16]),
                stop=(word([S, t, o, P]), wclut[:16]), sel=(sel, rows[1]), tracks=(word([t, R, a, c, k, S]), wclut[:16]))


if __name__ == '__main__':
    from PIL import Image
    import tim2png
    a = art()
    pieces = []
    for key in ('tri', 'play', 'sq', 'stop', 'sel', 'tracks'):
        idx, clut = a[key]
        rgba = np.zeros(idx.shape + (4,), np.uint8)
        for v in range(16):
            r, g, b, al = tim2png.c16(int(clut[v]))
            rgba[idx == v] = (r, g, b, 255 if v else 0)
        pieces.append(Image.fromarray(rgba, 'RGBA'))
    W = sum(p.width for p in pieces) + 6 * (len(pieces) - 1); H = 14
    sheet = Image.new('RGBA', (W, H), (60, 35, 102, 255)); xx = 0
    for p in pieces:
        sheet.alpha_composite(p, (xx, (H - p.height) // 2)); xx += p.width + 6
    out = ROOT / 'BAG2_build/generated/select_soundtrack/hint_preview.png'
    out.parent.mkdir(parents=True, exist_ok=True)
    sheet.resize((W * 6, H * 6), Image.NEAREST).save(out)
    print(out, {k: v[0].shape for k, v in a.items()})
