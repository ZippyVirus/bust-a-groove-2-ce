"""Title 1 PLAYER mode box art (NEW CE, 2026-11-27): the character-select COMMAND box (EASY / NORMAL / MIX),
re-laid out for the ONE PLAYER modes. Read-only with respect to the game files.

Sources (both retail, read from extracted/USA/BUST2.BIN):
- frame: BUST2 entry 13 child 10 (SelectUiSprites[9], 112 x 56 4bpp, three CLUT rows), the COMMAND box. Its
  frame, header band and translucent body are cut into a nine-slice and stretched to the new width/height.
- rows: the resident stats font (BUST2 entry 0, font 1, 10 rows; glyph table "SF" in SLUS at file 0x42ABC). The
  COMMAND box's EASY/NORMAL/MIX were rendered from this font (same shapes, checked texel by texel).
- header: the COMMAND box's own 6-row header letters; letters it lacks are drawn in the same strokes (HEADER_NEW).

Layout of the 8bpp texture: index 0 clear, 1 body (semi-transparent, retail d294), 2 frame cyan, 3 header
outline, 4 header fill, then three indices per row (outline, edge, fill). CLUT row k highlights row k in that
row's own colours (as the COMMAND box: Easy green, Normal yellow, Mix blue) and greys the others.

    python tools/title_mode_box.py preview OUT_DIR [--header MODE]     writes preview PNGs
"""
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from bpe import decompress            # noqa: E402
from bust2inv import table            # noqa: E402

RETAIL = Path(r'C:/Bust a Groove 2 CE/extracted/USA/BUST2.BIN')
RETAIL_EXE = Path(r'C:/Bust a Groove 2 CE/extracted/USA/SLUS_011.59')
FONT_TABLES = (0x428D8, 0x42ABC, 0x42CA0)   # file offsets of fonts 0..2's "SF" tables in SLUS_011.59
FONT = 1

# The modes, top to bottom. `colours` = (outline, edge, fill) when selected, 15-bit BGR, from the COMMAND box.
YELLOW = (0x0CD2, 0x1537, 0x279D)     # NORMAL
GREEN = (0x1562, 0x1E02, 0x1F49)      # EASY
BLUE = (0x4D23, 0x71C4, 0x7F0A)       # MIX
GREY = (0x3DEF, 0x4E73, 0x6F7B)       # unselected rows (all three COMMAND rows share it)
ROWS = [('FIRST GROOVE', GREEN), ('SECOND GROOVE', YELLOW), ('TENGOKU MIX', BLUE)]
HEADER = 'MODE'
ROW_TOP = 14                                  # COMMAND: text rows at y 14, 28, 42; 4 rows below the last
SPACE = 6
# Per font: (visible text rows, row pitch, clear columns either side of the widest row, index -> role).
# Font 1 = the stats font (the COMMAND box's own); font 2 = the HUD name font, narrower (user 2026-11-27:
# "the box should be slightly smaller, and drawn to the right of 1 player game").
LAYOUTS = {1: (10, 14, 14, lambda i: 1 if i <= 8 else 2 if i <= 12 else 3),
           2: (9, 12, 10, lambda i: {13: 1, 14: 2, 15: 3}.get(i, 1))}

BODY, FRAME, HDR_OUT, HDR_FILL, ROW0 = 1, 2, 3, 4, 5
RETAIL_BODY, RETAIL_FRAME = 0xD294, 0x66C7


def child(d, i):
    o, s = table(d)[i]
    return d[o:o + s]


def load_tim(t):
    flags = struct.unpack_from('<I', t, 4)[0]
    size, _, _, cw, ch = struct.unpack_from('<I4H', t, 8)
    cluts = [[struct.unpack_from('<H', t, 20 + (r * cw + i) * 2)[0] for i in range(cw)] for r in range(ch)]
    pos = 8 + size
    psize, _, _, pw, ph = struct.unpack_from('<I4H', t, pos)
    assert flags & 3 == 0
    idx = []
    for b in t[pos + 12:pos + psize]:
        idx += [b & 15, b >> 4]
    w = pw * 4
    return cluts, [idx[y * w:(y + 1) * w] for y in range(ph)], w, ph


def command_box():
    data = RETAIL.read_bytes()
    return load_tim(child(decompress(child(data, 13)), 10))


def font1(font=None):
    font = FONT if font is None else font
    exe = RETAIL_EXE.read_bytes()
    at = FONT_TABLES[font]
    assert exe[at:at + 2] == b'SF'
    glyphs = {chr(32 + i): struct.unpack_from('3B', exe, at + 4 + i * 3) for i in range(96)}
    cl, rows, w, h = load_tim(child(child(RETAIL.read_bytes(), 0), 0))
    return glyphs, rows, exe[at + 2]


def word_bitmap(text, glyphs, sheet, rows_h, role):
    """A word as rows of roles: 0 clear, 1 outline, 2 edge, 3 fill (font 1: ramp 7 / 9..12 / 13..15)."""
    out = [[] for _ in range(rows_h)]
    for ch in text:
        if ch == ' ':
            for r in out:
                r += [0] * SPACE
            continue
        u, v, w = glyphs[ch]
        assert u != 0xFF, ch
        for y in range(rows_h):
            for x in range(w):
                i = sheet[v + y][u + x]
                out[y].append(0 if i == 0 else role(i))
    return out


def header_retail():
    """The COMMAND header letters cut from the retail box (rows 3..8, indices 4 outline / 15 fill), split at
    empty columns: {'C','O','M','A','N','D'} -> rows of 'F'/'4'/'.' (M appears twice; the first is kept)."""
    _, src, sw, _ = command_box()
    cols = [''.join('F' if src[y][x] == 15 else '4' if src[y][x] == 4 else '.' for y in range(3, 9))
            for x in range(sw)]
    letters, cur = [], []
    for c in cols:
        if c.strip('.'):
            cur.append(c)
        elif cur:
            letters.append(cur)
            cur = []
    assert len(letters) == 7, len(letters)
    out = {}
    for ch, cs in zip('COMMAND', letters):
        out.setdefault(ch, [''.join(c[y] for c in cs) for y in range(6)])
    return out
# NEW CE strokes in the same weights (4-wide left stems, 3-wide others), for letters the COMMAND header lacks.
HEADER_NEW = {
    'E': ['FFFFFFFF4', 'FFFF.....', 'FFFFFFF4.', 'FFFF.....', 'FFFF.....', 'FFFFFFFF4'],
    'P': ['FFFFFFFF4', 'FFFF..4FF', 'FFFF...FF', 'FFFFFFFF4', 'FFFF.....', 'FFFF.....'],
    'L': ['FFFF....', 'FFFF....', 'FFFF....', 'FFFF....', 'FFFF....', 'FFFFFFF4'],
    'Y': ['FFF...FFF', '4FF4.4FF4', '.4FFFFF4.', '..4FFF4..', '...FFF...', '...FFF...'],
    'R': ['FFFFFFFF4', 'FFFF...FF', 'FFFF..4FF', 'FFFFFFF4.', 'FFFF.4FF.', 'FFFF..4FF'],
    '1': ['4FFF', 'FFFF', '.FFF', '.FFF', '.FFF', '.FFF'],
    'G': ['.4FFFFF44', 'FFFF44FFF', '4FF4.....', '4FF4.4FFF', 'FFFF44FFF', '.4FFFFF4F'],
}


def header_bitmap(text):
    retail = header_retail()
    rows = [''] * 6
    for n, ch in enumerate(text):
        if ch == ' ':
            rows = [r + '...' for r in rows]
            continue
        g = retail.get(ch) or HEADER_NEW[ch]
        w = max(len(r) for r in g)
        rows = [r + ('..' if n else '') + g[y].ljust(w, '.') for y, r in enumerate(rows)]
    return rows


def frame_texture(width, height, rows_count):
    """Nine-slice the retail COMMAND frame (text removed) to width x height. Returns index rows (0/1/2)."""
    _, src, sw, sh = command_box()
    clean = [[2 if i in (2, 4, 15) and y < 11 else BODY if i not in (0, 2) else i for i in row]
             for y, row in enumerate(src)]
    # columns: 0..15 left, 16 repeated, sw-16.. right; rows: 0..13 top, 14..51 body (repeat 26), 52.. bottom
    def col(x):
        return x if x < 16 else (sw - (width - x)) if x >= width - 16 else 16
    def row(y):
        return y if y < 14 else (sh - (height - y)) if y >= height - 4 else 26
    return [[clean[row(y)][col(x)] for x in range(width)] for y in range(height)]


def build(rows=ROWS, header=HEADER, font=FONT):
    text_h, pitch, margin, role = LAYOUTS[font]
    glyphs, sheet, _ = font1(font)
    words = [word_bitmap(t, glyphs, sheet, text_h, role) for t, _ in rows]
    width = max(len(w[0]) for w in words) + 2 * margin
    width += width & 1
    height = ROW_TOP + pitch * (len(rows) - 1) + text_h + 4   # COMMAND: 14 + 2 * 14 + 10 + 4 = 56
    tex = frame_texture(width, height, len(rows))
    hdr = header_bitmap(header)
    hx = (width - len(hdr[0])) // 2
    for y, line in enumerate(hdr):
        for x, c in enumerate(line):
            if c != '.':
                tex[3 + y][hx + x] = HDR_FILL if c == 'F' else HDR_OUT
    for k, w in enumerate(words):
        x0, y0 = (width - len(w[0])) // 2, ROW_TOP + pitch * k
        for y in range(text_h):
            for x, role in enumerate(w[y]):
                if role:
                    tex[y0 + y][x0 + x] = ROW0 + 3 * k + role - 1
    cluts = []
    _, _, _, _ = command_box()
    retail = command_box()[0][0]
    for sel in range(len(rows)):
        c = [0] * 256
        c[BODY], c[FRAME], c[HDR_OUT], c[HDR_FILL] = RETAIL_BODY, RETAIL_FRAME, retail[4], retail[15]
        for k, (_, colours) in enumerate(rows):
            for j in range(3):
                c[ROW0 + 3 * k + j] = (colours if k == sel else GREY)[j]
        cluts.append(c)
    return tex, cluts, width, height


def rgba(v, under=None):
    if v == 0:
        return None
    r, g, b = (v & 31) << 3, (v >> 5 & 31) << 3, (v >> 10 & 31) << 3
    if v & 0x8000 and under is not None:      # semi-transparent texel, tpage | 0x40: blend mode 2 (B - F)
        return tuple(max(0, u - f) for u, f in zip(under, (r, g, b)))
    return (r, g, b)


def preview(out, header=HEADER, font=FONT):
    from PIL import Image
    out = Path(out)
    out.mkdir(parents=True, exist_ok=True)
    tex, cluts, w, h = build(header=header, font=font)
    bg = (40, 40, 60)
    k = 4
    sheet = Image.new('RGB', ((w + 8) * len(cluts) * k, (h + 8) * k), bg)
    for n, c in enumerate(cluts):
        img = Image.new('RGB', (w, h), bg)
        for y in range(h):
            for x in range(w):
                col = rgba(c[tex[y][x]], bg)
                if col:
                    img.putpixel((x, y), col)
        sheet.paste(img.resize((w * k, h * k), Image.NEAREST), (n * (w + 8) * k + 4 * k, 4 * k))
    sheet.save(out / f'mode_box_{header.replace(" ", "_")}_font{font}_x4.png')
    cl, src, sw, sh = command_box()
    ref = Image.new('RGB', ((sw + 8) * 3 * k, (sh + 8) * k), bg)
    for n in range(3):
        img = Image.new('RGB', (sw, sh), bg)
        for y in range(sh):
            for x in range(sw):
                col = rgba(cl[n][src[y][x]], bg)
                if col:
                    img.putpixel((x, y), col)
        ref.paste(img.resize((sw * k, sh * k), Image.NEAREST), (n * (sw + 8) * k + 4 * k, 4 * k))
    ref.save(out / 'command_box_retail_x4.png')
    (out / 'mode_box.json').write_text(json.dumps(dict(width=w, height=h, header=header, rows=[r for r, _ in ROWS])))
    return tex, cluts, w, h


def composite(title_png, out_png, x, y, sel=0, header=HEADER, grow=256, font=FONT):
    """Box over a DuckStation title capture (game 512 x 240 shown at 163..1122 x 297..1016)."""
    from PIL import Image
    tex, cluts, w, h = build(header=header, font=font)
    shot = Image.open(title_png).convert('RGB')
    sx, sy = 959 / 512, 719 / 240
    px = shot.load()
    hh = h * grow // 256
    top = y + h // 2 - hh // 2
    for oy in range(int(hh * sy)):
        ty = min(h - 1, int(oy / sy * 256 / max(grow, 1)))
        for ox in range(int(w * sx)):
            tx = min(w - 1, int(ox / sx))
            X, Y = 163 + int(x * sx) + ox, 297 + int(top * sy) + oy
            col = rgba(cluts[sel][tex[ty][tx]], px[X, Y])
            if col:
                px[X, Y] = col
    shot.save(out_png)


# ---- Game assets (approved 2026-11-27: font 2, header MODE, description variant C) --------------------------------
# Free VRAM during the title (checked against title entry 14, the resident font/UI banks 0, 7, 8 and the CE logo):
# x 640..767, y 256..495 = texture pages 10 and 11 (4bpp: 256 texels each). Box on page 10 at the top; the three
# descriptions below it, 448 texels wide, so each is drawn as two sprites (page 10 u 0..255, page 11 u 0..191).
BUILD_FONT = 2
BOX_X, BOX_Y = 358, 99                       # screen position of the open box (user: "a couple of pixels to the right")
BOX_VRAM = (640, 256)
BOX_CLUT = (752, 256)                        # one CLUT row per highlighted row
DESC_VRAM = (640, 308)
DESC_CLUT = (752, 260)
DESC_W, DESC_ROW_H = 448, 48                 # each description block: up to 3 lines x 16 rows
DESC_BOX = (32, 160, 448, 50)                # the ending-style text box on screen (variant C)
DESC_TEXT_X = 12                             # text inset inside the box
DESCRIPTIONS = [
    "The first game, remixed: eight random 1st Groove rivals, Capoeira on stage 4 and Robo-Z waiting at the end.",
    "Bust A Groove 2 as it shipped: the original rivals, branching routes and endings.",
    "Anything goes! Rivals are drawn at random from your CHARACTER POOL, different every run.",
]
ASSET_DIR = ROOT / 'tools/assets/title'
HEADER_OUT = ROOT / 'decomp/options/readable/title_mode_assets.h'


def tim4(pixels, w, h, vram, clut_rows, clut_xy):
    """4bpp TIM: pixels = rows of indices 0..15, width w padded to a multiple of 4; clut_rows = lists of 16 colours."""
    pw = (w + 3) // 4
    data = bytearray()
    for y in range(h):
        row = list(pixels[y]) + [0] * (pw * 4 - len(pixels[y]))
        for x in range(0, pw * 4, 2):
            data.append(row[x] | row[x + 1] << 4)
    clut = b''.join(struct.pack('<16H', *r) for r in clut_rows)
    return (struct.pack('<II', 0x10, 0x08) +
            struct.pack('<I4H', 12 + len(clut), clut_xy[0], clut_xy[1], 16, len(clut_rows)) + clut +
            struct.pack('<I4H', 12 + len(data), vram[0], vram[1], pw, h) + bytes(data))


def description_pixels():
    """The three descriptions in the CE ending font, as 4bpp coverage indices (0 clear .. 15 white)."""
    import numpy as np
    import ending_subtitles as es
    font = es.Font()
    rows = np.zeros((DESC_ROW_H * len(DESCRIPTIONS), DESC_W), np.uint8)
    blocks = []
    for k, text in enumerate(DESCRIPTIONS):
        lines = es.wrap(font, text, DESC_BOX[2] - 2 * DESC_TEXT_X)
        cov = es.block(font, lines)
        assert cov.shape[0] <= DESC_ROW_H and cov.shape[1] <= DESC_W, (text, cov.shape)
        idx = np.clip(np.rint(cov * 15), 0, 15).astype(np.uint8)
        rows[k * DESC_ROW_H:k * DESC_ROW_H + idx.shape[0], :idx.shape[1]] = idx
        blocks.append(dict(lines=lines, width=int(idx.shape[1]), height=int(idx.shape[0])))
    return rows, blocks


def desc_clut():
    """Index 0 clear; 1..15 a grey ramp to white (opaque: drawn over the darkened box, as the ending text is)."""
    out = [0]
    for i in range(1, 16):
        g = max(1, round(i * 31 / 15))
        out.append(g | g << 5 | g << 10)
    return out


def assets():
    """Write tools/assets/title/mode_box.tim, mode_desc.tim and the C header of their draw constants."""
    tex, cluts, w, h = build(font=BUILD_FONT)
    assert max(max(r) for r in tex) < 16, 'the box needs 8bpp for a fourth row'
    box = tim4(tex, w, h, BOX_VRAM, [c[:16] for c in cluts], BOX_CLUT)
    desc, blocks = description_pixels()
    dtim = tim4(desc.tolist(), DESC_W, desc.shape[0], DESC_VRAM, [desc_clut()], DESC_CLUT)
    assert BOX_VRAM[1] + h <= DESC_VRAM[1] and DESC_VRAM[1] + desc.shape[0] <= 496
    assert BOX_CLUT[0] >= DESC_VRAM[0] + DESC_W // 4 and DESC_CLUT[1] < DESC_VRAM[1]
    ASSET_DIR.mkdir(parents=True, exist_ok=True)
    (ASSET_DIR / 'mode_box.tim').write_bytes(box)
    (ASSET_DIR / 'mode_desc.tim').write_bytes(dtim)

    def tpage(x, y):           # 4bpp (tp 0), page base x / 64, y / 256
        return (x // 64) | ((y // 256) << 4)

    def clut_id(x, y):
        return (x >> 4) | (y << 6)

    lines = ['/* GENERATED by tools/title_mode_box.py assets (NEW CE, 2026-11-27): the title MODE box and its',
             ' * descriptions. Do not edit; change the generator and rerun it. */',
             '#ifndef TITLE_MODE_ASSETS_H', '#define TITLE_MODE_ASSETS_H',
             f'#define MODE_ROWS          {len(ROWS)}',
             f'#define MODE_BOX_X         {BOX_X}',
             f'#define MODE_BOX_Y         {BOX_Y}',
             f'#define MODE_BOX_W         {w}',
             f'#define MODE_BOX_H         {h}',
             f'#define MODE_BOX_U         {(BOX_VRAM[0] % 64) * 4}',
             f'#define MODE_BOX_V         {BOX_VRAM[1] % 256}',
             f'#define MODE_BOX_TPAGE     0x{tpage(*BOX_VRAM):04X}',
             f'#define MODE_BOX_CLUT      0x{clut_id(*BOX_CLUT):04X}  /* + row << 6 highlights row `row` */',
             f'#define DESC_BOX_X         {DESC_BOX[0]}',
             f'#define DESC_BOX_Y         {DESC_BOX[1]}',
             f'#define DESC_BOX_W         {DESC_BOX[2]}',
             f'#define DESC_BOX_H         {DESC_BOX[3]}',
             f'#define DESC_TEXT_X        {DESC_BOX[0] + DESC_TEXT_X}',
             f'#define DESC_ROW_H         {DESC_ROW_H}',
             f'#define DESC_V             {DESC_VRAM[1] % 256}  /* + mode * DESC_ROW_H */',
             f'#define DESC_TPAGE_LEFT    0x{tpage(DESC_VRAM[0], DESC_VRAM[1]):04X}',
             f'#define DESC_TPAGE_RIGHT   0x{tpage(DESC_VRAM[0] + 64, DESC_VRAM[1]):04X}',
             f'#define DESC_CLUT          0x{clut_id(*DESC_CLUT):04X}',
             '/* Per description (m = mode row): the right sprite\'s width (the left one is DESC_LEFT_W), the drawn',
             ' * height and the text block\'s top inside the box. Ternaries, not a table: in-place C has no .rodata. */']
    for b in blocks:
        lines.append(f'/*   {b["width"]} wide: {" / ".join(b["lines"])} */')

    def pick(values):
        expr = str(values[-1])
        for i in range(len(values) - 2, -1, -1):
            expr = f'(m) == {i} ? {values[i]} : {expr}'
        return f'({expr})'
    right = [max(0, b['width'] - 256) for b in blocks]
    height = [b['height'] for b in blocks]
    top = [max(0, (DESC_BOX[3] - b['height']) // 2 - 1) for b in blocks]
    lines += [f'#define DESC_RIGHT_W(m)    {pick(right)}',
              f'#define DESC_H(m)          {pick(height)}',
              f'#define DESC_TOP(m)        {pick(top)}',
              '#define DESC_LEFT_W        256',
              '#endif', '']
    HEADER_OUT.write_text('\n'.join(lines), encoding='utf-8', newline='\n')
    print('wrote', ASSET_DIR / 'mode_box.tim', len(box), ASSET_DIR / 'mode_desc.tim', len(dtim), HEADER_OUT)
    return box, dtim


def append_children(entries):
    """Build step (tools/build_title_logo.py): title entry 14 gets the two TIMs as children 7 and 8 (after the six
    the title's TimTable uploads; Title_Init uploads these two itself)."""
    assert len(entries) == 7, 'title entry 14 layout changed'
    return entries + [(ASSET_DIR / 'mode_box.tim').read_bytes(), (ASSET_DIR / 'mode_desc.tim').read_bytes()]


if __name__ == '__main__':
    if sys.argv[1] == 'preview':
        hdr = sys.argv[sys.argv.index('--header') + 1] if '--header' in sys.argv else HEADER
        preview(sys.argv[2], hdr)
    elif sys.argv[1] == 'assets':
        assets()
