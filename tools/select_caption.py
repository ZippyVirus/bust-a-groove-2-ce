"""CSS punctuation in verified blank font texels; original glyphs and CLUT stay exact."""
import struct
import numpy as np

# Two 8x10 glyphs at (128,160) and (136,160) in the resident 4bpp font sheet
# (VRAM words 928..931, rows 160..169). The sheet loads once at boot and is never
# reloaded. Gameplay archive rows 8 and 246 reuse its top-left as scratch: TIMs
# at VRAM (896,0,60,72), (912,72,46,32), (896,0,27,64) and (923,0,11,33). The
# first placement (0,0)/(8,0) was inside them, so one match erased both glyphs
# (2026-11-05). A quad's right UV edge is u+width and must fit in 8 bits, so the
# blank u 240..255 column cannot hold two 8-wide glyphs (the slash's edge 256
# wrapped to 0). This cell is blank in the font, used by no font record, below
# every gameplay scratch upload (runtime: gameplay wrote rows 0..100 only) and
# outside every other TIM upload on the disc (test_select_caption.py).
# Native stats-lettering outline is index7; bright interior is index15.
COLON_U, SLASH_U, GLYPH_V, WIDTH, HEIGHT = 128, 136, 160, 8, 10
INK = (
    (0,0,0x18,0x18,0,0,0x18,0x18,0,0),
    (0,0x06,0x0c,0x0c,0x18,0x18,0x30,0x30,0x60,0),
)


def glyphs():
    result=[]
    for rows in INK:
        ink=np.array([[(row >> (7-x)) & 1 for x in range(WIDTH)] for row in rows],dtype=bool)
        a=np.zeros((HEIGHT,WIDTH),dtype=np.uint8)
        for y,x in zip(*np.nonzero(ink)):
            a[max(0,y-1):min(HEIGHT,y+2),max(0,x-1):min(WIDTH,x+2)]=7
        a[ink]=15
        result.append(a)
    return result


def install(archive):
    from build_frida_model import kids
    from bag2font import read_tim
    parts=kids(archive);tim=bytearray(kids(parts[0])[0]);sheet=read_tim(tim)[0].copy()
    cell=sheet[GLYPH_V:GLYPH_V+HEIGHT,COLON_U:COLON_U+WIDTH*2]
    if sheet.shape != (240,256) or SLASH_U != COLON_U+WIDTH or SLASH_U+WIDTH > 255 or cell.any():
        raise ValueError('CSS punctuation would overwrite existing font texels')
    for u,a in zip((COLON_U,SLASH_U),glyphs()):sheet[GLYPH_V:GLYPH_V+HEIGHT,u:u+WIDTH]=a
    pixel=8+struct.unpack_from('<I',tim,8)[0]+12
    tim[pixel:]=bytes((sheet[:,::2]|(sheet[:,1::2]<<4)).flatten())
    out=bytearray(archive)
    row=struct.unpack_from('<I',archive,8)[0]
    child=struct.unpack_from('<I',parts[0],8)[0]
    out[row+child:row+child+len(tim)]=tim
    return bytes(out)
