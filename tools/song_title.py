"""Song title HUD assets (NEW CE feature, 2026-11-12). Not retail console behaviour.

During the match intro the name of the playing song fades in at the top right, with the
arcade game's music-note icon beside it (decomp/timing_display/timing_display.c, "Song
title"). This tool supplies the textures and the table the C code is compiled with.

Sources, all read-only and never committed:
- Song names, in the arcade game's stage-select style (user's choice, 2026-11-13): the
  arcade's own 14-row cyan title strips where it has the song (tools/arcade_lettering.py,
  mask ROM mtr-bam-a02, VRAM 640,399, CLUT 640,510: a linear ramp, index 0 transparent ..
  15 cyan 73A0), else lettering cut from those strips. Index = ink coverage in sixteenths.
  (The first version used the console BGM TEST strips, Options pack entry 11 children
  13..24; tools/bgm_lettering.py remains for that style.)
- Music note: "Bust A Move 2 Dance Tengoku Mix" arcade (MAME set bam2), mask ROM
  mtr-bam-a02.u24. The 26x16 note is the left half of the TIM at banked offset 0x757600
  (VRAM 640,413, directly under the arcade's own song-title strip at 640,399; the right
  half is the Jammer icon, CLUT row 1 is that icon's). Its grown version is the 50x32 note
  of the arcade HUD sheet at banked 0x5DB81C (texels 0,72), drawn with the same 16 colours.

- Titles are keyed on the XA track that plays (g_XaTrackPlaying), so the SOUNDTRACK US/JP
  choice picks the name: JP recordings use their romanized names (Comet's JP song is the
  arcade's own "HIZASHINO OKUNO HAPPY HEART" strip), ported songs their simplified names.

VRAM: the 16 rows between the frame buffers (y 240..255, x < 512) and below the second one
(y 496..511, x 32..511; x 0..31 is in use) are unused in a match (runtime dumps,
notes/song_title_20261112). Uploaded with the HUD pack:

    static  (396,240) 52x16   x 396..408 grown note top half, 409..421 its bottom half,
                              422..428 note, 432..447 six CLUT rows
    pieces  every title's lettering, 16 rows a piece (one line each in the arcade style; two-
            line sources would be cut into two pieces), packed into texture pages of both bands

Two band images travel as extra children of the HUD pack (BUST2.BIN entry 8):
child 11 = band A, (0,240) 512x16 words: pieces plus the static block; child 12 = band B,
(32,496) 480x16 words. The SongTitleRec table is compiled into the timing HUD C
(song_title_data.h, song_titles[]).

Stage slot (2026-11-19): the Korean arcade songs' titles do not fit the bands with the rest, and every stage has
exactly one, so the bands keep one slot (SONG_SLOT) that CE_SongTitle_Load fills for the stage being loaded from HUD
pack child 14, writing that title's record into song_titles[]'s last entry. Every other title is resident for the
whole match: the stage cannot tell which song will play
(added stages share host stage 0 and are chosen by marker, CPU identity or roster), but
the intro can, from g_XaTrackPlaying, looking it up in song_titles[] (one SongTitleRec per
titled track, compiled into the HUD code). An earlier version kept table and drawing code in
"free" RAM at 8009F600; that is Match_Prepare's staging buffer (8009F3C0) and is overwritten
during setup (notes/song_title_20261112/HANDOFF.md).

CE_SongTitle_Load uploads both bands after the native TimTable upload; the native loader
stops at its ten sprite records and never reads them.

    python tools/song_title.py            # write the generated header and preview PNGs
"""
import hashlib
import struct
import sys
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

HEADER = ROOT / 'decomp/timing_display/song_title_data.h'
ARCADE_ROM = ROOT / 'roms/Windy Fairy - BAM2 MAME/roms/bam2/mtr-bam-a02.u24'
ARCADE_ROM_SHA256 = 'fda928fcb7e1a2f4975e8a53394f7c21f45bb59dec2851eb0ef474426cbdba08'
NOTE_TIM = 0x757600 - 0x400000      # offsets inside mtr-bam-a02.u24 (banked ROM 0x400000..0x7FFFFF)
HUD_TIM = 0x5DB81C - 0x400000
GROWN_RECT = (0, 72, 50, 32)        # u, v, w, h in the arcade HUD sheet
NOTE_SIZE = (26, 16)

# XA track -> its name in the arcade style. BAG2 tracks 0..11 are the BGM TEST songs in BGM
# TEST order (BGM TEST plays track = cursor); the JP SOUNDTRACK tracks 18/20/21/23 replace
# 2/4/5/7 (soundtrack_select.patch). Ported songs: the user's simplified names (2026-11-12),
# romanized for JP recordings. A name the arcade has is its strip; the rest are lettered.
NAMES = {0: 'THE HEAT IS ON', 1: 'HERE COMES TROUBLE', 2: 'MAGIC TOWER', 3: 'GOT TO BE HAPPY',
         4: 'MOON LIGHT PARTY', 5: 'HAPPY HEART IN THE SUNSHINE', 6: 'ENKA 1', 7: 'HELLO KITTY',
         8: 'LET THE MUSIC TAKE CONTROL', 9: 'ZOMBIE HOPPER', 10: 'ALLEGRETTO BREAK', 11: 'ACID-LINE',
         18: 'MAGIC TOWER', 20: 'MOON LIGHT PARTY', 21: 'HIZASHINO OKUNO HAPPY HEART', 23: 'HELLO KITTY-N',
         24: '2BAD', 29: 'SORA TO UMI TO NIJI NO YUME', 17: 'POWER', 27: 'I LUV HAMBURGERS',
         200: 'SHORTY AND THE EZ MOUSE', 203: 'WARATTE PON', 16: 'TRANSFORM', 19: 'TRANSFORM',
         25: 'CHEMICAL LOVE', 26: 'I KNOW', 206: 'THE NATURAL PLAYBOY', 193: 'BUST A GROOVE',
         195: 'AOZORA NO KNIFE', 179: 'CAPOEIRA', 182: 'UWASA NO CAPOEIRA', 198: "FLY'N TO YOUR SOUL",
         # The arcade songs (tools/arcade_songs.py, 2026-11-18), by logical track. The five alternates and ten Korean
         # songs use the arcade's own strips (arcade_lettering.WHOLE; stage of each read off the arcade's stage select);
         # the sixth alternate (NEO ROBOZ) has no name anywhere in the arcade: "Unknown" (user's spelling), lettered in
         # the alternates' mixed case. Pander's and Robo-Z's Korean songs have no strip either: "Unknown" until the
         # user picks their titles (notes/arcade_songs_20261118/HANDOFF.md).
         209: 'Dragon Breaker', 214: 'BLADE', 210: 'Debt Girl', 219: 'Cookie Cookie', 202: 'Over Shade', 205: 'Unknown'}
# The Korean songs' titles (step 8 of notes/arcade_songs_20261118/PLAN.md, 2026-11-19). With them every title no longer
# fits the two resident VRAM bands (1,025 of 928 words after sharing; measured 2026-11-18), and every stage has exactly
# one Korean song, so they are SLOT titles: the bands keep one SLOT_W-word slot, CE_SongTitle_Load uploads the current
# stage's Korean title into it from HUD pack child SLOT_CHILD (one slot image per stage) and copies that title's record
# from the child's header into RAM (CE_SlotTitle): slot titles have no record in song_titles[]. The SOUNDTRACK select
# shows them from its own VRAM (tools/select_soundtrack.py korean_layout).
KOREAN_NAMES = {218: '많이많이', 178: '우리는', 207: 'DOC와 춤을', 215: '여름 이야기', 196: '그래', 213: '3!4!',
                194: '이브의 경고', 180: 'LOVE IS', 204: 'We Are The Future', 212: '행복',
                # no strip in the arcade (Pander and Robo-Z are not on its stage select): Pander's from the user
                # (2026-11-19), Robo-Z's the wiki's other Korean title (user-confirmed); lettered (HangulLettering)
                211: '맨발의 청춘', 217: '현명한 선택'}
NAMES.update(KOREAN_NAMES)
SLOT_TRACKS = set(KOREAN_NAMES)
SLOT_CHILD = 14                     # HUD pack child: 32 x 8-byte heads (the title's record, 0, 0), then 32 images
SLOT_STRIDE = 1024                  # bytes per image (SLOT_W words x 16 rows, padded: the loader shifts, never multiplies)
SLOT_STAGE_IDS = 32                 # stage ids the header covers (natives, the hidden characters' 12..17, the rest none)
SLOT_HEAD = 8 * SLOT_STAGE_IDS
SECRET_STAGES = 0x80052E14          # retail byte table: hidden character 12..17 -> the stage it plays on
# Song versions (2026-11-18): {version track: its stage's default track}, from the song registry (tools/soundtrack_songs.json,
# Options > SOUND OPTION > SOUNDTRACK); was the TWEAKS > SOUNDTRACK US/JP list ALT_TRACK.
import soundtrack_songs
VARIANT_TRACKS = soundtrack_songs.variant_tracks()
# Texture-page bins for pieces: (x, y, words). A piece never crosses a page (64 words).
# Band B keeps two areas free for the SOUNDTRACK select (tools/select_soundtrack.py checks them): its US/JP/KR tags in
# page 22 texels 208.. (words 436..447) and its scroll arrow in page 20 texels 240.. (words 316..319). 2026-11-18: the
# arcade titles filled the band far enough to reach them, so the bins stop short of both.
SELECT_RESERVED = ((436, 448), (316, 320))
BINS = [(x, 240, 64) for x in range(0, 384, 64)] + [(448, 240, 64), (32, 496, 32)] + \
       [(x, 496, 64 - sum(hi - lo for lo, hi in SELECT_RESERVED if x <= lo < x + 64)) for x in range(64, 512, 64)]
BOX_PAD = 2                          # rows of box above/below the ink
OPTIONS_ENTRY, HUD_ENTRY = 11, 8
STRIP_ROWS = (3, 19)                # the 16 rows of a one-line title's piece within its strip
ARC_TOP = 5                         # arcade strips (14 rows) sit at strip rows 5..18: capitals centre
                                    # on row 29 on screen, the STAGE label's centre line
STATIC_CHILD, TITLE_CHILD = 11, 12

STATIC_X, STATIC_W, PIECE_W, Y, H = 396, 52, 48, 240, 16
GROWN_TOP_X, GROWN_BOTTOM_X, NOTE_X, CLUT_X = 396, 409, 422, 432
STATIC_BYTES, PIECE_BYTES = STATIC_W * H * 2, PIECE_W * H * 2
BAND_A, BAND_B = (0, 240, 512, 16), (32, 496, 480, 16)          # x, y, words, rows
# CLUT rows in the static block: a colour row and, right below it, its coverage mask.
ROW_TITLE, ROW_NOTE, ROW_STAGE = 0, 2, 4
STAGE_FONT_PALETTE = 8              # Hud_DrawStageNumber: Font_DrawText(..., palette 8, font 1)
STP = 0x8000


def rom():
    if not ARCADE_ROM.is_file():
        raise FileNotFoundError(f'The arcade ROM is needed for the music note: {ARCADE_ROM}')
    data = ARCADE_ROM.read_bytes()
    if hashlib.sha256(data).hexdigest() != ARCADE_ROM_SHA256:
        raise ValueError(f'{ARCADE_ROM.name} is not the bam2 (1999/07/17) mask ROM this tool was written for')
    return data


def tim(data, at=0):
    """(pixels HxW of 4bpp indices, CLUT rows) of a 4bpp TIM with a CLUT."""
    magic, flags = struct.unpack_from('<II', data, at)
    if magic != 16 or flags != 8:
        raise ValueError('Expected a 4bpp TIM with a CLUT')
    size, _, _, cw, ch = struct.unpack_from('<I4H', data, at + 8)
    if cw != 16:
        raise ValueError('Expected 16-colour CLUT rows')
    cluts = np.frombuffer(data[at + 20:at + 8 + size], '<u2').reshape(ch, 16)
    p = at + 8 + size
    size, _, _, words, height = struct.unpack_from('<I4H', data, p)
    raw = np.frombuffer(data[p + 12:p + size], np.uint8).reshape(height, words * 2)
    px = np.empty((height, words * 4), np.uint8)
    px[:, ::2], px[:, 1::2] = raw & 15, raw >> 4
    return px, cluts


def kids(blob):
    n = struct.unpack_from('<I', blob, 4)[0]
    return [blob[o:o + s] for o, s in struct.iter_unpack('<II', blob[8:8 + 8 * n])]


def notes():
    """(note 16x26, grown 32x50, 16 colours) from the arcade ROM."""
    data = rom()
    small, cluts = tim(data, NOTE_TIM)
    sheet, _ = tim(data, HUD_TIM)
    u, v, w, h = GROWN_RECT
    grown = sheet[v:v + h, u:u + w]
    note = small[:NOTE_SIZE[1], :NOTE_SIZE[0]]
    if not (note.any() and grown.any()) or small[:16, NOTE_SIZE[0]:28].any():
        raise ValueError('Unexpected arcade note data')
    # Both must be whole sprites: transparent corners, ink on every edge.
    for a in (note, grown):
        if a[0, 0] or a[-1, -1] or not (a[0].any() and a[-1].any() and a[:, 0].any() and a[:, -1].any()):
            raise ValueError('Arcade note rectangle is not the sprite expected')
    return note.copy(), grown.copy(), [int(c) for c in cluts[0]]


def retail_options():
    return kids(kids((ROOT / 'extracted/USA/BUST2.BIN').read_bytes())[OPTIONS_ENTRY])


def title(child, options=None):
    """(16x192 indices with 0 transparent, ink width, colour row, mask row) of a BGM TEST strip."""
    px, cluts = tim((options or retail_options())[child])
    if px.shape != (20, 192):
        raise ValueError('BGM TEST strip is not 192x20')
    pal = [int(c) for c in cluts[0]]
    ink_rows = np.flatnonzero((px < 15).any(axis=1))
    top, bottom = STRIP_ROWS
    if ink_rows[0] < top or ink_rows[-1] >= bottom:
        raise ValueError(f'Title ink rows {ink_rows[0]}..{ink_rows[-1]} do not fit the 16-row block')
    crop = px[top:bottom]
    width = int(np.flatnonzero((crop < 15).any(axis=0))[-1]) + 1
    # Retail index 15 is transparent and 0 is full ink; VRAM needs 0 transparent.
    out = (15 - crop).astype(np.uint8)
    rgb = lambda c: np.array([c & 31, c >> 5 & 31, c >> 10 & 31], float)
    ink, panel = rgb(pal[0]), rgb(pal[14])
    span = (panel - ink)[1:].sum()          # red hardly changes (25 -> 26): use green and blue
    colour, mask = [0] * 16, [0] * 16
    for i in range(15):
        cover = min(1.0, max(0.0, (panel - rgb(pal[i]))[1:].sum() / span))
        c = [int(round(v * cover)) for v in ink]
        m = int(round(31 * cover))
        colour[15 - i] = (c[0] | c[1] << 5 | c[2] << 10 | STP) if any(c) else 0
        mask[15 - i] = (m * 0x421 | STP) if m else 0
    return out, width, colour, mask


def strip(source, options=None):
    """A title source as a 20-row strip of "retail" indices (15 = no ink .. 0 = full ink): the
    arcade's own strip ('ARC', banked offset) or arcade-style lettering ('text', name)."""
    import arcade_lettering as A
    kind, value = source
    if kind == 'ARC':
        idx = A.strip(value)
    elif kind == 'WHOLE':                          # an arcade strip used whole, at its own rows (2026-11-18)
        idx = A.whole(value)
    elif kind == 'mixed':                          # the alternates' mixed-case lettering
        idx = A.indices(mixed_lettering().render(value))
    elif kind == 'hangul':                         # Hangul without an arcade strip (2026-11-19)
        idx = A.indices(hangul_lettering().render(value))
    else:
        idx = A.indices(lettering().render(value))
    out = np.full((20, idx.shape[1]), 15, np.uint8)
    out[ARC_TOP:ARC_TOP + A.ROWS] = 15 - idx
    return out


_lettering = []


_mixed, _hangul = [], []


def hangul_lettering():
    if not _hangul:
        import arcade_lettering
        _hangul.append(arcade_lettering.HangulLettering())
    return _hangul[0]


def mixed_lettering():
    if not _mixed:
        import arcade_lettering
        _mixed.append(arcade_lettering.MixedLettering())
    return _mixed[0]


def source_of(name):
    """How a title is drawn: the arcade's strip ('ARC' learned set, 'WHOLE' alternates and Hangul), else lettering in
    capitals ('text') or, for a mixed-case name, in the alternates' mixed case ('mixed')."""
    import arcade_lettering as A
    own = {text: off for off, text in A.STRIPS.items() if off not in A.CROP}
    whole = {text: off for off, text in A.WHOLE.items()}
    if name in whole:
        return ('WHOLE', whole[name])
    if name in own:
        return ('ARC', own[name])
    if any('\uac00' <= ch <= '\ud7a3' for ch in name):
        return ('hangul', name)
    return ('mixed', name) if name != name.upper() else ('text', name)


def lettering():
    if not _lettering:
        import arcade_lettering
        _lettering.append(arcade_lettering.Lettering())
    return _lettering[0]


def title_palette():
    """(colour row, coverage-mask row) for the title pieces: piece index i = arcade index i =
    i/15 ink. The colour is the arcade ramp itself (ink already scaled by coverage)."""
    import arcade_lettering as A
    pal = A.palette()
    colour = [(c | STP) if i and c else 0 for i, c in enumerate(pal)]
    mask = [(round(31 * i / 15) * 0x421 | STP) if i else 0 for i in range(16)]
    return colour, mask


def pieces(px):
    """A strip -> (width, [(indices Hxw with 0 transparent, dx, dy)]). A strip whose ink fits
    16 rows is one piece (rows 3..18, where every one-line title sits). A two-line strip is
    cut at its emptiest row between the lines; each part keeps its exact strip offset, so the
    cut may pass through letters that touch both lines. dy is relative to rows 3..18."""
    has = px < 15
    ys = np.flatnonzero(has.any(axis=1))
    if ys[-1] - ys[0] < H:
        top = max(min(STRIP_ROWS[0], ys[0]), ys[-1] - H + 1)
        bands = [(top, top + H)]
    else:
        lo, hi = ys[-1] - H + 1, ys[0] + H - 1          # the cut keeps both parts within 16 rows
        rows = (15 - px).sum(axis=1)
        cut = lo + int(np.argmin(rows[lo:hi + 1]))      # last row of the first part
        bands = [(ys[0], cut + 1), (cut + 1, ys[-1] + 1)]
    x0 = int(np.flatnonzero(has.any(axis=0))[0])
    out = []
    for r0, r1 in bands:
        part = np.zeros_like(has); part[r0:r1] = has[r0:r1]
        xs = np.flatnonzero(part.any(axis=0))
        a = np.zeros((H, xs[-1] - xs[0] + 1), np.uint8)
        a[:r1 - r0] = np.where(part, 15 - px, 0)[r0:r1, xs[0]:xs[-1] + 1]
        if a.shape[1] > 256:                       # one texture page (BINS are page-limited)
            raise ValueError('a text line is wider than a piece')
        out.append((a, int(xs[0] - x0), int(r0 - STRIP_ROWS[0])))
    width = max(dx + a.shape[1] for a, dx, _ in out)
    return width, out


BODY_ROWS = (3, 13)                 # the resident titles' capitals fill piece rows 3..13 (11 rows)


def body_rows(a):
    """(first, last) piece rows of a title's letter body: its ink rows without the trailing sparse ones (descenders,
    under a quarter of the fullest row's ink)."""
    count = (a > 0).sum(axis=1)
    rows = np.flatnonzero(count)
    top, bottom = int(rows[0]), int(rows[-1])
    while bottom > top and count[bottom] < 0.25 * count.max():
        bottom -= 1
    return top, bottom


def intro_dy(a):
    """The match intro's extra row offset for a title (its record's dy; NEW CE 2026-11-19, user: Dragon Breaker sat too
    low in its box). The arcade's mixed-case strips letter capitals at the resident height (11 rows) but on rows 4..14,
    one row lower than every resident title; the intro draws them one row up, so their capitals and baseline meet the
    resident rows and every title sits alike in the fixed box. Only the intro reads dy: the SOUNDTRACK list and every
    title's texels stay as they were."""
    top, bottom = body_rows(a)
    if bottom - top == BODY_ROWS[1] - BODY_ROWS[0] and top > BODY_ROWS[0]:
        return BODY_ROWS[0] - top
    return 0


def titles():
    """[(track, name, source)] in table order: the arcade strip when it has the name."""
    return [(t, name, source_of(name)) for t, name in NAMES.items()]


def font_palette(archive):
    """The resident font's CLUT row for STAGE n, from the archive being built."""
    for child in kids(kids(archive)[0]):
        if child[:8] == b'\x10\0\0\0\x08\0\0\0' and struct.unpack_from('<2H', child, 12) == (896, 240):
            _, cluts = tim(child)
            return [int(c) for c in cluts[STAGE_FONT_PALETTE]]
    raise ValueError('Resident font sheet (CLUT 896,240) not found in entry 0')


def pack4(px):
    """4bpp indices HxW -> VRAM words Hx(W/4, rounded up)."""
    px = np.pad(px.astype(np.uint16), ((0, 0), (0, -px.shape[1] & 3)))
    return px[:, 0::4] | px[:, 1::4] << 4 | px[:, 2::4] << 8 | px[:, 3::4] << 12


def faded(palette):
    """A CLUT row usable both opaque and semi-transparent, and its white coverage mask.
    A zero colour is transparent on the PS1 and stays so in both rows."""
    colour = [(c | STP) if i and c else 0 for i, c in enumerate(palette)]
    return colour, [(0x7FFF | STP) if c else 0 for c in colour]


def static_block(archive):
    note, grown, note_pal = notes()
    block = np.zeros((H, STATIC_W), np.uint16)
    rows = {}
    rows[ROW_TITLE], rows[ROW_TITLE + 1] = title_palette()
    rows[ROW_NOTE], rows[ROW_NOTE + 1] = faded(note_pal)
    rows[ROW_STAGE], rows[ROW_STAGE + 1] = faded(font_palette(archive))
    for r, values in rows.items():
        block[r, CLUT_X - STATIC_X:CLUT_X - STATIC_X + 16] = values
    for x, a in ((GROWN_TOP_X, grown[:16]), (GROWN_BOTTOM_X, grown[16:]), (NOTE_X, note)):
        words = pack4(a)
        block[:, x - STATIC_X:x - STATIC_X + words.shape[1]] = words
    return block.astype('<u2').tobytes()


def place(widths):
    """Piece index -> (x, y) in BINS. First fit, widest first, as before 2026-11-19; when that fails (the bands are 99 %
    full with the stage slot), an exhaustive search over bins (widest piece first, bins of equal free room tried once).
    Deterministic: the same widths always give the same places."""
    words = [(w + 3) // 4 for w in widths]
    order = sorted(range(len(widths)), key=lambda i: (-words[i], i))
    free = [list(b) for b in BINS]
    at = {}
    for i in order:
        for b in free:
            if b[2] >= words[i]:
                at[i] = (b[0], b[1]); b[0] += words[i]; b[2] -= words[i]; break
        else:
            break
    else:
        return at
    room = [b[2] for b in BINS]
    choice, failed = {}, set()

    def visit(k):
        if k == len(order):
            return True
        key = (k, tuple(sorted(room)))
        if key in failed:
            return False
        i, seen = order[k], set()
        for n in range(len(room)):
            if room[n] < words[i] or room[n] in seen:
                continue
            seen.add(room[n]); room[n] -= words[i]; choice[i] = n
            if visit(k + 1):
                return True
            room[n] += words[i]
        failed.add(key)
        return False
    if sum(words) > sum(room) or not visit(0):
        raise ValueError('song title pieces do not fit the VRAM bins')
    x = [b[0] for b in BINS]
    at = {}
    for i in order:
        n = choice[i]
        at[i] = (x[n], BINS[n][1]); x[n] += words[i]
    return at


_LAYOUT = []


def layout():
    """(made, placed, first, slot): every title drawn once per source; the base titles' pieces and one slot of SLOT_W words
    placed in the bands (first fit, widest first); slot = (vx, vy, words), the place every slot title's record points at.
    Cached: the lettering is slow and every caller wants the same result."""
    if _LAYOUT:
        return _LAYOUT[0]
    made, drawn = [], {}
    for track, name, source in titles():
        if source not in drawn:
            drawn[source] = pieces(strip(source))
        width, ps = drawn[source]
        if len(ps) > 1 or width > 255:            # one line: the compact record (2026-11-18)
            raise ValueError(f'title for track {track} has {len(ps)} pieces, width {width}')
        made.append((track, name, source, width, ps))
    # 2026-11-18: tracks with the same title (US/JP pairs, "Unknown") share one copy of its pieces in VRAM
    slot_sources = {s for track, _, s, _, _ in made if track in SLOT_TRACKS}
    if slot_sources & {s for track, _, s, _, _ in made if track not in SLOT_TRACKS}:
        raise ValueError('a slot title shares its source with a resident title')
    order = [s for s in drawn if s not in slot_sources]
    flat = [a for s in order for a, _, _ in drawn[s][1]]
    slot_words = max((drawn[s][1][0][0].shape[1] + 3) // 4 for s in slot_sources)
    placed = place([a.shape[1] for a in flat] + [slot_words * 4])
    first, k = {}, 0
    for s in order:
        first[s] = k; k += len(drawn[s][1])
    slot = (*placed[len(flat)], slot_words)
    _LAYOUT.append((made, placed, first, slot))
    return _LAYOUT[0]


def title_blocks(static=None):
    """(band A bytes, child 12 bytes = table + band B, table rows). Band A carries the
    static block when it is given (install); without it that area stays zero. The slot stays zero in the bands."""
    made, placed, first, (sx, sy, swords) = layout()
    bands = {240: np.zeros((H, BAND_A[2]), np.uint16), 496: np.zeros((H, BAND_B[2]), np.uint16)}
    origin = {240: BAND_A[0], 496: BAND_B[0]}
    if static is not None:
        bands[240][:, STATIC_X:STATIC_X + STATIC_W] = np.frombuffer(static, '<u2').reshape(H, STATIC_W)
    recs, lines, table = [], [], []
    for track, name, source, width, ps in made:
        u, tp, w, dx, dy = [0, 0], [0, 0], [0, 0], [0, 0], [0, 0]
        ink = []
        slot = track in SLOT_TRACKS
        for i, (a, x, y) in enumerate(ps):
            vx, vy = (sx, sy) if slot else placed[first[source] + i]
            u[i], tp[i] = vx % 64 * 4, vx // 64 | (16 if vy >= 256 else 0)
            w[i], dx[i], dy[i] = a.shape[1], x, y
            if not slot:
                words = (a.shape[1] + 3) // 4
                block = np.zeros((H, words * 4), np.uint8); block[:, :a.shape[1]] = a
                x0 = vx - origin[vy]
                bands[vy][:, x0:x0 + words] = pack4(block)
            rows = np.flatnonzero((a > 0).any(axis=1))
            ink += [y + rows[0], y + rows[-1]]
        if dx[0] != 0:
            raise ValueError(f'title for track {track}: its first line does not start the title')
        line = 0
        if len(ps) == 2:
            lines.append((u[1], tp[1], w[1], dx[1], dy[1])); line = len(lines)
        if not slot:                                 # a slot title's record travels in the slot child (slot_child)
            recs.append(struct.pack('<BBBBBb', track, width, u[0], tp[0], w[0], dy[0] + intro_dy(ps[0][0])))
        table.append(dict(track=track, width=width, pieces=len(ps), vram=[[(t & 15) * 64 + uu // 4, 496 if t & 16 else 240]
                          for uu, t in zip(u[:len(ps)], tp[:len(ps)])], name=name, slot=slot,
                          source='arcade strip' if source[0] in ('ARC', 'WHOLE') else 'lettered'))
    return bands[240].astype('<u2').tobytes(), bands[496].astype('<u2').tobytes(), table, (recs, lines)


def slot_pad(n):
    """Zero records before the slot entry so that it starts on a 4-byte boundary (6-byte records)."""
    return next(k for k in range(2) if (n + k) * 6 % 4 == 0)


def slot_stage_of():
    """{stage id 0..SLOT_STAGE_IDS-1: the native stage it plays on}: natives are themselves, the hidden characters'
    ids 12..17 their retail stage (SECRET_STAGES, read from the retail executable), every other id none."""
    retail = (ROOT / 'extracted/USA/SLUS_011.59').read_bytes()
    at = 0x800 + SECRET_STAGES - 0x80010000
    out = {s: s for s in range(12)}
    for k, stage in enumerate(retail[at:at + 6]):
        if stage >= 12:
            raise ValueError(f'secret stage table entry {k}: {stage}')
        out[12 + k] = stage
    return out


def slot_child():
    """HUD pack child SLOT_CHILD: SLOT_STAGE_IDS 8-byte heads {the title's SongTitleRec (track, width, u, tpage, w, dy)
    pointing at the slot, 0, 0} (all zero = no slot title for that stage id), then one image per stage id every
    SLOT_STRIDE bytes (SLOT_W words x 16 rows, the stage's Korean title left-aligned; zero = none)."""
    import arcade_songs
    made, _, _, (sx, sy, swords) = layout()
    stage_of_track = {s['track']: s['stage'] for s in arcade_songs.table()}
    by_stage = {}
    for track, name, source, width, ps in made:
        if track in SLOT_TRACKS:
            stage = stage_of_track[track]
            if stage in by_stage:
                raise ValueError(f'stage {stage} has two slot titles ({by_stage[stage][0]}, {track})')
            a, dx, dy = ps[0]
            rec = struct.pack('<BBBBBb', track, width, sx % 64 * 4, sx // 64 | (16 if sy >= 256 else 0), a.shape[1], dy + intro_dy(a))
            by_stage[stage] = (track, a, rec)
    head = bytearray(SLOT_HEAD)
    for sid, stage in slot_stage_of().items():
        if stage in by_stage:
            head[8 * sid:8 * sid + 8] = by_stage[stage][2] + bytes(2)
    if swords * H * 2 > SLOT_STRIDE:
        raise ValueError(f'a {swords}-word slot image does not fit SLOT_STRIDE')
    images = bytearray()
    stage_of = slot_stage_of()
    for sid in range(SLOT_STAGE_IDS):
        block = np.zeros((H, swords * 4), np.uint8)
        if stage_of.get(sid) in by_stage:
            a = by_stage[stage_of[sid]][1]
            block[:, :a.shape[1]] = a
        images += pack4(block).astype('<u2').tobytes().ljust(SLOT_STRIDE, b'\0')
    return bytes(head) + bytes(images)


def header_text(table, recs):
    lines = ['/* GENERATED by tools/song_title.py. Do not edit: rerun the tool. NEW CE data. */',
             '#ifndef SONG_TITLE_DATA_H', '#define SONG_TITLE_DATA_H',
             f'#define SONG_STATIC_CHILD {STATIC_CHILD}', f'#define SONG_TITLE_CHILD {TITLE_CHILD}',
             f'#define SONG_STATIC_X {STATIC_X}', f'#define SONG_STATIC_W {STATIC_W}',
             f'#define SONG_PIECE_W {PIECE_W}', f'#define SONG_PIECE_BYTES {PIECE_BYTES}',
             f'#define SONG_Y {Y}', f'#define SONG_H {H}',
             f'#define SONG_BAND_A {{{", ".join(map(str, BAND_A))}}}',
             f'#define SONG_BAND_B {{{", ".join(map(str, BAND_B))}}}',
             '/* CLUT ids (y << 6 | x >> 4); each colour row has its coverage mask one row below. */',
             f'#define SONG_CLUT_TITLE 0x{(Y + ROW_TITLE) << 6 | CLUT_X >> 4:04X}',
             f'#define SONG_CLUT_NOTE 0x{(Y + ROW_NOTE) << 6 | CLUT_X >> 4:04X}',
             f'#define SONG_CLUT_STAGE 0x{(Y + ROW_STAGE) << 6 | CLUT_X >> 4:04X}',
             '/* 4bpp texture pages (x / 64) and texel columns inside them. */',
             f'#define SONG_TPAGE_NOTE {STATIC_X // 64}',
             f'#define SONG_U_GROWN_TOP {GROWN_TOP_X % 64 * 4}',
             f'#define SONG_U_GROWN_BOTTOM {GROWN_BOTTOM_X % 64 * 4}',
             f'#define SONG_U_NOTE {NOTE_X % 64 * 4}',
             f'#define SONG_NOTE_W {NOTE_SIZE[0]}', f'#define SONG_NOTE_H {NOTE_SIZE[1]}',
             f'#define SONG_GROWN_W {GROWN_RECT[2]}', f'#define SONG_GROWN_H {GROWN_RECT[3]}',
             '/* One record per titled XA track: its first line\'s texel u and texture page (bit 4 =',
             ' * the y 256 band) in VRAM, width and dy (from the one-line rows; dx is 0). Compact since',
             ' * 2026-11-18 (the arcade songs\' titles had to fit the timing HUD slots): the track is a u8',
             ' * (every XA track is < 224; the playing track -1 matches none), one line only, and the',
             ' * box rows, which title_box never read, are left out. */',
             'typedef struct { u8 track,width,u,tpage,w; s8 dy; } SongTitleRec;',
             '/* The stage slot (2026-11-19): one title per stage (the Korean arcade song) is uploaded here from child',
             ' * SONG_SLOT_CHILD at load: SONG_SLOT_STAGES 8-byte heads by stage id (that title\'s SongTitleRec, 0, 0),',
             ' * then an image per stage id every SONG_SLOT_STRIDE bytes. Its record is copied to CE_SlotTitle. */',
             f'#define SONG_SLOT_CHILD {SLOT_CHILD}',
             f'#define SONG_SLOT {{{layout()[3][0]}, {layout()[3][1]}, {layout()[3][2]}, {H}}}',
             f'#define SONG_SLOT_STAGES {SLOT_STAGE_IDS}',
             f'#define SONG_SLOT_HEAD {SLOT_HEAD}',
             f'#define SONG_SLOT_STRIDE {SLOT_STRIDE}',
             f'#define SONG_TITLE_COUNT {len(recs[0]) + slot_pad(len(recs[0])) + 1}',
             f'#define SONG_SLOT_ENTRY {len(recs[0]) + slot_pad(len(recs[0]))}',
             f'/* {len(table)} titles: ' + '; '.join(f"{t['track']} {t['name']}" for t in table)
             .encode('ascii', 'backslashreplace').decode() + ' */',          # the header stays ASCII (Hangul escaped)
             '/* Not const: the last entry is the stage slot\'s, written at load (4-aligned; zero records track 0, which',
             ' * the Heat record before them always matches first). */',
             'static SongTitleRec __attribute__((aligned(4))) song_titles[SONG_TITLE_COUNT]={',
             *['    {' + ','.join(map(str, struct.unpack('<BBBBBb', r))) + '},' for r in recs[0]],
             *['    {0,0,0,0,0,0},' for _ in range(slot_pad(len(recs[0])) + 1)],
             '};',
             '#endif', '']
    return '\n'.join(lines)


# The whole HUD pack is read into two buffers: in a match player 1's model buffer at 800DDF98 (488,092 bytes,
# docs/MODEL_EDITING.md), on the SOUNDTRACK select the row-212 window 800C7800..800F8CF8 that the extras row loads
# into afterwards (soundtrack_preload.c BUFFER, select_variants ROW_BASE / ROW_LIMIT): the smaller bounds it.
HUD_PACK_LIMIT = 0x800F8CF8 - 0x800C7800


def install(archive):
    """Build step (tools/build.py, after hud_hints): the HUD pack gains children 11 and 12 (and 13, the SOUNDTRACK art;
    14, the stage slot's titles)."""
    from hiro_jp import table as toc_of, room
    band_a, titles, table, recs = title_blocks(static_block(archive))
    if not HEADER.is_file() or HEADER.read_text() != header_text(table, recs):
        raise ValueError('decomp/timing_display/song_title_data.h is stale: run tools/song_title.py, '
                         'then tools/timing_display.py --apply and export Studio')
    toc = toc_of(archive)
    offset, size = toc[HUD_ENTRY]
    pack = archive[offset:offset + size]
    old = kids(pack)
    if len(old) != STATIC_CHILD:
        raise ValueError(f'HUD pack has {len(old)} children; expected the retail {STATIC_CHILD}')
    from build_frida_model import dfs
    import select_soundtrack                         # child 13: the SOUNDTRACK select's art (NEW CE 2026-11-18): the select
    art = select_soundtrack.art_layout()[0]           # preloader uploads it; a match loads only children 11 and 12
    code = select_soundtrack.resident_code()          # child 15: the SOUNDTRACK package's resident part (2026-11-19)
    new = dfs(old + [band_a, titles, art, slot_child(), code])   # child 14: the stage slot's titles (2026-11-19)
    if len(new) > HUD_PACK_LIMIT:
        raise ValueError(f'the HUD pack is {len(new)} bytes; its select buffer holds {HUD_PACK_LIMIT}')
    if kids(new)[:STATIC_CHILD] != old:
        raise AssertionError('HUD pack children changed while appending')
    out = bytearray(archive)
    space = room(toc, HUD_ENTRY, len(out))
    if len(new) <= space:
        where = offset
        out[where:where + space] = new.ljust(space, b'\0')
    else:
        out.extend(b'\0' * (-len(out) & 0x7FF))
        where = len(out)
        out.extend(new)
        out.extend(b'\0' * (-len(out) & 0x7FF))
    struct.pack_into('<II', out, 8 + 8 * HUD_ENTRY, where, len(new))
    receipt = dict(titles=table, variant_tracks=VARIANT_TRACKS,
                   static_rect=[STATIC_X, Y, STATIC_W, H], bins=BINS,
                   hud_pack_bytes=len(new), moved=where != offset,
                   band_a_sha256=hashlib.sha256(kids(new)[STATIC_CHILD]).hexdigest(),
                   titles_sha256=hashlib.sha256(titles).hexdigest(),
                   slot=list(layout()[3]), slot_sha256=hashlib.sha256(kids(new)[SLOT_CHILD]).hexdigest(),
                   arcade_rom_sha256=hashlib.sha256(rom()).hexdigest(),
                   source_sha256=hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
                   lettering_sha256=hashlib.sha256((ROOT / 'tools/arcade_lettering.py').read_bytes()).hexdigest())
    return bytes(out), receipt


def preview(out):
    """Every title as the match shows it (ink colour over a dark panel), and the notes."""
    from PIL import Image
    note, grown, pal = notes()
    out.mkdir(parents=True, exist_ok=True)
    def rgba(a, palette):
        lut = np.array([(c & 31, c >> 5 & 31, c >> 10 & 31, 31 if c else 0) for c in palette], float) * 255 / 31
        return Image.fromarray(lut.astype(np.uint8)[a])
    for name, a in (('note', note), ('note_grown', grown)):
        im = rgba(a, pal); im.resize((im.width * 4, im.height * 4), Image.Resampling.NEAREST).save(out / f'{name}.png')
    colour, mask = title_palette()
    cov_lut = np.array([(c & 31) / 31 if c else 0 for c in mask])
    col_lut = np.array([((c & 31) * 8, (c >> 5 & 31) * 8, (c >> 10 & 31) * 8) for c in colour], float)
    rows = []
    for track, name, source in titles():
        width, ps = pieces(strip(source))
        canvas = np.zeros((H + 14, 256, 3)); canvas[:] = (40, 30, 45)
        for a, dx, dy in ps:
            y0 = 5 + dy
            reg = canvas[y0:y0 + H, 8 + dx:8 + dx + a.shape[1]]
            k = cov_lut[a][:reg.shape[0], :reg.shape[1], None]
            reg[:] = reg * (1 - k) + col_lut[a][:reg.shape[0], :reg.shape[1]]
        rows.append((track, canvas))
    sheet = np.concatenate([c for _, c in rows])
    Image.fromarray(sheet.clip(0, 255).astype(np.uint8)).resize((256 * 3, sheet.shape[0] * 3),
        Image.Resampling.NEAREST).save(out / 'titles.png')
    print('titles', [t for t, _ in rows])


if __name__ == '__main__':
    sys.stdout.reconfigure(errors='backslashreplace')         # Hangul titles on a cp932 console
    _, _, table, recs = title_blocks()
    HEADER.write_text(header_text(table, recs), newline='\n')
    print('wrote', HEADER.relative_to(ROOT), table)
    preview(ROOT / 'BAG2_build/generated/song_title')
