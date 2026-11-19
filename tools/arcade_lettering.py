"""Arcade stage-select song-title lettering (NEW CE asset tool, 2026-11-13).

"Bust A Move 2 Dance Tengoku Mix" (MAME bam2) shows the selected song's name at the bottom
left of its stage select: cyan capitals, 14 rows tall, one 4bpp TIM per song at VRAM (640,399)
in mask ROM mtr-bam-a02 (banked 0x751EE0.., CLUT (640,510): a linear ramp from transparent
index 0 to full cyan 73A0 at 15). The user chose this style for the in-match song title
(2026-11-13). Songs the arcade has are taken from its strips unchanged; the others are
lettered here from glyphs cut out of those strips (one sample per clean column run, split at
the faintest column where letters touch, as tools/bgm_lettering.py does). Characters no
strip contains (1 2 F J) are drawn from Arial Bold at the strips' cap height.

Coverage arrays are (14, w), 0..1, on the strips' baseline.

    python tools/arcade_lettering.py inventory
    python tools/arcade_lettering.py preview OUT.png "TEXT" ...
"""
import hashlib
import struct
import sys
from collections import defaultdict
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import bgm_lettering as B

ROM = ROOT / 'roms/Windy Fairy - BAM2 MAME/roms/bam2/mtr-bam-a02.u24'
ROM_SHA256 = 'fda928fcb7e1a2f4975e8a53394f7c21f45bb59dec2851eb0ef474426cbdba08'
BANK = 0x400000                      # banked offsets below are in the a01..a10 concatenation
# Arcade title strips (the (640,399) set) and what they say. 0x75505C is "DOC" + Hangul: only
# its first 27 columns (D O C, touching) are used (CROP).
STRIPS = {0x751EE0: 'HERE COMES TROUBLE', 0x7522F4: 'MAGIC TOWER', 0x75259C: 'GOT TO BE HAPPY',
          0x752AD0: 'HIZASHINO OKUNO HAPPY HEART', 0x75306C: 'HELLO! KETTY-N',
          0x753368: 'LET THE MUSIC TAKE CONTROL', 0x753B04: 'ALLEGRETTO BREAK',
          0x753EA8: 'THE HEAT IS ON', 0x754318: 'MOON LIGHT PARTY', 0x754980: 'ZOMBIE HOPPER',
          0x755A34: 'LOVE IS', 0x75505C: 'DOC'}
CROP = {0x75505C: 27}
# Strips used whole and never as glyph sources (2026-11-18, arcade songs): the five alternate titles of the
# Japan/English set (mixed case at VRAM 704,399, their own CLUT) and the Korean set's Hangul titles. Which stage each
# belongs to was read off the arcade's own stage select (notes/arcade_songs_20261118/runtime/d1_*): NEO HEAT Dragon
# Breaker, NEO COMET BLADE, NEO KELLY Debt Girl, NEO SHORTY Cookie Cookie, NEO BIO Over Shade.
WHOLE = {0x751BC8: 'Dragon Breaker', 0x754188: 'BLADE', 0x7528EC: 'Debt Girl', 0x7546A0: 'Cookie Cookie',
         0x7538B0: 'Over Shade',
         0x754D04: '많이많이', 0x754EE8: '우리는', 0x75505C: 'DOC와 춤을', 0x7552CC: '여름 이야기', 0x755530: '그래',
         0x755650: '3!4!', 0x7557C4: '이브의 경고', 0x755BC4: 'We Are The Future', 0x755EDC: '행복'}
MIXED = (0x751BC8, 0x7528EC, 0x7546A0, 0x7538B0)   # glyph sources for mixed-case lettering (MixedLettering)
ROWS = 14
BASE = 10                            # baseline row (last solid row of capitals) in every strip
FALLBACK_FONT = 'C:/Windows/Fonts/arialbd.ttf'


def rom():
    data = ROM.read_bytes()
    if hashlib.sha256(data).hexdigest() != ROM_SHA256:
        raise ValueError(f'{ROM.name} is not the bam2 mask ROM this tool was written for')
    return data


def tim(data, at):
    """(indices HxW, CLUT row 0) of a 4bpp TIM with one CLUT row."""
    magic, flags = struct.unpack_from('<II', data, at)
    if (magic, flags) != (16, 8):
        raise ValueError(f'no 4bpp TIM at {at:X}')
    size, _, _, cw, ch = struct.unpack_from('<I4H', data, at + 8)
    clut = [int(c) for c in np.frombuffer(data[at + 20:at + 20 + 32], '<u2')]
    p = at + 8 + size
    size, _, _, words, h = struct.unpack_from('<I4H', data, p)
    raw = np.frombuffer(data[p + 12:p + size], np.uint8).reshape(h, words * 2)
    px = np.empty((h, words * 4), np.uint8); px[:, ::2], px[:, 1::2] = raw & 15, raw >> 4
    return px, clut


def strip(offset, data=None):
    """Arcade indices (ROWS x w, 0 = transparent .. 15 = full cyan), cropped to its ink."""
    px, _ = tim(data or rom(), offset - BANK)
    if px.shape[0] < ROWS:
        px = np.pad(px, ((0, ROWS - px.shape[0]), (0, 0)))
    px = px[:ROWS]
    if offset in CROP:                               # columns before the Hangul
        px = px[:, :CROP[offset]]
    xs = np.flatnonzero(px.any(axis=0))
    px = px[:, xs[0]:xs[-1] + 1]
    # Same baseline for every strip: the last row of solid ink sits on row BASE (the DOC
    # strip is drawn two rows lower than the others).
    solid = np.flatnonzero((px >= 12).sum(axis=1) >= 3)
    return np.roll(px, BASE - solid[-1], axis=0)


def whole(offset, data=None):
    """A WHOLE strip as shared-palette indices (ROWS x w), at its own rows (no baseline roll: the Hangul fills all 14
    rows and the mixed-case titles have descenders), cropped to its ink columns. A strip with its own CLUT (the
    mixed-case set) is mapped index by index to the shared ramp entry of the nearest colour, so it looks as the
    arcade draws it."""
    data = data or rom()
    px, clut = tim(data, offset - BANK)
    shared = palette()
    if clut != shared:
        g = lambda c: (c >> 5 & 31) + (c >> 10 & 31)
        lut = np.array([0] + [min(range(1, 16), key=lambda k: abs(g(shared[k]) - g(c))) for c in clut[1:]], np.uint8)
        px = lut[px]
    if px.shape[0] < ROWS:
        px = np.pad(px, ((0, ROWS - px.shape[0]), (0, 0)))
    px = px[:ROWS]
    xs = np.flatnonzero(px.any(axis=0))
    return px[:, xs[0]:xs[-1] + 1]


def palette():
    """The strips' shared CLUT row (checked equal for every strip)."""
    data = rom()
    rows = {tuple(tim(data, o - BANK)[1]) for o in STRIPS}
    if len(rows) != 1:
        raise ValueError('arcade title strips no longer share one CLUT')
    return list(rows.pop())


def text_of(offset):
    return STRIPS[offset]


def _widths(cap):
    from PIL import ImageFont
    f = ImageFont.truetype(FALLBACK_FONT, 100); hb = f.getbbox('H'); k = cap / (hb[3] - hb[1])
    return lambda ch: max(1.0, (f.getbbox(ch)[2] - f.getbbox(ch)[0]) * k)


def modal_glyph(arrs):
    """Per-pixel median of the samples with the commonest width (ties: the wider)."""
    widths = [a.shape[1] for a in arrs]
    w = max(set(widths), key=lambda v: (widths.count(v), v))
    return np.median(np.stack([a for a in arrs if a.shape[1] == w]), axis=0)


def metrics(glyphs, capital='H'):
    h = B.median_glyph(glyphs[capital])
    ys = np.flatnonzero((h > .5).any(axis=1))
    return dict(base=int(ys[-1]), cap=int(ys[-1] - ys[0] + 1),
                stem=float(h[ys[0] + 2:ys[-1] - 1, :].sum(axis=1).mean() / 2))


def synth(ch, m):
    """A missing character from Arial Bold, its cap height the strips' and its ink scaled to
    the strips' stem weight."""
    from PIL import Image, ImageDraw, ImageFont
    SS = 8
    probe = ImageFont.truetype(FALLBACK_FONT, 100); hb = probe.getbbox('H')
    f = ImageFont.truetype(FALLBACK_FONT, int(round(100 * m['cap'] / (hb[3] - hb[1]) * SS)))
    top = f.getbbox('H')
    def draw(c):
        w = int(f.getlength(c)) + 4 * SS
        img = Image.new('L', (w, ROWS * SS), 0)
        ImageDraw.Draw(img).text((2 * SS, (m['base'] + 1) * SS - top[3]), c, font=f, fill=255)
        return np.asarray(img.resize((w // SS, ROWS), Image.BOX), float) / 255
    hh = draw('H'); ys = np.flatnonzero((hh > .5).any(axis=1))
    stem = float(hh[ys[0] + 2:ys[-1] - 1, :].sum(axis=1).mean() / 2)
    a = np.clip(draw(ch) * max(1.0, m['stem'] / stem), 0, 1)
    xs = np.flatnonzero((a > .02).any(axis=0))
    return a[:, xs[0]:xs[-1] + 1]


class Lettering:
    SOURCES = None                      # {offset: text}; None = STRIPS
    REFERENCE = 0x753EA8                # a strip whose ink height is the cap height (THE HEAT IS ON)
    CAPITAL = 'H'                       # the glyph metrics() measures

    def cut(self, offset, data):
        return strip(offset, data)

    def __init__(self):
        data = rom()
        clean, split, gaps, spaces = defaultdict(list), defaultdict(list), [], []
        first = self.cut(self.REFERENCE, data) / 15
        ys = np.flatnonzero((first > .5).any(axis=1))
        width = _widths(ys[-1] - ys[0] + 1)
        for off, text in (self.SOURCES or STRIPS).items():
            cov = self.cut(off, data) / 15
            B._cov_now[0] = cov
            a = B.align(text, B.runs(cov), width)
            if a is None:                            # tight word gaps: other strips have its letters
                self.skipped = getattr(self, 'skipped', []) + [text]
                continue
            idxs = [i for i, t in enumerate(text) if t != ' ']
            for k, (ch, x0, x1, was_split) in enumerate(a):
                (split if was_split else clean)[ch].append(cov[:, x0:x1])
                if k:
                    if text[idxs[k] - 1] == ' ':
                        spaces.append(x0 - a[k - 1][2])
                    else:
                        gaps.append(B.optical(cov[:, a[k - 1][1]:a[k - 1][2]], cov[:, x0:x1], x0 - a[k - 1][2]))
        # All samples, clean runs and splits alike: a single mislabelled run (an I stuck to a C)
        # is outvoted by the per-pixel median of the commonest width.
        self.samples = {ch: clean[ch] + split[ch] for ch in set(clean) | set(split)}
        self.glyph = {ch: modal_glyph(v) for ch, v in self.samples.items()}
        self.m = metrics(self.samples, self.CAPITAL)
        self.gap = int(np.median(gaps)); self.space = int(np.median(spaces))
        self.synthetic = set()

    def get(self, ch):
        if ch not in self.glyph:
            self.glyph[ch] = synth(ch, self.m); self.synthetic.add(ch)
        return self.glyph[ch]

    def render(self, text):
        cols, x = [], 0
        for i, ch in enumerate(text):
            if ch == ' ':
                continue
            g = self.get(ch)
            if cols:
                if text[i - 1] == ' ':
                    x += self.space
                else:
                    off = -3
                    while B.optical(cols[-1][1], g, off) < self.gap:
                        off += 1
                    x += off
            cols.append((x, g)); x += g.shape[1]
        shift = -min(0, min(c[0] for c in cols))
        out = np.zeros((ROWS, x + shift))
        for x0, g in cols:
            out[:, x0 + shift:x0 + shift + g.shape[1]] = np.maximum(out[:, x0 + shift:x0 + shift + g.shape[1]], g)
        return out


class MixedLettering(Lettering):
    """Mixed-case lettering in the alternate titles' style (2026-11-18: "Unknown", the arcade's sixth alternate, which
    has no strip). The mixed-case font's glow joins most letters, so the run alignment Lettering uses mislabels them;
    the glyphs are cut by hand from clean column runs at the strips' own rows (CUTS: strip, x0, x1; checked against
    the strip images in notes/arcade_songs_20261118). Letters none of them has (U, w) fall back to synth() at the
    strips' cap height and stem weight."""
    CUTS = {'D': (0x751BC8, 0, 8), 'B': (0x751BC8, 48, 57), 'a': (0x751BC8, 70, 76), 'k': (0x7546A0, 25, 31),
            'e': (0x751BC8, 85, 91), 'r': (0x751BC8, 92, 97), 'o': (0x7546A0, 17, 24), 'C': (0x7546A0, 47, 56),
            'i': (0x7546A0, 32, 34), 'O': (0x7538B0, 0, 9), 'S': (0x7538B0, 35, 43), 'h': (0x7538B0, 44, 50),
            'd': (0x7538B0, 58, 65), 'g': (0x751BC8, 21, 28), 'n': (0x751BC8, 36, 43)}   # n: the second half of "on"
    SPLIT = {}                          # {letter: the letter before it in the same cut}: keep what follows the faintest column

    def __init__(self):
        data = rom()
        self.glyph, self.samples = {}, {}
        for ch, (off, x0, x1) in self.CUTS.items():
            cov = whole(off, data)[:, x0:x1] / 15
            if ch in self.SPLIT:
                w = self.CUTS[self.SPLIT[ch]][2] - self.CUTS[self.SPLIT[ch]][1]
                col = cov.sum(axis=0)
                cut = w - 2 + int(np.argmin(col[w - 2:w + 3]))
                cov = cov[:, cut + 1:]
            self.glyph[ch] = cov
            self.samples[ch] = [cov]
        self.m = metrics(self.samples, 'D')
        cookie = whole(0x7546A0, data) / 15
        self.gap = int(round(B.optical(cookie[:, 17:24], cookie[:, 25:31], 25 - 24)))
        over = whole(0x7538B0, data) / 15
        self.space = 35 - 30                # "Over Shade": r ends at 30, S starts at 35
        self.synthetic = set()


HANGUL_FONT = 'C:/Windows/Fonts/malgunbd.ttf'
HANGUL = (0x754D04, 0x754EE8, 0x7552CC, 0x755530, 0x7557C4, 0x755EDC)   # the all-Hangul strips (metrics sources)


class HangulLettering:
    """Hangul titles the arcade has no strip for (2026-11-19: Pander's and Robo-Z's Korean songs, titles from the user and
    the wiki). The arcade's Hangul is a bitmap font with nothing to cut a new syllable from, so each syllable is drawn from
    Malgun Gothic Bold, fitted to the Hangul strips: the same ink rows (syllable box height and top), the same stem weight,
    the same syllable pitch and word space (measured from HANGUL), coverage in sixteenths like every strip."""
    SS = 8

    def __init__(self):
        data = rom()
        tops, bottoms, pitches, spaces, stems = [], [], [], [], []
        for off in HANGUL:
            px = whole(off, data) / 15
            ys = np.flatnonzero((px > .5).any(axis=1))
            tops.append(ys[0]); bottoms.append(ys[-1])
            text = WHOLE[off].replace(' ', '')
            words = WHOLE[off].split(' ')
            ink = np.flatnonzero((px > .02).any(axis=0))
            gaps = [ink[i + 1] - ink[i] for i in range(len(ink) - 1) if ink[i + 1] - ink[i] > 1]
            space = max(gaps) - 1 if len(words) > 1 else None
            if space is not None:
                spaces.append(space)
            width = px.shape[1] - (space or 0)
            pitches.append(width / len(text))
            rows = (px > .5).sum(axis=1)
            stems.append(float(np.median(rows[rows > 0])))
        self.top, self.bottom = int(np.median(tops)), int(np.median(bottoms))
        self.pitch = float(np.median(pitches))
        self.space = int(round(np.median(spaces))) if spaces else 5
        self.m = dict(top=self.top, bottom=self.bottom, pitch=round(self.pitch, 2), space=self.space)

    def syllable(self, ch):
        from PIL import Image, ImageDraw, ImageFont
        SS = self.SS
        h = self.bottom - self.top + 1
        f = ImageFont.truetype(HANGUL_FONT, 100)
        bb = f.getbbox('한')                                 # a full-height syllable sets the scale
        size = int(round(100 * h / (bb[3] - bb[1]) * SS))
        f = ImageFont.truetype(HANGUL_FONT, size)
        bb = f.getbbox(ch); ref = f.getbbox('한')
        w = bb[2] - bb[0] + 2 * SS
        img = Image.new('L', (w, ROWS * SS), 0)
        # A 1/8 px stroke and a contrast curve give the strips' bold 2-px strokes while dense syllables (름 발 명 택)
        # keep their gaps; a 2/8 px stroke matched the total ink better but clogged them (previews compared 2026-11-19).
        ImageDraw.Draw(img).text((SS - bb[0], self.top * SS - ref[1]), ch, font=f, fill=255, stroke_width=1, stroke_fill=255)
        a = np.asarray(img.resize((max(1, w // SS), ROWS), Image.BOX), float) / 255
        a = np.clip((a - .2) / .45, 0, 1)
        xs = np.flatnonzero((a > .02).any(axis=0))
        return a[:, xs[0]:xs[-1] + 1]

    def render(self, text):
        cols, x = [], 0.0
        for ch in text:
            if ch == ' ':
                x += self.space
                continue
            g = self.syllable(ch)
            cols.append((int(round(x + (self.pitch - g.shape[1]) / 2)), g))
            x += self.pitch
        width = max(c[0] + c[1].shape[1] for c in cols)
        out = np.zeros((ROWS, width))
        for x0, g in cols:
            out[:, x0:x0 + g.shape[1]] = np.maximum(out[:, x0:x0 + g.shape[1]], g)
        xs = np.flatnonzero((out > .02).any(axis=0))
        return out[:, xs[0]:xs[-1] + 1]


def indices(cov):
    """Coverage -> arcade indices 0..15."""
    return np.clip(np.round(cov * 15), 0, 15).astype(np.uint8)


if __name__ == '__main__':
    L = Lettering()
    if sys.argv[1] == 'inventory':
        print('metrics', L.m, 'gap', L.gap, 'space', L.space)
        print('from strips:', ''.join(sorted(L.samples)))
        for off, text in STRIPS.items():
            if off not in CROP:
                print(f'{text:30s} arcade {strip(off).shape[1]:3d} lettered {L.render(text).shape[1]:3d}')
    elif sys.argv[1] == 'preview':
        from PIL import Image
        texts = sys.argv[3:]
        rows = [L.render(t) for t in texts]
        pal = np.array([((c & 31) * 8, (c >> 5 & 31) * 8, (c >> 10 & 31) * 8) for c in palette()], np.uint8)
        W = max(r.shape[1] for r in rows) + 8
        sheet = np.zeros((ROWS * len(rows) + 4 * len(rows), W, 3), np.uint8)
        for i, r in enumerate(rows):
            sheet[i * (ROWS + 4):i * (ROWS + 4) + ROWS, 4:4 + r.shape[1]] = pal[indices(r)]
        Image.fromarray(sheet).resize((W * 4, sheet.shape[0] * 4), Image.NEAREST).save(sys.argv[2])
        print('synthetic:', ''.join(sorted(L.synthetic)), [r.shape[1] for r in rows])
