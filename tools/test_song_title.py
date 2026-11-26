"""Song title intro (new CE code in decomp/timing_display/timing_display.c).

Retail and rebuilt Game Flow MIPS run in Unicorn, as in test_timing_display. Covers what
can be decided without a console: the banner choice against the retail block, the READY/GO
packets, the STAGE label's glyph geometry, the fade arithmetic, the note's packets and the
HUD-pack upload. Assets are checked against the retail and arcade sources. Not a substitute
for the cold-boot checks recorded in notes/song_title_20261112/HANDOFF.md.
"""
import struct
import unittest

import numpy as np

import song_title as S
import test_timing_display as H
import timing_display as T
from unicorn import UC_HOOK_CODE
from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_S2, UC_MIPS_REG_T1, UC_MIPS_REG_V0

BLOCK, RESUME = T.INTRO_BLOCK[0], T.INTRO_BLOCK[1] + 4      # both retail exits pass 8009CD80
# The rebuilt image has no intro block since Match_UpdateFrame became compiled C (2026-11-18, match_frame.c
# calls CE_IntroHud(t) at the same point): it runs the old four-word block, placed off the image.
TRAMPOLINE = 0x80170200


def intro_hud():
    """CE_IntroHud's address in the rebuilt image (the compile that filled H.TimingTests.blobs)."""
    for owner in (SongTitleTests, RewriteTests, H.TimingTests):   # whichever compiled the rebuilt image
        if getattr(owner, 'symbols', None):
            return owner.symbols['CE_IntroHud']
    raise RuntimeError('no compiled symbols yet')
BOX_MODE = 0xE1000640                                       # the name box's subtractive mode
FONT_TABLE, STATE_PAD = 0x801C4000, 0
GLYPHS = {c: (8 * i, 40, 9 + i % 3) for i, c in enumerate('STAGE0123456789')}
STAGE_Y = 0x18


class Machine(H.Machine):
    def __init__(self, patched=False):
        super().__init__(patched)
        self.block = BLOCK
        if patched:
            self.block = TRAMPOLINE
            self.write(TRAMPOLINE, struct.pack('<4I', 0x0C000000 | (intro_hud() >> 2) & 0x3FFFFFF,
                                               0x02402021, 0x08000000 | (RESUME >> 2) & 0x3FFFFFF, 0))
        table = bytearray(b'SF' + bytes((10, 0)) + b'\xff\0\0' * 96)
        for c, record in GLYPHS.items():
            at = 4 + (ord(c) - 0x20) * 3
            table[at:at + 3] = bytes(record)
        self.write(FONT_TABLE, table)
        self.put(0x8005F7A8 + 4, FONT_TABLE)
        self.put(0x80052048 + 0x14, 0x3C38, 'H'); self.put(0x80052048 + 0x16, 0x000E, 'H')
        # The executable's strlen is the BIOS A0 call 0x1B; the BIOS is not in this machine.
        self.write(0xA0, struct.pack('<2I', 0x03E00008, 0))
        self.u.hook_add(UC_HOOK_CODE, self.bios, begin=0xA0, end=0xA0)

    def bios(self, u, address, size, data):
        function = u.reg_read(UC_MIPS_REG_T1)
        if function == 0x2F:                                  # rand(): the BIOS LCG, 15 bits
            self.seed = (getattr(self, 'seed', 0x24040001) * 0x41C64E6D + 0x3039) & 0xFFFFFFFF
            u.reg_write(UC_MIPS_REG_V0, self.seed >> 16 & 0x7FFF)
            return
        assert function == 0x1B, f'BIOS A0 call {function:#x} is not emulated'
        at = text = u.reg_read(UC_MIPS_REG_A0)
        while self.read(at, 1) != b'\0':
            at += 1
        u.reg_write(UC_MIPS_REG_V0, at - text)

    def intro(self, t, beat_index=0, beats_left=8, game_type=1, stage=0, cleared=0, step=2, track=0):
        self.put(0x8008A350, track, 'h')                      # g_XaTrackPlaying
        self.put(0x8005F7C0, beat_index, 'h'); self.put(0x8005FB48, beats_left, 'h')
        self.put(0x8005E6A4, game_type, 'h'); self.put(0x8005FB56, stage, 'h')
        self.put(0x8005FB61, cleared, 'B'); self.put(0x8006EE8C, step)
        self.u.reg_write(UC_MIPS_REG_S2, t & 0xffffffff)
        start = len(self.packets())
        self.u.emu_start(self.block, RESUME, count=500000)
        assert self.get(0x801EF010, 'I') == 0xC0DEF00D, 'Write beyond four-entry HUD OT'
        return self.packets()[start:]


def sprites(packets):
    """(x, y, u, v, clut, w, h, colour word, draw mode) of every sprite with its texture-page packet."""
    found, modes = [], []
    ps = prims(packets)
    if len(ps) >= 2 and ps[-1] == (BOX_MODE,) and len(ps[-2]) == 3:
        ps = ps[:-1]                                          # the name box's mode (after its tiles)
    for p in ps:
        if len(p) == 4 and p[0] >> 24 in (0x64, 0x65, 0x66, 0x67):
            x, y, u, v, clut, w, h = struct.unpack('<hhBBHHH', struct.pack('<3I', *p[1:]))
            found.append((x, y, u, v, clut, w, h, p[0]))
        elif len(p) == 1 and p[0] >> 24 == 0xE1:
            modes.append(p[0])
    assert len(found) == len(modes)
    return [s + (m,) for s, m in zip(found, modes)]


def table():
    """{track: record fields} and the second lines, as compiled into the HUD code."""
    _, _, _, (recs, lines) = S.title_blocks()
    keys = ('track', 'width', 'u', 'tpage', 'w', 'dy')
    return {r[0]: dict(zip(keys, r)) for r in (struct.unpack('<BBBBBb', x) for x in recs)}, lines


REC, LINES = table()
HEAT_W = REC[0]['width']
HOME = 456 - HEAT_W - 8 - 13                                # the note's centre beside Heat's title


def prims(packets):
    out, at = [], 0
    while at < len(packets):
        words = struct.unpack_from('<I', packets, at)[0] >> 24
        out.append(struct.unpack_from(f'<{words}I', packets, at + 4)); at += 4 + 4 * words
    return out


class SongTitleTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        blobs, cls.symbols = T.compile_code()
        H.TimingTests.blobs = {**blobs, **T.hooks(cls.symbols)}
        cls.state = cls.symbols['CE_SongTitle']

    def state_of(self, m):
        return m.get(self.state, 'h'), m.get(self.state + 2, 'B')

    def test_ready_and_go_packets_match_retail(self):
        for native, name in ((0x80092A10, 'Hud_DrawReady'), (0x80092B28, 'Hud_DrawGo')):
            self.assertEqual(self.symbols[name], native)
            old, new = Machine(), Machine(True)
            old.call(native); new.call(self.symbols[name])
            self.assertEqual(old.packets(), new.packets(), name)
            self.assertEqual(old.read(0x801EF000, 16), new.read(0x801EF000, 16), name)

    def test_banner_choice_matches_the_retail_block(self):
        """Same READY/GO packets and the same STAGE glyph rectangles for every branch."""
        for t in (-5, 0, 1, 14, 15, 16, 300, 599, 600, 700):
            for beat_index in (0, 1, 9):
                for beats_left in (0, 1, 2, 3, 4, 5, 6):
                    for game_type in (0, 1, 2, 3):
                        for cleared in (0, 8, 9, 11):
                            case = (t, beat_index, beats_left, game_type, cleared)
                            old, new = Machine(), Machine(True)
                            a = old.intro(t, beat_index, beats_left, game_type, 5, cleared)
                            # A stage without a title; label at full strength as retail draws it.
                            new.put(self.state + 2, 128, 'B')
                            b = new.intro(t, beat_index, beats_left, game_type, 5, cleared, track=-1)
                            native = [s[:4] + s[5:7] for s in sprites(a)]
                            rebuilt = sprites(b)
                            label = bool(native) and native[0][1] == STAGE_Y
                            window = t > 0 and (beat_index < 1 or beats_left > 4) and 14 < t < 600
                            self.assertEqual(label, window and game_type == 1, case)
                            if label:
                                # Colour pass then mask pass per glyph, in retail's glyph order.
                                self.assertEqual([s[:4] + s[5:7] for s in rebuilt[0::2]], native, case)
                                self.assertEqual([s[:4] + s[5:7] for s in rebuilt[1::2]], native, case)
                                for colour, mask in zip(rebuilt[0::2], rebuilt[1::2]):
                                    self.assertEqual((colour[4], colour[7], colour[8] & 0x7FF), (S_CLUT('STAGE'), 0x66808080, 0x60E | 0x20))
                                    self.assertEqual((mask[4], mask[7], mask[8] & 0x7FF), (S_CLUT('STAGE') + 0x40, 0x66808080, 0x60E | 0x40))
                                continue
                            # READY, GO or nothing: the same packets first.
                            self.assertEqual(b[:len(a)], a, case)
                            if window or game_type != 1:
                                self.assertEqual(b, a, case)
                            else:
                                # Outside its window the one-player label is fading out (128 - 16).
                                fading = sprites(b[len(a):])
                                self.assertTrue(fading and all(s[1] == STAGE_Y and s[7] == 0x66707070 for s in fading), case)

    def test_fade_in_hold_and_fade_out(self):
        m = Machine(True)
        seen = []
        for _ in range(20):
            m.intro(300, step=2); seen.append(self.state_of(m))
        self.assertEqual(seen[:4], [(2, 8), (4, 16), (6, 24), (8, 32)])
        self.assertEqual(seen[-1], (40, 128))
        for _ in range(7):                                    # READY: four intro beats left
            packets = m.intro(300, beat_index=3, beats_left=4, step=2); seen.append(self.state_of(m))
        self.assertEqual([a for _, a in seen[20:]], [112, 96, 80, 64, 48, 32, 16])
        self.assertEqual(seen[-1][0], 40)                     # the note stays where it settled
        # Label, title and note share the fading strength; READY itself is untouched.
        self.assertTrue(all(s[7] & 0xFFFFFF == 0x101010 for s in sprites(packets) if s[7] >> 24 == 0x66))
        m.intro(300, beat_index=3, beats_left=4, step=2)
        self.assertEqual(self.state_of(m), (0, 0))

    def test_title_sprite_and_note_at_rest(self):
        m = Machine(True)
        m.put(self.state, 200, 'h'); m.put(self.state + 2, 128, 'B')
        m.put(0x8005FB5E, 40, 'h')                            # 40 frames after the beat
        packets = m.intro(300, beat_index=2, beats_left=8, game_type=2, stage=0)
        title = sprites(packets)
        heat = REC[0]
        self.assertEqual([s[:7] for s in title], [(456 - HEAT_W, 21 + heat['dy'], heat['u'], 240, S_CLUT('TITLE') + c, HEAT_W, 16) for c in (0, 0x40)])
        self.assertEqual([s[8] & 0x7FF for s in title], [0x600 | heat['tpage'] | 0x20, 0x600 | heat['tpage'] | 0x40])
        quads = [p for p in prims(packets) if len(p) == 9]
        self.assertEqual(len(quads), 2)
        for quad, (clut, blend) in zip(quads, ((S_CLUT('NOTE'), 0x20), (S_CLUT('NOTE') + 0x40, 0x40))):
            self.assertEqual(quad[0], 0x2E808080)
            xy = [(struct.unpack('<hh', struct.pack('<I', quad[1 + i * 2]))) for i in range(4)]
            self.assertEqual(xy, [(HOME - 13, 22), (HOME + 13, 22), (HOME - 13, 38), (HOME + 13, 38)])
            self.assertEqual([quad[2 + i * 2] & 0xFFFF for i in range(4)],
                             [S.NOTE_X % 64 * 4, S.NOTE_X % 64 * 4 + 26, S.NOTE_X % 64 * 4 | 16 << 8, S.NOTE_X % 64 * 4 + 26 | 16 << 8])
            self.assertEqual((quad[2] >> 16, quad[4] >> 16), (clut, S.STATIC_X // 64 | blend))
        # Texture window around the quads only: set is linked last (drawn first), cleared after.
        commands = [p[0] for p in prims(packets) if len(p) == 1 and p[0] >> 24 == 0xE2]
        self.assertEqual(commands, [0xE2000000, 0xE20F03C0])
        # then the name box: five tiles and its mode, linked last (drawn first)
        self.assertEqual([len(p) for p in prims(packets)][-10:], [1, 9, 9, 1, 3, 3, 3, 3, 3, 1])

    def test_title_follows_the_playing_track(self):
        """US/JP (SOUNDTRACK) and port alternates: the title of the track that plays."""
        def title_sprites(track, patch=None):
            m = Machine(True)
            if patch:
                patch(m)
            m.put(self.state, 200, 'h'); m.put(self.state + 2, 128, 'B'); m.put(0x8005FB5E, 40, 'h')
            packets = m.intro(300, beat_index=2, beats_left=8, game_type=2, track=track)
            return sprites(packets), [p for p in prims(packets) if len(p) == 9]
        for track in (2, 5, 21, 7, 23, 200, 203, 24):         # US/JP pairs, a port and its JP song
            got, quads = title_sprites(track)
            r = REC[track]
            self.assertEqual([(s[0], s[1], s[2], s[3], s[5], s[8] & 0x1F) for s in got],
                             [(456 - r['width'], 21 + r['dy'], r['u'], 240, r['w'], r['tpage'])] * 2, track)
            self.assertEqual(len(quads), 2, track)
        self.assertNotEqual((REC[5]['u'], REC[5]['tpage']), (REC[21]['u'], REC[21]['tpage']))   # Comet US / JP
        # Two-line titles were dropped on 2026-11-18 (compact records); every title is one sprite pair.
        for track in REC:
            self.assertEqual(len(title_sprites(track)[0]), 2, track)
        none, quads = title_sprites(99)                       # a track without a title
        self.assertEqual((none, quads), ([], []))

    def test_box_behind_the_name(self):
        m = Machine(True)
        m.put(self.state, 200, 'h'); m.put(self.state + 2, 128, 'B')
        packets = prims(m.intro(300, beat_index=2, beats_left=8, game_type=2))
        tiles = [p for p in packets if len(p) == 3 and p[0] >> 24 == 0x62]
        x, y, h, bw = 456 - HEAT_W - 5, 29 - 11, 23, HEAT_W + 10   # the name only, ink rows 24..34 centred
        rows = [(struct.unpack('<hh', struct.pack('<I', p[1])), struct.unpack('<hh', struct.pack('<I', p[2]))) for p in tiles]
        self.assertEqual(rows, [((x + 2, y), (bw - 4, 1)), ((x + 1, y + 1), (bw - 2, 1)), ((x, y + 2), (bw, h - 4)),
                                ((x + 1, y + h - 2), (bw - 2, 1)), ((x + 2, y + h - 1), (bw - 4, 1))])
        self.assertTrue(all(p[0] == 0x62282828 for p in tiles))
        for age in (40, 0, 2, 4):                             # the note at rest and through a bounce
            mm = Machine(True); mm.put(self.state, 200, 'h'); mm.put(self.state + 2, 128, 'B'); mm.put(0x8005FB5E, age, 'h')
            quads = [p for p in prims(mm.intro(300, beat_index=2, beats_left=8, game_type=2)) if len(p) == 9]
            pts = [struct.unpack('<hh', struct.pack('<I', q[1 + i * 2])) for q in quads for i in range(4)]
            # outside the box at rest; the beat's peak (1.31x) reaches its first column
            self.assertTrue(all(px < x + (0 if age == 40 else 2) for px, _ in pts), (age, pts))
        # drawn first (linked last), in subtractive mode
        self.assertEqual(packets[-1], (0xE1000640,))
        m2 = Machine(True); m2.put(self.state, 200, 'h'); m2.put(self.state + 2, 64, 'B')
        half = [p for p in prims(m2.intro(300, beat_index=3, beats_left=4, game_type=2)) if len(p) == 3 and p[0] >> 24 == 0x62]
        self.assertTrue(half and all(p[0] & 0xFF < 0x28 for p in half))     # fades with the name

    def test_note_rolls_in_from_beyond_the_left_edge(self):
        last_x = None
        for timer in (0, 4, 32, 64, 96, 124):
            m = Machine(True)
            m.put(self.state, timer - 2, 'h'); m.put(self.state + 2, 64, 'B')
            packets = m.intro(300, step=2)
            quad = [p for p in prims(packets) if len(p) == 9][0]
            xs = [struct.unpack('<hh', struct.pack('<I', quad[1 + i * 2]))[0] for i in range(4)]
            centre = sum(xs) / 4
            if timer == 0:
                self.assertLess(max(xs), 0)                   # wholly off screen
            if last_x is not None:
                self.assertGreater(centre, last_x)
            self.assertLessEqual(centre, HOME + 1)
            last_x = centre
        self.assertGreater(last_x, HOME - 3)

    def test_note_grows_and_hops_on_the_beat(self):
        def quads(age, beat_index=2, clock=0):
            m = Machine(True)
            m.put(self.state, 200, 'h'); m.put(self.state + 2, 128, 'B')
            m.put(0x8005FB5E, age, 'h'); m.put(0x8008A354, clock)
            m.write(0x8005F7E0, struct.pack('<2h', 100, 130))  # first beats: 30 frames apart
            return [p for p in prims(m.intro(300, beat_index=beat_index, game_type=2)) if len(p) == 9]
        def box(quad_list):
            pts = [struct.unpack('<hh', struct.pack('<I', q[1 + i * 2])) for q in quad_list for i in range(4)]
            return min(p[0] for p in pts), min(p[1] for p in pts), max(p[0] for p in pts), max(p[1] for p in pts)
        on_beat = quads(0)
        self.assertEqual(len(on_beat), 4)                     # the grown drawing: two halves, two passes
        self.assertEqual({q[2] & 0xFF for q in on_beat}, {S.GROWN_TOP_X % 64 * 4, S.GROWN_BOTTOM_X % 64 * 4})
        x0, y0, x1, y1 = box(on_beat)
        self.assertGreater(x1 - x0, 32); self.assertGreater(y1 - y0, 19)     # peak 1.31x
        self.assertLess(x1 - x0, 36); self.assertLess(y1 - y0, 23)
        self.assertLess((y0 + y1) / 2, 30)                    # hops upward from 29 + 1
        # The halves meet on one shared edge (top piece's lower corners = bottom piece's upper ones).
        top, bottom = on_beat[0], on_beat[2]
        self.assertEqual((top[5], top[7]), (bottom[1], bottom[3]))
        sizes = [box(quads(age))[2] - box(quads(age))[0] for age in (0, 4, 8, 12, 15, 16, 40)]
        self.assertEqual(sizes, sorted(sizes, reverse=True))
        self.assertEqual(sizes[-2:], [26, 26])
        self.assertEqual(len(quads(16)), 2)
        # Before the chart's first beat: beats counted back from it (100, 70, 40, 10 ...).
        self.assertEqual(len(quads(999, beat_index=0, clock=70)), 4)
        self.assertEqual(len(quads(999, beat_index=0, clock=10)), 4)
        self.assertEqual(len(quads(999, beat_index=0, clock=11)), 4)
        self.assertEqual(len(quads(999, beat_index=0, clock=90)), 2)

    def test_hud_pack_upload(self):
        from build_frida_model import dfs
        children = [bytes(4)] + [bytes([i]) * 8 for i in range(1, 11)]
        band_a, band_b = bytes(range(256)) * 64, bytes([7]) * (480 * 16 * 2)
        for pack, expected in ((dfs(children + [band_a, band_b]), True), (dfs(children), False)):
            m = Machine(True)
            scratch, calls = 0x80100000, []
            m.write(scratch, pack)
            names = ('Match_LoadSharedArchive', 'LoadImage', 'DrawSync')
            for name in names:
                m.write(T.BINDINGS[name], struct.pack('<2I', 0x03E00008, 0))
            def hook(u, address, size, data):
                if address in [T.BINDINGS[n] for n in names]:
                    calls.append((address, u.reg_read(UC_MIPS_REG_A0), u.reg_read(UC_MIPS_REG_A1)))
            m.u.hook_add(UC_HOOK_CODE, hook)
            m.call(self.symbols['CE_SongTitle_Load'], 0x800DDF88, scratch)
            self.assertEqual(calls[0], (T.BINDINGS['Match_LoadSharedArchive'], 0x800DDF88, scratch))
            loads = [c for c in calls if c[0] == T.BINDINGS['LoadImage']]
            if not expected:                                  # a pack without the CE children
                self.assertEqual(loads, []); continue
            offsets = [o for o, _ in struct.iter_unpack('<II', pack[8:8 + 8 * 13])]
            self.assertEqual([struct.unpack('<4h', m.read(r, 8)) for _, r, _ in loads], [S.BAND_A, S.BAND_B])
            self.assertEqual([d for _, _, d in loads], [scratch + offsets[11], scratch + offsets[12]])
            self.assertEqual(len([c for c in calls if c[0] == T.BINDINGS['DrawSync']]), 2)

    def slot_load(self, stage, marker=0):
        """CE_SongTitle_Load on a pack with all four CE children; returns (LoadImage calls, the slot entry's bytes)."""
        from build_frida_model import dfs
        children = [bytes(4)] + [bytes([i]) * 8 for i in range(1, 11)]
        slot = S.slot_child()
        pack = dfs(children + [bytes(512 * 16 * 2), bytes(480 * 16 * 2), bytes(8), slot])
        m = Machine(True)
        scratch, calls = 0x80100000, []
        m.write(scratch, pack)
        m.put(0x8005FB56, stage, 'h')                         # g_StageId
        m.put(0x8002ED49, marker, 'B')                        # the Debug Stage Select marker
        entry = self.symbols['song_titles'] + 6 * S.slot_pad(len(REC)) + 6 * len(REC)
        m.write(entry, bytes((0xAA,)) * 6)                    # stale: the load must rewrite it
        names = ('Match_LoadSharedArchive', 'LoadImage', 'DrawSync')
        for name in names:
            m.write(T.BINDINGS[name], struct.pack('<2I', 0x03E00008, 0))
        def hook(u, address, size, data):
            if address == T.BINDINGS['LoadImage']:
                calls.append((struct.unpack('<4h', m.read(u.reg_read(UC_MIPS_REG_A0), 8)), u.reg_read(UC_MIPS_REG_A1)))
        m.u.hook_add(UC_HOOK_CODE, hook)
        m.call(self.symbols['CE_SongTitle_Load'], 0x800DDF88, scratch)
        offsets = [o for o, _ in struct.iter_unpack('<II', pack[8:8 + 8 * 15])]
        return calls, m.read(entry, 6), scratch + offsets[S.SLOT_CHILD], slot, m

    def test_stage_slot_upload(self):
        """Every stage id gets its own Korean title (2026-11-19); the hidden characters' stages their host's; the Debug
        Stage Select marker wins over g_StageId (13 -> 0, as CE_SelectedStage); other stages get none."""
        import arcade_songs
        kr = {s['stage']: s['track'] for s in arcade_songs.table() if s['set'] == 'kr_main'}
        alias = S.slot_stage_of()
        slot_rect = S.layout()[3]
        for stage, marker, want in [(s, 0, s) for s in range(12)] + [(12 + k, 0, alias[12 + k]) for k in range(6)] + \
                                   [(9, 0x80 | 2, 2), (9, 0x80 | 13, 0), (20, 0, None), (31, 0, None), (40, 0, None)]:
            calls, rec, child, slot, _ = self.slot_load(stage, marker)
            if want is None:
                self.assertEqual(len(calls), 2, stage)          # the two bands only
                self.assertEqual(rec[0], 0, stage)              # track 0: no slot title
                continue
            sid = marker & 0x7F if marker & 0x80 else stage
            sid = 0 if marker & 0x80 and sid == 13 else sid
            self.assertEqual(len(calls), 3, stage)
            self.assertEqual(calls[2][0], (slot_rect[0], slot_rect[1], slot_rect[2], S.H), stage)
            self.assertEqual(calls[2][1], child + S.SLOT_HEAD + sid * S.SLOT_STRIDE, stage)
            self.assertEqual(rec, slot[8 * sid:8 * sid + 6], stage)
            self.assertEqual(rec[0], kr[want], stage)

    def test_slot_title_draws_only_its_own_track(self):
        calls, rec, child, slot, m = self.slot_load(2)        # Comet's stage: DOC (track 207) in the slot
        track = rec[0]
        m.put(self.state, 200, 'h'); m.put(self.state + 2, 128, 'B')
        got = sprites(m.intro(300, beat_index=2, beats_left=8, game_type=2, track=track))
        x = 456 - rec[1]
        self.assertEqual([(s[0], s[2], s[5], s[8] & 0x1F) for s in got],
                         [(x, rec[2], rec[4], rec[3] & 0x1F)] * 2)
        other = next(t for t in S.SLOT_TRACKS if t != track)   # another stage's Korean song: no title, no note
        self.assertEqual(sprites(m.intro(300, beat_index=2, beats_left=8, game_type=2, track=other)), [])
        heat = sprites(m.intro(300, beat_index=2, beats_left=8, game_type=2, track=0))   # Heat's own title still wins
        self.assertEqual(heat[0][2], REC[0]['u'])

    def test_assets(self):
        note, grown, palette = S.notes()
        self.assertEqual((note.shape, grown.shape), ((16, 26), (32, 50)))
        self.assertTrue(set(np.unique(grown)) <= set(range(16)) and all(palette[i] for i in np.unique(note) if i))
        colour, mask = S.title_palette()
        self.assertEqual((colour[0], mask[0]), (0, 0))
        self.assertEqual(colour[15] & 0x7FFF, 0x73A0)         # full ink is the arcade's title cyan
        self.assertEqual(mask[15], 0xFFFF)
        self.assertTrue(all(a <= b for a, b in zip(mask[1:], mask[2:])))
        archive = (S.ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
        block = np.frombuffer(S.static_block(archive), '<u2').reshape(S.H, S.STATIC_W)
        clut = block[:, S.CLUT_X - S.STATIC_X:]
        for row in (S.ROW_NOTE, S.ROW_STAGE):                 # 128 = the opaque sprite exactly
            self.assertTrue(all((m == 0xFFFF) == bool(c) and (c == 0 or c & 0x8000) for c, m in zip(clut[row], clut[row + 1])))
        self.assertEqual([int(c) & 0x7FFF for c in clut[S.ROW_STAGE]], S.font_palette(archive))
        self.assertFalse(clut[6:].any())
        for x, y, words in S.BINS:                            # inside one page, below 512, clear of the static block
            self.assertEqual(x // 64, (x + words - 1) // 64); self.assertLessEqual(x + words, 512)
            self.assertTrue(x + words <= S.STATIC_X or x >= S.STATIC_X + S.STATIC_W or y != 240)
            self.assertIn(y, (240, 496))
        self.assertEqual((S.Y, S.H), (240, 16))               # the rows between the frame buffers
        out, receipt = S.install(archive)
        pack = S.kids(out)[S.HUD_ENTRY]
        retail = S.kids(S.kids(archive)[S.HUD_ENTRY])
        self.assertEqual(S.kids(pack)[:11], retail)
        band_a, band_b, table, recs = S.title_blocks(S.static_block(archive))
        # child 13 (2026-11-18): the SOUNDTRACK select's art, uploaded by its preloader; a match loads 11 and 12 only
        # child 15 (2026-11-19): the package's resident functions, copied by the same preloader; since 2026-11-22 a table
        # of gaps (r, q, s, t): count, then per gap its address, its words and the words, each inside its gap
        import select_soundtrack
        self.assertEqual(select_soundtrack.CODE_CHILD, 15)
        resident = select_soundtrack.resident_code()
        n, at = struct.unpack_from('<I', resident)[0], 4
        self.assertEqual(n, len(select_soundtrack.RESIDENT_GAPS))
        for name in select_soundtrack.RESIDENT_GAPS:
            lo, hi = select_soundtrack.GAPS[name]
            address, words = struct.unpack_from('<II', resident, at)
            self.assertEqual(address, lo, name)
            self.assertLessEqual(lo + 4 * words, hi, name)
            at += 8 + 4 * words
        self.assertEqual(at, len(resident))
        self.assertEqual(S.kids(pack)[11:], [band_a, band_b, select_soundtrack.art_layout()[0], S.slot_child(),
                                             resident])
        a = np.frombuffer(band_a, '<u2').reshape(S.H, 512)
        self.assertEqual(a[:, S.STATIC_X:S.STATIC_X + S.STATIC_W].tobytes(), S.static_block(archive))
        self.assertEqual(S.HEADER.read_text(), S.header_text(receipt['titles'], recs))
        # every piece's pixels sit where its record says (first lines; band B starts at x 32)
        bands = {240: (a, 0), 496: (np.frombuffer(band_b, '<u2').reshape(S.H, 480), 32)}
        for r in REC.values():
            img, x0 = bands[496 if r['tpage'] & 16 else 240]
            vx = (r['tpage'] & 15) * 64 + r['u'] // 4 - x0
            self.assertTrue(img[:, vx:vx + (r['w'] + 3) // 4].any(), r['track'])

    def test_every_port_track_has_a_title(self):
        import json
        registry = json.loads((S.ROOT / 'tools/bag1_ports.json').read_text())
        tracks = {p['xa_track'] for p in registry['ports'] if 'xa_track' in p}
        tracks |= {s['track'] for s in registry['added_stages']}
        # every version of a song in the song registry (2026-11-18; was the roster records' alt_track and ALT_TRACK)
        import soundtrack_songs
        tracks |= set(soundtrack_songs.tracks())
        titled = {t for t, _, _ in S.titles()}
        self.assertEqual(tracks - titled, set())
        self.assertEqual(set(S.VARIANT_TRACKS) | set(S.VARIANT_TRACKS.values()), set(soundtrack_songs.tracks()))


    def test_lettering_matches_the_strips(self):
        """Re-lettering the arcade's own names reproduces their widths and baseline."""
        import arcade_lettering as A
        L = S.lettering()
        for off, text in A.STRIPS.items():
            if off in A.CROP:
                continue
            arc, lettered = A.strip(off), L.render(text)
            self.assertLessEqual(abs(lettered.shape[1] - arc.shape[1]), 6, text)
            self.assertEqual(np.flatnonzero((lettered > .7).sum(axis=1) >= 3)[-1], A.BASE, text)
        self.assertEqual(L.synthetic & set('ABCDEGHIKLMNOPRSTUVWYZ'), set())  # only 1 2 F J are drawn
        idx = A.indices(L.render('TRANSFORM'))
        self.assertTrue(set(np.unique(idx)) <= set(range(16)) and (idx == 0).any() and (idx == 15).any())


    def test_every_title_has_the_same_box_and_sits_inside_it(self):
        """User 2026-11-19: Dragon Breaker sat too low and seemed to grow its box. The box's rows never depend on the
        title (only its width does); every title's ink lies inside them; a title lettered at the resident capital height
        is drawn on the resident rows through its record's dy (song_title.intro_dy), its texels untouched, so the
        SOUNDTRACK list (which ignores dy) looks as before. Retail HIZASHINO's strip sits a row higher and is left alone."""
        def box_rows(track):
            m = Machine(True)
            m.put(self.state, 200, 'h'); m.put(self.state + 2, 128, 'B'); m.put(0x8005FB5E, 40, 'h')
            tiles = [p for p in prims(m.intro(300, beat_index=2, beats_left=8, game_type=2, track=track))
                     if len(p) == 3 and p[0] >> 24 == 0x62]
            return [(struct.unpack('<hh', struct.pack('<I', p[1]))[1], struct.unpack('<hh', struct.pack('<I', p[2]))[1])
                    for p in tiles]
        want = [(18, 1), (19, 1), (20, 19), (39, 1), (40, 1)]          # rows 18..40 whatever the title
        for track in (0, 2, 21, 209, 214, 210, 219, 202, 205):          # resident and the six alternates
            self.assertEqual(box_rows(track), want, track)
        made, _, _, _ = S.layout()
        for track, name, source, width, ps in made:
            a, _, dy = ps[0]
            dy += S.intro_dy(a)
            if track in REC:
                self.assertEqual(REC[track]['dy'], dy, track)          # the header carries it
            rows = [r for r in range(a.shape[0]) if (a[r] > 0).any()]
            self.assertGreaterEqual(21 + dy + rows[0], 18 + 4, track)     # at least 4 box rows above the ink
            self.assertLessEqual(21 + dy + rows[-1], 40 - 4, track)       # and below it
            b0, b1 = S.body_rows(a)
            if b1 - b0 == S.BODY_ROWS[1] - S.BODY_ROWS[0] and track != 21:
                self.assertEqual((b0 + dy, b1 + dy), S.BODY_ROWS, track)
        alternates = {t: (ps[0][0], S.intro_dy(ps[0][0])) for t, _, _, _, ps in made if t in (209, 214, 210, 219, 202, 205)}
        for track, (a, d) in alternates.items():
            self.assertEqual((S.body_rows(a), d), ((4, 14), -1), track)  # texels on their own rows; the intro lifts them

class KoreanTitles(unittest.TestCase):
    """The Korean arcade songs' titles (tools/song_title.py KOREAN_NAMES, not in NAMES until the per-stage title loader
    exists): ten are the arcade's own strips used whole, the two without a strip are lettered in Hangul. Each must draw as
    one 16-row piece no wider than a title record allows."""

    def test_every_korean_title_draws(self):
        import arcade_lettering as A
        whole = set(A.WHOLE.values()) | set(A.STRIPS.values())
        for track, name in S.KOREAN_NAMES.items():
            kind, value = S.source_of(name)
            self.assertEqual(kind == 'hangul', name not in whole and name != 'LOVE IS', name)
            width, pieces = S.pieces(S.strip((kind, value)))
            self.assertEqual(len(pieces), 1, name)
            self.assertLessEqual(width, 255, name)
        self.assertEqual(S.source_of(S.KOREAN_NAMES[211])[0], 'hangul')
        self.assertEqual(S.source_of(S.KOREAN_NAMES[217])[0], 'hangul')


class RewriteTests(unittest.TestCase):
    """The four native HUD routines rebuilt as compact C (2026-11-13) build the retail
    packets exactly. Each native entry is called on retail Game Flow and on the rebuilt
    one (where it is now a jump into the C)."""
    @classmethod
    def setUpClass(cls):
        if not H.TimingTests.__dict__.get('blobs'):
            blobs, symbols = T.compile_code()
            H.TimingTests.blobs = {**blobs, **T.hooks(symbols)}
            cls.symbols = symbols

    def both(self, entry, *args, setup=None, calls=1):
        out = []
        for patched in (False, True):
            m = Machine(patched)
            m.write(0x801E0000, bytes([0xA5]) * 0x400)        # untouched packet bytes must stay so
            if setup:
                setup(m)
            for _ in range(calls):
                m.call(entry, *args)
            out.append((m.packets(), m.read(0x801E0000, 0x400), m.read(0x801EF000, 16), m.get(0x80052E10, 'I')))
        return out

    def test_game_over(self):
        for w, h in ((0x9C, 0x4A), (0x9D, 0x4B), (0x200, 0xF0), (1, 1)):
            def setup(m, w=w, h=h):
                m.put(0x80055FCC + 7 * 48 + 16, w, 'H'); m.put(0x80055FCC + 7 * 48 + 18, h, 'H')
            old, new = self.both(0x80092E78, setup=setup)
            self.assertEqual(old, new, (w, h))

    def test_jitter_word(self):
        old, new = self.both(0x80092818, calls=3)             # rand() sequence over three frames
        self.assertEqual(old, new)
        self.assertEqual(len(old[0]), 3 * 9 * 40)

    def test_scaled_quad_85(self):
        for case in ((0x80, 0x40, 0x20, 100, 60, 10, 20, 0x7C40, 30, 16, 0x19, 0x1000, 0),
                     (1, 2, 3, -7, 300, 250, 251, 0x1234, 31, 17, 0x1F, 0xE00, 1),
                     (9, 9, 9, 511, -40, 0, 0, 0x7FFF, 255, 255, 0x0A, 0x1E3F, 2),
                     (0, 0, 0, 0, 0, 5, 5, 0, 0, 0, 0, 0x2000, 3),
                     (0x7F, 0x7F, 0x7F, 40, 50, 7, 9, 0x40, -12, -9, 0x15, 0x0800, 1)):
            old, new = self.both(0x800919F8, *case[:13], 0x801EF004)
            self.assertEqual(old, new, case)

    def test_retry_menu(self):
        for ok in (0, 1):
            for selection in (0, 1):
                def setup(m, ok=ok):
                    m.write(0x80097384, struct.pack('<2I', 0x03E00008, 0x24020000 | ok))
                old, new = self.both(0x80095F90, selection, setup=setup)
                self.assertEqual(old, new, (ok, selection))
                self.assertTrue(len(old[0]) > 100, (ok, selection))


def S_CLUT(name):
    row = {'TITLE': S.ROW_TITLE, 'NOTE': S.ROW_NOTE, 'STAGE': S.ROW_STAGE}[name]
    return (S.Y + row) << 6 | S.CLUT_X >> 4


if __name__ == '__main__':
    unittest.main()
