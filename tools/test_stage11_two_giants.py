"""Two giants on Robo-Z Gold's stage (tools/stage11_two_giants.py, NEW CE 2026-11-17): the per-frame wrapper, the
travel box, the per-giant counters and the splash offset, run in unicorn on the planned stage overlay."""
import struct
import unittest

import robo1_studio as S
import stage11_two_giants as T
from test_robo1_studio import emu

SIDE = 0x801EA08C
ACTORS = (0x80170000, 0x80178000)
COUNTERS = (0x801E6812, 0x801E6814, 0x801E6816, T.PUFF_COUNTER)


@unittest.skipUnless(__import__('importlib').util.find_spec('unicorn'), 'unicorn not installed')
class TwoGiantsFrame(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        p = S.make()
        base, data = p.data[T.STAGE11]
        cls.base, cls.body = base, bytes(data)
        cls.b = T.build()

    def machine(self, side):
        from unicorn import UC_HOOK_CODE
        from unicorn.mips_const import UC_MIPS_REG_SP, UC_MIPS_REG_RA
        mu = emu()
        w = lambda a, d: mu.mem_write(a & 0x1FFFFFFF, d)
        w(self.base, self.body)
        w(SIDE, bytes([side & 0xFF]))
        w(0x80060E30, struct.pack('<IIII', ACTORS[0], 0, ACTORS[1], 0))
        w(0x8006EE8C, struct.pack('<i', 1))                          # g_FrameStep
        for k, a in enumerate(ACTORS):                               # anchors outside the box
            seat = -T.SEAT_X if k == 0 else T.SEAT_X
            w(a + 0x14B8, struct.pack('<iii', seat + 3 * T.TRAVEL, 0, -5 * T.TRAVEL))
            w(a + 0x810, struct.pack('<iii', 1000 * (k + 1), 0, 0))
        for k, c in enumerate(COUNTERS):
            w(c, struct.pack('<H', 10 + k))
        pool = T.POOL
        w(pool + 0 * 156, struct.pack('<hhh', 100, 0, 7)); w(pool + 151, b'\1'); w(pool + 138, struct.pack('<h', 32))
        w(pool + 1 * 156, struct.pack('<hhh', 100, 0, 7)); w(pool + 156 + 151, b'\1'); w(pool + 156 + 138, struct.pack('<h', 64))
        w(T.UPDATE, struct.pack('<II', 0x03E00008, 0))              # the update: stubbed, records the side it sees
        seen = []
        mu.hook_add(UC_HOOK_CODE, lambda uc, a, n, d: seen.append(uc.mem_read(SIDE & 0x1FFFFFFF, 1)[0]),
                    begin=T.UPDATE, end=T.UPDATE)

        def run():
            mu.reg_write(UC_MIPS_REG_SP, 0x801FFF00)
            mu.reg_write(UC_MIPS_REG_RA, 0x80001000)
            mu.emu_start(self.b['frame_at'], 0x80001000, count=5000)
        r = lambda a, f, n: struct.unpack(f, mu.mem_read(a & 0x1FFFFFFF, n))
        return mu, run, seen, r

    def test_the_callback_calls_the_wrapper(self):
        o = T.FRAME_CALL - self.base
        self.assertEqual(self.body[o:o + 4], T.frame_call_word())

    def test_one_giant_runs_the_update_untouched(self):
        for side in (0, 1):
            mu, run, seen, r = self.machine(side)
            run()
            self.assertEqual(seen, [side])
            self.assertEqual(r(ACTORS[0] + 0x14B8, '<i', 4)[0], -T.SEAT_X + 3 * T.TRAVEL, 'no box with one giant')

    def test_two_giants_alternate_and_stay_in_their_boxes(self):
        mu, run, seen, r = self.machine(-1)
        run(); run(); run()
        self.assertEqual(seen, [1, 0, 1], 'one giant a frame, alternately')
        self.assertEqual(r(SIDE, '<b', 1)[0], -1, 'side -1 again after the update')
        for k, a in enumerate(ACTORS):
            seat = -T.SEAT_X if k == 0 else T.SEAT_X
            x, _, z = r(a + 0x14B8, '<iii', 12)
            self.assertEqual((x, z), (seat + T.TRAVEL, -T.TRAVEL))

    def test_counters_are_kept_per_giant(self):
        mu, run, seen, r = self.machine(-1)
        before = [r(c, '<H', 2)[0] for c in COUNTERS]
        run()                                                 # giant 1: its counters (zero stash) come in
        self.assertEqual([r(c, '<H', 2)[0] for c in COUNTERS], [0, 0, 0, 0])
        run()                                                 # giant 0: its own counters back
        self.assertEqual([r(c, '<H', 2)[0] for c in COUNTERS], before)

    def test_new_splashes_move_to_the_drawn_root(self):
        mu, run, seen, r = self.machine(-1)
        run()                                                 # served giant 1: node-0 x 2000
        self.assertEqual(r(T.POOL, '<h', 2)[0], 100 + (2000 * T.OFFSET_K >> 12), 'spawned this frame')
        self.assertEqual(r(T.POOL + 156, '<h', 2)[0], 100, 'older splash untouched')
        self.assertEqual(r(T.POOL + 4, '<h', 2)[0], 7, 'z untouched')

    def test_the_view_block_jumps_over_the_helpers(self):
        """The INIT view block falls through its tail to 801DB4C8: the helpers there must be jumped over (a stage-load
        hang at runtime, 2026-11-17, before this jump)."""
        o = T.VIEW_TAIL - self.base
        self.assertEqual(struct.unpack_from('<II', self.body, o), (0x08000000 | (T.VIEW_END >> 2) & 0x3FFFFFF, 0))
        self.assertGreaterEqual(T.REGION_A[0], T.VIEW_TAIL + 8)

    def test_puff_position(self):
        o = T.PUFF_POS - self.base
        self.assertEqual(self.body[o:o + 36], T.puff_words())


if __name__ == '__main__':
    unittest.main()
