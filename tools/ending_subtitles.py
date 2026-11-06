"""English ending subtitles: render the English script into the ending text pages (NEW CE tool, 2026-11-05).

How the original game shows ending subtitles (USA, decompiled from overlay #3, see
decomp/endings/README.md and notes/ENDING_SUBTITLES.md):
  * Ending script slot 3 (table 0x80099EAC + 3 * 0x48, per character) is a list of 16-byte events
    {u32 start, s16 x, s16 y, u8 type, u8 image, u8 blend, u8 pad, s32 duration}, ended by start < 0.
    Type 4 shows `image` of the winner's image list at (x, y) from start to start + duration.
  * Image list 0x8009A1A0[character] -> entries {sprite records *, s32 count}. A sprite record is 16 bytes
    {texture descriptor *, u8 u, u8 v, u16 w, u16 h, s16 dx, s16 dy, u16 pad}; the draw loop
    0x800934F0..0x80093624 emits one textured sprite per record at (x + dx, y + dy) with (u, v, w, h)
    inside the descriptor's texture. count <= 0 draws nothing.
  * The textures are 4bpp 256x256 (or 128x256) "text pages" in the character's ending banks
    (bank files 0x80099C24, descriptor lists 0x80099CFC). The Japanese text is pre-drawn into them.

This tool keeps every event (so no subtitle box is added or removed) and rewrites, per character:
  * each text page's pixels (same TIM size, same CLUT, same archive offsets),
  * the sprite records of each box (the box's first image draws the whole English block with 1-2 sprites;
    the box's other images get count 0),
using the English box mapping in tools/assets/ending_subtitles/english.json and the CE ending font
(MS Gothic, matched to the retail "FAMILY TV PROGRAM! / DANCING HEROES!" lettering; atlas in
tools/font_assets/ending_msgothic/).

Usage:
  python tools/ending_subtitles.py font          rebuild the glyph atlas from C:/Windows/Fonts/msgothic.ttc
  python tools/ending_subtitles.py preview OUT   write per-character preview sheets (retail archive)
  python tools/ending_subtitles.py plan          write the Studio byte plan (Stage Play, Kitty-N overlays)
  python tools/ending_subtitles.py               apply to BAG2_build/generated/frida_model/BUST2.BIN
Bytes inside BAG2CE_Studio components (overlay #3 'Stage Play', Kitty-N's character overlays) are not written
here: they are applied in the Studio from tools/assets/ending_subtitles/studio_edits.json and exported to
patches/ghidra/edits.json; this tool checks that the export contains exactly those bytes.
"""
import json
import math
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import bust2inv  # noqa: E402

RETAIL = ROOT / 'extracted/USA/BUST2.BIN'
RETAIL_EXE = ROOT / 'extracted/USA/SLUS_011.59'
TARGET = ROOT / 'BAG2_build/generated/frida_model/BUST2.BIN'
SCRIPT = ROOT / 'tools/assets/ending_subtitles/english.json'
FONT_DIR = ROOT / 'tools/font_assets/ending_msgothic'
OUT = ROOT / 'BAG2_build/generated/ending_subtitles'

# ---- retail layout (USA; Confirmed static + runtime, see decomp/endings/README.md) ----
OVL3 = 3                      # BUST2.BIN row of the stage/ending overlay
OVL3_BASE = 0x8008F6C0
BANK_FILES = 0x80099C24       # u16[18][6]
BANK_DESCS = 0x80099CFC       # u32[18][6]
SCRIPT_TABLES = 0x80099EAC    # u32[10][18]
IMAGE_LISTS = 0x8009A1A0      # u32[18]
P1_OVERLAY = 0x80056778       # exe u16[18]: winner -> character overlay row (sub-entry 1 = DBI_)
HOST_OVERLAY = 0x80056808     # exe u16[36]: winner -> host overlay row (sub-entry 0)
STAGE12 = 245                 # TV studio stage overlay row (sub-entry 0)
P1_BASE, HOST_BASE, STAGE_BASE = 0x801CC510, 0x801D3B64, 0x801DB1B8
DESC_SIZE = 0x30

# ---- CE ending font (MS Gothic), fitted to the retail heading on page 314/2 ----
FONT = dict(source='MS Gothic (msgothic.ttc index 0)', em=13.5, x_scale=1.6, advance=10.5, x0=2.0, y0=2.5,
            row=16, supersample=8, cell_w=16, cell_h=16)
# On-screen box: retail boxes start at (32, 170) and grow down to 3 rows (bottom 218); 512-wide display.
BOX_X, BOX_TOP, BOX_BOTTOM, MAX_W = 32, 170, 218, 448
TIGHT_ROW = 12                # line pitch of a 4-line block (see line_pitch)
PIECE_W = 256                 # a sprite cannot cross a 4bpp texture page


# ------------------------------------------------------------------------------------------------
# Font
def font_charset():
    return [chr(c) for c in range(0x20, 0x7F)] + ['\u00b0', '\u00e9', '\u00f3']


def build_font():
    """Rasterise the glyph atlas (needs Windows' MS Gothic; the atlas is committed so builds do not)."""
    from PIL import ImageDraw, ImageFont
    ss = FONT['supersample']
    face = ImageFont.truetype('C:/Windows/Fonts/msgothic.ttc', int(round(FONT['em'] * ss)), index=0)
    half = face.getlength('A')
    cw, ch = FONT['cell_w'], FONT['cell_h']
    chars = font_charset()
    atlas = Image.new('L', (cw * 2, ch * len(chars)))
    for i, c in enumerate(chars):
        scale = FONT['x_scale'] * half / face.getlength(c)        # full-width glyphs share the half-width cell
        g = Image.new('L', (int(face.getlength(c)) + 4 * ss, ch * ss))
        ImageDraw.Draw(g).text((0, 0), c, font=face, fill=255)
        g = g.resize((max(1, int(round(g.width * scale))), g.height), Image.LANCZOS)
        for phase in (0, 1):                                     # pen at .0 and .5 px
            can = Image.new('L', (cw * ss, ch * ss))
            can.paste(g, (int(round((FONT['x0'] % 1 + phase * 0.5) * ss)), int(round(FONT['y0'] * ss))))
            atlas.paste(can.resize((cw, ch), Image.BOX), (phase * cw, i * ch))
    FONT_DIR.mkdir(parents=True, exist_ok=True)
    atlas.save(FONT_DIR / 'atlas.png')
    (FONT_DIR / 'font.json').write_text(json.dumps(dict(FONT, chars=''.join(chars)), indent=1,
                                                   ensure_ascii=True) + '\n')
    print('wrote', FONT_DIR / 'atlas.png', len(chars), 'glyphs')


class Font:
    def __init__(self):
        meta = json.loads((FONT_DIR / 'font.json').read_text())
        atlas = np.asarray(Image.open(FONT_DIR / 'atlas.png'), dtype=np.float32) / 255
        self.m = meta
        cw, ch = meta['cell_w'], meta['cell_h']
        self.glyph = {c: (atlas[i * ch:(i + 1) * ch, :cw], atlas[i * ch:(i + 1) * ch, cw:])
                      for i, c in enumerate(meta['chars'])}

    def width(self, text):
        return int(math.ceil(self.m['x0'] + len(text) * self.m['advance'] + 1))

    def render(self, text, width):
        """Coverage 0..1, row x width."""
        m = self.m
        buf = np.zeros((m['row'], width + m['cell_w'] + 2), np.float32)
        for i, c in enumerate(text):
            if c not in self.glyph:
                raise ValueError(f'character {c!r} (U+{ord(c):04X}) is not in the ending font')
            pen = int(m['x0']) + i * m['advance']
            g = self.glyph[c][1 if pen % 1 else 0]
            x = int(pen)
            np.maximum(buf[:, x:x + g.shape[1]], g, out=buf[:, x:x + g.shape[1]])
        return buf[:, :width]


# ------------------------------------------------------------------------------------------------
# Retail data
class Archive:
    """Item access by (row, sub-entry) path, with absolute offsets into a BUST2.BIN image."""

    def __init__(self, data):
        self.data = data

    def locate(self, row, sub=None):
        off, size = struct.unpack_from('<II', self.data, 8 + 8 * row)
        if sub is None:
            return off, size
        so, ss = struct.unpack_from('<II', self.data, off + 8 + 8 * sub)
        return off + so, ss

    def item(self, row, sub=None):
        o, s = self.locate(row, sub)
        return bytes(self.data[o:o + s])


def tim_layout(b):
    """(clut colours, pixel offset in item, width px, height px) of a 4bpp TIM."""
    flags = struct.unpack_from('<I', b, 4)[0]
    if flags != 8:
        raise ValueError(f'expected a 4bpp TIM with CLUT, flags {flags}')
    ln, cx, cy, cw, chh = struct.unpack_from('<I4H', b, 8)
    clut = struct.unpack_from(f'<{cw}H', b, 20)
    pos = 8 + ln
    _, x, y, w, h = struct.unpack_from('<I4H', b, pos)
    return clut, pos + 12, w * 4, h


class Retail:
    def __init__(self):
        self.arc = Archive(RETAIL.read_bytes())
        self.exe = RETAIL_EXE.read_bytes()[0x800:]
        self.ovl = self.arc.item(OVL3)[12:]

    def exe_u16(self, addr, i):
        return struct.unpack_from('<H', self.exe, addr - 0x80010000 + 2 * i)[0]

    def regions(self, char):
        """[(RAM base, (row, sub), body offset in item)] of the four overlays holding ending data."""
        return [(OVL3_BASE, (OVL3, None)), (P1_BASE, (self.exe_u16(P1_OVERLAY, char), 1)),
                (HOST_BASE, (self.exe_u16(HOST_OVERLAY, char), 0)), (STAGE_BASE, (STAGE12, 0))]

    def where(self, char, addr, n):
        for base, path in self.regions(char):
            body = self.arc.item(*path)[12:]
            if base <= addr and addr + n <= base + len(body):
                return path, 12 + addr - base, body[addr - base:addr - base + n]
        raise ValueError(f'{addr:#x} is in no ending overlay of character {char}')

    def read(self, char, addr, n):
        return self.where(char, addr, n)[2]

    def ow(self, addr):
        return struct.unpack_from('<I', self.ovl, addr - OVL3_BASE)[0]

    def character(self, char):
        files = [struct.unpack_from('<H', self.ovl, BANK_FILES - OVL3_BASE + 12 * char + 2 * i)[0] for i in range(6)]
        descs = [self.ow(BANK_DESCS + 24 * char + 4 * i) for i in range(6)]
        p = self.ow(SCRIPT_TABLES + 3 * 0x48 + 4 * char)
        events = []
        while True:
            t, x, y, ty, idx, bl, _, du = struct.unpack('<IhhBBBBi', self.read(char, p, 16))
            if t & 0x80000000:
                break
            if ty == 4:
                events.append(dict(t=t, x=x, y=y, image=idx, dur=du))
            p += 16
        lst = self.ow(IMAGE_LISTS + 4 * char)
        images = []
        for i in range(max(e['image'] for e in events) + 1):
            ptr, n = struct.unpack('<Ii', self.read(char, lst + 8 * i, 8))
            rects = []
            for k in range(n):
                d, u, v, w, h, dx, dy, z = struct.unpack('<IBBHHhhH', self.read(char, ptr + 16 * k, 16))
                # the descriptor lists are packed one after another: the nearest list at or below d owns it
                bank = max((b for b, dl in enumerate(descs) if dl and dl <= d), key=lambda b: descs[b])
                tim, rest = divmod(d - descs[bank], DESC_SIZE)
                if rest or tim >= struct.unpack_from('<I', self.arc.item(files[bank]), 4)[0]:
                    raise ValueError(f'character {char}: descriptor {d:#x} is not a texture of bank {bank}')
                rects.append(dict(desc=d, bank=bank, page=(files[bank], tim), u=u, v=v, w=w, h=h, dx=dx, dy=dy))
            images.append(dict(entry=lst + 8 * i, ptr=ptr, rects=rects))
        boxes = []
        for e in events:
            if boxes and boxes[-1][0]['t'] == e['t']:
                boxes[-1].append(e)
            else:
                boxes.append([e])
        # Slot 5: 8-byte records {u32 time, u8 kind, u8 pad, u16 arg}; kind 3 runs stage command `arg`
        # (dispatcher 0x8009218C); command 3 (0x80092238) loads bank ++counter (0x801C9E92, starts at 1).
        p = self.ow(SCRIPT_TABLES + 5 * 0x48 + 4 * char)
        records = []
        while True:
            rec = self.read(char, p + 8 * len(records), 8)
            if struct.unpack_from('<I', rec)[0] & 0x80000000:
                break
            records.append(rec)
        pages = {}
        for b, f in enumerate(files):
            if not f:
                continue
            for t in range(struct.unpack_from('<I', self.arc.item(f), 4)[0]):
                item = self.arc.item(f, t)
                flags = struct.unpack_from('<I', item, 4)[0]
                pos = 8 + (struct.unpack_from('<I', item, 8)[0] if flags & 8 else 0)
                _, x, y, w, h = struct.unpack_from('<I4H', item, pos)
                pages[(f, t)] = dict(bank=b, vram=(x, y, w, h))
        return dict(files=files, descs=descs, images=images, boxes=boxes, slot5=p, records=records, pages=pages)


# ------------------------------------------------------------------------------------------------
# Layout
def wrap(font, text, max_w):
    """Fewest lines that fit max_w, then the narrowest balanced break with that line count."""
    def greedy(limit):
        lines = []
        for para in text.split('\n'):
            cur = ''
            for word in para.split(' '):
                trial = word if not cur else cur + ' ' + word
                if font.width(trial) <= limit or not cur:
                    cur = trial
                else:
                    lines.append(cur)
                    cur = word
            lines.append(cur)
        return lines
    best = greedy(max_w)
    if any(font.width(l) > max_w for l in best):
        raise ValueError(f'a word does not fit {max_w}px: {text!r}')
    limit = max(font.width(l) for l in best)
    while limit > 0:
        trial = greedy(limit - 1)
        if len(trial) > len(best) or any(font.width(l) > limit - 1 for l in trial):
            break
        best, limit = trial, max(font.width(l) for l in trial)
    return best


def line_pitch(count):
    """Row pitch of a block. The game's textbox shows y 168..220: three 16-px rows (ink 173..217). A
    4-line box (2026-11-06 fix: it used to start at y 154, above the box) uses 12-px rows: glyph ink is
    cell rows 3..15, so the block's ink is 49 rows, y 169..217 at the computed top 166."""
    return FONT['row'] if count <= 3 else TIGHT_ROW


def block(font, lines):
    w = max(font.width(l) for l in lines)
    pitch = line_pitch(len(lines))
    cov = np.zeros((pitch * (len(lines) - 1) + FONT['row'], w), np.float32)
    for k, l in enumerate(lines):
        rows = cov[k * pitch:k * pitch + FONT['row']]
        np.maximum(rows, font.render(l, w), out=rows)
    return cov


def pieces_of(cov):
    w = cov.shape[1]
    return [(x, cov[:, x:x + PIECE_W]) for x in range(0, w, PIECE_W)]


class Packer:
    """MaxRects (best short side fit) over a set of pages."""

    def __init__(self, pages):
        self.free = {p: [(0, 0, w, h)] for p, (w, h) in pages.items()}

    def occupy(self, page, x, y, w, h):
        out = []
        for fx, fy, fw, fh in self.free[page]:
            if x >= fx + fw or x + w <= fx or y >= fy + fh or y + h <= fy:
                out.append((fx, fy, fw, fh))
                continue
            if x > fx:
                out.append((fx, fy, x - fx, fh))
            if x + w < fx + fw:
                out.append((x + w, fy, fx + fw - x - w, fh))
            if y > fy:
                out.append((fx, fy, fw, y - fy))
            if y + h < fy + fh:
                out.append((fx, y + h, fw, fy + fh - y - h))
        self.free[page] = [r for r in out if not any(
            r != o and o[0] <= r[0] and o[1] <= r[1] and r[0] + r[2] <= o[0] + o[2] and r[1] + r[3] <= o[1] + o[3]
            for o in out)]

    def place(self, pages, w, h):
        best = None
        for p in pages:
            for fx, fy, fw, fh in self.free[p]:
                if w <= fw and h <= fh:
                    score = (fy, min(fw - w, fh - h), fx)
                    if best is None or score < best[0]:
                        best = (score, p, fx, fy)
        if best is None:
            return None
        _, p, x, y = best
        self.occupy(p, x, y, w, h)
        return p, x, y


def is_bank_load(rec):
    _, kind, _, arg = struct.unpack('<IBBH', rec)
    return kind == 3 and arg == 3


def overlap(a, b):
    ax, ay, aw, ah = a
    bx, by, bw, bh = b
    return ax < bx + bw and bx < ax + aw and ay < by + bh and by < ay + ah


def schedule(info, text_pages, cuts=None):
    """(bank order, slot-5 records) of a CE schedule.

    Retail loads bank 0 at the start (CE ending_initial_bank) and banks 1, 2, ... with each command-3 record
    of script slot 5. The text pages share two VRAM slots: A (512,256) for banks 0, 1, 3, 4 and B (576,256)
    for bank 2 alone. CE regenerates every text page, so only the slots and load times matter:
      * the slot-B bank loads first, at frame 0, and stays resident for the whole ending;
      * the slot-A banks load at `cuts` (box start times; retail times if None), in their retail order;
      * other banks (Heat's bank 5 artwork) keep their retail times.
    Bank table entries are reordered to match (0x80099C24 / 0x80099CFC; read only by the loader
    0x80091F50). Records are re-sorted by time; none is added or removed. The loader's other output,
    0x801C9E68 (last loaded descriptor list), is read only by display type 1, which no ending script uses
    (every DBI_ overlay and the exe scanned)."""
    records = list(info['records'])
    loads = [i for i, r in enumerate(records) if is_bank_load(r)]
    times = {b + 1: struct.unpack_from('<I', records[i])[0] for b, i in enumerate(loads)}
    def pages(b):
        return [m['vram'] for p, m in info['pages'].items() if m['bank'] == b and p in text_pages]
    text = [b for b in times if pages(b)]
    # (Kelly's and Shorty's bank 0 also has a half page in slot B; it is overwritten at frame 0 and unused.)
    lone = [b for b in text if not any(overlap(v, o) for c in text if c != b for v in pages(b) for o in pages(c))]
    if not lone:
        raise ValueError('no lone slot-B text bank')
    s = lone[0]
    slot_a = [b for b in text if b != s]
    other = [b for b in times if b not in text]
    if cuts is None:
        cuts = [times[b] for b in slot_a]
    order = [0, s] + slot_a + other
    when = [0] + list(cuts) + [times[b] for b in other]
    if when != sorted(when):
        raise ValueError(f'load times out of order: {when}')
    template = records[loads[0]][4:]
    out = [r for i, r in enumerate(records) if i not in loads]
    after = 0
    for t in when:
        # The list runs in order while time <= timer, so a record fires at the running maximum of the times
        # up to it (retail lists are not strictly sorted). Insert each load before the first record that fires
        # at or after t: the load fires exactly at t and no other record moves.
        eff = effective(out)
        at = next((i for i in range(after, len(out)) if eff[i] >= t), len(out))
        out.insert(at, struct.pack('<I', t) + template)
        after = at + 1
    others = lambda rs: [e for r, e in zip(rs, effective(rs)) if not is_bank_load(r)]
    if others(out) != others(records):
        raise ValueError('rescheduling would move another slot-5 record')
    return order, out


def effective(records):
    """Frame at which each slot-5 record fires (running maximum of the record times)."""
    out, top = [], 0
    for r in records:
        top = max(top, struct.unpack_from('<I', r)[0])
        out.append(top)
    return out


def residency(info, records, order):
    """{page: (first frame, end frame)} of every bank texture under a schedule (bank i loads order[i])."""
    times = [0] + [e for r, e in zip(records, effective(records)) if is_bank_load(r)]
    when = {order[i]: (i, times[i]) for i in range(len(times))}
    out = {}
    for page, meta in info['pages'].items():
        if meta['bank'] not in when:
            continue
        i, t = when[meta['bank']]
        end = min([when[o['bank']][1] for o in info['pages'].values()
                   if o['bank'] in when and when[o['bank']][0] > i and overlap(meta['vram'], o['vram'])],
                  default=1 << 30)
        out[page] = (t, end)
    return out


def pack_all(char, boxes, texts, info, sizes, text_pages, live, jobs):
    pack = Packer(sizes)
    keep = []
    for box, text in zip(boxes, texts):
        if text is None:
            for e in box:
                for r in info['images'][e['image']]['rects']:
                    pack.occupy(r['page'], r['u'], r['v'], r['w'], r['h'])
                    keep.append(r)
                    s0, s1 = live[r['page']]
                    if not (s0 <= window(box)[0] and window(box)[1] <= s1):
                        raise ValueError(f'character {char}: kept box loses its page under the new schedule')
    for j in sorted(jobs, key=lambda j: (j['events'][0]['t'], -j['cov'].size)):
        t0, t1 = window(j['events'])
        # Fill the page whose residency ends first; the long-lived slot-B page is kept for later boxes.
        cand = sorted((p for p in text_pages if live[p][0] <= t0 and t1 <= live[p][1]), key=lambda p: (live[p][1], p))
        j['spots'] = {}
        for k in sorted(range(len(j['pieces'])), key=lambda k: -j['pieces'][k][1].shape[1]):
            cov = j['pieces'][k][1]
            for page in cand:
                spot = pack.place([page], cov.shape[1], cov.shape[0])
                if spot:
                    break
            else:
                raise ValueError(f'character {char}: no resident page has room for box {j["box"]} '
                                 f'({cov.shape[1]}x{cov.shape[0]}; pages {cand})')
            j['spots'][k] = spot
    return pack, keep


def window(box):
    return box[0]['t'], max(e['t'] + e['dur'] for e in box)


def layout(retail, font, char, texts):
    info = retail.character(char)
    boxes = info['boxes']
    if len(texts) != len(boxes):
        raise ValueError(f'character {char}: {len(texts)} English boxes for {len(boxes)} retail boxes')
    text_pages = {r['page'] for img in info['images'] for r in img['rects']}
    sizes = {p: tuple(info['pages'][p]['vram'][2:]) for p in text_pages}
    sizes = {p: (w * 4, h) for p, (w, h) in sizes.items()}
    # The residency model must explain every retail box before it is trusted with a new schedule.
    live = residency(info, info['records'], list(range(len(info['files']))))
    for bi, box in enumerate(boxes):
        t0, t1 = window(box)
        for e in box:
            for r in info['images'][e['image']]['rects']:
                s0, s1 = live[r['page']]
                if not (s0 <= t0 and t1 <= s1):
                    raise ValueError(f'character {char} box {bi}: retail page {r["page"]} not resident '
                                     f'for {t0}..{t1} ({s0}..{s1}); residency model is wrong')
    jobs = []
    for bi, (box, text) in enumerate(zip(boxes, texts)):
        if text is None:
            continue
        lines = wrap(font, text, MAX_W)
        cov = block(font, lines)
        jobs.append(dict(box=bi, events=box, images=[info['images'][e['image']] for e in box], lines=lines,
                         cov=cov, pieces=pieces_of(cov)))
    # Candidate slot-A load times: retail first, then cuts that balance the English text over the pages.
    starts = sorted({window(b)[0] for b in boxes})
    valid = [t for t in starts if all(window(b)[1] <= t for b in boxes if window(b)[0] < t)]
    text_banks = {info['pages'][p]['bank'] for p in text_pages}
    n_a = sum(1 for b in schedule(info, text_pages)[0][2:] if b in text_banks)
    def balanced(fill):
        cuts, used, cap = [], 0, 65536 * fill
        for j in jobs:
            t = j['events'][0]['t']
            if used + j['cov'].size > cap and len(cuts) < n_a and t in valid and t > (cuts[-1] if cuts else 0):
                cuts.append(t)
                used = 0
            used += j['cov'].size
        return cuts if len(cuts) == n_a else None
    attempts = [None] + [c for c in (balanced(f / 100) for f in range(100, 40, -3)) if c]
    error = None
    for cuts in attempts:
        try:
            order, records = schedule(info, text_pages, cuts)
            live = residency(info, records, order)
            pack, keep = pack_all(char, boxes, texts, info, sizes, text_pages, live, jobs)
            break
        except ValueError as e:
            error = e
    else:
        raise error
    # Sprite records: one pool per character (every image's records except the kept boxes'), allocated in
    # box order. The image lists of all characters are contiguous record runs (checked when allocating).
    kept_imgs = {e['image'] for box, text in zip(boxes, texts) if text is None for e in box}
    pool = sorted(img['ptr'] + 16 * k for i, img in enumerate(info['images']) if i not in kept_imgs
                  for k in range(len(img['rects'])))
    plan = []
    for j in jobs:
        ev = j['events'][0]
        h = j['cov'].shape[0]
        top = min(BOX_TOP, BOX_BOTTOM - h)
        j['rects'] = []
        for k, (x0, cov) in enumerate(j['pieces']):
            page, u, v = j['spots'][k]
            j['rects'].append(dict(page=page, u=u, v=v, w=cov.shape[1], h=cov.shape[0],
                                   dx=BOX_X + x0 - ev['x'], dy=top - ev['y']))
        n = len(j['rects'])
        run, pool = pool[:n], pool[n:]
        if len(run) < n or run != [run[0] + 16 * k for k in range(n)]:
            raise ValueError(f'character {char} box {j["box"]}: no contiguous run of {n} sprite records left')
        j['ptr'] = run[0]
        plan.append(j)
    info['new_records'] = records
    info['order'] = order
    info['cuts'] = cuts
    return info, sizes, keep, plan


def quantise(cov, clut):
    lum = np.array([((c & 31) + ((c >> 5) & 31) + ((c >> 10) & 31)) / 93 for c in clut])
    lum[0] = 0
    choices = np.arange(16)
    return choices[np.abs(cov[..., None] - lum[None, None, :]).argmin(-1)].astype(np.uint8)


# ------------------------------------------------------------------------------------------------
# Output
def page_pixels(retail, page, w, h, keep, plan):
    row, tim = page
    b = retail.arc.item(row, tim)
    clut, pos, _, _ = tim_layout(b)
    old = np.frombuffer(b[pos:pos + w * h // 2], np.uint8)
    old_idx = np.empty(w * h, np.uint8)
    old_idx[0::2], old_idx[1::2] = old & 15, old >> 4
    old_idx = old_idx.reshape(h, w)
    new = np.zeros((h, w), np.uint8)
    for r in keep:
        if r['page'] == page:
            new[r['v']:r['v'] + r['h'], r['u']:r['u'] + r['w']] = old_idx[r['v']:r['v'] + r['h'], r['u']:r['u'] + r['w']]
    for j in plan:
        for k, (x0, cov) in enumerate(j['pieces']):
            rr = j['rects'][k]
            if rr['page'] == page:
                new[rr['v']:rr['v'] + rr['h'], rr['u']:rr['u'] + rr['w']] = quantise(cov, clut)
    return pos, new


def pack4(idx):
    flat = idx.reshape(-1)
    return bytes((flat[0::2] | (flat[1::2] << 4)).astype(np.uint8))


def edits_for(retail, font, char, texts):
    """[(item path, offset in item, old bytes, new bytes)] plus preview data."""
    info, sizes, keep, plan = layout(retail, font, char, texts)
    edits = []
    pages = {}
    for page, (w, h) in sizes.items():
        pos, idx = page_pixels(retail, page, w, h, keep, plan)
        old = retail.arc.item(*page)[pos:pos + w * h // 2]
        edits.append((page, pos, old, pack4(idx)))
        pages[page] = idx
    desc_of = {}
    for b, (f, dl) in enumerate(zip(info['files'], info['descs'])):
        if dl:
            desc_of[f] = dl
    if info['order'] != sorted(info['order']):
        for table, size in ((BANK_FILES, 2), (BANK_DESCS, 4)):
            stride = 6 * size
            old = retail.ovl[table - OVL3_BASE + stride * char:table - OVL3_BASE + stride * (char + 1)]
            vals = [old[size * i:size * (i + 1)] for i in range(6)]
            order = info['order'] + [b for b in range(6) if b not in info['order']]
            new = b''.join(vals[b] for b in order)
            path, off, cur = retail.where(char, table + stride * char, stride)
            edits.append((path, off, cur, new))
    if info['new_records'] != info['records']:
        old_recs = b''.join(info['records'])
        path, off, old = retail.where(char, info['slot5'], len(old_recs))
        edits.append((path, off, old, b''.join(info['new_records'])))
    for j in plan:
        first = j['images'][0]
        recs = b''.join(struct.pack('<IBBHHhhH', desc_of[r['page'][0]] + DESC_SIZE * r['page'][1], r['u'], r['v'],
                                    r['w'], r['h'], r['dx'], r['dy'], 0) for r in j['rects'])
        path, off, old = retail.where(char, j['ptr'], len(recs))
        edits.append((path, off, old, recs))
        for i, img in enumerate(j['images']):
            entry = struct.pack('<Ii', j['ptr'], len(j['rects'])) if i == 0 else struct.pack('<Ii', img['ptr'], 0)
            path, off, old = retail.where(char, img['entry'], 8)
            if old != entry:
                edits.append((path, off, old, entry))
    return edits, info, plan, pages


def host_rows(retail, char):
    """Host-overlay rows the winner table (exe 0x80056808, two 18-entry halves) loads for this winner."""
    return sorted({(retail.exe_u16(HOST_OVERLAY, char), 0), (retail.exe_u16(HOST_OVERLAY, char + 18), 0)})


def p1_rows(retail, char):
    """The winner's P1 character overlays (costume 1 table 0x80056778, costume 2 table 0x800567C0)."""
    rows = [(retail.exe_u16(P1_OVERLAY, char), 1), (retail.exe_u16(P1_OVERLAY + 0x48, char), 1)]
    if len({retail.arc.item(*r) for r in rows}) != 1:
        raise ValueError(f'character {char}: costume overlays differ')
    return rows


WORKSPACE = ROOT / 'BAG2_build/generated/ghidra/workspace.json'
EDITS = ROOT / 'patches/ghidra/edits.json'
STUDIO_PLAN = ROOT / 'tools/assets/ending_subtitles/studio_edits.json'


def studio_components():
    """{(row, sub): component} for every Studio overlay component (their bytes are edited in Ghidra)."""
    out = {}
    for c in json.loads(WORKSPACE.read_text())['components']:
        loc = c['locator']
        if c['file'] == 'BUST2.BIN' and loc['kind'] == 'overlay':
            path = loc.get('path', [loc.get('entry')])
            out[(path[0], path[1] if len(path) > 1 else None)] = c
    return out


def split_studio(edits):
    """(file edits, Studio edits as [{component, project_path, address, old, new}])."""
    comps = studio_components()
    files, studio = [], []
    for path, off, old, new in edits:
        if len(old) != len(new):
            raise ValueError(f'row {path}: unequal edit at {off:#x}')
        c = comps.get(path)
        if c is None:
            files.append((path, off, old, new))
            continue
        body = off - 12
        if body < 0 or body + len(old) > c['size']:
            raise ValueError(f'{c["name"]}: edit at body {body:#x} is outside the Studio program')
        studio.append(dict(component=c['name'], project_path=c['project_path'],
                           address=f'{int(c["base"], 16) + body:08X}', old=old.hex(), new=new.hex()))
    return files, studio


def check_studio(studio):
    """Every Studio byte must already be in the exported edits (patches/ghidra/edits.json)."""
    doc = {c['name']: c for c in json.loads(EDITS.read_text())['components']}
    base = {c['name']: int(c['base'], 16) for c in json.loads(WORKSPACE.read_text())['components']}
    missing = []
    for e in studio:
        c = doc.get(e['component'])
        want = bytes.fromhex(e['new'])
        start = int(e['address'], 16) - base[e['component']]
        have = bytearray(bytes.fromhex(e['old']))
        for ch in (c or {}).get('changes', []):
            a, n = ch['offset'], bytes.fromhex(ch['new'])
            for i in range(len(n)):
                if start <= a + i < start + len(have):
                    have[a + i - start] = n[i]
        if bytes(have) != want:
            missing.append(f'{e["component"]} {e["address"]}')
    return missing


def all_edits(retail, font, script):
    out, report = [], {}
    for key, entry in script.items():
        if key.startswith('_'):
            continue
        char = int(key)
        edits, info, plan, pages = edits_for(retail, font, char, entry['boxes'])
        for path, off, old, new in edits:
            targets = [path]
            if path in host_rows(retail, char):
                targets = host_rows(retail, char)
            if path in p1_rows(retail, char):          # the winner's P1 overlay, per costume
                targets = p1_rows(retail, char)
            for t in targets:
                out.append((t, off, old, new))
        report[key] = dict(name=entry['name'], boxes=[
            dict(box=j['box'], start=j['events'][0]['t'], lines=j['lines'],
                 sprites=[{k: (list(v) if isinstance(v, tuple) else v) for k, v in r.items()} for r in j['rects']])
            for j in plan])
    return out, report


def apply(data, retail, edits):
    arc = Archive(data)
    for (row, sub), off, old, new in edits:
        base, size = arc.locate(row, sub)
        if off + len(old) > size:
            raise ValueError(f'row {row}/{sub}: edit at {off:#x} is past the item end')
        cur = bytes(data[base + off:base + off + len(old)])
        if cur != old:
            raise ValueError(f'row {row}/{sub} +{off:#x}: bytes differ from retail (another generator changed them)')
        data[base + off:base + off + len(new)] = new


def preview(retail, font, script, out):
    """One sheet per character: each box drawn as the game draws it (sprites at their screen offsets)."""
    out = Path(out)
    out.mkdir(parents=True, exist_ok=True)
    for key, entry in script.items():
        if key.startswith('_'):
            continue
        char = int(key)
        edits, info, plan, pages = edits_for(retail, font, char, entry['boxes'])
        clut = {p: tim_layout(retail.arc.item(*p))[0] for p in pages}
        boxes = info['boxes']
        sheet = np.full((len(boxes) * 76, 512, 3), 40, np.uint8)
        rects_of = {j['box']: (j['events'][0], j['rects']) for j in plan}
        for bi, box in enumerate(boxes):
            if bi in rects_of:
                ev, rects = rects_of[bi]
                draws = [(ev, r) for r in rects]
            else:
                draws = [(e, r) for e in box for r in info['images'][e['image']]['rects']]
            for ev, r in draws:
                idx = pages[tuple(r['page'])][r['v']:r['v'] + r['h'], r['u']:r['u'] + r['w']]
                pal = np.array([[((c & 31) * 255 // 31), ((c >> 5 & 31) * 255 // 31), ((c >> 10 & 31) * 255 // 31)]
                                for c in clut[tuple(r['page'])]], np.uint8)
                pal[0] = (0, 0, 0)
                x, y = ev['x'] + r['dx'], bi * 76 + ev['y'] + r['dy'] - 150
                sheet[y:y + r['h'], x:x + r['w']] = pal[idx]
        Image.fromarray(sheet).save(out / f'{key}_{entry["name"]}.png')
        for p, idx in pages.items():
            Image.fromarray((idx * 17).astype(np.uint8)).save(out / f'{key}_page_{p[0]}_{p[1]}.png')
    print('previews in', out)


def main():
    script = json.loads(SCRIPT.read_text(encoding='utf-8'))
    if len(sys.argv) > 1 and sys.argv[1] == 'font':
        build_font()
        return
    retail, font = Retail(), Font()
    if len(sys.argv) > 2 and sys.argv[1] == 'preview':
        preview(retail, font, script, sys.argv[2])
        return
    edits, report = all_edits(retail, font, script)
    edits, studio = split_studio(edits)
    STUDIO_PLAN.write_text(json.dumps(studio, indent=1) + '\n')
    if len(sys.argv) > 1 and sys.argv[1] == 'plan':
        print(f'{len(studio)} Studio edits written to {STUDIO_PLAN}')
        return
    missing = check_studio(studio)
    if missing:
        raise ValueError(f'{len(missing)} Studio edits are not in patches/ghidra/edits.json (first: {missing[0]}). '
                         'Apply tools/assets/ending_subtitles/studio_edits.json in BAG2CE_Studio and export.')
    data = bytearray(TARGET.read_bytes())
    apply(data, retail, edits)
    TARGET.write_bytes(data)
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / 'layout.json').write_text(json.dumps(report, indent=1, ensure_ascii=True) + '\n')
    print(f'English ending subtitles: {len(edits)} guarded edits, {len(report)} characters')


if __name__ == '__main__':
    main()
