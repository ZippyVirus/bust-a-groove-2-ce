#!/usr/bin/env python3
"""Restore Hiro's Japanese (cigarette) assets in a USA-layout BUST2.BIN.

Everything is located by content hash, not entry number, so it follows CE's
re-laid-out archive. Evidence and offsets: notes/hiro_jp_restore/FINDINGS.md.

  python tools/hiro_jp.py IN_BUST2 OUT_BUST2 [--jp JPN_BUST2.BIN --us USA_BUST2.BIN]

Reads retail data only from extracted/; writes only OUT_BUST2.
"""
import argparse
import hashlib
import os
import struct
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
# A worktree has no extracted/, so fall back to the primary checkout.
while not os.path.isdir(os.path.join(ROOT, 'extracted')) and os.path.dirname(ROOT) != ROOT:
    ROOT = os.path.dirname(ROOT)

# USA entry -> JPN entry; numbering differs between regions.
MODELS = ((131, 97), (203, 169))        # main, second costume
PAGES = ((95, 61, (2, 3)), (167, 133, (2, 3)))  # P1 texture entries, TIM children
ATTACK_SHEET = (95, 61, 0)              # 64x56 attack-icon TIM, child 0
CELL_ROWS, CELL_COLS = (23, 43), (18, 36)   # retail byte box of the only differing cell


def md5(data):
    return hashlib.md5(data).hexdigest()


def table(data, base=0):
    count = struct.unpack_from('<I', data, base + 4)[0]
    return [struct.unpack_from('<II', data, base + 8 + 8 * i) for i in range(count)]


def entry(data, toc, i):
    offset, size = toc[i]
    return data[offset:offset + size]


def children(blob):
    return [blob[o:o + s] for o, s in table(blob)] if blob[:4] == b'DFS_' else None


def tim_pixels(tim):
    """(offset of pixels in the TIM, width in bytes per row, height)."""
    pos = 8
    if struct.unpack_from('<I', tim, 4)[0] & 8:
        pos += struct.unpack_from('<I', tim, pos)[0]
    width, height = struct.unpack_from('<HH', tim, pos + 8)
    return pos + 12, width * 2, height


def walk(blob, base):
    """Yield (absolute offset, bytes) for every leaf of a DFS_ tree."""
    if blob[:4] == b'DFS_':
        for offset, size in table(blob):
            yield from walk(blob[offset:offset + size], base + offset)
    else:
        yield base, blob


def room(toc, i, file_size):
    offset = toc[i][0]
    later = [o for o, _ in toc if o > offset]
    return min(later, default=file_size) - offset


def find_cell(tim, cell):
    start, stride, height = tim_pixels(tim)
    width = len(cell[0])
    for y in range(height - len(cell) + 1):
        for x in range(stride - width + 1):
            if all(tim[start + (y + j) * stride + x:start + (y + j) * stride + x + width] == row
                   for j, row in enumerate(cell)):
                return start + y * stride + x, stride
    return None


def restore(data, us, jp, log=print):
    """Return a patched copy of data. Raises if anything expected is missing."""
    out = bytearray(data)
    us_toc, jp_toc = table(us), table(jp)

    # Textures: same size in both regions, replaced in place.
    page_map = {}
    for us_entry, jp_entry, kids in PAGES:
        us_kids, jp_kids = children(entry(us, us_toc, us_entry)), children(entry(jp, jp_toc, jp_entry))
        for k in kids:
            if len(us_kids[k]) != len(jp_kids[k]):
                raise ValueError(f'texture size differs: USA {us_entry}/{k}')
            page_map[md5(us_kids[k])] = jp_kids[k]

    us_sheet = children(entry(us, us_toc, ATTACK_SHEET[0]))[ATTACK_SHEET[2]]
    jp_sheet = children(entry(jp, jp_toc, ATTACK_SHEET[1]))[ATTACK_SHEET[2]]
    start, stride, _ = tim_pixels(us_sheet)
    rows = range(*CELL_ROWS)
    us_cell = [us_sheet[start + y * stride + CELL_COLS[0]:start + y * stride + CELL_COLS[1]] for y in rows]
    jp_cell = [jp_sheet[start + y * stride + CELL_COLS[0]:start + y * stride + CELL_COLS[1]] for y in rows]

    pages = sheets = 0
    cell_at = {}
    toc = table(data)
    for i in range(len(toc)):
        for offset, leaf in walk(entry(data, toc, i), toc[i][0]):
            key = md5(leaf)
            if key in page_map:
                out[offset:offset + len(leaf)] = page_map[key]
                pages += 1
            elif leaf[:4] == b'\x10\0\0\0' and struct.unpack_from('<I', leaf, 4)[0] == 8:
                if key not in cell_at:
                    cell_at[key] = find_cell(leaf, us_cell)
                if cell_at[key]:
                    pos, sheet_stride = cell_at[key]
                    for j, row in enumerate(jp_cell):
                        out[offset + pos + j * sheet_stride:offset + pos + j * sheet_stride + len(row)] = row
                    sheets += 1
    if pages != 8 or sheets < 36:
        raise ValueError(f'expected 8 texture pages and at least 36 icon sheets, found {pages} and {sheets}')

    # Models: whole JP DFS entries replace any entry holding the US mesh.
    models = {}
    for us_entry, jp_entry in MODELS:
        models[md5(children(entry(us, us_toc, us_entry))[0])] = children(entry(jp, jp_toc, jp_entry))[0]
    replaced = 0
    appended = {}
    for i in range(len(toc)):
        blob = entry(data, toc, i)
        kids = children(blob)
        if not kids or md5(kids[0]) not in models:
            continue
        jp_model = models[md5(kids[0])]
        new = next((entry(jp, jp_toc, j) for j in range(len(jp_toc))
                    if (k := children(entry(jp, jp_toc, j))) and k[0] == jp_model and k[1:] == kids[1:]), None)
        if new is None:
            raise ValueError(f'no JPN entry matches the other children of entry {i}')
        if len(new) <= room(toc, i, len(data)):
            offset = toc[i][0]
            out[offset:offset + room(toc, i, len(data))] = new.ljust(room(toc, i, len(data)), b'\0')
            where = 'in place'
        else:
            key = md5(new)
            if key not in appended:
                out.extend(b'\0' * (-len(out) & 0x7FF))
                appended[key] = len(out)
                out.extend(new)
            offset = appended[key]
            where = 'appended'
        struct.pack_into('<II', out, 8 + 8 * i, offset, len(new))
        log(f'entry {i}: {len(blob)} -> {len(new)} bytes, {where}')
        replaced += 1
    if replaced != 4:
        raise ValueError(f'expected 4 model entries, found {replaced}')
    out.extend(b'\0' * (-len(out) & 0x7FF))
    log(f'{pages} texture pages, {sheets} icon sheets, {replaced} model entries')
    return bytes(out)


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('input')
    parser.add_argument('output')
    parser.add_argument('--us', default=os.path.join(ROOT, 'extracted', 'USA', 'BUST2.BIN'))
    parser.add_argument('--jp', default=os.path.join(ROOT, 'extracted', 'JPN', 'BUST2.BIN'))
    args = parser.parse_args()
    if os.path.abspath(args.input) == os.path.abspath(args.output):
        sys.exit('refusing to overwrite the input')
    read = lambda path: open(path, 'rb').read()
    result = restore(read(args.input), read(args.us), read(args.jp))
    with open(args.output, 'wb') as handle:
        handle.write(result)


if __name__ == '__main__':
    main()
