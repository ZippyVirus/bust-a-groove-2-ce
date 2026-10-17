import struct, sys, os, importlib.util
_ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))   # project folder
TOOLS = os.path.join(_ROOT, 'tools')
def mod(n):
    s = importlib.util.spec_from_file_location(n, os.path.join(TOOLS, n + '.py')); m = importlib.util.module_from_spec(s); s.loader.exec_module(m); return m
tim2png = mod('tim2png'); bpe = mod('bpe')
BIN = open(os.path.join(_ROOT, 'extracted', 'USA', 'BUST2.BIN'), 'rb').read()
EXE = open(os.path.join(_ROOT, 'extracted', 'USA', 'SLUS_011.59'), 'rb').read()
def toc(b):
    n = struct.unpack_from('<I', b, 4)[0]
    return [struct.unpack_from('<II', b, 8 + 8*i) for i in range(n)]
TOC = toc(BIN)
def entry(i):
    o, s = TOC[i]; return BIN[o:o+s]
def unbpe(b):
    if b[:4] == b'BPE_': return bpe.decompress(b)
    return b
def children(b):
    b = unbpe(b)
    if b[:4] in (b'DFS_', b'DF2_'):
        return [b[o:o+s] for o, s in toc(b)]
    return None
def kind(b):
    if b[:4] in (b'DFS_', b'DBI_', b'BPE_', b'SEDT', b'pBAV'): return b[:4].decode()
    if struct.unpack_from('<I', b, 0)[0] == 0x10: return 'TIM'
    return 'raw:' + b[:8].hex()
def timinfo(b):
    fl = struct.unpack_from('<I', b, 4)[0]; pos = 8; clut = None
    if fl & 8:
        ln, cx, cy, cw, ch = struct.unpack_from('<I4H', b, pos); clut = (cx, cy, cw, ch); pos += ln
    if pos + 12 > len(b): return dict(bpp=fl & 3, clut=clut, img=None)
    ln, x, y, w, h = struct.unpack_from('<I4H', b, pos)
    return dict(bpp=fl & 3, clut=clut, img=(x, y, w, h), pw=w*[4,2,1,1][fl&3]//(1 if (fl&3)!=3 else 1), ph=h)
def exe_word(addr): return struct.unpack_from('<I', EXE, addr - 0x80010000 + 0x800)[0]
def exe_bytes(addr, n): o = addr - 0x80010000 + 0x800; return EXE[o:o+n]
import numpy as np
def tim_idx(b):
    fl = struct.unpack_from('<I', b, 4)[0]; pos = 8; pal=None
    if fl & 8:
        ln, cx, cy, cw, ch = struct.unpack_from('<I4H', b, pos)
        pal = np.frombuffer(b[pos+12:pos+12+cw*ch*2], '<u2').reshape(ch, cw); pos += ln
    ln, x, y, w, h = struct.unpack_from('<I4H', b, pos)
    px = np.frombuffer(b[pos+12:pos+12+w*h*2], np.uint8).reshape(h, w*2)
    if fl & 3 == 0:
        out = np.zeros((h, w*4), np.uint8); out[:, 0::2] = px & 15; out[:, 1::2] = px >> 4; return out, pal
    return px.copy(), pal
