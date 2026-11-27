"""The SOUNDTRACK character select (CE marker 5): build its package and plan its preloader. NEW CE tool (2026-11-18).

    python tools/select_soundtrack.py             # build the package, print sizes and the lists
    python tools/select_soundtrack.py --offline   # also write the preloader's Studio edits (this checkout) + receipt
    python tools/select_soundtrack.py --apply     # the same into live Studio (ghidra lock)

The package (decomp/character_select/readable/select_soundtrack/select_soundtrack.c, NEW CE C) is compiled at
SOUNDTRACK_PACKAGE_ADDR and placed in the select extras row (archive row 212) by tools/select_variants.py attach(),
in the gap after Gas-O's portrait. Its data come from the song registry (tools/soundtrack_songs.json: one list per
character-select owner, the group's songs in order) and the song-title records (decomp/timing_display/
song_title_data.h, tools/song_title.py). Design: notes/soundtrack_menu_20261118/PLAN.md s4.5-4.7.

The preloader (decomp/character_select/readable/select_soundtrack/soundtrack_preload.c) is a Studio edit in CE Select
Assets and Hooks (guarded; a repeat run changes nothing):
  800A8330..800A87FF  its code (zero padding after the RANDOM helper 800A8300..800A832B; must be zero or this receipt's)
  800A8A60            Burger Dog's setup tail: j Gaso_SelectSetup -> j Soundtrack_SelectPreload (which ends in it)
"""
import hashlib
import json
import re
import struct
import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))

ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIR = ROOT / 'decomp/character_select/readable/select_soundtrack'
WORK = ROOT / 'BAG2_build/generated/select_soundtrack'
TITLE_DATA = ROOT / 'decomp/timing_display/song_title_data.h'
PACKAGE_ADDR, PACKAGE_LIMIT = 0x800E60C0, 0x800E6F48     # select_soundtrack.h; 800E6F48..800E7000 (before Kelly (BAG1)'s
#                                                          preview) is select_variants.py's .ext4 since 2026-11-25
# Smaller row-212 gaps for single functions (section .text.gap.<name>): the unused tails of the 0x3000 slots of the
# 11704-byte (0x2DB8) stage-preview TIMs and the gap after the ROBO-Z name image. Each part is checked against its gap.
# h (2026-11-19): the tail of Capoeira (1G)'s preview slot (the TIM ends 800F5DB8; Robo-Z (1G)'s starts 800F5E00).
# i (2026-11-19): after the Heat portrait TIM (select_variants.heat_portrait, 0x90A0 bytes from 800D0000: ends 800D90A0)
#   up to the 1st Groove texels (FIRST_GROOVE_PIXELS 800D9100); zero padding before (select_variants.attach checks overlap).
GAPS = {'a': (0x800E9DC0, 0x800EA000), 'b': (0x800ECDC0, 0x800ECFA0), 'c': (0x800EFDC0, 0x800F0000),
        'd': (0x800F2DC0, 0x800F3000), 'e': (0x800DCDC0, 0x800DD000), 'f': (0x800D9E20, 0x800DA000),
        'g': (0x800F8BB8, 0x800F8CF8), 'h': (0x800F5DC0, 0x800F5E00), 'i': (0x800D90A0, 0x800D9100),
        'r': (0x800A7578, 0x800A8000), 'q': (0x800A8560, 0x800A8800),
        's': (0x800C40A0, 0x800C4400), 't': (0x800C4600, 0x800C4800)}
# r (2026-11-19): not in row 212 but the package's RESIDENT part: RAM after the Select Extension package (row 40 at
#   80098000 + 0xF574 = 800A7574) and before CE Select Assets (800A8000), unused while the select runs (runtime canary,
#   notes/arcade_songs_20261118/runtime/ram_canary.py: intact through the VERSUS select and the SOUNDTRACK screen,
#   overwritten only by the match's overlay after the exit; 800A7600..800A7EFF first, the whole 800A7578..800A7FFF in
#   round 5, ram_canary_wide.json, when the nine-slice card and the turned arrow moved here). Its bytes travel as HUD pack child CODE_CHILD, padded to
#   the whole gap, and the preloader copies them there (soundtrack_preload.c) in the two selects that run the package.
# q (NEW CE 2026-11-22, the VERSUS P2 join and CPU LEVEL box, select_soundtrack.c versus_p2): also resident, the tail
#   of the preloader's own zero region in CE Select Assets (800A8330..800A87FF, PRELOAD..PRELOAD_END; the preloader's
#   code ends before 800A8560 since 2026-11-22), filled the same way: the code child holds gap r, then gap q, and the preloader copies both.
#   Studio keeps that tail zero (the receipt's allocation); only the VERSUS select and the SOUNDTRACK screen run it.
# s, t (NEW CE 2026-11-22, the VERSUS players, versus_players.c): resident as well, RAM no row fills while the select runs:
#   after row 43's end (800C40A0; its last CD sector reaches 800C4800, so the select's load leaves it dead) up to the
#   variant package's CLUT buffer (PORTRAIT_CLUT 800C4400..800C45FF), and after that buffer up to Pinky's stage preview
#   (row 156 at 800C4800, loaded after the preloader). Since 2026-11-22 the code child is a table: u32 count, then per gap
#   u32 address, u32 words and the gap's used words (soundtrack_preload.c copies each).
RESIDENT_GAP, CODE_CHILD = 'r', 15
RESIDENT_GAPS = ('r', 'q', 's', 't')
VS_UPDATE_AT = 0x800C40A0   # Versus_Update: first in gap s; versus_cpu.c (CE_DebugSelect_Update) calls it (2026-11-22)
# The variant package's runtime CLUT buffer (512 bytes, the fixture and empty portraits): after Heat (BAG1)'s preview in
# row 212 (800CFDC0) until 2026-11-21, now in RAM no row fills: between row 43's end (800C40A0, its last CD sector
# reaches 800C4800) and Pinky's stage preview (row 156 at 800C4800), unused once entry 13 is decompressed
# (pinky_select.c). Its old place holds the package's section ext1 (select_variants.EXT_SECTIONS).
PORTRAIT_CLUT = 0x800C4400
MAGIC = 0x53540000
ASSETS = 'CE Select Assets and Hooks'
SELECT = 'Character Select'
# The stage select's height. Retail StageSelect_Open sets the stage panel's home y 79 (the slide stops 3 rows short, at
# 76) and StagePanel_DrawName draws the stage name at preview h + 81 and its two arrows centred at h + 86: absolute rows,
# 5 and 10 under the preview at rest (decomp/character_select/readable/character_select/select_stage.c).
# Round 5 (user, 2026-11-19: the song box under the stage select) moved every stage select up: home y STAGE_Y and the
# three immediates with it. Round 8 (user, 2026-11-19: VERSUS's stage select back at its place, the box pushing it up
# when the tracks are listed; the name had come too close to the preview): the home y is retail again, and the name and
# arrows follow the preview: each `lhu v0, 0x12(s3)` (StagePreviewSprites[0].h) reads g_PanelSlot[2].y instead
# (`lhu v0, 0x1A(s2)`, s2 = g_PanelSlot), the name at y + 65 and the arrows at y + 70, so VERSUS at rest is retail
# (76: 141 and 146) and the raised preview (SOUNDTRACK's enter(), VERSUS's list) carries them up. STAGE_Y is that raised
# preview's top (select_soundtrack.c).
STAGE_Y = 37
NAME_BELOW, ARROWS_BELOW = 65, 70           # rows from the preview's top: retail at the VERSUS rest (76 + 65 = 141)
LAYOUT = ((0x80090418, 0x2403004F, 0x2403004F, 'StageSelect_Open: addiu v1, zero, 79 (home y of the panel, retail again)'),
          (0x80093B74, 0x96620012, 0x9642001A, 'StagePanel_DrawName: lhu v0, g_PanelSlot[2].y (was the preview h)'),
          (0x80093B80, 0x24420051, 0x24420000 | NAME_BELOW, 'StagePanel_DrawName: addiu v0, v0, 65 (name y)'),
          (0x80093BC8, 0x96620012, 0x9642001A, 'StagePanel_DrawName: lhu v0, g_PanelSlot[2].y (left arrow)'),
          (0x80093BE0, 0x24420056, 0x24420000 | ARROWS_BELOW, 'StagePanel_DrawName: addiu v0, v0, 70 (left arrow centre y)'),
          (0x80093C58, 0x96620012, 0x9642001A, 'StagePanel_DrawName: lhu v0, g_PanelSlot[2].y (right arrow)'),
          (0x80093C7C, 0x24420056, 0x24420000 | ARROWS_BELOW, 'StagePanel_DrawName: addiu v0, v0, 70 (right arrow centre y)'))
# SelectState_StageSelect's call of CenterEmblem_Draw (VERSUS only) goes through the package's Soundtrack_Emblem, which
# leaves the emblem out while a stage's tracks are listed (round 8, user).
EMBLEM_CALL, EMBLEM_RETAIL = 0x80090814, 0x0C024F41            # jal CenterEmblem_Draw (80093D04)
EMBLEM_AT = 0x800A7578                                         # Soundtrack_Emblem: first in gap r (compile_package checks)


def layout_edits():
    """[(address, retail word, new word, why)]."""
    return list(LAYOUT)
PRELOAD, PRELOAD_LIMIT, PRELOAD_END = 0x800A8330, 0x800A8560, 0x800A8800   # its code; its Studio region ends at END
BURGER_TAIL, GASO_SETUP = 0x800A8A60, 0x800A8260
RECEIPT = ROOT / 'decomp/character_select/soundtrack_preload_import.json'
SELECT_MUSIC = 13
DEFAULT_BEAT = 30.0                 # XA ticks (60 a second) per beat when a song's tempo is not measured: 120 BPM
ROUTINES = dict(Font_DrawText=0x8001F970, Sfx_Play=0x8002D230, PolyFT4_DrawRect=0x80095830, Xa_Play=0x80035760,
                Xa_StopNow=0x800358C8, Xa_SeekFile=0x80035930, Xa_ApplyTrackVolume=0x80035BE0,
                MemCard_ProbeRetry=0x80023D90, MemCard_SaveRetry=0x80023E3C, LoadImage=0x80048234, DrawSync=0x80047F88,
                SelectState_EnterStageSelect=0x80090670, Xa_RequestFade=0x80035A80,   # the stage select (2026-11-19)
                CenterEmblem_Draw=0x80093D04,                                        # the VS emblem (round 8)
                Portrait_Upload=0x80092100)                                          # VERSUS players (2026-11-22)
PRELOAD_BINDINGS = dict(Archive_LoadEntry=0x8001F6C0, Archive_Valid=0x8001F86C, Archive_GetChild=0x8001F8CC,
                        LoadImage=0x80048234, DrawSync=0x80047F88, Gaso_SelectSetup=GASO_SETUP,
                        PolyFT4_DrawRect=0x80095830, FlushCache=0x8004B60C)
# Studio addresses of Main Executable globals; the package uses their relinked addresses (select_variants.GLOBALS).
GLOBALS = dict(LINKED_PAD=0x8005FD60, LINKED_ORDERING_TABLE=0x8006EE88, LINKED_ACTIVE_SIDE=0x8005FBB8,
               LINKED_CE_MARKER=0x8002ED48, LINKED_XA_TRACK=0x8008A350, LINKED_XA_CLOCK=0x8008A354,
               LINKED_SAVE=0x8004F650, LINKED_SOUND_MODE=0x8005E6B8, LINKED_BGM_VOLUME=0x8008A332,
               LINKED_SE_VOLUME=0x8006EFA8, LINKED_FONT_TABLES=0x8005F7A8, LINKED_FONT_SHEETS=0x80052048,
               LINKED_FONT_OT_TOP=0x8006EE74, LINKED_VERSUS_CPU=0x8001F7DE,
               LINKED_PAD_STATUS=0x800606FC, LINKED_GAME_TYPE=0x8005E6A4,
               LINKED_PLAYER_CHARACTER=0x8005FB90)   # 2026-11-23: the last VERSUS cells (Versus_Update)   # VERSUS_CPU: round 8 tag colours; the rest: VERSUS players (2026-11-22)
TAGS = ('US', 'JP', 'KR')
FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0',
         '-Os', '-std=c11', '-ffreestanding', '-fno-builtin', '-fno-common', '-fno-stack-protector',
         '-fno-unwind-tables', '-fno-asynchronous-unwind-tables', '-mno-check-zero-division', '-Wall', '-Werror']


def title_records():
    """{track: (width, u, tpage, w, line)} and the SONG_* defines of song_title_data.h."""
    text = TITLE_DATA.read_text(encoding='utf-8')
    defines = dict(re.findall(r'#define (SONG_\w+) (\S+)', text))
    recs = {}
    for m in re.finditer(r'\{(\d+),(\d+),(\d+),(\d+),(\d+),(-?\d+)\}', text):   # the compact record (2026-11-18)
        track, width, u, tpage, w, _ = map(int, m.groups())
        if not width:                                  # the stage slot's entry and its padding (filled in a match)
            continue
        recs[track] = (width, u, tpage, w, 0)
    # The match's stage-slot titles (the Korean songs, 2026-11-19) have no record in the header; on this screen each has
    # its own place (korean_layout)
    import song_title as S
    if S.SLOT_TRACKS:
        places, _ = korean_layout()
        if set(places) != S.SLOT_TRACKS or set(places) & set(recs):
            raise ValueError(f'the select screen\'s Korean titles {sorted(places)} != the slot titles {sorted(S.SLOT_TRACKS)}')
        recs.update(places)
    return recs, defines


# The Korean songs' titles on this screen (2026-11-19). In a match they share one stage slot in the title bands
# (tools/song_title.py); here a list of any group can open, so each has its own place in the VRAM rows 496..511 right of
# the controller hint, up to x 832 (free on this screen: runtime/vram_map.txt, rows 124..127 = y 496..511, x 512..831
# empty after a list was opened and closed; checked again at runtime with every Korean list open). The preloader uploads
# them as one block with the rest of the art.


# The Korean songs' titles on the select screens (2026-11-19: moved from rows 496..511, x 544..752, whose row 511 holds the
# stage preview's CLUT on the stage select: each preview upload overwrote the titles' bottom row; runtime VRAM dumps of
# the VERSUS stage select and the SOUNDTRACK screen, notes/arcade_songs_20261118/runtime/vs_vram_check.py). Rows
# 240..255 (the last rows of the upper texture pages, drawn through the same TWIN_ROWS window as title band A) are unused
# on both screens in these word ranges; a title never crosses a texture page (u wraps).
# 2026-11-25: the middle span ended at 946, so the titles' last two words per row landed on x 944-945, entries 0-1 of the
# resident font sheet 1 palettes (VRAM 944,240..255; font palettes 16+, loaded once at boot): after any visit to these
# screens the font's transparent colour became title ink, the purple behind DEMONSTRATION, the memory-card YES/NO and
# the campaign save text (user, 2026-11-25). Words 912..943 are the HUD's own palettes, which every match re-uploads.
KOREAN_Y = 240
KOREAN_SPANS = ((783, 896), (912, 944), (960, 1024))


def korean_layout():
    """({track: (width, u, tpage, w, 0)}, [(rect, block bytes)]): the Korean titles in KOREAN_SPANS, rows 240..255."""
    import numpy as np
    import song_title as S
    made = [(track, ps[0][0]) for track, name, source, width, ps in S.layout()[0] if track in S.SLOT_TRACKS]
    widths = {track: width for track, name, source, width, ps in S.layout()[0]}
    spans = [[lo, lo, hi, []] for lo, hi in KOREAN_SPANS]      # start, next free word, end, [(x, piece)]
    places = {}
    for track, a in sorted(made, key=lambda m: -m[1].shape[1]):  # widest first
        words = (a.shape[1] + 3) // 4
        for sp in spans:
            x = sp[1]
            if x // 64 != (x + words - 1) // 64:
                x = (x // 64 + 1) * 64
            if x + words <= sp[2]:
                places[track] = (widths[track], x % 64 * 4, x // 64, a.shape[1], 0)
                sp[3].append((x, a))
                sp[1] = x + words
                break
        else:
            raise ValueError(f'the Korean title of track {track} does not fit KOREAN_SPANS')
    blocks = []
    for lo, nxt, hi, parts in spans:
        if not parts:
            continue
        block = np.zeros((16, (nxt - lo) * 4), np.uint8)
        for x, a in parts:
            block[:, (x - lo) * 4:(x - lo) * 4 + a.shape[1]] = a
        blocks.append(((lo, KOREAN_Y, nxt - lo, 16), S.pack4(block).astype('<u2').tobytes()))
    return places, blocks


def identity(variant):
    """'bag2' -> -1; a port name -> its character id (the roster id select_variants gives a 'port' variant)."""
    if variant == 'bag2':
        return -1
    import port_registry
    for p in port_registry.characters():
        if p['name'] == variant:
            return p['id']
    raise ValueError(f'soundtrack owner variant {variant!r}: no such port in tools/bag1_ports.json')


def port_registry_ring():
    """The stage ring (stage id per slot, RANDOM last): tools/stage_ring.py writes it at its RING table."""
    import port_registry
    return port_registry.STAGE_RING


def ring_table():
    import stage_ring
    return stage_ring.RING


def stage_lists(doc=None):
    """[(stage id, group)] in registry order: the SOUNDTRACK screen's lists, one per stage (the stage select, 2026-11-19).
    Only groups of two or more songs; a stage owns at most one group."""
    import soundtrack_songs as T
    doc = doc or T.load()
    out, seen = [], set()
    for g in doc['groups']:
        if len(g['entries']) < 2:
            continue
        if g['stage'] in seen or not 0 <= g['stage'] < 31:
            raise ValueError(f"stage {g['stage']}: two song groups, or not a ring stage id")
        seen.add(g['stage'])
        out.append((g['stage'], g))
    return out


def lists(doc=None):
    """[(object, identity, [entry with its group])] in registry order (the select entries that own a group)."""
    import soundtrack_songs as T
    doc = doc or T.load()
    out, seen = [], set()
    for g in doc['groups']:
        for o in g['owners']:
            key = (o['object'], identity(o['variant']))
            if key in seen:
                raise ValueError(f'select entry {key} owns two song groups')
            seen.add(key)
            out.append((*key, g))
    return out


def beat(entry, default=DEFAULT_BEAT):
    """(first beat, beat length) in XA ticks, 8.8: the registry entry's measured `tempo` [first, length] (XA clock ticks,
    60 a second, since Xa_Play; tempo_source says where each came from). The first beat is kept modulo the beat length:
    the package holds it in a u16 8.8 (under 256 ticks), and the note pulses on the same grid through the intro."""
    first, length = entry.get('tempo', (0, default))
    return int(round((first % length) * 256)), int(round(length * 256))


# The US / JP / KR tags in the titles' own arcade lettering (song_title.py strip/pieces, title palette indices), placed
# in the unused texels of title band B's texture page 22 (u 208..255; tag_strips() checks the titles leave them free)
# and uploaded by the package on its first frame. row() appends a tag to its title so it scrolls with it.
TAG_PAGE, TAG_U0, TAG_WORDS = 22, 208, 12
TAG_ROWS = [0, 16]                                                       # inked rows, set by tag_strips()


def tag_rect():
    return ((TAG_PAGE - 16) * 64 + TAG_U0 // 4, 496 + TAG_ROWS[0], TAG_WORDS, TAG_ROWS[1] - TAG_ROWS[0])


def tag_strips():
    """(4bpp words as bytes, [(u, width)] per TAGS entry)."""
    import numpy as np
    import song_title as S
    recs, _ = title_records()
    for track, (width, u, tpage, w, line) in recs.items():
        if line:
            raise ValueError(f'track {track}: two-line titles are not checked by tag_strips() (band B page {TAG_PAGE})')
        if tpage == TAG_PAGE and u + w > TAG_U0:
            raise ValueError(f'track {track} title uses band B page {TAG_PAGE} texels {u}..{u + w}: the tags need {TAG_U0}+')
    import soundtrack_songs as T
    used = set(T.shown_tags(T.load(), S.NAMES).values())   # only the tags in use: (US) + (JP) fill the free texels
    block = np.zeros((16, TAG_WORDS * 4), np.uint8)
    out, u = [], TAG_U0
    for t in TAGS:
        if t not in used:
            out.append((0, 0))
            continue
        _, ps = S.pieces(S.strip(('text', f'({t})')))     # in parentheses (user, 2026-11-18)
        a = ps[0][0]
        if len(ps) != 1 or u + a.shape[1] > 255:
            raise ValueError(f'tag {t}: does not fit band B page {TAG_PAGE} after u {u}')
        block[:, u - TAG_U0:u - TAG_U0 + a.shape[1]] = a
        out.append((u, a.shape[1]))
        u += a.shape[1]
    rows = np.flatnonzero(block.any(axis=1))                  # only the inked rows are uploaded (the band is zero)
    TAG_ROWS[:] = [int(rows[0]), int(rows[-1]) + 1]
    return S.pack4(block[TAG_ROWS[0]:TAG_ROWS[1]]).astype('<u2').tobytes(), out


# The scroll arrow: Controller Remap's P1/P2 selector arrow (decomp/controller_remapping/assets/remap_art.c, the
# Japanese select's 12x12 left arrow), turned to point up; draw() flips it for down. Its pixels go to band B page 20's
# unused tail (u 240..251, rows 498..509) and its CLUT under the title/note/stage CLUT rows (x 432, row 246): both free
# on the SOUNDTRACK select (runtime VRAM dump 2026-11-18, runtime/vram_arrow.py).
ARROW_PAGE, ARROW_U, ARROW_V = 20, 240, 2
ARROW_RECT = ((ARROW_PAGE - 16) * 64 + ARROW_U // 4, 496 + ARROW_V, 3, 12)
ARROW_CLUT_RECT = (432, 246, 16, 1)
ARROW_CLUT = 246 << 6 | 432 >> 4


def arrow_data():
    """(4bpp words as bytes, CLUT bytes) of the up arrow."""
    import numpy as np
    import song_title as S
    from c_assets import compile_source
    recs, _ = title_records()
    for track, (width, u, tpage, w, line) in recs.items():
        if tpage == ARROW_PAGE and u + w > ARROW_U:
            raise ValueError(f'track {track} title uses band B page {ARROW_PAGE} texels {u}..{u + w}: the arrow needs {ARROW_U}+')
    tim = compile_source(ROOT / 'decomp/controller_remapping/assets/remap_art.c')['controller_remap_selector_arrows']
    n = struct.unpack_from('<I', tim, 8)[0]
    clut = tim[20:20 + 32]
    x, y, w, h = struct.unpack_from('<4H', tim, 8 + n + 4)
    px = np.frombuffer(tim, np.uint8, w * 2 * h, 8 + n + 12).reshape(h, w * 2)
    idx = np.zeros((h, w * 4), np.uint8)
    idx[:, 0::2], idx[:, 1::2] = px & 15, px >> 4
    up = np.rot90(idx[:12, :12], -1)                         # the left arrow, turned clockwise: points up
    return S.pack4(np.ascontiguousarray(up)).astype('<u2').tobytes(), bytes(clut)


def data_header(doc=None):
    import soundtrack_songs as T
    import song_title
    doc = doc or T.load()
    recs, defines = title_records()
    tags = T.shown_tags(doc, song_title.NAMES)
    titles, songs, rows, beats = [], [], [], []
    for stage, g in stage_lists(doc):
        first = len(songs)
        weights = T.default_weights(g)
        for e, w in zip(g['entries'], weights):
            if e['track'] not in recs:
                raise ValueError(f"track {e['track']}: no song title (tools/song_title.py NAMES)")
            if e['track'] not in [t for t, _ in titles]:
                titles.append((e['track'], recs[e['track']]))
            tag = TAGS.index(tags[e['track']]) if e['track'] in tags else 0xFF
            if beat(e) not in beats:                    # distinct (first, length) pairs: StSong holds an index
                beats.append(beat(e))                  # (6-byte songs since 2026-11-19, the arcade songs' room)
            name = song_title.NAMES[e['track']].encode('ascii', 'backslashreplace').decode()
            if e.get('after_stage_clear'):              # bit 7: 0 until its stage is cleared in 1P (as Song_Table)
                w |= 0x80
            songs.append(f"    {{ {e['track']}, {e['slot']}, {[t for t, _ in titles].index(e['track'])}, {tag}, {w}, "
                         f"{beats.index(beat(e))} }},   /* {name} */")
        rows.append(f"    {{ {stage}, 0, {first}, {len(g['entries'])} }},   /* {g['name']} */")
    sel_first, sel_len = beat(doc.get('select_music', {}))
    labels = doc.get('bar_labels', {})
    keep = ('SONG_H', 'SONG_CLUT_TITLE', 'SONG_CLUT_NOTE', 'SONG_TPAGE_NOTE', 'SONG_U_NOTE', 'SONG_NOTE_W',
            'SONG_NOTE_H')
    out = ['/* GENERATED by tools/select_soundtrack.py from tools/soundtrack_songs.json and song_title_data.h. */']
    out += [f'#define {k} {defines[k]}' for k in keep]
    out += [f'#define SONG_TAIL_SIZE {T.TAIL_SIZE}', f'#define SONG_CPU_LEVEL {T.CPU_LEVEL_AT}', f'#define SONG_VS_LAST {T.VS_LAST_AT}', f'#define SONG_RAM 0x{__import__("soundtrack_pick").song_ram():08X}u',
            f'#define ST_LISTS {len(rows)}', f'#define ST_SONGS {len(songs)}', f'#define ST_TAGS {len(TAGS)}',
            f'#define ST_STAGES 0x{sum(1 << s for s, _ in stage_lists(doc)):08X}u',
            f'#define ST_RING 0x{ring_table():08X}u', f'#define ST_RING_SLOTS {len(port_registry_ring())}',
            f'#define ST_SELECT_FIRST {sel_first}', f'#define ST_SELECT_BEAT {sel_len}',
            f'#define ST_LEFT_LABEL "{labels.get("left", "")}"', f'#define ST_RIGHT_LABEL "{labels.get("right", "")}"',
            f'#define STAGE_Y {STAGE_Y}',
            'static const StList st_lists[ST_LISTS] = {', *rows, '};',
            'static const StSong st_songs[ST_SONGS] = {', *songs, '};',
            f'static const StBeat st_beats[{len(beats)}] = {{ ' + ', '.join(f'{{ {a}, {b} }}' for a, b in beats) + ' };',
            f'static const StTitle st_titles[{len(titles)}] = {{']
    for track, (width, u, tpage, w, line) in titles:
        out.append(f'    {{ {width}, {u}, {tpage}, {w} }},   /* track {track}{" (first line of two)" if line else ""} */')
    _, tags = tag_strips()
    out += ['};', f'#define ST_TAG_TPAGE {TAG_PAGE}',
            'static const u8 st_tag_u[ST_TAGS] = { ' + ', '.join(str(u) for u, _ in tags) + ' };',
            'static const u8 st_tag_w[ST_TAGS] = { ' + ', '.join(str(w) for _, w in tags) + ' };',
            f'#define ST_ARROW_U {ARROW_U}', f'#define ST_ARROW_V {ARROW_V}', f'#define ST_ARROW_TPAGE {ARROW_PAGE}',
            f'#define ST_ARROW_CLUT 0x{ARROW_CLUT:04X}']
    return '\n'.join(out) + '\n'


# The art the preloader uploads after the title bands travels as HUD pack child ART_CHILD (tools/song_title.py install):
# the preloader reads that pack into a dead buffer anyway, so it costs no resident memory. (CE Select Assets has no free
# block: its zero runs are transparent pixels of Hamm's and Burger Dog's select art, test_hamm_port caught one, 2026-11-18.)
# ART_SIZE is this block's own cap (0x2000 until the heading, 2026-11-19); what bounds the whole pack is its buffers:
# song_title.install checks it against the smaller, the select's (HUD_PACK_LIMIT).
ART_CHILD, ART_SIZE = 13, 0x5000      # 0x2800 until 2026-11-22 (then the VERSUS CPU art, versus_level_art.py, and the RANDOM name)
# The list's controller hint (soundtrack_hint_art.py): VRAM texels right of title band B, rows 496..509 (free on this screen,
# runtime/vram_map.txt), CLUT rows 247..249 at x 432 (under the arrow's).
HINT_X, HINT_Y, HINT_CLUT_Y = 512, 496, 247
HINT_ORDER = ('sq', 'play', 'stop', 'sel', 'tracks')  # Square PLAY / STOP; Select TRACKS on the VERSUS stage select (2026-11-19;
                                                      # SONGS until round 8, user)


# The screen's heading (user, 2026-11-19: "Soundtrack" in place of "Stage Select", in the Tengoku Mix lettering of the
# Lettering Studio, BAG2_build/generated/typeface/BAG2_Lettering_Studio.html). Exported by the Studio's own encoder
# (BAG2Studio.encodeTim / metadata: Custom canvas 208 x 20, Character select palette and style, Keep proportions, no
# CLUT, VRAM words 576,256) and committed (*.tim is git-ignored: git add -f). It replaces the stage heading's 208 x 20
# rows of the select UI sheet (SelectUiSprites[3], 4-bit page 576,256, v 0..19; Heading_Draw variant 0), which
# SelectAssets_Load uploads before the preloader runs (CE_Select_LoadRow40's chain) and every select entry uploads
# again, so only this screen shows it; drawn with the heading's own CLUT (indices 5 and 7..15: its rust and yellow).
HEADING_TIM = ROOT / 'tools/assets/select/soundtrack_heading.tim'
HEADING_JSON = ROOT / 'tools/assets/select/soundtrack_heading.json'
HEADING_RECT = (576, 256, 52, 20)


def heading_texture():
    tim = HEADING_TIM.read_bytes()
    meta = json.loads(HEADING_JSON.read_text())
    tag, flag = struct.unpack_from('<II', tim)
    _, x, y, w, h = struct.unpack_from('<I4H', tim, 8)
    if (tag, flag, (x, y, w, h)) != (16, 0, HEADING_RECT) or len(tim) != 20 + 2 * 52 * 20:
        raise ValueError('soundtrack_heading.tim must be the Lettering Studio export: 208x20 4bpp, no CLUT, VRAM (576,256)')
    if (meta.get('text'), meta.get('width'), meta.get('height'), meta.get('palette'), meta.get('font_family'),
            meta.get('image_xy_vram_words'), meta.get('clut_xy')) != ('Soundtrack', 208, 20, 'select', 'Tengoku Mix',
                                                                     [576, 256], None):
        raise ValueError('soundtrack_heading.json does not record the Soundtrack heading export')
    return tim[20:]


def art_layout():
    """(blob bytes, [(VRAM rect, blob offset)], {name: (u, v, w, h, clut)}) of everything the preloader uploads."""
    import numpy as np
    import song_title as S
    import soundtrack_hint_art as H
    blob, uploads = bytearray(), []

    def add(rect, data):
        while len(blob) % 4:
            blob.append(0)
        uploads.append((rect, len(blob)))
        blob.extend(data)
    tags, _ = tag_strips()
    add(tag_rect(), tags)
    apix, aclut = arrow_data()
    add(ARROW_RECT, apix)
    add(ARROW_CLUT_RECT, aclut)
    art, x, hint = H.art(), HINT_X, {}
    for k, name in enumerate(HINT_ORDER):
        idx, clut = art[name]
        words = (idx.shape[1] + 3) // 4
        block = np.zeros((idx.shape[0], words * 4), np.uint8)
        block[:, :idx.shape[1]] = idx
        add((x, HINT_Y, words, idx.shape[0]), S.pack4(block).astype('<u2').tobytes())
        cy = HINT_CLUT_Y + {'sq': 0, 'sel': 0}.get(name, 1)   # the icons share the Square's CLUT, the words theirs
        hint[name] = ((x - 512) * 4, HINT_Y - 256, idx.shape[1], idx.shape[0], cy << 6 | 432 >> 4)
        x += words
    for cy, name in ((0, 'sq'), (1, 'play')):
        add((432, HINT_CLUT_Y + cy, 16, 1), b''.join(int(v).to_bytes(2, 'little') for v in art[name][1]))
    if S.SLOT_TRACKS:                                 # the Korean songs' titles (2026-11-19, korean_layout)
        for rect, data in korean_layout()[1]:
            add(rect, data)
    import versus_level_art                            # the VERSUS CPU LEVEL box and CPU tags (2026-11-22)
    for rect, data in versus_level_art.uploads():
        add(rect, data)
    import random_name_art                             # the RANDOM cell's name (2026-11-22; ONE PLAYER and VERSUS)
    add(*random_name_art.texture())
    add(HEADING_RECT, heading_texture())               # LAST: "Soundtrack" over "Stage Select", skipped in VERSUS
    # The upload table travels with the pieces (2026-11-19; it was preloader data): u32 count, then per upload
    # s16 x, y, w, h and u32 offset from the child's start (soundtrack_preload.c).
    head = len(uploads).to_bytes(4, 'little')
    table = b''.join(struct.pack('<4hI', *rect, 4 + 12 * len(uploads) + off) for rect, off in uploads)
    blob = bytearray(head + table + blob)
    if len(blob) > ART_SIZE:
        raise ValueError(f'the SOUNDTRACK art needs {len(blob)} bytes; keep it under {ART_SIZE}')
    return bytes(blob), uploads, hint


def preload_header():
    """soundtrack_preload_data.h: the art child's number and the hint pieces' texture coordinates."""
    _, uploads, hint = art_layout()
    if tuple(uploads[-1][0]) != HEADING_RECT:
        raise ValueError('the heading must be the last upload (VERSUS skips it)')
    pieces = []                                              # the Options prompts' 3-texel gap between icon and word
    for name in HINT_ORDER:                                  # an icon, then its word after it
        u, v, w, h, clut = hint[name]
        icon = name in ('sq', 'sel')
        x = 0 if icon else hint['sel' if name == 'tracks' else 'sq'][2] + 3
        pieces.append((u, v, w, h, clut, x, (14 - h) // 2))
    hint_w = max(hint['sq'][2] + 3 + hint[n][2] for n in ('play', 'stop'))
    sel_w = hint['sel'][2] + 3 + hint['tracks'][2]
    import versus_level_art
    out = ['/* GENERATED by tools/select_soundtrack.py (art_layout). */',
           f'#define ART_CHILD {ART_CHILD}', f'#define CODE_CHILD {CODE_CHILD}', versus_level_art.header(),
           '#define HINT_TPAGE 24                                   /* x 512, y 256: 4-bit page 8 of the lower half */',
           '/* Square, PLAY, STOP, Select, TRACKS: u, v, w, h, clut, x from the hint start, y from its top */',
           f'#define HINT_W {hint_w}', f'#define HINT_SEL_W {sel_w}',
           f'static const short hint_piece[{len(pieces)}][7] = {{ ' + ', '.join('{ ' + ', '.join(map(str, p)) + ' }'
                                                                         for p in pieces) + ' };']
    return '\n'.join(out) + '\n'


def toolchain_tools():
    from ce_c_functions import toolchain
    tools = toolchain()
    return tools, (lambda name: str(tools['gcc']).replace('gcc.exe', name + '.exe'))


def compile_package(doc=None, work=WORK):
    import relayout
    tools, tool = toolchain_tools()
    work.mkdir(parents=True, exist_ok=True)
    (work / 'soundtrack_data.h').write_text(data_header(doc), encoding='utf-8', newline='\n')
    (work / 'soundtrack_preload_data.h').write_text(preload_header(), encoding='utf-8', newline='\n')   # hint pieces
    defines = [f'-D{k}=0x{relayout.linked(v):08X}u' for k, v in GLOBALS.items()]
    import port_registry
    defines.append(f'-DSTAGE_RING_RANDOM_SLOT={len(port_registry.STAGE_RING) - 1}')   # 2026-11-25: versus_players.c stage_cover
    obj, elf, code = work / 'select_soundtrack.o', work / 'select_soundtrack.elf', work / 'select_soundtrack.bin'
    subprocess.run([str(tools['gcc']), *FLAGS, *defines, '-I', str(work), '-I', str(SOURCE_DIR),
                    '-c', str(SOURCE_DIR / 'select_soundtrack.c'), '-o', str(obj)], check=True)
    script = work / 'select_soundtrack.ld'
    gaps = ''.join(f' .gap_{n} 0x{lo:08X} : {{ *(.text.gap.{n}.first) *(.text.gap.{n}) *(.rodata.gap.{n}) }}\n'
                   for n, (lo, _) in GAPS.items())
    compile_preload(work)
    script.write_text(''.join(f'{k} = 0x{v:08X};\n' for k, v in ROUTINES.items()) + 'SECTIONS {\n' + gaps +
                      f' .text 0x{PACKAGE_ADDR:08X} : {{ KEEP(*(.header)) *(.text*) *(.rodata*) *(.data*) }}\n'
                      ' .bss : { *(.bss*) *(.sbss*) *(COMMON) }\n'
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n',
                      newline='\n')
    subprocess.run([tool('ld'), '--no-check-sections', '-T', str(script), '-e', 'soundtrack_package', str(obj),
                    '-o', str(elf)], check=True)
    subprocess.run([tool('objcopy'), '-O', 'binary', '-j', '.text', str(elf), str(code)], check=True)
    head = subprocess.run([tool('objdump'), '-h', str(elf)], check=True, capture_output=True, text=True).stdout
    bss = [l.split() for l in head.splitlines() if ' .bss ' in l]
    bss_end = int(bss[0][3], 16) + int(bss[0][2], 16) if bss else 0
    blob = code.read_bytes()
    blob += bytes(max(0, bss_end - PACKAGE_ADDR - len(blob)))   # .bss is zero on the disc
    if PACKAGE_ADDR + len(blob) > PACKAGE_LIMIT:
        raise ValueError(f'the SOUNDTRACK package needs {len(blob)} bytes; room {PACKAGE_LIMIT - PACKAGE_ADDR}')
    if struct.unpack_from('<I', blob)[0] != MAGIC:
        raise ValueError('SOUNDTRACK package magic missing: the header must be the first object')
    parts = [(PACKAGE_ADDR, blob)]
    for n, (lo, hi) in GAPS.items():
        out = work / f'select_soundtrack.gap_{n}.bin'
        subprocess.run([tool('objcopy'), '-O', 'binary', '-j', f'.gap_{n}', str(elf), str(out)], check=True)
        data = out.read_bytes() if out.exists() else b''
        if lo + len(data) > hi:
            raise ValueError(f'SOUNDTRACK gap {n} ({lo:08X}) needs {len(data)} bytes; room {hi - lo}')
        if n in RESIDENT_GAPS:                               # HUD pack child CODE_CHILD, not row 212
            RESIDENT[n] = data + bytes(-len(data) & 3)
        elif data:
            parts.append((lo, data))
    listing = subprocess.run([tool('nm'), str(elf)], check=True, capture_output=True, text=True).stdout
    emblem = [int(q[0], 16) & 0xFFFFFFFF for q in (l.split() for l in listing.splitlines()) if q[-1:] == ['Soundtrack_Emblem']]
    if emblem != [EMBLEM_AT]:
        raise ValueError(f'Soundtrack_Emblem must start gap {RESIDENT_GAP} ({EMBLEM_AT:08X}): the emblem call is a fixed jal')
    update = [int(q[0], 16) & 0xFFFFFFFF for q in (l.split() for l in listing.splitlines()) if q[-1:] == ['Versus_Update']]
    if update != [VS_UPDATE_AT]:
        raise ValueError(f'Versus_Update must start gap s ({VS_UPDATE_AT:08X}): versus_cpu.c calls it there')
    (work / 'select_soundtrack.dis.txt').write_text(subprocess.run([tool('objdump'), '-d', str(elf)], check=True,
                                                    capture_output=True, text=True).stdout, newline='\n')
    (work / 'package.bin').write_bytes(blob)
    return parts


RESIDENT = {}                                                # the last compile's resident gaps: {name: used bytes}


def resident_code():
    """HUD pack child CODE_CHILD: the package's resident functions (tools/song_title.py install), as the table
    soundtrack_preload.c copies: u32 count, then per gap u32 address, u32 words, the words."""
    compile_package()
    out = struct.pack('<I', len(RESIDENT_GAPS))
    for n in RESIDENT_GAPS:
        out += struct.pack('<II', GAPS[n][0], len(RESIDENT[n]) // 4) + RESIDENT[n]
    return out


def attach_parts():
    """[(address, bytes)] for tools/select_variants.py attach(): the package and its gap functions."""
    parts = compile_package()
    print('select soundtrack: ' + ', '.join(f'{len(d)} B at 0x{a:08X}' for a, d in parts))
    return parts


PRELOAD_SYMS = {}


def compile_preload(work=WORK):
    tools, tool = toolchain_tools()
    work.mkdir(parents=True, exist_ok=True)
    obj, elf, out = work / 'soundtrack_preload.o', work / 'soundtrack_preload.elf', work / 'soundtrack_preload.bin'
    (work / 'soundtrack_preload_data.h').write_text(preload_header(), encoding='utf-8', newline='\n')
    # Studio-resident code: the final link (tools/relayout.py) retargets its references into moved data itself, so it is
    # compiled against the Studio addresses (row-212 package code is not relinked and gets linked ones; runtime 2026-11-18:
    # linked addresses here were shifted twice)
    defines = [f'-D{k}=0x{v:08X}u' for k, v in GLOBALS.items() if k.startswith('LINKED_FONT') or k == 'LINKED_ORDERING_TABLE']
    subprocess.run([str(tools['gcc']), *FLAGS, *defines, '-I', str(work), '-c', str(SOURCE_DIR / 'soundtrack_preload.c'),
                    '-o', str(obj)], check=True)
    script = work / 'soundtrack_preload.ld'
    script.write_text(''.join(f'{k} = 0x{v:08X};\n' for k, v in PRELOAD_BINDINGS.items()) + 'SECTIONS {\n'
                      f' .text 0x{PRELOAD:08X} : {{ *(.text*) *(.rodata*) *(.data*) *(.bss*) }}\n'
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n',
                      newline='\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'Soundtrack_SelectPreload', str(obj), '-o', str(elf)], check=True)
    subprocess.run([tool('objcopy'), '-O', 'binary', '-j', '.text', str(elf), str(out)], check=True)
    code = out.read_bytes()
    if PRELOAD + len(code) > PRELOAD_LIMIT:
        raise ValueError(f'soundtrack_preload.c needs {len(code)} bytes; room {PRELOAD_LIMIT - PRELOAD}')
    listing = subprocess.run([tool('nm'), str(elf)], check=True, capture_output=True, text=True).stdout
    syms = {p[2]: int(p[0], 16) & 0xFFFFFFFF for p in (l.split() for l in listing.splitlines()) if len(p) == 3}
    if syms['Soundtrack_SelectPreload'] != PRELOAD:
        raise ValueError('Soundtrack_SelectPreload must be first')
    PRELOAD_SYMS.clear(); PRELOAD_SYMS.update(syms)
    return code


def j(target):
    return struct.pack('<I', 0x08000000 | (target >> 2) & 0x3FFFFFF)


def jal(target):
    return struct.pack('<I', 0x0C000000 | (target >> 2) & 0x3FFFFFF)


def plan(p):
    """The preloader's guarded edits into hamm_studio.Plan p; returns its receipt."""
    old = json.loads(RECEIPT.read_text()) if RECEIPT.exists() else None
    code = compile_preload()
    desired = code + bytes(PRELOAD_END - PRELOAD - len(code))   # gap q (PRELOAD_LIMIT..PRELOAD_END) stays zero in Studio
    region = p.get(ASSETS, PRELOAD, PRELOAD_END - PRELOAD)
    if region != bytes(len(region)) and not (old and region.hex() == old['allocation']):
        raise ValueError(f'{ASSETS} {PRELOAD:08X}..{PRELOAD_END - 1:08X} has an independent edit; reconcile it')
    tail = p.get(ASSETS, BURGER_TAIL, 4)
    if tail not in (j(GASO_SETUP), j(PRELOAD)):
        raise ValueError(f'{ASSETS} {BURGER_TAIL:08X}: Burger Dog setup tail is not j Gaso_SelectSetup ({tail.hex()})')
    p.put(ASSETS, PRELOAD, desired, 'SOUNDTRACK select preloader (soundtrack_preload.c): title bands in marker 5', True)
    p.put(ASSETS, BURGER_TAIL, j(PRELOAD), 'select setup chain: Burger Dog -> SOUNDTRACK preloader -> Gas-O', True)
    round5 = {0x80090418: 0x24030025, 0x80093B80: 0x24420027, 0x80093BE0: 0x2442002C, 0x80093C7C: 0x2442002C}
    for a, old, new, why in layout_edits():
        cur = struct.unpack('<I', p.get(SELECT, a, 4))[0]
        if cur not in (old, new, round5.get(a)):
            raise ValueError(f'{SELECT} {a:08X}: {cur:08X} is neither retail {old:08X} nor the layout edit; reconcile it')
        p.put(SELECT, a, struct.pack('<I', new), 'stage select layout (SOUNDTRACK round 5, round 8): ' + why, True)
    compile_package()                                        # checks Soundtrack_Emblem is at EMBLEM_AT
    emblem = jal(EMBLEM_AT)
    cur = p.get(SELECT, EMBLEM_CALL, 4)
    word = struct.unpack('<I', cur)[0]
    earlier = word >> 26 == 3 and GAPS[RESIDENT_GAP][0] <= (0x80000000 | (word & 0x3FFFFFF) << 2) < GAPS[RESIDENT_GAP][1]
    if word != EMBLEM_RETAIL and cur != emblem and not earlier:    # earlier: a redirect into gap r before the pin
        raise ValueError(f'{SELECT} {EMBLEM_CALL:08X}: {cur.hex()} is neither jal CenterEmblem_Draw nor the redirect')
    p.put(SELECT, EMBLEM_CALL, emblem, 'VERSUS stage select: the VS emblem via Soundtrack_Emblem (round 8)', True)
    return dict(schema=1, layout={f'{a:08X}': f'{new:08X}' for a, _, new, _ in layout_edits()}, emblem=emblem.hex(),
                source='decomp/character_select/readable/select_soundtrack/soundtrack_preload.c',
                source_sha256=hashlib.sha256((SOURCE_DIR / 'soundtrack_preload.c').read_bytes().replace(b'\r\n', b'\n'))
                .hexdigest(), allocation=desired.hex(),
                chain=dict(address=f'{BURGER_TAIL:08X}', new=j(PRELOAD).hex()))


def write_receipt(receipt):
    RECEIPT.write_text(json.dumps(receipt, indent=1) + '\n', encoding='utf-8', newline='\n')


if __name__ == '__main__':
    parts = compile_package()
    print(', '.join(f'{len(d)} B at {a:08X}' for a, d in parts), f'(main room {PACKAGE_LIMIT - PACKAGE_ADDR} B)')
    for stage, g in stage_lists():
        print(f'  stage {stage:2}: {g["name"]} {[e["track"] for e in g["entries"]]}')
    if '--offline' in sys.argv or '--apply' in sys.argv:
        import hamm_studio as hs
        p = hs.Plan()
        receipt = plan(p)
        print(json.dumps({k: len(v) for k, v in p.changes.items()}))
        if '--offline' in sys.argv:
            import widescreen
            widescreen.write_offline(p)
        else:
            from hamm_studio import request
            for name, changes in p.changes.items():
                path = next(c['project_path'] for c in p.m['components'] if c['name'] == name)
                print(request('patch_bytes', project='BAG2CE_Studio', path=path,
                              changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))
                print(request('save_program', project='BAG2CE_Studio', path=path))
        write_receipt(receipt)
