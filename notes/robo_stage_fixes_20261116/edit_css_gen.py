import sys
sys.path.insert(0, __file__.rsplit('\\', 1)[0] if '\\' in __file__ else __file__.rsplit('/', 1)[0])
from edit_util import sub

G = 'tools/select_variants.py'
sub(G, '''FIRST_GROOVE_PIXELS = 0x800D9100   # 1st Groove texels (1056 B) in the gap after the Heat portrait (ends 800D90A0)
''', '''FIRST_GROOVE_PIXELS = 0x800D9100   # 1st Groove texels (1056 B) in the gap after the Heat portrait (ends 800D90A0)
NAME_IMAGE_PIXELS = 0x800D9520     # name image texels (164x28 4bpp, 2296 B) after the 1st Groove texels (NEW CE 2026-11-16)
''')
sub(G, 'FLAG_FIRST_GROOVE, FLAG_TEMP, FLAG_SWAP_RB = 1, 2, 4\n',
    'FLAG_FIRST_GROOVE, FLAG_TEMP, FLAG_SWAP_RB = 1, 2, 4\n'
    'FLAG_NAME_IMAGE = 8                # select_variants.h VARIANT_NAME_IMAGE (NEW CE 2026-11-16)\n'
    'NAME_IMAGES = ("robo_z",)          # registry "name_image" values: name_image_robo_z()\n'
    'NAME_IMAGE_SIZE = (164, 28)        # select_variants.c NAME_IMAGE_W / NAME_IMAGE_H\n')
sub(G, '''            crop = (v.get('name_rows', 0), v.get('name_width', 0))       # NEW CE 2026-11-15: name crops
            if not (0 <= crop[0] < 256 and 0 <= crop[1] < 256):
                raise ValueError(f"{fam['name']} variant {n}: name_rows / name_width are bytes")
''', '''            crop = (v.get('name_rows', 0), v.get('name_width', 0))       # NEW CE 2026-11-15: name crops
            if not (0 <= crop[0] < 256 and 0 <= crop[1] < 256):
                raise ValueError(f"{fam['name']} variant {n}: name_rows / name_width are bytes")
            if 'name_image' in v:                                        # NEW CE 2026-11-16: name images
                if v['name_image'] not in NAME_IMAGES or any(crop):
                    raise ValueError(f"{fam['name']} variant {n}: name_image must be one of {NAME_IMAGES}, "
                                     'without name_rows / name_width')
                flags |= FLAG_NAME_IMAGE
                crop = (NAME_IMAGE_SIZE[1], 0)       # NameLabel_Draw places a name of the image's height
''')
sub(G, '''    defines.append(f'-DFIRST_GROOVE_PIXELS_ADDR=0x{FIRST_GROOVE_PIXELS:08X}u')
''', '''    defines.append(f'-DFIRST_GROOVE_PIXELS_ADDR=0x{FIRST_GROOVE_PIXELS:08X}u')
    defines.append(f'-DNAME_IMAGE_PIXELS_ADDR=0x{NAME_IMAGE_PIXELS:08X}u')
''')
sub(G, '''    parts.append((FIRST_GROOVE_PIXELS, label_texture()))
''', '''    parts.append((FIRST_GROOVE_PIXELS, label_texture()))
    parts.append((NAME_IMAGE_PIXELS, name_image_robo_z()))
''')
sub(G, '''def font_palette_row(row):''', '''# BAG2's ROBO-Z GOLD name (object 11's rectangle: label sheet 2, u 0, v 112, 164x50) inside BUST2.BIN entry 77
# (the label sheet's pixel block, 82-byte rows). Retail bytes, checked by hash.
ROBO_NAME_ENTRY, ROBO_NAME_OFFSET = 77, 0x2E0A0
ROBO_NAME_SHA256 = '1168f858cd6d3ca9b894a556a3e04bd769d45fd6dd8f63d9d568a3d13716f1c8'


def name_image_robo_z():
    """NEW CE 2026-11-16: ROBO-Z without GOLD, 164x28 4bpp in the name sheet's palette (indices 1..5 outline,
    6..15 fill). The 2026-11-15 crop (top 25 rows) cut ROBO-Z's bottom outline, because GOLD's outline merges with it.
    Here the fill of each line is a separate 8-connected component (ROBO-Z: rows 3..23, GOLD: rows 22..42); GOLD's
    fill is dropped and every outline texel is given to the nearer line. Where GOLD's fill is near (<= 5.5 px), the
    kept outline follows ROBO-Z's own measured edge profile (5 up to 2.2 px from the fill, then 4, 3, 2, 1 to 4.3 px)."""
    import hashlib
    import math
    data = (ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
    off, size = struct.unpack_from('<II', data, 8 + 8 * ROBO_NAME_ENTRY)
    src = data[off + ROBO_NAME_OFFSET:off + ROBO_NAME_OFFSET + 82 * 50]
    if ROBO_NAME_OFFSET + 82 * 50 > size or hashlib.sha256(src).hexdigest() != ROBO_NAME_SHA256:
        raise ValueError('BUST2.BIN entry 77 does not hold the retail ROBO-Z GOLD name where expected')
    W, H = 164, 50
    px = [[src[y * 82 + x // 2] >> 4 if x & 1 else src[y * 82 + x // 2] & 15 for x in range(W)] for y in range(H)]
    fill = {(x, y) for y in range(H) for x in range(W) if px[y][x] >= 6}
    comp, top, bottom = {}, [], []
    for start in sorted(fill, key=lambda p: (p[1], p[0])):
        if start in comp:
            continue
        members, stack = [start], [start]
        comp[start] = True
        while stack:
            x, y = stack.pop()
            for q in ((x + dx, y + dy) for dx in (-1, 0, 1) for dy in (-1, 0, 1)):
                if q in fill and q not in comp:
                    comp[q] = True
                    members.append(q)
                    stack.append(q)
        (top if max(p[1] for p in members) <= 24 else bottom).extend(members)
    if len(top) + len(bottom) != len(fill) or not top or not bottom or max(p[1] for p in top) > 23:
        raise ValueError('ROBO-Z GOLD: the two lines are not separate fill components')

    def near(p, pts):
        return min(math.hypot(p[0] - q[0], p[1] - q[1]) for q in pts if abs(p[0] - q[0]) < 12 and abs(p[1] - q[1]) < 12) \\
            if any(abs(p[0] - q[0]) < 12 and abs(p[1] - q[1]) < 12 for q in pts) else 99.0

    def edge(d):
        for limit, value in ((2.2, 5), (2.8, 4), (3.3, 3), (3.8, 2), (4.3, 1)):
            if d <= limit:
                return value
        return 0
    top_set = set(top)
    rows = NAME_IMAGE_SIZE[1]
    out = [[0] * W for _ in range(rows)]
    for y in range(H):
        for x in range(W):
            v = px[y][x]
            if not v:
                continue
            if (x, y) in fill:
                value = v if (x, y) in top_set else 0
            else:
                dt, db = near((x, y), top), near((x, y), bottom)
                if db > 5.5:
                    value = v if dt <= db else 0
                else:
                    value = min(v, edge(dt)) if dt <= db + 1.5 else 0
            if value:
                if y >= rows:
                    raise ValueError(f'ROBO-Z name image: ink at row {y} beyond {rows} rows')
                out[y][x] = value
    return bytes(out[y][2 * i] | out[y][2 * i + 1] << 4 for y in range(rows) for i in range(W // 2))


def font_palette_row(row):''')
print('ok')
