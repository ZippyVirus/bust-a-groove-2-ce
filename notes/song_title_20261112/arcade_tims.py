"""Scan the arcade bam2 ROMs (read-only) for TIM images and dump the ones the
JPN console BUST2.BIN does not contain. Research helper for the song-title HUD.

Usage: python arcade_tims.py <out_dir>
"""
import hashlib, struct, sys
from pathlib import Path
import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
MAIN = Path('C:/Bust a Groove 2 CE')
sys.path.insert(0, str(ROOT / 'tools'))
import bpe

ROMS = MAIN / 'roms/Windy Fairy - BAM2 MAME/roms/bam2'


def c16(c):
    r, g, b = c & 31, (c >> 5) & 31, (c >> 10) & 31
    a = 0 if c == 0 else 255
    return (r * 255 // 31, g * 255 // 31, b * 255 // 31, a)


def tim_at(data, at):
    """Return (size, dict) for a plausible TIM at `at`, else None."""
    if data[at:at + 4] != b'\x10\0\0\0' or at + 20 > len(data):
        return None
    flags = struct.unpack_from('<I', data, at + 4)[0]
    if flags not in (0, 1, 2, 8, 9):
        return None
    p = at + 8; cluts = None; cpos = None
    if flags & 8:
        size, cx, cy, cw, ch = struct.unpack_from('<I4H', data, p)
        if size != 12 + cw * ch * 2 or cw not in (16, 256) or not 1 <= ch <= 256 or cx >= 1024 or cy >= 512:
            return None
        cluts = np.frombuffer(data[p + 12:p + size], '<u2').reshape(ch, cw); cpos = (cx, cy)
        p += size
    if p + 12 > len(data):
        return None
    size, x, y, w, h = struct.unpack_from('<I4H', data, p)
    if size != 12 + w * h * 2 or not 1 <= w <= 1024 or not 1 <= h <= 512 or x >= 1024 or y >= 512:
        return None
    if p + size > len(data):
        return None
    raw = np.frombuffer(data[p + 12:p + size], np.uint8).reshape(h, w * 2)
    bpp = (4, 8, 16)[flags & 3]
    if bpp == 4:
        px = np.empty((h, w * 4), np.uint8); px[:, ::2], px[:, 1::2] = raw & 15, raw >> 4
    elif bpp == 8:
        px = raw
    else:
        px = raw.view('<u2')
    return p + size - at, dict(bpp=bpp, cluts=cluts, cpos=cpos, pos=(x, y), px=px)


def render(t, row=0):
    px = t['px']
    if t['bpp'] == 16:
        lut = None
        out = np.array([c16(int(c)) for c in px.flatten()], np.uint8).reshape(px.shape + (4,))
        return Image.fromarray(out)
    if t['cluts'] is None:
        n = 16 if t['bpp'] == 4 else 256
        pal = np.array([(i * 255 // (n - 1),) * 3 + (255,) for i in range(n)], np.uint8)
    else:
        pal = np.array([c16(int(c)) for c in t['cluts'][row]], np.uint8)
    return Image.fromarray(pal[px])


def scan(data, label, found, depth=0):
    at = 0
    while True:
        at = data.find(b'\x10\0\0\0', at)
        if at < 0:
            break
        r = tim_at(data, at) if at % 4 == 0 else None
        if r:
            size, t = r
            found.append((label, at, hashlib.sha1(data[at:at + size]).hexdigest(), t))
            at += size
        else:
            at += 1
    if depth < 2:
        at = 0
        while True:
            at = data.find(b'BPE_', at)
            if at < 0:
                break
            try:
                inner = bpe.decompress(data[at:])
                scan(inner, f'{label}+{at:X}/bpe', found, depth + 1)
            except Exception:
                pass
            at += 4


def main(out):
    out = Path(out); out.mkdir(parents=True, exist_ok=True)
    banked = b''.join((ROMS / f'mtr-bam-a{i:02d}.u{22 + i}').read_bytes() for i in range(1, 11))
    arcade = []
    scan(banked, 'banked', arcade)
    for name in ('u19', 'u20'):
        scan((ROMS / name).read_bytes(), name, arcade)
    console = []
    scan((MAIN / 'extracted/JPN/BUST2.BIN').read_bytes(), 'jpn', console)
    known = {h for _, _, h, _ in console}
    print('arcade TIMs', len(arcade), 'console TIMs', len(console))
    seen = set(); lines = []
    for label, at, h, t in arcade:
        if h in known or h in seen:
            continue
        seen.add(h)
        rows = 1 if t['cluts'] is None else len(t['cluts'])
        name = f"{label.replace('/', '_').replace('+', '_')}_{at:07X}"
        lines.append(f"{name} bpp={t['bpp']} size={t['px'].shape[1]}x{t['px'].shape[0]} pos={t['pos']} clut={t['cpos']} rows={rows}")
        for row in range(min(rows, 16)):
            render(t, row).save(out / f'{name}_r{row}.png')
    (out / 'index.txt').write_text('\n'.join(lines) + '\n')
    print('arcade-only unique TIMs', len(lines))


if __name__ == '__main__':
    main(sys.argv[1])
