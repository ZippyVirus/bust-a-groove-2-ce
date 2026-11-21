"""Find every title-strip TIM (byte-level scan) and look for tables in main.bin that reference them."""
import struct
import sys
from pathlib import Path

sys.path.insert(0, r'C:/workspace/candidate-build-20261112/notes/song_title_20261112')
sys.path.insert(0, r'C:/workspace/candidate-build-20261112/tools')
import arcade_tims as A

ROOT = Path(r'C:/Bust a Groove 2 CE')
banked = b''.join((A.ROMS / f'mtr-bam-a{i:02d}.u{22 + i}').read_bytes() for i in range(1, 11))
main = (ROOT / 'notes/arcade_debug_20261028/main.bin').read_bytes()      # 0x80010000..
ram = (ROOT / 'notes/arcade_debug_20261028/ram.bin').read_bytes()

lo, hi = 0x751000, 0x75C000
at = lo
tims = []
while at < hi:
    r = A.tim_at(banked, at) if banked[at:at + 4] == b'\x10\0\0\0' and at % 2 == 0 else None
    if r and r[1]['pos'][1] in range(380, 420):
        tims.append((at, r[0], r[1])); at += r[0]
    else:
        at += 1
for off, size, t in tims:
    h, w = t['px'].shape
    print(f'{off:07X} size {size:5d} {w}x{h} pos {t["pos"]} clut {t["cpos"]}')
offs = [o for o, _, _ in tims]
# what precedes the first strip / follows: an archive header?
print('before first:', banked[offs[0] - 0x80:offs[0]].hex(' ', 4))
# words in RAM equal to offset variants
for name, blob, base in (('main', main, 0x80010000), ('ram', ram, 0x80000000)):
    for o in range(0, len(blob) - 3, 4):
        v = struct.unpack_from('<I', blob, o)[0]
        for off in offs[:6]:
            for cand in (off, off & 0x3FFFFF, off - 0x400000, off + 0x1F000000, (off & 0x3FFFFF) + 0x1F000000,
                         (off & 0x3FFFFF) + 0x1F400000, (off & 0x7FFFFF) | 0xBF000000):
                if v == cand and v > 0x1000:
                    print(name, f'{base + o:08X}: {v:08X} (strip {off:07X})')
if len(sys.argv) > 1:
    from PIL import Image, ImageDraw
    imgs = []
    for off, size, t in tims:
        im = A.render(t, 0).convert('RGBA')
        bg = Image.new('RGBA', im.size, (40, 40, 40, 255)); bg.alpha_composite(im)
        imgs.append((off, t['pos'], bg))
    W = max(im.size[0] for _, _, im in imgs) * 2 + 130
    H = sum(im.size[1] * 2 + 6 for _, _, im in imgs)
    sheet = Image.new('RGB', (W, H), (0, 0, 0)); d = ImageDraw.Draw(sheet); y = 0
    for off, pos, im in imgs:
        im2 = im.resize((im.size[0] * 2, im.size[1] * 2), Image.NEAREST)
        d.text((2, y + 4), f'{off:07X} x{pos[0]}', fill=(255, 255, 0))
        sheet.paste(im2.convert('RGB'), (126, y)); y += im2.size[1] + 6
    sheet.save(sys.argv[1])
