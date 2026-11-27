"""SHOW STEALER! lettering for the combo-word HUD sheet (NEW CE 2026-11-26; combat rebalance, user request 2026-11-25).

When a hit hands the opponent's solo to the attacker (match_frame.c: the first solo after a both section, one side
still knocked down, g_StolenTurn), the attacker's half shows "SHOW STEALER!" the way the retail combo words show:
every letter shakes on its own and the word holds for one bar; it does not fly to the groove bars
(decomp/game_flow/match_judge/meter_hud.c, Game Flow Extension builds).

Art (user-approved 2026-11-26, notes/combat_rebalance_20261117/art/): Lettering Studio export (preset select-double,
Tengoku Mix, outline 5, 180 x 48, 4 bpp), palette A without its red edge ("A1": blue outline, white letters), the
staircase steps inside the outline rounded and blended blue -> white over palette entries 7..14
(art/show_stealer_smooth.py). Committed as tools/assets/combat/show_stealer.tim with its CLUT (git add -f: *.tim
is ignored).

Placement: the art is cut into its 12 letters (fill components; the ! bar and dot together). Since 2026-11-26 each
letter is a glyph of its own, as the retail words' are: the art's fill and blend ramp with a complete outline of the
art's thickness, laid out with the retail combo words' letter spacing (letters(), spacing()). Each letter is then cut
into horizontal slices (pieces()). The slices and one CLUT row go into texels of HUD pack (BUST2.BIN entry 8) child 3 -- the combo-word sheet,
4-bit page VRAM 576,256 (g_HudSprites[2]) -- that are zero and that no retail sprite samples: every rectangle the
game draws from this sheet is reserved (the six pop-up word glyph tables 8009E93C/8009EA30, the FEVER TIME jitter
word 8009EAD4, the Ready / Go! / You / Lose / Win / Draw banners of Hud_DrawBanner_80092A10 / 80092B28 and
Result_Draw*), plus MARGIN texels around them and around all art. A letter's rectangle may cover zero texels of
those reserved areas (it only draws its own non-zero texels), never a non-zero one. The CLUT row needs 64 zero,
unreserved texels at a texel x that is a multiple of 64 (VRAM x a multiple of 16). Same-size replacement of the
child, as tools/hud_hints.py does for child 1.

    python tools/show_stealer.py            # write decomp/game_flow/match_judge/show_stealer_data.h + preview
"""
import hashlib
import struct
import sys
from collections import deque
from functools import lru_cache
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
ROOT = Path(__file__).resolve().parents[1]
ART = ROOT / 'tools/assets/combat/show_stealer.tim'
HEADER = ROOT / 'decomp/game_flow/match_judge/show_stealer_data.h'
PREVIEW = ROOT / 'notes/combat_rebalance_20261117/art/show_stealer_sheet.png'
HUD_ENTRY, SHEET_CHILD = 8, 3
SHEET_VRAM = (576, 256)            # child 3's TIM: 64 x 256 words, 4 bpp
MARGIN, SLICE = 1, 9
OUTLINE_INDEX = 5                  # the art's outline entry (palette A: blue)
OVERLAY_BASE = 0x8008F6C0          # Game Flow (entry 4) load address, retail
# Rectangles drawn from the sheet outside the glyph tables (u, v, w, h; g_HudSprites[2].u/v are 0):
BANNERS = (('Ready', 0, 189, 197, 34),     # Hud_DrawBanner_80092A10: v = 0 - 0x43
           ('Go!', 92, 152, 105, 32),      # Hud_DrawBanner_80092B28: u 0x5C, v = 0 - 0x68
           ('You', 0, 223, 107, 33),       # Result_DrawLose1P / Result_DrawWin1P: v = 0 - 0x21
           ('Lose', 116, 228, 135, 26),    # Result_DrawLose1P: u 0x74, v = 0 - 0x1C
           ('Win', 0, 152, 92, 27),        # Result_DrawWin1P / P1Wins / P2Wins: v = 0 - 0x68
           ('Draw', 0, 112, 164, 31))      # Result_DrawDraw: v 0x70


def _kids(b):
    n = struct.unpack_from('<I', b, 4)[0]
    return [b[o:o + s] for o, s in struct.iter_unpack('<II', b[8:8 + 8 * n])]


def read_tim4(data):
    """(indices HxW, palette or None, (x, y)) of a 4-bit TIM."""
    flags = struct.unpack_from('<I', data, 4)[0]
    at, pal = 8, None
    if flags & 8:
        pal = list(struct.unpack_from('<16H', data, 20))
        at += struct.unpack_from('<I', data, 8)[0]
    size, x, y, words, h = struct.unpack_from('<I4H', data, at)
    raw = np.frombuffer(data[at + 12:at + size], np.uint8).reshape(h, words * 2)
    px = np.empty((h, words * 4), np.uint8)
    px[:, ::2], px[:, 1::2] = raw & 15, raw >> 4
    return px, pal, (x, y), at + 12


def art():
    px, pal, _, _ = read_tim4(ART.read_bytes())
    if px.shape != (48, 180) or pal is None or pal[0] != 0:
        raise ValueError(f'{ART}: expected the 180 x 48 4-bit art with its CLUT (entry 0 transparent)')
    return px, pal


def _chess(mask):
    """Chessboard distance of every texel to the nearest set texel of mask."""
    H, W = mask.shape
    d = np.full((H, W), 1 << 20, np.int32)
    q = deque()
    for y, x in zip(*np.nonzero(mask)):
        d[y, x] = 0; q.append((y, x))
    while q:
        y, x = q.popleft()
        for dy in (-1, 0, 1):
            for dx in (-1, 0, 1):
                a, b = y + dy, x + dx
                if 0 <= a < H and 0 <= b < W and d[a, b] > d[y, x] + 1:
                    d[a, b] = d[y, x] + 1; q.append((a, b))
    return d


def _components(mask):
    H, W = mask.shape
    seen = np.zeros_like(mask, bool)
    out = []
    for y, x in zip(*np.nonzero(mask)):
        if seen[y, x]:
            continue
        q, pts = deque([(y, x)]), []
        seen[y, x] = True
        while q:
            a, b = q.popleft(); pts.append((a, b))
            for dy in (-1, 0, 1):
                for dx in (-1, 0, 1):
                    c, d = a + dy, b + dx
                    if 0 <= c < H and 0 <= d < W and mask[c, d] and not seen[c, d]:
                        seen[c, d] = True; q.append((c, d))
        out.append(pts)
    return out


@lru_cache(maxsize=1)
def letters():
    """The 12 letters in reading order: dicts x0, y0 (art position), bitmap (h x w indices, 0 = clear)."""
    px, _ = art()
    fill = px >= 7
    comps = _components(fill)
    groups = []                                    # fill components that share columns on one line are one letter
    for pts in sorted(comps, key=lambda p: (min(q[0] for q in p) >= 22, min(q[1] for q in p))):
        line = min(q[0] for q in pts) >= 22
        x0, x1 = min(q[1] for q in pts), max(q[1] for q in pts)
        for g in groups:
            if g['line'] == line and x0 <= g['x1'] and g['x0'] <= x1:
                g['pts'] += pts; g['x0'] = min(g['x0'], x0); g['x1'] = max(g['x1'], x1)
                break
        else:
            groups.append(dict(line=line, x0=x0, x1=x1, pts=list(pts)))
    if [g['line'] for g in groups] != [False] * 4 + [True] * 8:
        raise ValueError(f'expected ShOW / STEALER! (4 + 8 letters), found {len(groups)} fill groups')
    # 2026-11-26 (user: "The spacing should also be the same" as COOL / CHILLIN' / FREEZE): every letter becomes a
    # glyph of its own, as the retail words' are: its fill and blend ramp exactly as in the art, and a complete outline
    # of the art's own thickness (outline texels within T of the fill, T = the median distance of the art's outer
    # outline edge to the fill), so a letter is whole where the art merged its outline with a neighbour's. The glyphs
    # are then laid out like HudPopup_LayoutGlyphs does (rectangle after rectangle, `spacing()` apart), each line
    # centred, letters keeping their art heights.
    outline = (px > 0) & ~fill
    d = _chess(fill)
    edge = outline & _dilate(px == 0, 1)
    T = int(np.median(d[edge]))
    pad = T + 2
    glyphs = []
    for g in groups:
        m = np.zeros(px.shape, bool)
        for y, x in g['pts']:
            m[y, x] = True
        big = np.pad(m, pad)
        ring = _grow(big, T) & ~big
        bm = np.where(big, np.pad(np.where(m, px, 0), pad), 0).astype(np.uint8)
        bm[ring] = OUTLINE_INDEX
        ys, xs = np.nonzero(bm)
        y0, y1, x0, x1 = ys.min(), ys.max() + 1, xs.min(), xs.max() + 1
        glyphs.append(dict(line=g['line'], top=int(y0 - pad), bitmap=bm[y0:y1, x0:x1]))
    sp = spacing()
    rows = [[L for L in glyphs if not L['line']], [L for L in glyphs if L['line']]]
    widths = [sum(L['bitmap'].shape[1] for L in r) + sp * (len(r) - 1) for r in rows]
    top = min(L['top'] for L in glyphs)
    box_w = max(widths)
    out = []
    for r, w in zip(rows, widths):
        x = (box_w - w) // 2
        for k, L in enumerate(r):
            x += sp if k else 0
            out.append(dict(x0=x, y0=L['top'] - top, bitmap=L['bitmap'], line=int(L['line'])))
            x += L['bitmap'].shape[1]
    return tuple(out)


def _grow(mask, r):
    """Texels within Euclidean radius r of mask (a round brush, as the Lettering Studio's outline)."""
    out = np.zeros_like(mask)
    H, W = mask.shape
    for dy in range(-r, r + 1):
        for dx in range(-r, r + 1):
            if dx * dx + dy * dy > r * r + r:
                continue
            out[max(0, dy):H + min(0, dy), max(0, dx):W + min(0, dx)] |= \
                mask[max(0, -dy):H + min(0, -dy), max(0, -dx):W + min(0, -dx)]
    return out


@lru_cache(maxsize=1)
def spacing():
    """The retail letter spacing: the median PopupSpacing of CHILLIN' and FREEZE (8009EA74[4], [5]) between letters,
    without each word's first entry (0) and FREEZE's -13 before its '!' (a glyph-specific tuck)."""
    o4 = _kids((ROOT / 'extracted/USA/BUST2.BIN').read_bytes())[4][12:]
    rd = lambda a, f: struct.unpack_from(f, o4, a - OVERLAY_BASE)
    counts, tables = rd(0x8009E93C, '6B'), rd(0x8009EA74, '6I')
    vals = sorted(v for t in (4, 5) for v in rd(tables[t], f'{counts[t]}b')[1:] if v > -8)
    return vals[len(vals) // 2]


def box():
    """The word's layout box (w, h): every letter rectangle lies inside it; the C centres it on the side."""
    L = letters()
    return (max(l['x0'] + l['bitmap'].shape[1] for l in L), max(l['y0'] + l['bitmap'].shape[0] for l in L))


def _dilate(m, n):
    for _ in range(n):
        d = m.copy()
        d[1:] |= m[:-1]; d[:-1] |= m[1:]; d[:, 1:] |= m[:, :-1]; d[:, :-1] |= m[:, 1:]
        d[1:, 1:] |= m[:-1, :-1]; d[1:, :-1] |= m[:-1, 1:]; d[:-1, 1:] |= m[1:, :-1]; d[:-1, :-1] |= m[1:, 1:]
        m = d
    return m


def retail_rects(bust2):
    """Every rectangle the retail game draws from the sheet: (name, u, v, w, h)."""
    o4 = _kids(bust2)[4][12:]
    rd = lambda a, f: struct.unpack_from(f, o4, a - OVERLAY_BASE)
    rects = []
    counts, ptrs = rd(0x8009E93C, '6B'), rd(0x8009EA30, '6I')
    for t in range(6):                             # PopupGlyphCount / PopupGlyphTables
        for i in range(counts[t]):
            u, v, w, h, _ = rd(ptrs[t] + 6 * i, '4Bh')
            rects.append((f'word{t}', u, v, w, h))
    for i in range(9):                             # JitterWord_Glyphs (FEVER TIME)
        u, v, w, h, _ = rd(0x8009EAD4 + 6 * i, '4Bh')
        rects.append(('fever', u, v, w, h))
    return rects + list(BANNERS)


@lru_cache(maxsize=1)
def retail_inputs():
    bust2 = (ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
    sheet_tim = _kids(_kids(bust2)[HUD_ENTRY])[SHEET_CHILD]
    px, _, xy, _ = read_tim4(sheet_tim)
    if xy != SHEET_VRAM or px.shape != (256, 256):
        raise ValueError('HUD pack child 3 is not the 256 x 256 combo-word sheet at VRAM 576,256')
    return bust2, px, retail_rects(bust2)


def pieces():
    """Horizontal slices of the letters, at most SLICE rows, each trimmed to its ink columns: dicts letter, ox, oy
    (slice position inside the letter's rectangle), bitmap. The draw shares each cut line between the two slices
    (meter_hud.c computes both from the same letter-relative row), so a sliced letter shows no seam."""
    out = []
    for k, L in enumerate(letters()):
        bm = L['bitmap']; h = bm.shape[0]
        n = -(-h // SLICE)
        cuts = [round(i * h / n) for i in range(n + 1)]
        for a, b in zip(cuts, cuts[1:]):
            part = bm[a:b]
            cols = np.flatnonzero(part.any(axis=0))
            rows = np.flatnonzero(part.any(axis=1))
            if not len(cols):
                continue
            x0, x1 = cols[0], cols[-1] + 1
            out.append(dict(letter=k, ox=int(x0), oy=int(a), bitmap=part[:, x0:x1]))
    return out


SHARD_W = 16                       # the break-up (2026-11-26): shards at most this wide


def shards():
    """SHOW STEALER!'s exit (user request 2026-11-26: "disappear by breaking into a bunch of pieces, and spinning around
    until it falls down offscreen"; mock-up approved the same day): every slice of pieces() split into columns at most
    SHARD_W wide (equal widths, cut on the same column for draw and texture). Dicts piece (index into pieces()), dx
    (first column inside the slice), w. Shards with no ink are dropped."""
    out = []
    for k, P in enumerate(pieces()):
        bm = P['bitmap']
        w = bm.shape[1]
        n = -(-w // SHARD_W)
        cuts = [round(i * w / n) for i in range(n + 1)]
        for a, b in zip(cuts, cuts[1:]):
            if bm[:, a:b].any():
                out.append(dict(piece=k, dx=a, w=b - a))
    return out


def layout(sheet, rects):
    """(placements [(u, v)] per piece, CLUT texel (tx, ty)) on a 256 x 256 index sheet. Deterministic: largest piece
    first, first free position in row order. u + w and v + h stay below 256 (u8 texture coordinates)."""
    art_near = _dilate(sheet > 0, MARGIN)          # our texels keep MARGIN from all existing art
    reserved = np.zeros(sheet.shape, bool)
    for _, u, v, w, h in rects:
        reserved[max(0, v - MARGIN):v + h + MARGIN, max(0, u - MARGIN):u + w + MARGIN] = True
    nonzero = sheet > 0
    taken = np.zeros(sheet.shape, bool)            # our pieces' rectangles so far
    ps = pieces()
    places = {}
    for i in sorted(range(len(ps)), key=lambda i: (-ps[i]['bitmap'].size, i)):
        bm = ps[i]['bitmap']; h, w = bm.shape; ink = bm > 0
        for v in range(0, 255 - h + 1):
            for u in range(0, 255 - w + 1):
                box = (slice(v, v + h), slice(u, u + w))
                if nonzero[box].any() or taken[box].any():
                    continue
                if (ink & (reserved[box] | art_near[box])).any():
                    continue
                places[i] = (u, v); taken[box] = True
                break
            else:
                continue
            break
        else:
            raise ValueError(f'no free texels for piece {i} of letter {ps[i]["letter"]} ({w} x {h})')
    # the CLUT: one row of 64 zero, unreserved, unused texels at x = 0, 64, 128, 192
    occupied = taken | nonzero | reserved | art_near
    for ty in range(255, -1, -1):
        for tx in (192, 128, 64, 0):
            if not occupied[ty, tx:tx + 64].any():
                return [places[i] for i in range(len(ps))], (tx, ty)
    raise ValueError('no room for the CLUT row')


@lru_cache(maxsize=1)
def placed_sheet():
    """The new sheet indices, the placements and the CLUT texel, from the retail sheet."""
    _, sheet, rects = retail_inputs()
    places, (tx, ty) = layout(sheet, rects)
    out = sheet.copy()
    for P, (u, v) in zip(pieces(), places):
        bm = P['bitmap']; h, w = bm.shape
        if out[v:v + h, u:u + w].any():
            raise AssertionError('a letter would cover existing art')
        out[v:v + h, u:u + w] = bm
    _, pal = art()
    words = np.array(pal, np.uint16)               # 16 colours = 16 VRAM words = 64 texels of the row
    nib = np.zeros(64, np.uint8)
    for k, c in enumerate(words):
        for j in range(4):
            nib[k * 4 + j] = (int(c) >> (4 * j)) & 15
    out[ty, tx:tx + 64] = nib
    return out, places, (tx, ty)


def clut_word(tx, ty):
    x, y = SHEET_VRAM[0] + tx // 4, SHEET_VRAM[1] + ty
    assert x % 16 == 0
    return y << 6 | x >> 4


def header_text():
    _, places, (tx, ty) = placed_sheet()
    lines = ['/* show_stealer_data.h -- GENERATED by tools/show_stealer.py: do not edit. NEW CE (2026-11-26).',
             ' * SHOW STEALER! on the combo-word sheet (HUD pack child 3, g_HudSprites[2], 4-bit page VRAM 576,256).',
             ' * Letters: x, y = the letter rectangle top left in the layout box (STEALER_ART_W x _H, laid out with the retail',
             ' * letter spacing tools/show_stealer.py spacing()), w, h its size.',
             ' * Pieces: horizontal slices of a letter, at (u, v) on the sheet, w x h, placed at (ox, oy)',
             ' * inside the letter rectangle. CLUT: its own row inside the sheet.',
             ' * Shards (the exit, 2026-11-26): columns of a piece, from its column dx, w wide. */',
             '#ifndef SHOW_STEALER_DATA_H', '#define SHOW_STEALER_DATA_H',
             f'#define STEALER_ART_W {box()[0]}', f'#define STEALER_ART_H {box()[1]}',
             f'#define STEALER_LETTERS {len(letters())}',
             f'#define STEALER_PIECES {len(places)}',
             f'#define STEALER_SHARDS {len(shards())}',
             f'#define STEALER_CLUT 0x{clut_word(tx, ty):04X}u   /* VRAM {SHEET_VRAM[0] + tx // 4},{SHEET_VRAM[1] + ty} */',
             'typedef struct StealerLetter { u8 x, y, w, h; } StealerLetter;',
             'typedef struct StealerPiece { u8 letter, u, v, w, h, ox, oy, pad; } StealerPiece;',
             'typedef struct StealerShard { u8 piece, dx, w; } StealerShard;   /* the exit: a column of a piece */',
             'static const StealerLetter StealerLetters[STEALER_LETTERS] = {']
    for L in letters():
        h, w = L['bitmap'].shape
        lines.append(f'    {{{L["x0"]}, {L["y0"]}, {w}, {h}}},')
    lines += ['};', 'static const StealerPiece StealerPieces[STEALER_PIECES] = {']
    for P, (u, v) in zip(pieces(), places):
        h, w = P['bitmap'].shape
        lines.append(f'    {{{P["letter"]}, {u}, {v}, {w}, {h}, {P["ox"]}, {P["oy"]}, 0}},')
    lines += ['};', 'static const StealerShard StealerShards[STEALER_SHARDS] = {']
    lines += [f'    {{{d["piece"]}, {d["dx"]}, {d["w"]}}},' for d in shards()]
    lines += ['};', '#endif', '']
    return '\n'.join(lines)


def install(archive):
    """Build step (tools/build.py, after hud_hints): same-size replacement of HUD pack child 3's pixels."""
    parts = _kids(archive)
    hud = _kids(parts[HUD_ENTRY])
    tim = bytearray(hud[SHEET_CHILD])
    px, _, xy, pix_at = read_tim4(bytes(tim))
    _, retail_sheet, _ = retail_inputs()
    if xy != SHEET_VRAM or (px != retail_sheet).any():
        raise ValueError('HUD pack child 3 is not the retail combo-word sheet (edited elsewhere?)')
    if not HEADER.is_file() or HEADER.read_text() != header_text():
        raise ValueError('decomp/game_flow/match_judge/show_stealer_data.h is stale: run tools/show_stealer.py')
    sheet, places, clut = placed_sheet()
    tim[pix_at:] = bytes((sheet[:, ::2] | (sheet[:, 1::2] << 4)).flatten())
    assert len(tim) == len(hud[SHEET_CHILD])
    out = bytearray(archive)
    row = struct.unpack_from('<I', archive, 8 + 8 * HUD_ENTRY)[0]
    child = struct.unpack_from('<I', parts[HUD_ENTRY], 8 + 8 * SHEET_CHILD)[0]
    out[row + child:row + child + len(tim)] = tim
    return bytes(out), dict(letters=[list(p) for p in places], clut_texel=list(clut),
                            clut_vram=[SHEET_VRAM[0] + clut[0] // 4, SHEET_VRAM[1] + clut[1]],
                            art_sha256=hashlib.sha256(ART.read_bytes()).hexdigest(),
                            sheet_sha256=hashlib.sha256(bytes(tim)).hexdigest(),
                            source_sha256=hashlib.sha256(Path(__file__).read_bytes()).hexdigest())


def preview():
    from PIL import Image, ImageDraw
    import tim2png
    sheet, places, (tx, ty) = placed_sheet()
    _, pal = art()
    retail_pal = list(struct.unpack_from('<16H', _kids(_kids(retail_inputs()[0])[HUD_ENTRY])[SHEET_CHILD], 20))
    S = 3
    rgb_r = np.array([tim2png.c16(c)[:3] for c in retail_pal], np.uint8)
    rgb_a = np.array([tim2png.c16(c)[:3] for c in pal], np.uint8)
    base = rgb_r[sheet]
    ours = np.zeros((256, 256), bool)
    for P, (u, v) in zip(pieces(), places):
        h, w = P['bitmap'].shape
        ours[v:v + h, u:u + w] |= P['bitmap'] > 0
    base[ours] = rgb_a[sheet[ours]]
    base[sheet == 0] = (40, 40, 40)
    im = Image.fromarray(base).resize((256 * S, 256 * S), Image.NEAREST)
    d = ImageDraw.Draw(im)
    for _, u, v, w, h in retail_rects(retail_inputs()[0]):
        d.rectangle((u * S, v * S, (u + w) * S - 1, (v + h) * S - 1), outline=(120, 120, 40))
    for P, (u, v) in zip(pieces(), places):
        h, w = P['bitmap'].shape
        d.rectangle((u * S, v * S, (u + w) * S - 1, (v + h) * S - 1), outline=(255, 60, 60))
    d.rectangle((tx * S, ty * S, (tx + 64) * S - 1, (ty + 1) * S - 1), outline=(60, 255, 60))
    # the word reassembled from the sheet (pieces at their art positions)
    word = Image.new('RGB', (box()[0] * 4, box()[1] * 4), (64, 44, 32))
    for P, (u, v) in zip(pieces(), places):
        L = letters()[P['letter']]
        h, w = P['bitmap'].shape
        bm = sheet[v:v + h, u:u + w]
        a = Image.fromarray(rgb_a[bm]).resize((w * 4, h * 4), Image.NEAREST)
        m = Image.fromarray(((bm > 0) * 255).astype(np.uint8)).resize(a.size, Image.NEAREST)
        word.paste(a, ((L['x0'] + P['ox']) * 4, (L['y0'] + P['oy']) * 4), m)
    out = Image.new('RGB', (im.width, im.height + word.height + 10), (20, 20, 20))
    out.paste(im, (0, 0)); out.paste(word, (0, im.height + 10))
    PREVIEW.parent.mkdir(parents=True, exist_ok=True)
    out.save(PREVIEW)


if __name__ == '__main__':
    text = header_text()
    HEADER.write_text(text, newline='\n')
    preview()
    _, places, clut = placed_sheet()
    print(len(places), 'pieces', places, 'clut texel', clut, 'word', hex(clut_word(*clut)))
    print('wrote', HEADER, 'and', PREVIEW)
