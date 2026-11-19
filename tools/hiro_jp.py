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

# Character-select grid icon: BPE row, TIM child 1, 88x224 4bpp; Hiro is the 44x28 cell at (44,28).
CSS_ROWS, CSS_CELL = (13, 15), (28, 56, 22, 44)     # USA row, JPN row; rows y0..y1, byte columns x0..x1
CSS_STRIDE = 88                                     # CE's 176-pixel select atlas (tools/select_icons.py)
CSS_ATLAS = (960, 0, 44, 196)                       # its VRAM rectangle, unique in the archive

# Cigarette smoke. Both regions contain the routines; USA removed only the calls to them from 801CCA3C.
# (USA row, child, load address.) Offsets are from the load address and are the same in all four overlays.
OVERLAYS = ((95, 1, 0x801CC510), (96, 0, 0x801D3B64), (167, 1, 0x801CC510), (168, 0, 0x801D3B64))
ROUTINE, RETURN = 0x52C, 0x564      # 801CCA3C and its epilogue
ANIMATE, TEXTURE = 0x920, 0xF30     # 801CCE30 / 801CD440 (JPN 801CCA1C / 801CCFF8), uncalled in USA
SMOKE_STATE = 0x5136                # 801D1646 (JPN 801D11D6), a bss byte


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


def j(address):
    return 0x08000000 | (address >> 2) & 0x3FFFFFF


def jal(address):
    return 0x0C000000 | (address >> 2) & 0x3FFFFFF


def smoke_overlay(dbi, base):
    """A USA Hiro overlay with JPN's end of routine 801CCA3C restored.

    JPN, after the routine's existing work:
        on = g_SmokeState == 1 && a[0] && a[1] && a[2];
        if (on) Smoke_Animate(a);
        Smoke_SelectFrame(a, !on);
    The overlay has no free bytes, so the code goes after its bss: bss becomes explicit zeros, which the loader
    would have written anyway, and the code follows. The overlay's window ends well before the next slot."""
    size, bss = struct.unpack_from('<II', dbi, 4)
    body = bytearray(dbi[12:12 + size])
    word = lambda offset: struct.unpack_from('<I', body, offset)[0]
    if word(ROUTINE) != 0x27BDFFE8 or word(ANIMATE) >> 16 != 0x27BD or word(TEXTURE) >> 16 != 0x27BD or \
            [word(RETURN + 4 * i) for i in range(4)] != [0x8FBF0014, 0x8FB00010, 0x03E00008, 0x27BD0018]:
        raise ValueError(f'Hiro overlay at {base:08X} is not the expected code')
    body += bytes(bss)
    body += bytes(-len(body) & 3)
    cave = base + len(body)
    state = base + SMOKE_STATE
    tail = (
        0x3C020000 | ((state + 0x8000) >> 16) & 0xFFFF,     # lui   v0, %hi(state)
        0x90430000 | state & 0xFFFF,                        # lbu   v1, %lo(state)(v0)
        0x24020001,                                         # li    v0, 1
        0x1462000D,                                         # bne   v1, v0, select
        0x24050001,                                         #  li   a1, 1
        0x92020000,                                         # lbu   v0, 0(s0)
        0x92030001,                                         # lbu   v1, 1(s0)
        0x92080002,                                         # lbu   t0, 2(s0)
        0x10400008,                                         # beqz  v0, select
        0,                                                  #  nop
        0x10600006,                                         # beqz  v1, select
        0,                                                  #  nop
        0x11000004,                                         # beqz  t0, select
        0,                                                  #  nop
        jal(base + ANIMATE),                                # jal   Smoke_Animate
        0x02002021,                                         #  move a0, s0
        0x00002821,                                         # move  a1, zero
        jal(base + TEXTURE),                                # select: jal Smoke_SelectFrame
        0x02002021,                                         #  move a0, s0
        0x8FBF0014,                                         # lw    ra, 0x14(sp)
        j(base + RETURN + 8),                               # j     the epilogue's jr ra
        0x8FB00010,                                         #  lw   s0, 0x10(sp)
    )
    body += struct.pack(f'<{len(tail)}I', *tail)
    struct.pack_into('<II', body, RETURN, j(cave), 0)
    return b'DBI_' + struct.pack('<II', len(body), 0) + bytes(body)


def command_ranges(retail, base):
    """DBI_ child offsets (header included) of Hiro's command lists and per-mode pointer tables in this overlay
    copy, from the retail bytes. NEW CE 2026-11-19: the Mix rebalance (tools/combat/mix_lists.py) repacks the
    lists inside this region and repoints the tables; the smoke code (smoke_overlay) touches neither."""
    import bag1_commands
    body, side = retail[12:], 0 if base == 0x801CC510 else 1
    ranges, at = [], {}
    for (_, _, n), t in bag1_commands._tables(8, side).items():
        ranges.append((12 + t - base, 12 + t - base + 4 * n))
        for i in range(n):
            p = struct.unpack_from('<I', body, t - base + 4 * i)[0]
            if base <= p < base + len(body):
                at[p - base] = 2 * len(bag1_commands._read_list(body, p - base)) + 2
    return ranges + [(12 + min(at), 12 + max(o + n for o, n in at.items()))]


def view_patched(kid, retail, base=None):
    """kid is retail apart from stage11_view.py's one-word offset patches (lbu x, 0(r) -> 3; lh x, 4(r) -> 6)
    and, given the copy's load address, words inside Hiro's command lists and pointer tables (command_ranges)."""
    if len(kid) != len(retail) or kid[:12] != retail[:12]:
        return False
    lists = command_ranges(retail, base) if base is not None else []
    changed = 0
    for o in range(12, len(kid) - 3, 4):
        a, b = struct.unpack_from('<I', kid, o)[0], struct.unpack_from('<I', retail, o)[0]
        if a == b:
            continue
        if all(kid[k] == retail[k] or any(lo <= k < hi for lo, hi in lists) for k in range(o, o + 4)):
            changed += 1
            continue
        if a & ~0xFFFF != b & ~0xFFFF or (b >> 26, b & 0xFFFF, a & 0xFFFF) not in ((0x24, 0, 3), (0x21, 4, 6)):
            return False
        changed += 1
    return changed > 0


def with_child(blob, index, child):
    """A DFS_ blob with one child replaced; later children move by a whole multiple of their alignment."""
    items = table(blob)
    offset, size = items[index]
    later = [o for o, _ in items[index + 1:]]
    alignment = 0x800
    while alignment > 1 and any(o % alignment for o in later):
        alignment //= 2
    shift = (len(child) - size + alignment - 1) & -alignment
    out = bytearray(blob[:offset]) + child + bytes(shift + size - len(child)) + blob[offset + size:]
    struct.pack_into('<II', out, 8 + 8 * index, offset, len(child))
    for n, (o, s) in enumerate(items[index + 1:], index + 1):
        struct.pack_into('<II', out, 8 + 8 * n, o + shift, s)
    return bytes(out)


def css_cell(sheet):
    """Hiro's grid-icon pixels from a retail 88x224 sheet, one bytes object per row."""
    start, stride, _ = tim_pixels(sheet)
    y0, y1, x0, x1 = CSS_CELL
    return [sheet[start + y * stride + x0:start + y * stride + x1] for y in range(y0, y1)]


def restore_css_icon(out, us, jp):
    """Paint the JPN artwork over Hiro's cell in CE's select atlas; returns the (x, y) offset of the art in that cell.

    The atlas is 4bpp, 176x196, built from a redrawn PNG whose icons sit a pixel or so off the retail cells, so only
    the pixels that differ between the regions are written, at the offset where the USA art best matches."""
    from bpe import decompress
    header = struct.pack('<4H', *CSS_ATLAS)
    if out.count(header) != 1:
        raise ValueError('select atlas header not found exactly once')
    pixels = out.find(header) + len(header)
    width = CSS_ATLAS[2] * 4
    def get(x, y):
        return out[pixels + y * CSS_STRIDE + x // 2] >> (4 * (x & 1)) & 15
    def put(x, y, value):
        at = pixels + y * CSS_STRIDE + x // 2
        out[at] = out[at] & (0xF0 if x & 1 == 0 else 0x0F) | value << (4 * (x & 1))
    nibble = lambda rows, x, y: rows[y][x // 2] >> (4 * (x & 1)) & 15
    us_cell = css_cell(children(decompress(entry(us, table(us), CSS_ROWS[0])))[1])
    jp_cell = css_cell(children(decompress(entry(jp, table(jp), CSS_ROWS[1])))[1])
    height, cell_width = len(us_cell), len(us_cell[0]) * 2
    changed = [(x, y) for y in range(height) for x in range(cell_width) if nibble(us_cell, x, y) != nibble(jp_cell, x, y)]
    us_art = [(x, y) for y in range(height) for x in range(cell_width) if (x, y) in set(changed) and nibble(us_cell, x, y) != 15]
    x0, y0 = CSS_CELL[2] * 2, CSS_CELL[0]
    def score(dx, dy):
        return sum(0 <= x0 + x + dx < width and get(x0 + x + dx, y0 + y + dy) == nibble(us_cell, x, y) for x, y in us_art)
    dx, dy = max(((a, b) for a in range(-3, 4) for b in range(-2, 3)), key=lambda o: score(*o))
    if score(dx, dy) * 10 < len(us_art) * 8:
        raise ValueError(f'USA art not found in the select atlas: {score(dx, dy)} of {len(us_art)} pixels at {dx},{dy}')
    for x, y in changed:
        put(x0 + x + dx, y0 + y + dy, nibble(jp_cell, x, y))
    return dx, dy


def bpe_blocks(blob):
    """Split a BPE_ entry into its blocks: [(compressed block bytes, decompressed size)]."""
    from bpe import decompress
    total, pos, blocks = struct.unpack_from('>I', blob, 4)[0], 8, []
    while pos < total:
        start, c = pos, 0
        while True:
            count = blob[pos]; pos += 1
            if count > 127:
                c, count = c + count - 127, 0
            if c == 256:
                break
            for _ in range(count + 1):
                pos += 1 if blob[pos] == c else 2
                c += 1
            if c == 256:
                break
        pos += 2 + (blob[pos] << 8 | blob[pos + 1])
        block = blob[start:pos]
        blocks.append((block, len(decompress(b'BPE_' + struct.pack('>I', 8 + len(block)) + block))))
    return blocks


def bpe_table(block):
    """(left, right, table length) of one BPE block's pair table (bpe.decompress's reading)."""
    left, right, pos, c = list(range(256)), [0] * 256, 0, 0
    while True:
        count = block[pos]; pos += 1
        if count > 127:
            c, count = c + count - 127, 0
        if c == 256:
            break
        for _ in range(count + 1):
            left[c] = block[pos]; pos += 1
            if c != left[c]:
                right[c] = block[pos]; pos += 1
            c += 1
        if c == 256:
            break
    return left, right, pos


def encode_table(left, right, explicit, run):
    """A pair table in Gage's format listing the codes in `explicit` (plus every pair code and every code a skip
    lands on) in records of at most `run` entries. Several encodings decode to the same table; this one lets
    the caller choose the length."""
    out, c = bytearray(), 0
    want = set(explicit) | {i for i in range(256) if left[i] != i}
    def entry(i):
        out.append(left[i])
        if left[i] != i:
            out.append(right[i])
    while c < 256:
        if c not in want:
            gap = next((i for i in range(c, 256) if i in want), 256) - c
            gap = min(gap, 128)
            out.append(127 + gap)
            c += gap
            if c == 256:
                break
            entry(c)
            c += 1
            continue
        n = 1
        while n < run and c + n < 256 and c + n in want:
            n += 1
        out.append(n - 1)
        for i in range(c, c + n):
            entry(i)
        c += n
    return bytes(out)


def padded_block(block, length):
    """The same BPE block (same decoded bytes) re-encoded to exactly `length` bytes by listing its pair table
    less tightly. Character Select decompresses row 13 to just after the compressed copy (output at
    80096FCC + its rounded size, notes: 800F8CF8), and CE loads other rows into that dead copy up to 800F8CF8,
    so the row must keep its size."""
    left, right, size = bpe_table(block)
    data = block[size:]
    literal = [i for i in range(256) if left[i] == i]
    for n in range(len(literal) + 1):
        for run in range(128, 0, -1):
            table = encode_table(left, right, literal[:n], run)
            if len(table) + len(data) == length and bpe_table(table + data)[:2] == (left, right):
                return table + data
    raise ValueError(f'cannot re-encode the block to {length} bytes')


def select_sheet(us, jp):
    """(USA select package, the same package with Hiro's JPN grid icon) as BPE_ entries.

    Retail row 13 (JPN 15) is Character Select's own package; child 1 is the 88x224 icon sheet it uploads to VRAM
    (512,256). CE draws its grid from the row-40 atlas, but the package is still loaded, so its sheet changes too
    (user request 2026-11-13). Both regions split the package into the same blocks; the one block holding Hiro's
    cell is taken from JPN, re-encoded to the USA block's length (padded_block), so the result decodes to USA bytes
    everywhere except that cell and keeps the row's size (both asserted)."""
    from bpe import decompress
    us_row, jp_row = entry(us, table(us), CSS_ROWS[0]), entry(jp, table(jp), CSS_ROWS[1])
    us_plain, jp_plain = decompress(us_row), decompress(jp_row)
    us_blocks, jp_blocks = bpe_blocks(us_row), bpe_blocks(jp_row)
    sheet = children(us_plain)[1]
    first = us_plain.find(sheet) + tim_pixels(sheet)[0]
    y0, y1, x0, x1 = CSS_CELL
    stride = tim_pixels(sheet)[1]
    cell = {first + y * stride + x for y in range(y0, y1) for x in range(x0, x1)}
    out, at = [], 0
    for (block, size), (jp_block, jp_size) in zip(us_blocks, jp_blocks):
        hit = size == jp_size and any(at <= i < at + size for i in cell)
        out.append(padded_block(jp_block, len(block)) if hit else block)
        at += size
    body = b''.join(out)
    new = b'BPE_' + struct.pack('>I', 8 + len(body)) + body
    plain = decompress(new)
    changed = [i for i in range(len(us_plain)) if us_plain[i] != plain[i]]
    if len(plain) != len(us_plain) or not changed or not set(changed) <= cell \
            or any(plain[i] != jp_plain[i] for i in cell) or children(plain)[1] != children(jp_plain)[1]:
        raise ValueError('select package: the spliced JPN block does not give exactly the JPN icon cell')
    if len(new) != len(us_row):
        raise ValueError(f'select package: {len(new)} bytes, the USA row has {len(us_row)}')
    return us_row, new


def restore_select_sheet(out, us, jp):
    """Replace every copy of the USA select package (retail row 13) in place; returns the number replaced."""
    us_row, new = select_sheet(us, jp)
    current, done = table(bytes(out)), 0
    for i in range(len(current)):
        if bytes(entry(out, current, i)) != us_row:
            continue
        space = room(current, i, len(out))
        if len(new) > space:
            raise ValueError(f'entry {i}: JPN select package does not fit ({len(new)} > {space})')
        where = current[i][0]
        out[where:where + space] = new.ljust(space, b'\0')
        struct.pack_into('<II', out, 8 + 8 * i, where, len(new))
        done += 1
    if done != 1:
        raise ValueError(f'expected 1 select package entry, found {done}')
    return done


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

    # Smoke: the four overlays grow, so their entries are rewritten like the models.
    overlays = {}
    retails = []
    for row, child, base in OVERLAYS:
        retail = children(entry(us, us_toc, row))[child]
        overlays[md5(retail)] = smoke_overlay(retail, base)
        retails.append((retail, base))

    def rebuilt(kid):
        """The smoke overlay for a current Hiro overlay: retail, or retail with the stage-11 rider-view offset patches
        (tools/stage11_view.py, kept: smoke is built on the current bytes)."""
        if md5(kid) in overlays:
            return overlays[md5(kid)]
        for retail, base in retails:
            if view_patched(kid, retail, base):
                return smoke_overlay(kid, base)
        return None
    current = table(bytes(out))
    smoked = 0
    for i in range(len(current)):
        blob = bytes(entry(out, current, i))
        kids = children(blob)
        hits = [(k, r) for k, r in ((k, rebuilt(kid)) for k, kid in enumerate(kids or [])) if r]
        if not hits:
            continue
        new = with_child(blob, hits[0][0], hits[0][1])
        space = room(current, i, len(out))
        if len(new) <= space:
            where = current[i][0]
            out[where:where + space] = new.ljust(space, b'\0')
        else:
            out.extend(b'\0' * (-len(out) & 0x7FF))
            where = len(out)
            out.extend(new)
        struct.pack_into('<II', out, 8 + 8 * i, where, len(new))
        smoked += 1
    if smoked != 4:
        raise ValueError(f'expected 4 Hiro overlays, found {smoked}')
    css_at = restore_css_icon(out, us, jp)
    packages = restore_select_sheet(out, us, jp)

    out.extend(b'\0' * (-len(out) & 0x7FF))
    log(f'{pages} texture pages, {sheets} icon sheets, {replaced} model entries, {smoked} overlays with smoke, '
        f'select icon art offset {css_at}, {packages} select package icon sheet')
    return bytes(out)


def install(data):
    """Build step (tools/build.py, before the relink): data with Hiro's JPN assets restored."""
    regions = []
    for region in ('USA', 'JPN'):
        with open(os.path.join(ROOT, 'extracted', region, 'BUST2.BIN'), 'rb') as stream:
            regions.append(stream.read())
    return restore(data, *regions, log=lambda text: print('  hiro_jp:', text))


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
