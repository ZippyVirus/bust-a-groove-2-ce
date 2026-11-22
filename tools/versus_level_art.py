"""VERSUS CPU art (NEW CE, 2026-11-22, user): the CPU LEVEL box's title, its 10..90 digits and the CPU cursor tag.

User request: "When the cursor is a cpu, the cursor text should say "CPU" in the same Tengoku mix font, size, and color.
After choosing a cpus difficulty (Easy, Normal, or Mix), another box appears (in the same style) titled "CPU LEVEL"
(ensure the sizing works). By default, the cursor is selected on 30. But the options range from 10-90."

Everything is drawn here in the select UI sheet's own pixel styles and palettes (BUST2.BIN entry 13, decompressed):
  - child 10, the command box (112x56 4bpp, VRAM 608,336, CLUTs 512,487..489: one row per mode; SelectUiSprites[9]).
    Its header lettering ("COMMAND", 6 rows: index 15 ink, 4 its light edge, on the teal 2) gives the style of the
    CPU LEVEL title; its words (EASY/NORMAL/MIX, 10 rows: 9 outline, 10 edge, 11 fill for NORMAL, which CLUT row 0
    shows yellow on red and row 1 grey) give the style of the digits. The box itself is the command box drawn with
    BLANK_CLUT: row 0 with the words' and the header ink's entries turned into the interior's and the header's colour,
    so the frame, header band and translucent interior stay the retail pixels.
  - child 7, the cursor sheet (60x24 4bpp, VRAM 534,376, CLUT 528,485; SelectUiSprites[6]): the 20x8 1P / 2P tags at
    u 40, v 0 / 8. Each side's CPU tag is its own tag's box with CPU in its letters' inks (1P: 1 white, 8 shade on the
    pink 2; 2P: 1 white, 6 shade on the blue 3), so the grey the VERSUS code gives a CPU side's tag palette entries
    (select_soundtrack/versus_players.c) applies to it unchanged; copies of the retail tags put them back.
The pieces travel in the SOUNDTRACK art child (tools/select_soundtrack.py art_layout) to VRAM that the VERSUS select
leaves empty (notes/versus_cpu_20261120/runtime/vram_vs.py, both the choosing state and the stage select: x 752..895,
y 0..119 empty) and the SOUNDTRACK screen too (notes/soundtrack_menu_20261118/runtime/vram_map.txt: x 816..895, y
0..68; it holds texels at 768..815, so page 12 was left on 2026-11-22): page 13 (832, 0).

    python tools/versus_level_art.py      # writes notes/versus_cpu_20261120/art/preview.png
"""
import struct
import sys
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

PAGE_X, PAGE_Y = 832, 0                 # VRAM words: 4-bit texture page 13 of the upper half (tpage 13)
TPAGE = PAGE_X // 64 | PAGE_Y // 256 << 4
TITLE_V, DIGITS_V = 0, 8                # rows inside the page (u 0 for each)
TAG_V = {'cpu1': 20, '1p': 28, 'cpu2': 36, '2p': 44}   # the tags, 5 words x 8 rows each at u 0
BLANK_CLUT_XY = (PAGE_X, 56)            # 16 entries; CLUT id = y << 6 | x >> 4
TAG_RECT = (544, 376, 5, 8)             # the 1P tag in VRAM (sheet x 534 + u 40 / 4, y 376); the 2P tag 8 rows lower
# The portrait emblems (entry 13 child 2, VRAM 534,320: 1p rows 320..347, 2p 348..375; 2026-11-22, user: "the 2p should
# say CPU on its cursor on its portrait"): each side's "Cpu" version and a copy of its own, 24 words x 28 rows each, in
# x 832..879, y 64..119 (free on all three screens checked: notes/versus_cpu_20261120/runtime/vram_vs_*.txt).
EMBLEM_XY = {'cpu1': (832, 64), '1p': (856, 64), 'cpu2': (832, 92), '2p': (856, 92)}
EMBLEM_RECT = (534, 320, 24, 28)        # the 1p emblem; the 2p emblem 28 rows lower
EMBLEM_C_X = 21                         # the C's left column (both sides: one lettering since 2026-11-22)
EMBLEM_P_DX = -5                        # the 2p's p moved left (2026-11-22, user: "The p and u needs to move to the
                                        # left, and the u needs to be a couple of pixels to the right")
EMBLEM_U_XY = (63, 5)                   # (67, 3) until 2026-11-22 (user: "The p and u need to be way closer, and the u needs
                                        # to be slightly lower"): its yellow 2 columns from the p's, its bottom on the p's bowl
DIGIT_W = 12                            # digit cell (outline included), 10 rows
TITLE_ROWS = 6

# "CPU LEVEL" in the COMMAND header's lettering: C from the retail art (columns 9..18), the rest drawn to match its
# weight (four-pixel stems, two- or three-pixel bowls, light edge '+').
TITLE_GLYPHS = {
    'C': ['  +#####++',
          ' ####++###',
          '+##+      ',
          '+##+      ',
          ' ####++###',
          '  +#####++'],
    'P': ['########+',
          '####   ##',
          '####   ##',
          '#######+ ',
          '####     ',
          '####     '],
    'U': ['####   ###',
          '####   ###',
          '####   ###',
          '####   ###',
          '+###++###+',
          ' +######+ '],
    'L': ['####    ',
          '####    ',
          '####    ',
          '####    ',
          '####    ',
          '########'],
    'E': ['#########',
          '####     ',
          '#######  ',
          '####     ',
          '####     ',
          '#########'],
    'V': ['####    ###',
          '####    ###',
          '+###   ###+',
          ' +###+###+ ',
          '  +#####+  ',
          '   +###+   '],
}
TITLE_GAP, TITLE_SPACE = 2, 5

# Digit cores (10x8, four-pixel stems) for the 10..90 values; outline and edge are added as the NORMAL word has them.
DIGIT_CORES = {
    '0': ['.########.', '####..####', '####..####', '####..####', '####..####', '####..####', '####..####', '.########.'],
    '1': ['..#####...', '.######...', '...####...', '...####...', '...####...', '...####...', '...####...', '...####...'],
    '2': ['.########.', '####..####', '......####', '...######.', '.######...', '####......', '####......', '##########'],
    '3': ['#########.', '......####', '......####', '..#######.', '......####', '......####', '......####', '#########.'],
    '4': ['####..####', '####..####', '####..####', '##########', '......####', '......####', '......####', '......####'],
    '5': ['##########', '####......', '####......', '#########.', '......####', '......####', '####..####', '.########.'],
    '6': ['.########.', '####......', '####......', '#########.', '####..####', '####..####', '####..####', '.########.'],
    '7': ['##########', '......####', '......####', '.....####.', '....####..', '....####..', '....####..', '....####..'],
    '8': ['.########.', '####..####', '####..####', '.########.', '####..####', '####..####', '####..####', '.########.'],
    '9': ['.########.', '####..####', '####..####', '####..####', '.#########', '......####', '......####', '.########.'],
}

# The CPU tag's letters in the 1P / 2P tags' lettering (five rows, '#' white = 1, '+' light shade = 6), on the 2P tag's
# own box (rows 8..15 of the sheet's tag column); 16 columns between the box's two-pixel left edge and its right edge.
CPU_LETTERS = ['+###  ####+ ## ##',
               '###   ### # ## ##',
               '##    ####+ ## ##',
               '###   ###   ## ##',
               '+###  ###   +###+']


def sheet(child):
    """(indices HxW, CLUT rows) of entry 13's 4-bit child."""
    from bpe import decompress
    from bust2inv import table
    data = (ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
    off, size = table(data)[13]
    pack = decompress(data[off:off + size])
    off, size = table(pack)[child]
    t = pack[off:off + size]
    s, _, _, cw, ch = struct.unpack_from('<I4H', t, 8)
    clut = np.frombuffer(t[20:8 + s], '<u2').reshape(ch, cw).copy()
    p = 8 + s
    _, _, _, w, h = struct.unpack_from('<I4H', t, p)
    raw = np.frombuffer(t[p + 12:p + 12 + w * 2 * h], np.uint8).reshape(h, w * 2)
    px = np.empty((h, w * 4), np.uint8)
    px[:, ::2], px[:, 1::2] = raw & 15, raw >> 4
    return px, clut


def title():
    """'CPU LEVEL', TITLE_ROWS x width: 15 ink, 4 edge, 0 clear (the blanked header's teal shows)."""
    cols = []
    for k, ch in enumerate('CPU LEVEL'):
        if ch == ' ':
            cols.append(np.zeros((TITLE_ROWS, TITLE_SPACE), np.uint8))
            continue
        g = np.array([[{'#': 15, '+': 4, ' ': 0}[c] for c in row] for row in TITLE_GLYPHS[ch]], np.uint8)
        if cols and 'CPU LEVEL'[k - 1] != ' ':
            cols.append(np.zeros((TITLE_ROWS, TITLE_GAP), np.uint8))
        cols.append(g)
    return np.concatenate(cols, axis=1)


def digit(core):
    """One 12x10 digit: 9 outline, 10 edge (a stroke's left column), 11 fill, 0 clear."""
    fill = np.zeros((10, DIGIT_W), bool)
    fill[1:9, 1:DIGIT_W - 1] = np.array([[c == '#' for c in row] for row in core])
    grow = np.zeros_like(fill)
    for dy in (-1, 0, 1):
        for dx in (-1, 0, 1):
            grow |= np.roll(np.roll(fill, dy, 0), dx, 1)
    out = np.where(grow & ~fill, 9, 0).astype(np.uint8)
    side = fill & ~np.roll(fill, 1, 1)                # the stroke's left column: NORMAL's red edge
    out[fill] = 11
    out[side] = 10
    return out


def values():
    """The levels 10, 20 .. 90 side by side, 2 * DIGIT_W columns each (216: one quad draws a value)."""
    zero = digit(DIGIT_CORES['0'])
    return np.concatenate([np.concatenate([digit(DIGIT_CORES[str(d)]), zero], axis=1) for d in range(1, 10)], axis=1)


def tags():
    """{'cpu1', '1p', 'cpu2', '2p'}: 20x8 indices, each side's CPU letters on a blank copy of its retail tag."""
    px, _ = sheet(7)
    out = {}
    for side, (fill, shade) in enumerate(((2, 8), (3, 6))):
        own = px[8 * side:8 * side + 8, 40:60].copy()
        cpu = own.copy()
        inner = cpu[1:6, 2:18]
        inner[np.isin(inner, (1, shade))] = fill  # the box fill under the old letters
        for r, row in enumerate(CPU_LETTERS):
            for c, ch in enumerate(row[:16]):
                if ch != ' ':
                    inner[r, c] = {'#': 1, '+': shade}[ch]
        out[f'cpu{side + 1}'], out[f'{side + 1}p'] = cpu, own
    return out


EMBLEM_YELLOW = (10, 11, 12, 13)         # the emblems' letter fill (CLUT 512,481 row 0)
EMBLEM_INK = (15, 2, 14, 7)               # their outline inks (the streaks' edges use them too)
EMBLEM_UNDER_P = ((17, 23), (52, 62))     # rows, columns right of the p's stem below its bowl (closed in black)
# Until 2026-11-22 the old letters' removal also took the streak's grey and edge near them (user: "ensure the grey by
# the C is not broken in game"): emblems() keeps ink within 2 of the streak's colours.


def _dilate(m, r):
    out = m.copy()
    for dy in range(-r, r + 1):
        for dx in range(-r, r + 1):
            out |= np.roll(np.roll(m, dy, 0), dx, 1)
    return out


def _component(m, seed):
    """The 4-connected part of mask m that holds seed (row, col)."""
    out = np.zeros_like(m)
    todo = [seed]
    while todo:
        r, c = todo.pop()
        if 0 <= r < m.shape[0] and 0 <= c < m.shape[1] and m[r, c] and not out[r, c]:
            out[r, c] = True
            todo += [(r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)]
    return out


def emblem_word():
    """"Cpu", 28x96 (0 = clear), the same for both sides (2026-11-22, user: "The p on the player 1 cursor appears
    differently, and the positioning of the letters is completely different between the first and second players cpu
    cursor"): the Tengoku Mix C at (EMBLEM_C_X, 1), the retail 2p emblem's p in its own place (its yellow as one
    connected shape and the outline within 2 of it, none of the 2), the Tengoku Mix u at EMBLEM_U_XY."""
    import cpu_emblem_art
    px, _ = sheet(2)
    g = cpu_emblem_art.glyphs()
    two = px[28:56]
    p = _component(np.isin(two, EMBLEM_YELLOW), (9, 60))
    p |= _dilate(p, 2) & np.isin(two, EMBLEM_INK)
    two = np.roll(two, EMBLEM_P_DX, 1)            # the p in its place in the word (its mask is clear of the edges)
    p = np.roll(p, EMBLEM_P_DX, 1)
    word = np.zeros((28, 96), np.uint8)
    p_yellow = p & np.isin(two, EMBLEM_YELLOW)
    for ch, (x, y) in (('C', (EMBLEM_C_X, 1)), ('u', EMBLEM_U_XY)):
        h, w = g[ch].shape
        m = np.zeros((28, 96), bool)
        m[y:y + h, x:x + w] = g[ch] != 0
        if ch == 'u':
            m &= ~p_yellow                         # the u over the p's outline, never over its yellow
        word[m] = np.pad(g[ch], ((y, 28 - y - h), (x, 96 - x - w)))[m]
        if ch == 'u':                              # and a 1-pixel black line wherever its yellow meets the p's
            touch = m & np.isin(word, EMBLEM_YELLOW) & _dilate(p_yellow, 1)
            word[touch] = 15
        if ch == 'C':
            word[p] = two[p]                       # the p over the C's outline
    return word


def emblems():
    """{'cpu1', '1p', 'cpu2', '2p'}: 28x96 indices. "Cpu" on each side's streak: the retail emblem with its letters
    taken out (their yellow and the outline ink within 6 of it: the 1p's outline reaches that far), emblem_word() put in,
    and where the old letters were the new outline 2 wider (no notches where the old outlines had merged); pixels of the
    old letters farther out are left clear (the user saw the 2's leftover pixels between C and p)."""
    px, _ = sheet(2)
    word = emblem_word()
    m = word != 0
    out = {}
    for side in (0, 1):
        own = px[28 * side:28 * side + 28].copy()
        e = own.copy()
        y = np.isin(e, EMBLEM_YELLOW)
        # the old letters: their yellow and their outline ink (within 9: the 1's flag is that wide), except ink within 2 of
        # the streak's own colours (red / blue: neither yellow nor ink), which is the streak's edge and grey shading
        colour = ~np.isin(e, EMBLEM_YELLOW + EMBLEM_INK + (0,))
        gone = y | (_dilate(y, 9) & np.isin(e, EMBLEM_INK) & ~_dilate(colour, 2))
        e[gone] = 0
        e[m] = word[m]
        # where the old letters were, a gap between new letters (lettering within 3 on both sides, across or down) is black,
        # as the retail joins; nothing more, so the silhouette is the same on both sides
        near = lambda axis, k: np.roll(m, k, axis)
        lr = np.zeros_like(m); rl = np.zeros_like(m); ud = np.zeros_like(m); du = np.zeros_like(m)
        for k in (1, 2, 3):
            lr |= near(1, k); rl |= near(1, -k); ud |= near(0, k); du |= near(0, -k)
        e[gone & ~m & ((lr & rl) | (ud & du))] = 15
        # under the p (2026-11-22, user: "ensure the stroke is connected under the p"): the clear notch between the p's
        # stem and the streak / u below its bowl is black, so the outline runs on under the bowl on both sides
        (r0, r1), (c0, c1) = EMBLEM_UNDER_P
        nz = e != 0
        lft = np.zeros_like(nz); rgt = np.zeros_like(nz)
        for k in range(1, 6):
            lft |= np.roll(nz, k, 1); rgt |= np.roll(nz, -k, 1)
        box = np.zeros_like(nz); box[r0:r1, c0:c1] = True
        e[box & ~nz & lft & rgt] = 15
        # a hole of 1-2 pixels in a row where an old letter's outline met the streak's edge gets its retail ink back
        # (2026-11-22, user: "There's some pixel bothering under the left cursor C": P1 had a lone black pixel there)
        nz = e != 0
        lft = np.roll(nz, 1, 1) | np.roll(nz, 2, 1)
        rgt = np.roll(nz, -1, 1) | np.roll(nz, -2, 1)
        hole = gone & ~nz & lft & rgt
        e[hole] = own[hole]
        out[f'cpu{side + 1}'], out[f'{side + 1}p'] = e, own
    return out


def blank_clut():
    """The command box's CLUT row 0 with the words (6..14) as the interior (1) and the header ink (4, 15) as the teal
    (2): the box frame, header band and interior alone."""
    _, clut = sheet(10)
    row = clut[0].copy()
    row[6:15] = row[1]
    row[4] = row[15] = row[2]
    return row


def pack4(px):
    px = np.pad(px.astype(np.uint16), ((0, 0), (0, -px.shape[1] & 3)))
    return (px[:, 0::4] | px[:, 1::4] << 4 | px[:, 2::4] << 8 | px[:, 3::4] << 12).astype('<u2')


def uploads():
    """[(VRAM rect, bytes)] for the SOUNDTRACK art child (VERSUS select)."""
    t, d = title(), values()
    tag = tags()
    out = []
    for v, px in [(TITLE_V, t), (DIGITS_V, d)] + [(TAG_V[k], tag[k]) for k in TAG_V]:
        words = pack4(px)
        out.append(((PAGE_X, PAGE_Y + v, words.shape[1], words.shape[0]), words.tobytes()))
    for k, px in emblems().items():
        words = pack4(px)
        out.append(((*EMBLEM_XY[k], words.shape[1], words.shape[0]), words.tobytes()))
    out.append(((*BLANK_CLUT_XY, 16, 1), blank_clut().astype('<u2').tobytes()))   # last (tests rely on it)
    return out


def header():
    """C defines for select_soundtrack.c (soundtrack_data.h)."""
    t = title()
    return '\n'.join([
        f'/* GENERATED by tools/versus_level_art.py: the VERSUS CPU art in VRAM page ({PAGE_X}, {PAGE_Y}). */',
        f'#define VS_ART_TPAGE      {TPAGE}',
        f'#define VS_TITLE_V        {TITLE_V}',
        f'#define VS_TITLE_W        {t.shape[1]}',
        f'#define VS_TITLE_H        {TITLE_ROWS}',
        f'#define VS_DIGITS_V       {DIGITS_V}',
        f'#define VS_VALUE_W        {2 * DIGIT_W}             /* "10" at u 0, "20" at u {2 * DIGIT_W} .. "90" */',
        f'#define VS_BLANK_CLUT     {BLANK_CLUT_XY[1] << 6 | BLANK_CLUT_XY[0] >> 4}',
        f'#define VS_TAG_SRC        0x{PAGE_Y + TAG_V["cpu1"]:04X}{PAGE_X:04X}u   /* GP0 80 source (y << 16 | x): '
        f'P1\'s CPU tag; + 0x80000 its own, + 0x100000 P2\'s CPU tag, + 0x180000 its own */',
        f'#define VS_TAG_DST        0x{TAG_RECT[1]:04X}{TAG_RECT[0]:04X}u   /* the 1P tag; + 0x80000 the 2P tag */',
        f'#define VS_TAG_SIZE       0x{TAG_RECT[3]:04X}{TAG_RECT[2]:04X}u',
        f'#define VS_EMBLEM_CPU1    0x{EMBLEM_XY["cpu1"][1]:04X}{EMBLEM_XY["cpu1"][0]:04X}u   /* GP0 80 sources (y << 16 | x) */',
        f'#define VS_EMBLEM_1P      0x{EMBLEM_XY["1p"][1]:04X}{EMBLEM_XY["1p"][0]:04X}u',
        f'#define VS_EMBLEM_CPU2    0x{EMBLEM_XY["cpu2"][1]:04X}{EMBLEM_XY["cpu2"][0]:04X}u',
        f'#define VS_EMBLEM_2P      0x{EMBLEM_XY["2p"][1]:04X}{EMBLEM_XY["2p"][0]:04X}u',
        f'#define VS_EMBLEM_DST     0x{EMBLEM_RECT[1]:04X}{EMBLEM_RECT[0]:04X}u   /* the 1p emblem; + 0x1C0000 the 2p */',
        f'#define VS_EMBLEM_SIZE    0x{EMBLEM_RECT[3]:04X}{EMBLEM_RECT[2]:04X}u', ''])


def preview(path):
    """The pieces next to the retail art they follow, at 4x."""
    from PIL import Image
    box, clut = sheet(10)
    cur, cclut = sheet(7)

    def rgba(px, row):
        c = row.astype(np.uint32)
        pal = np.stack([(c & 31) << 3, (c >> 5 & 31) << 3, (c >> 10 & 31) << 3, np.where(c == 0, 0, 255)], 1)
        return pal[px].astype(np.uint8)
    blank = rgba(box, blank_clut())
    t = title()
    x0 = (112 - t.shape[1]) // 2
    over = blank.copy()
    tr = rgba(t, clut[0])
    m = t != 0
    over[3:3 + TITLE_ROWS, x0:x0 + t.shape[1]][m] = tr[m]
    d = values()
    for r, (val, row) in enumerate(((20, 1), (30, 0), (40, 1))):
        y = 14 + 14 * r
        g = d[:, (val // 10 - 1) * 2 * DIGIT_W:(val // 10) * 2 * DIGIT_W]
        gr = rgba(g, clut[row])
        gm = g != 0
        x = 56 - DIGIT_W
        over[y:y + 10, x:x + 2 * DIGIT_W][gm] = gr[gm]
    t4 = tags()
    gap = np.zeros((8, 4, 4), np.uint8)
    tag = np.concatenate([rgba(t4['1p'], cclut[0]), gap, rgba(t4['cpu1'], cclut[0]), gap,
                          rgba(t4['2p'], cclut[0]), gap, rgba(t4['cpu2'], cclut[0])], 1)
    canvas = np.zeros((56 + 8 + 8, 112 * 2 + 8, 4), np.uint8)
    canvas[:56, :112] = rgba(box, clut[0])
    canvas[:56, 120:232] = over
    canvas[64:72, :tag.shape[1]] = tag
    Image.fromarray(canvas, 'RGBA').resize((canvas.shape[1] * 4, canvas.shape[0] * 4), Image.NEAREST).save(path)


if __name__ == '__main__':
    out = ROOT / 'notes/versus_cpu_20261120/art'
    out.mkdir(parents=True, exist_ok=True)
    preview(out / 'preview.png')
    print(f'title {title().shape}, values {values().shape}, uploads {[r for r, _ in uploads()]}')
