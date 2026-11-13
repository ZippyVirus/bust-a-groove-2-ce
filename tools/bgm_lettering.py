"""BGM TEST lettering for songs that have no retail strip (NEW CE asset tool, 2026-11-12).

The retail BGM TEST song names (Options pack entry 11, children 13..24 on both discs) are
hand-made 192x20 4bpp strips, not a font. To letter ported (1st Groove) songs in the same
style, glyphs are cut out of those strips: every one-line strip whose ink splits into one
column run per character gives one sample of each character; the median of the samples is
kept. Characters no strip contains are drawn from Segoe UI Bold, scaled to the strips' cap
and x-height and to their stroke weight (tools/bgm_lettering.py synth). Spacing follows the
strips: the median blank columns between glyphs and at word spaces.

Output: coverage arrays (0..1, 1 = full ink) of shape (20, w) on the strips' baseline, which
tools/song_title.py converts to the same 15-level index ramp the retail strips use.

    python tools/bgm_lettering.py inventory      # which characters come from strips
    python tools/bgm_lettering.py preview OUT.png "text" ...
"""
import sys
from collections import defaultdict
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import song_title as S

# Text of each one-line retail strip (child index -> text), checked against the ink below.
USA_TEXT = {13: 'The Heat is On', 14: 'Here Comes Trouble', 15: 'Magic Tower', 16: 'Got To Be Happy',
            17: 'Moon Light Party', 18: 'Happy Heart In The Sunshine', 19: 'ENKA 1', 20: 'Hello Kitty',
            22: 'ZOMBIE HOPPER', 23: 'ALLEGRETTO BREAK', 24: 'ACID-LINE'}
JPN_TEXT = {14: 'Hear Comes Trouble', 18: 'Hizashi-no-oku-no Happy Heart', 20: 'Hello Kitty-N'}
FALLBACK_FONT = 'C:/Windows/Fonts/segoeuib.ttf'
ROWS = 20


def strips(region):
    blob = (ROOT / 'extracted' / region / 'BUST2.BIN').read_bytes()
    if region == 'USA':
        kids = S.kids(S.kids(blob)[S.OPTIONS_ENTRY])
        return {c: S.tim(kids[c])[0] for c in USA_TEXT}
    # JP entry 11 is stored compressed; its twelve strips are found uncompressed at a fixed stride.
    first = 0xD3D0C
    return {c: S.tim(blob, first + 0x7C0 * (c - 13))[0] for c in JPN_TEXT}


def _cover_table():
    """Coverage of each strip index from the shared palette (0 = ink 3A19, 14 = panel 6B5A, 15 = none)."""
    pal = [int(c) for c in S.tim(S.retail_options()[13])[1][0]]
    rgb = lambda c: np.array([c & 31, c >> 5 & 31, c >> 10 & 31], float)
    ink, panel = rgb(pal[0]), rgb(pal[14])
    span = (panel - ink)[1:].sum()
    t = [min(1.0, max(0.0, (panel - rgb(pal[i]))[1:].sum() / span)) for i in range(15)] + [0.0]
    return np.array(t)


COVER = _cover_table()


def coverage(px):
    return COVER[px]


def runs(cov):
    ink = (cov > 0.02).any(axis=0)
    out, x = [], 0
    while x < len(ink):
        if ink[x]:
            s = x
            while x < len(ink) and ink[x]:
                x += 1
            out.append((s, x))
        else:
            x += 1
    return out


def _expected_widths():
    """Ink width of each character in the fallback font at the strips' cap height (strip 13)."""
    from PIL import Image, ImageDraw, ImageFont
    cov = coverage(strips('USA')[13])
    ys = np.flatnonzero((cov > .5).any(axis=1))
    cap = ys[-1] - ys[0] + 1
    probe = ImageFont.truetype(FALLBACK_FONT, 100); hb = probe.getbbox('H')
    f = ImageFont.truetype(FALLBACK_FONT, 100)
    k = cap / (hb[3] - hb[1])
    def width(ch):
        bb = f.getbbox(ch)
        return max(1.0, (bb[2] - bb[0]) * k)
    return width


def split_run(cov, x0, x1, widths):
    """Cut columns x0..x1 into len(widths) glyphs at the faintest column near each expected cut."""
    col = cov[:, x0:x1].sum(axis=0)
    total = sum(widths); W = x1 - x0
    cuts, acc = [], 0.0
    for w in widths[:-1]:
        acc += w
        e = int(round(acc * W / total))
        lo, hi = max(1, e - 3), min(W - 1, e + 3)
        if cuts:
            lo = max(lo, cuts[-1] + 2)
        if lo >= hi:
            return None
        cuts.append(lo + int(np.argmin(col[lo:hi + 1])))
    edges = [0] + cuts + [W]
    return [(x0 + edges[i], x0 + edges[i + 1]) for i in range(len(widths))]


def align(text, r, width):
    """Assign column runs to the characters of text (runs never span a space).
    Returns [(char, x0, x1, split)] or None."""
    words = text.split(' ')
    # runs separated from the next by a word gap: the widest gaps, one per space
    gaps = sorted(range(len(r) - 1), key=lambda i: r[i + 1][0] - r[i][1], reverse=True)[:len(words) - 1]
    groups, start = [], 0
    for g in sorted(gaps) + [len(r) - 1]:
        groups.append(r[start:g + 1]); start = g + 1
    if len(groups) != len(words):
        return None
    out = []
    for word, rr in zip(words, groups):
        n, m = len(word), len(rr)
        if m > n:
            return None
        # DP: runs i.. take chars j..; cost = |run width - expected|
        INF = 1e9
        best = [[INF] * (n + 1) for _ in range(m + 1)]; back = {}
        best[0][0] = 0
        for i in range(m):
            W = rr[i][1] - rr[i][0]
            for j in range(n):
                if best[i][j] >= INF:
                    continue
                for k in range(1, n - j + 1):
                    e = sum(width(c) for c in word[j:j + k])
                    c2 = best[i][j] + abs(W - e) / e
                    if c2 < best[i + 1][j + k]:
                        best[i + 1][j + k] = c2; back[(i + 1, j + k)] = k
        if best[m][n] >= INF:
            return None
        ks, i, j = [], m, n
        while i:
            k = back[(i, j)]; ks.append(k); i -= 1; j -= k
        ks.reverse(); j = 0
        for (x0, x1), k in zip(rr, ks):
            chars = word[j:j + k]; j += k
            if k == 1:
                out.append((chars, x0, x1, False))
            else:
                parts = split_run(None if False else _cov_now[0], x0, x1, [width(c) for c in chars])
                if parts is None:
                    return None
                out += [(c, a, b, True) for c, (a, b) in zip(chars, parts)]
    return out


_cov_now = [None]


def samples_exact():
    """char -> clean samples (whole runs) and split samples; gaps between letters / at spaces."""
    width = _expected_widths()
    clean, split, gaps, spaces = defaultdict(list), defaultdict(list), [], []
    for region, table in (('USA', USA_TEXT), ('JPN', JPN_TEXT)):
        for c, px in strips(region).items():
            text = table[c]; cov = coverage(px); _cov_now[0] = cov
            a = align(text, runs(cov), width)
            if a is None:
                print('no alignment for', region, c, text); continue
            letters = [ch for ch in text if ch != ' ']
            for k, (ch, x0, x1, was_split) in enumerate(a):
                (split if was_split else clean)[ch].append(cov[:, x0:x1])
                if k:
                    prev_end = a[k - 1][2]
                    # a space precedes this char in text?
                    idx = [i for i, t in enumerate(text) if t != ' '][k]
                    if text[idx - 1] == ' ':
                        spaces.append(x0 - prev_end)
                    else:
                        gaps.append(optical(cov[:, a[k - 1][1]:prev_end], cov[:, x0:x1], x0 - prev_end))
    glyphs = {ch: clean[ch] or split[ch] for ch in set(clean) | set(split)}
    return glyphs, gaps, spaces


INK = 0.4


def edges(g):
    """Per row: (first, last) column with coverage >= INK, or None."""
    out = []
    for row in g:
        xs = np.flatnonzero(row >= INK)
        out.append((xs[0], xs[-1]) if len(xs) else None)
    return out


def optical(left, right, offset):
    """Smallest per-row distance between the ink of two glyphs placed `offset` columns apart
    (right glyph starts offset columns after the left glyph ends)."""
    le, re_ = edges(left), edges(right)
    d = [offset + left.shape[1] - 1 - l[1] + r[0] for l, r in zip(le, re_) if l and r]
    return min(d) if d else offset + 1


def median_glyph(arrs):
    w = int(np.median([a.shape[1] for a in arrs]))
    same = [a for a in arrs if a.shape[1] == w] or arrs[:1]
    return np.median(np.stack(same), axis=0)


def metrics(glyphs):
    """Baseline row, cap height and x height measured on clean samples."""
    def rows(ch):
        a = median_glyph(glyphs[ch]); ys = np.flatnonzero((a > .5).any(axis=1)); return ys[0], ys[-1]
    cap_top, base = rows('H')
    x_top, _ = rows('o') if 'o' in glyphs else rows('e')
    stems = []                                   # stroke weight: ink columns across the H stem
    h = median_glyph(glyphs['H'])
    mid = (cap_top + base) // 2
    stems.append(float(h[cap_top + 2:base - 1, :].sum(axis=1).mean() / 2))
    return dict(base=int(base), cap=int(base - cap_top + 1), xh=int(base - x_top + 1), stem=stems[0])


def synth(ch, m):
    """A missing character from the fallback font, fitted to the strips' metrics."""
    from PIL import Image, ImageDraw, ImageFont, ImageFilter
    SS = 8
    probe = ImageFont.truetype(FALLBACK_FONT, 100)
    # scale so that the font's cap height (H) maps to the strips' cap height
    hb = probe.getbbox('H')
    size = 100 * m['cap'] / (hb[3] - hb[1])
    f = ImageFont.truetype(FALLBACK_FONT, int(round(size * SS)))
    asc = f.getbbox('H')
    w = int(f.getlength(ch)) + 4 * SS
    img = Image.new('L', (w, ROWS * SS), 0)
    # place the baseline at m['base'] + 1 (row below the last ink row)
    ImageDraw.Draw(img).text((2 * SS, (m['base'] + 1) * SS - asc[3]), ch, font=f, fill=255)
    small = np.asarray(img.resize((w // SS, ROWS), Image.BOX), float) / 255
    # weight: embolden until the H stem matches the strips' stem
    hs = synth_stem(m)
    if hs < m['stem']:
        grow = m['stem'] / hs
        small = np.clip(small * grow, 0, 1)
    xs = np.flatnonzero((small > .02).any(axis=0))
    return small[:, xs[0]:xs[-1] + 1] if len(xs) else small[:, :max(1, w // SS // 3)]


_stem = {}


def synth_stem(m):
    if 'v' not in _stem:
        from PIL import Image, ImageDraw, ImageFont
        SS = 8
        probe = ImageFont.truetype(FALLBACK_FONT, 100); hb = probe.getbbox('H')
        f = ImageFont.truetype(FALLBACK_FONT, int(round(100 * m['cap'] / (hb[3] - hb[1]) * SS)))
        asc = f.getbbox('H')
        img = Image.new('L', (int(f.getlength('H')) + 4 * SS, ROWS * SS), 0)
        ImageDraw.Draw(img).text((2 * SS, (m['base'] + 1) * SS - asc[3]), 'H', font=f, fill=255)
        a = np.asarray(img.resize((img.width // SS, ROWS), Image.BOX), float) / 255
        ys = np.flatnonzero((a > .5).any(axis=1))
        _stem['v'] = float(a[ys[0] + 2:ys[-1] - 1, :].sum(axis=1).mean() / 2)
    return _stem['v']


class Lettering:
    def __init__(self):
        self.samples, gaps, spaces = samples_exact()
        self.glyph = {ch: median_glyph(a) for ch, a in self.samples.items()}
        self.m = metrics(self.samples)
        self.synthetic = set()
        # Spacing: the (letter distance, space) pair that best reproduces the retail widths of the
        # one-line USA strips (18 is condensed in retail and left out).
        want = {}
        for c, px in strips('USA').items():
            if c != 18:
                xs = np.flatnonzero((coverage(px) > .02).any(axis=0)); want[c] = xs[-1] - xs[0] + 1
        best = None
        # Word spaces stay at least 5 blank columns (the retail median, 5..6): narrower fits
        # read as run-together words although they score a little better.
        for g in (1, 2):
            for sp in range(5, 8):
                self.gap, self.space = g, sp
                err = np.mean([abs(self.render(USA_TEXT[c]).shape[1] - w) for c, w in want.items()])
                if best is None or err < best[0]:
                    best = (err, g, sp)
        self.fit_error, self.gap, self.space = best

    def get(self, ch):
        if ch not in self.glyph:
            self.glyph[ch] = synth(ch, self.m)
            self.synthetic.add(ch)
        return self.glyph[ch]

    def render(self, text):
        parts, x = [], 0
        cols = []
        for i, ch in enumerate(text):
            if ch == ' ':
                continue
            g = self.get(ch)
            if cols:
                if text[i - 1] == ' ':
                    x += self.space
                else:
                    prev = cols[-1][1]
                    off = -3
                    while optical(prev, g, off) < self.gap:
                        off += 1
                    x += off
            cols.append((x, g)); x += g.shape[1]
        shift = -min(0, min(c[0] for c in cols))
        out = np.zeros((ROWS, x + shift))
        for x0, g in cols:
            x0 += shift
            out[:, x0:x0 + g.shape[1]] = np.maximum(out[:, x0:x0 + g.shape[1]], g)
        return out


def to_strip(cov):
    """Coverage -> retail strip indices (15 transparent .. 0 full ink), 192 wide."""
    if cov.shape[1] > 192:
        raise ValueError(f'lettering is {cov.shape[1]} px wide; a strip holds 192')
    idx = np.full((ROWS, 192), 15, np.uint8)
    # nearest retail index by coverage (index 15 for none)
    levels = COVER[:15]
    near = np.abs(cov[..., None] - levels[None, None, :]).argmin(axis=2).astype(np.uint8)
    near[cov < levels.min() / 2 + 0.01] = 15
    idx[:, :cov.shape[1]] = near
    return idx


if __name__ == '__main__':
    L = Lettering()
    if sys.argv[1] == 'inventory':
        print('metrics', L.m, 'gap', L.gap, 'space', L.space)
        for c, t in USA_TEXT.items():
            want = (coverage(strips('USA')[c]) > .02).any(axis=0); want = np.flatnonzero(want)
            print(c, t, 'retail', want[-1] - want[0] + 1, 'lettered', L.render(t).shape[1])
        print('from strips:', ''.join(sorted(L.samples)), {k: len(v) for k, v in sorted(L.samples.items())})
    elif sys.argv[1] == 'preview':
        from PIL import Image
        texts = sys.argv[3:]
        rows = [L.render(t) for t in texts]
        sheet = np.zeros((ROWS * len(rows), max(192, max(r.shape[1] for r in rows))))
        for i, r in enumerate(rows):
            sheet[i * ROWS:(i + 1) * ROWS, :r.shape[1]] = r
        Image.fromarray((255 - sheet * 255).astype(np.uint8)).resize(
            (sheet.shape[1] * 3, sheet.shape[0] * 3), Image.NEAREST).save(sys.argv[2])
        print('synthetic:', ''.join(sorted(L.synthetic)), [r.shape[1] for r in rows])
