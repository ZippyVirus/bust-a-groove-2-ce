"""Tests for VERSUS P2 waiting, joining and the CPU LEVEL box (NEW CE, 2026-11-22).

    python tools/test_versus_join.py

Runs in unicorn the select variant package's pool_frame (tools/select_variants.py build, linked addresses; versus_p2 in
decomp/character_select/readable/select_variants/select_variants.c) with the SOUNDTRACK package's pieces it draws with
(tools/select_soundtrack.py: row-212 parts and the resident gaps, Soundtrack_VersusDraw at 800A8560). The VERSUS
routine (versus_cpu.c, 800A8C00, and Versus_Update) is a stub here: VERSUS_CPU[0] is set by the test (tools/
test_versus_cpu.py runs it). Checked: P2 hidden while it waits (inactive cursor, panel at the edge), Comet growing in when
the CPU or controller 2 takes P2 (the confirm sound when a player takes a side or hands it to the CPU), the CPU LEVEL box
over the CPU's command box, P2's or P1's (level 30 at first, 10..90, held repeats, Cross decides, Triangle goes back),
the CPU side's tags (grey palette entries, the CPU tag texels), nothing outside VERSUS or for a human side.
"""
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from test_select_random import Machine, STUBS, CURSORS, PANELS, SCREEN, PORTRAITS, COLORS

VERSUS_CPU, VERSUS_UPDATE, PORTRAIT_UPLOAD = 0x8001F7DE, 0x800A8C00, 0x80092100
BOX_RECORD, PRIM_NEXT, PRIMS, OT = 0x800969D0, 0x80052E10, 0x80190000, 0x80180000
INACTIVE, CHOOSING, COMMAND, DECIDED = 0, 1, 2, 3
UP, DOWN, TRIANGLE, CROSS = 0x1000, 0x4000, 0x0010, 0x0040
P2 = CURSORS + 0x20


class Join(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        import relayout
        import select_soundtrack as ss
        import select_variants as sv
        import versus_level_art as art
        cls.L = staticmethod(relayout.linked)
        cls.sv, cls.ss, cls.art = sv, ss, art
        cls.blob, _ = sv.build(write=False)
        cls.parts = list(sv.EXT_PARTS)
        cls.st_parts = ss.compile_package()
        cls.resident = [(ss.GAPS[n][0], ss.RESIDENT[n]) for n in ss.RESIDENT_GAPS]

    def machine(self, cpu, p2_state, game_type=2, index=7, level=0, held=0, pressed=0, p1_state=DECIDED):
        m = Machine()
        m.put(self.sv.PACKAGE_ADDR, self.blob)
        for a, d in self.parts:
            m.put(a, d)
        for a, d in list(self.st_parts) + list(self.resident):
            m.put(a, d)
        m.put(0x800E60C0, bytes(4))                              # no SOUNDTRACK frame: its magic cleared
        for a in (VERSUS_UPDATE, PORTRAIT_UPLOAD):
            m.put(a, struct.pack('<2I', 0x03E00008, 0))
        self.uploads = []
        from unicorn import UC_HOOK_CODE
        m.u.hook_add(UC_HOOK_CODE, lambda uc, a, s, d: self.uploads.append(a), begin=PORTRAIT_UPLOAD, end=PORTRAIT_UPLOAD)
        L = self.L
        m.put(L(0x8002ED48), b'\0')
        m.put(L(0x8005E6A4), struct.pack('<h', game_type))
        m.put(L(0x8005FBB8), b'\0')
        pads = [0] * 8
        side = 0 if cpu & 0x10 else 1                            # the CPU side's words (P2's unless bit 4)
        pads[4 * side:4 * side + 2] = held, pressed
        m.put(L(0x8005FD60), struct.pack('<8H', *pads))
        m.put(VERSUS_CPU, bytes((cpu, 0xFF)))
        m.put(L(0x8006EE88), struct.pack('<I', OT))
        m.put(OT, bytes(0x400))
        m.put(PRIM_NEXT, struct.pack('<I', PRIMS))
        m.put(PRIMS, bytes(0x1000))
        m.put(SCREEN, struct.pack('<iiiIII', 1, 0, 0, 0, 0xFFFFFF, 0xFFFFFF) + bytes(0x10))
        for side, (state, idx) in enumerate(((p1_state, 3), (p2_state, index))):
            c = struct.pack('<II', 0x80097000, PANELS + side * 0xC) + bytes(16) + struct.pack(
                '<bbbbBbbb', 99, side, idx, idx, 1, level, state, 0)
            m.put(CURSORS + side * 0x20, c)
        m.put(PANELS, struct.pack('<6h', 0, 0, 0, 0, 0, 0) + struct.pack('<6h', 360, 0, 0, 0, 0, 0))
        box = bytearray(0x30)
        struct.pack_into('<BBhhHH', box, 0x0E, 128, 80, 112, 56, 487 << 6 | 512 >> 4, 9)
        m.put(BOX_RECORD, box)
        rec = bytearray(0x30)
        struct.pack_into('<BBhhHH', rec, 0x0E, 0, 0, 152, 240, 248 << 6 | 512 >> 4, 0x8A)
        m.put(PORTRAITS + 0x30, rec)
        m.put(COLORS + 2 * 4, bytes((0x30, 0x60, 0x90, 0)))
        return m

    def frame(self, m, pressed=None, held=None, cpu=None, side=1):
        if pressed is not None or held is not None:
            m.put(self.L(0x8005FD60) + 8 * side, struct.pack('<2H', held or 0, pressed or 0))
        if cpu is not None:
            m.put(VERSUS_CPU, bytes((cpu,)))
        m.calls.clear()
        m.put(PRIM_NEXT, struct.pack('<I', PRIMS))
        m.put(PRIMS, bytes(0x1000))
        entry = struct.unpack_from('<I', self.blob, 28)[0]          # VariantPackage.pool_frame
        return m.call(entry, 0, 0)

    def p2(self, m):
        c = m.get(P2, 0x20)
        return dict(index=c[0x1A], prev=c[0x1B], level=c[0x1D], state=c[0x1E], anim=c[0x18],
                    x=struct.unpack('<h', m.get(PANELS + 0xC, 2))[0], box_h=struct.unpack('<h', m.get(BOX_RECORD + 0x12, 2))[0])

    def sfx(self, m):
        return [a0 for name, a0, _ in m.calls if name == 'Sfx_Play']

    def tags(self, m):
        """The tags' packet: (portrait CLUT entries 1..10, grid entries 2..9, 1P tag source, 2P tag source)."""
        w = next(w for c, w in self.all_prims(m) if c == 0xA0)
        h = struct.unpack('<10H', struct.pack('<5I', *w[3:8])), struct.unpack('<8H', struct.pack('<4I', *w[11:15]))
        self.emblems = w[24], w[28]                                  # the portrait emblems' sources
        return h[0], h[1], w[16], w[20]

    def prims(self, m):
        """The drawing packets (not the tags' loads and copies)."""
        return [(c, w) for c, w in self.all_prims(m) if c != 0xA0]

    def all_prims(self, m):
        """[(code, words)] of the packets linked this frame (from the start of the prim buffer)."""
        out, a, end = [], PRIMS, struct.unpack('<I', m.get(PRIM_NEXT, 4))[0]
        while a < end:
            n = m.get(a, 4)[3]
            words = struct.unpack(f'<{n}I', m.get(a + 4, 4 * n))
            out.append((words[0] >> 24, words))
            a += 4 * (n + 1)
        return out

    def test_waiting_p2_is_hidden(self):
        m = self.frame(self.machine(3, CHOOSING))
        p = self.p2(m)
        self.assertEqual((p['state'], p['anim'], p['x']), (INACTIVE, 0, 512))
        self.assertEqual(self.prims(m), [])
        self.assertEqual(self.sfx(m), [])

    def test_the_cpu_joins_growing_in_as_comet(self):
        m = self.frame(self.machine(3, CHOOSING))
        self.frame(m, cpu=1)
        p = self.p2(m)
        self.assertEqual((p['index'], p['prev'], p['state'], p['x']), (2, 2, INACTIVE, 512))
        self.assertEqual(len(self.uploads), 1)
        self.assertEqual(self.sfx(m), [])                          # no sound for the CPU
        codes = [c for c, _ in self.prims(m)]
        self.assertIn(0x2C, codes)                                 # the portrait
        self.assertIn(0x28, codes)                                 # Comet's colour
        colour = next(w for c, w in self.prims(m) if c == 0x28)[0] & 0xFFFFFF
        self.assertEqual(colour, 0x906030)
        sizes = []
        for k in range(1, 9):
            quad = next(w for c, w in self.prims(m) if c == 0x2C)
            x0, x1 = quad[1] & 0xFFFF, quad[3] & 0xFFFF
            sizes.append(x1 - x0)
            if k < 8:
                self.assertEqual(self.p2(m)['state'], INACTIVE, k)
                self.frame(m)
        self.assertEqual(sizes, [2 * (76 * k >> 3) for k in range(1, 9)])
        p = self.p2(m)
        self.assertEqual((p['state'], p['anim'], p['x']), (CHOOSING, 0, 360))
        self.frame(m)                                              # then the native panel: nothing drawn here
        self.assertEqual(self.prims(m), [])
        self.assertEqual(self.p2(m)['state'], CHOOSING)

    def test_controller_2_joins_with_the_confirm_sound(self):
        m = self.frame(self.machine(3, CHOOSING))
        self.frame(m, cpu=0)
        self.assertEqual(self.sfx(m), [0x201])
        self.assertEqual(self.p2(m)['index'], 2)
        # and taking P2 from the visible CPU: the sound, no second growth
        m = self.frame(self.machine(1, CHOOSING))
        self.frame(m, cpu=0)
        self.assertEqual(self.sfx(m), [0x201])
        self.assertEqual(self.p2(m)['state'], CHOOSING)
        self.assertEqual(self.prims(m), [])

    def test_cpu_level_box(self):
        m = self.frame(self.machine(1, COMMAND))
        self.assertEqual(self.p2(m)['box_h'], 56)
        self.frame(m, pressed=CROSS)                               # the difficulty: the box opens instead
        p = self.p2(m)
        self.assertEqual((p['state'], p['level'], p['box_h']), (COMMAND, 30, 0))
        self.assertEqual(self.sfx(m), [0x201])
        self.assertEqual(struct.unpack('<2H', m.get(self.L(0x8005FD60) + 8, 4)), (0, 0))
        box = next(w for c, w in self.prims(m) if c == 0x2E)       # subtractive, the blank CLUT
        self.assertEqual(box[2] >> 16, self.art.BLANK_CLUT_XY[1] << 6 | self.art.BLANK_CLUT_XY[0] >> 4)
        for _ in range(8):                                         # it grows, then the title and three values
            self.frame(m, pressed=0)
        quads = [w for c, w in self.prims(m) if c == 0x2C]
        self.assertEqual(len(quads), 4)
        values = [(w[2] & 0xFF) // (2 * self.art.DIGIT_W) + 1 for w in quads[1:]]
        self.assertEqual(sorted(values), [2, 3, 4])                # 20, 30, 40
        self.frame(m, pressed=DOWN)
        self.assertEqual(self.p2(m)['level'], 40)
        self.assertEqual(self.sfx(m), [0x200])
        for _ in range(3):
            self.frame(m, pressed=UP)
        self.assertEqual(self.p2(m)['level'], 10)
        self.frame(m, pressed=UP)                                  # the end: no move, no sound
        self.assertEqual((self.p2(m)['level'], self.sfx(m)), (10, []))
        quads = [w for c, w in self.prims(m) if c == 0x2C]
        self.assertEqual(len(quads), 3)                            # nothing above 10
        for k in range(16):                                        # held: one step after 15 frames
            self.frame(m, pressed=0, held=DOWN)
        self.assertEqual(self.p2(m)['level'], 20)
        self.frame(m, pressed=TRIANGLE, held=0)                    # back: the command box again
        p = self.p2(m)
        self.assertEqual((p['state'], p['anim'], p['box_h'], p['level']), (COMMAND, 0, 56, 20))
        self.frame(m, pressed=CROSS)
        self.frame(m, pressed=DOWN)
        self.frame(m, pressed=CROSS)                               # decided at 30
        p = self.p2(m)
        self.assertEqual((p['state'], p['anim'], p['box_h'], p['level']), (DECIDED, 0, 56, 30))
        self.assertEqual(self.sfx(m), [0x201])

    def test_p1_as_the_cpu_has_its_box_and_tags(self):
        m = self.frame(self.machine(0x11, CHOOSING, p1_state=COMMAND))
        self.assertEqual(self.p2(m)['state'], CHOOSING)              # P2 a player: untouched
        portrait, grid, src1, src2 = self.tags(m)
        self.assertEqual((portrait[0], portrait[3], grid[0], grid[1]), (0x1084, 0x48C0, 0x4E73, 0x69D2))  # P1 grey
        art = self.art
        self.assertEqual((src1, src2), (art.PAGE_Y + art.TAG_V['cpu1'] << 16 | art.PAGE_X,
                                        art.PAGE_Y + art.TAG_V['2p'] << 16 | art.PAGE_X))
        self.frame(m, pressed=CROSS, side=0)                         # P1's difficulty: its CPU LEVEL box on the left
        box = next(w for c, w in self.prims(m) if c == 0x2E)
        self.assertEqual(box[1] & 0xFFFF, 19)
        self.assertEqual(m.get(CURSORS + 0x1D, 1)[0], 30)
        for _ in range(3):
            self.frame(m, pressed=DOWN, side=0)
        self.frame(m, pressed=CROSS, side=0)
        self.assertEqual((m.get(CURSORS + 0x1D, 1)[0], m.get(CURSORS + 0x1E, 1)[0]), (60, DECIDED))

    def test_tags_follow_the_cpu_side(self):
        art = self.art
        for cpu, p1g, p2g in ((0, False, False), (1, False, True), (2, False, True), (0x11, True, False)):
            m = self.frame(self.machine(cpu, CHOOSING))
            portrait, grid, src1, src2 = self.tags(m)
            self.assertEqual(portrait[3] == 0x2529, p2g, cpu)        # P2's blue entry 4
            self.assertEqual(grid[1] == 0x4E73, p2g, cpu)            # P2's tag fill (entry 3)
            self.assertEqual(grid[0] == 0x4E73, p1g, cpu)            # P1's tag fill (entry 2)
            self.assertEqual(src1 >> 16, art.TAG_V['cpu1' if p1g else '1p'], cpu)
            self.assertEqual(src2 >> 16, art.TAG_V['cpu2' if p2g else '2p'], cpu)
            want = [art.EMBLEM_XY[k][1] << 16 | art.EMBLEM_XY[k][0] for k in ('cpu1' if p1g else '1p', 'cpu2' if p2g else '2p')]
            self.assertEqual(list(self.emblems), want, cpu)

    def test_square_and_join_sounds(self):
        m = self.frame(self.machine(0, CHOOSING))
        self.assertEqual(self.sfx(m), [])
        self.frame(m, cpu=0x11)                                      # P1 handed to the CPU
        self.assertEqual(self.sfx(m), [0x201])
        self.frame(m, cpu=0)                                         # ... and taken back
        self.assertEqual(self.sfx(m), [0x201])

    def test_a_human_p2_and_other_selects_are_left_alone(self):
        m = self.frame(self.machine(0, COMMAND), pressed=CROSS)
        self.assertEqual(struct.unpack('<H', m.get(self.L(0x8005FD60) + 10, 2))[0], CROSS)
        self.assertEqual((self.p2(m)['state'], self.p2(m)['box_h'], self.prims(m)), (COMMAND, 56, []))
        m = self.frame(self.machine(3, CHOOSING, game_type=1))
        p = self.p2(m)
        self.assertEqual((p['state'], p['x'], p['index']), (CHOOSING, 360, 7))

    def test_art_pieces(self):
        art = self.art
        t = art.tags()
        px, _ = art.sheet(7)
        for side in (1, 2):
            own, cpu = t[f'{side}p'], t[f'cpu{side}']
            self.assertEqual(own.tolist(), px[8 * side - 8:8 * side, 40:60].tolist())   # the retail tag, restored
            self.assertTrue((cpu[0] == own[0]).all() and (cpu[7] == own[7]).all())     # the same box
        self.assertLessEqual(art.title().shape[1], 112 - 2 * 8)    # CPU LEVEL inside the box's header
        self.assertLessEqual(art.values().shape[1], 255)
        rects = [r for r, _ in art.uploads()]
        for x, y, w, h in rects[:-1]:                              # page 13: empty on the VERSUS and SOUNDTRACK selects
            self.assertTrue(832 <= x and x + w <= 896 and y + h <= 120, (x, y, w, h))
        self.assertEqual(rects[-1], (832, 56, 16, 1))
        for k, (x, y) in art.EMBLEM_XY.items():                    # the emblems: 24 x 28 in x 832..879, y 64..119
            self.assertIn((x, y, 24, 28), rects, k)
            self.assertTrue(x + 24 <= 880 and y + 28 <= 120, k)
        e = art.emblems()
        px, _ = art.sheet(2)
        for side in (0, 1):
            self.assertEqual(e[f'{side + 1}p'].tolist(), px[28 * side:28 * side + 28].tolist())   # retail, restored
        # one "Cpu" for both sides (user 2026-11-22: same p, same places): the lettering's pixels are equal on both, the p
        # is the 2p emblem's, and no yellow of the old digits or of the 1p's p is left outside it
        import numpy as np
        word = art.emblem_word()
        m = word != 0
        self.assertTrue((e['cpu1'][m] == e['cpu2'][m]).all())
        dx = art.EMBLEM_P_DX                                       # the p moved left in the word (approved design)
        two = np.roll(px[28:56], dx, 1)
        p_cols = np.isin(two, art.EMBLEM_YELLOW); p_cols[:, :52 + dx] = False; p_cols[:, 66 + dx:] = False
        self.assertTrue((word[p_cols] == two[p_cols]).all())        # the p's yellow, moved
        for k in ('cpu1', 'cpu2'):
            self.assertFalse((np.isin(e[k], (10, 11, 12, 13)) & ~m).any(), k)
        # the streaks stay whole (user 2026-11-22: "ensure the grey by the C is not broken in game"): every pixel of the
        # retail streak (its red / blue and the ink within 2 of them) outside the lettering is unchanged
        for side, k in ((0, 'cpu1'), (1, 'cpu2')):
            o = px[28 * side:28 * side + 28]
            colour = ~np.isin(o, art.EMBLEM_YELLOW + art.EMBLEM_INK + (0,))
            streak = colour | (np.isin(o, art.EMBLEM_INK) & art._dilate(colour, 2))
            self.assertFalse((streak & ~m & (e[k] != o)).any(), k)
        # no 1-2 pixel holes in a row of the art (user 2026-11-22: "There's some pixel bothering under the left cursor C"),
        # and the outline closed under the p ("ensure the stroke is connected under the p")
        (r0, r1), (c0, c1) = art.EMBLEM_UNDER_P
        for k in ('cpu1', 'cpu2'):
            nz = e[k] != 0
            holes = [(r, c) for r in range(28) for c in range(1, 94) for w in (1, 2)
                     if nz[r, c - 1] and nz[r, c + w] and not nz[r, c:c + w].any()]
            if k == 'cpu2':                                        # P2's approved art: only right of the p's stem
                holes = [(r, c) for r, c in holes if r0 <= r < r1 and c0 <= c < c1]
            self.assertEqual(holes, [], k)
        edge = np.zeros_like(m); edge[19:21, 36:47] = True             # P1's edge under the C: the retail's ink
        self.assertTrue((e['cpu1'][edge & ~m] == px[0:28][edge & ~m]).all())


if __name__ == '__main__':
    unittest.main()
