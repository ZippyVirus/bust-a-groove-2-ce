"""Parentheses for the Options font (font 1) in verified blank resident font texels. NEW CE asset step (2026-11-07).

TWEAKS > SOUNDTRACK shows "KELLY (1G)" (Kelly (BAG1)'s song row, tools/options_menus/soundtrack_ports.c). Font 1
(glyph table Main Executable 800522BC: u, v, width per character from 0x20, height 10) has no '(' or ')' (and no
lowercase, so the row is lettered in capitals like every other Options row). Two 7x10 glyphs drawn in font 1's own
style (outline index 7, fill ramp 9..F, as its 'C') go into the resident 4bpp font sheet (BUST2 row 0, loaded once at
boot and never reloaded) at (144,160) and (152,160), right of the CSS caption's colon/slash cell (select_caption.py):
blank in the font, used by no font record, below every gameplay scratch upload (rows 0..100) and outside every other
TIM upload on the disc (tools/test_kelly1_port.py, the caption test's scan). Their glyph-table entries are guarded
Studio data edits (tools/kelly1_studio.py). Original glyphs, CLUT and header stay exact.
"""
import struct
import numpy as np

OPEN_U, CLOSE_U, GLYPH_V, WIDTH, HEIGHT, CELL = 144, 152, 160, 7, 10, 8
TABLE = 0x800522BC                      # font 1 glyph table: 4-byte header, then (u, v, width) from 0x20
OPEN = (
    '   777 ',
    '  7BF7 ',
    ' 7BF97 ',
    '7AFF7  ',
    '7EFF7  ',
    '7EFF7  ',
    '7AFF7  ',
    ' 7BF97 ',
    '  7BF7 ',
    '   777 ',
)


def glyphs():
    """(open, close) as HEIGHT x WIDTH arrays of 4-bit indices; close is open mirrored."""
    a = np.array([[int(c, 16) if c != ' ' else 0 for c in row] for row in OPEN], dtype=np.uint8)
    assert a.shape == (HEIGHT, WIDTH)
    return a, a[:, ::-1].copy()


def entries():
    """{table address: (u, v, width)} for '(' and ')'."""
    return {TABLE + 4 + 3 * (ord('(') - 0x20): (OPEN_U, GLYPH_V, WIDTH),
            TABLE + 4 + 3 * (ord(')') - 0x20): (CLOSE_U, GLYPH_V, WIDTH)}


def install(archive):
    from build_frida_model import kids
    from bag2font import read_tim
    parts = kids(archive); tim = bytearray(kids(parts[0])[0]); sheet = read_tim(tim)[0].copy()
    cell = sheet[GLYPH_V:GLYPH_V + HEIGHT, OPEN_U:OPEN_U + 2 * CELL]
    if sheet.shape != (240, 256) or CLOSE_U != OPEN_U + CELL or CLOSE_U + WIDTH > 255 or cell.any():
        raise ValueError('Options parentheses would overwrite existing font texels')
    for u, a in zip((OPEN_U, CLOSE_U), glyphs()):
        sheet[GLYPH_V:GLYPH_V + HEIGHT, u:u + WIDTH] = a
    pixel = 8 + struct.unpack_from('<I', tim, 8)[0] + 12
    tim[pixel:] = bytes((sheet[:, ::2] | (sheet[:, 1::2] << 4)).flatten())
    out = bytearray(archive)
    row = struct.unpack_from('<I', archive, 8)[0]
    child = struct.unpack_from('<I', parts[0], 8)[0]
    out[row + child:row + child + len(tim)] = tim
    return bytes(out)
