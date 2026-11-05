"""CSS punctuation in verified blank font texels; original glyphs and CLUT stay exact."""
import struct
import numpy as np

# Two 8x10 glyphs at (0,0) and (8,0) in the resident 4bpp font sheet.
# Native stats-lettering outline is index7; bright interior is index15.
COLON_U, SLASH_U, GLYPH_V, WIDTH, HEIGHT = 0, 8, 0, 8, 10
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
    if sheet.shape != (240,256) or sheet[:HEIGHT,:WIDTH*2].any():
        raise ValueError('CSS punctuation would overwrite existing font texels')
    for u,a in zip((COLON_U,SLASH_U),glyphs()):sheet[:HEIGHT,u:u+WIDTH]=a
    pixel=8+struct.unpack_from('<I',tim,8)[0]+12
    tim[pixel:]=bytes((sheet[:,::2]|(sheet[:,1::2]<<4)).flatten())
    out=bytearray(archive)
    row=struct.unpack_from('<I',archive,8)[0]
    child=struct.unpack_from('<I',parts[0],8)[0]
    out[row+child:row+child+len(tim)]=tim
    return bytes(out)
