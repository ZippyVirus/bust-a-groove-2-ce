"""Tests for tools/roster_template_branches.py (NEW CE code, 2026-11-09, Shorty (1G) port).

The four rewritten id selectors are run under the small R3000 interpreter of test_soundtrack_pages.py, an executable
with the retail selectors against the same image with the rewrite installed (the build under test's final executable
while it still has the retail selectors, else its prelink copy, else retail; see image()): every
id 0..26 must take the same exit with the same observable state, and a slot whose BRANCH byte names template 5 must
take id 5's exits. Static checks: guards, room, the table, the pose entry retarget, the roster wiring.
"""
import struct
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import roster_template_branches as T
from test_soundtrack_pages import Machine

import ce_paths

ROOT = Path(__file__).resolve().parents[1]
FINAL = ce_paths.CANDIDATE/'files/SLUS_011.59'       # the build under test (BAG2CE_CANDIDATE for --out builds)
PRELINK = ce_paths.CANDIDATE/'prelink/SLUS_011.59'   # the same build before the final link step (retail selectors)
RETAIL = ROOT/'extracted/USA/SLUS_011.59'
TRAMPOLINE = 0x80100000
ACTOR, COMPANION, ROW, SAVED = 0x80180000, 0x80182000, 0x80184000, 0x80186000


def image():
    """An executable that still has the retail selectors. Until 2026-11-10 this was always BAG2_build/candidate's final
    executable, which worked only while the candidate predated the rewrite: once the candidate itself was built with
    it, install()'s guard refused it and the whole class errored in the gate."""
    for path in (FINAL, PRELINK, RETAIL):
        if path.exists():
            data = bytearray(path.read_bytes())
            if not T.installed(data):
                return data
    raise FileNotFoundError('no executable with the retail id selectors')


def word(exe, a):
    return struct.unpack_from('<I', exe, 0x800 + a - 0x80010000)[0]


def hi_lo_address(exe, lui_at, lo_at):
    """The address a lui / immediate pair forms (relinked or retail)."""
    hi = word(exe, lui_at) & 0xFFFF
    lo = word(exe, lo_at) & 0xFFFF
    return ((hi << 16) + ((lo ^ 0x8000) - 0x8000)) & 0xFFFFFFFF


class Runner:
    def __init__(self, exe):
        self.exe = exe
        self.m = Machine()
        self.m.blob(0x80010000, bytes(exe[0x800:]))

    def run(self, entry, regs, stops, calls=None):
        """Set regs (name -> value) through a trampoline and jump to entry. stops {address: name} are terminal: a
        stub there records its index and a2, then returns to the interpreter's exit. calls {address: name} are
        resident calls (hooks: they return to the caller). Returns ([calls as (name, a0..a3)], stop name, a2)."""
        m = self.m
        m.calls = []
        m.hooks = dict(calls or {})
        names = list(stops.items())
        for k, (address, name) in enumerate(names):
            m.blob(address, struct.pack('<6I', 0x24010000 | k, 0xA0010100, 0xAC060104, 0x3C1FDEAD, 0x03E00008, 0))
        m.put(0x100, 0xFF, 1)
        code = []
        for reg, value in regs.items():
            code += [0x3C000000 | reg << 16 | value >> 16, 0x34000000 | reg << 21 | reg << 16 | value & 0xFFFF]
        code += [0x08000000 | (entry >> 2) & 0x3FFFFFF, 0]
        m.blob(TRAMPOLINE, struct.pack(f'<{len(code)}I', *code))
        m.run(TRAMPOLINE)
        stop = m.get(0x100, 1)
        if stop == 0xFF:
            raise AssertionError('returned without reaching a stop')
        return [(name, tuple(args[:4])) for name, args in m.calls], names[stop][1], m.get(0x104)


V0, V1, A0, A1, A2, A3, T0, S1, S2, S3, S6, FP = 2, 3, 4, 5, 6, 7, 8, 17, 18, 19, 22, 30


class TemplateBranches(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.base = image()
        cls.new = bytearray(cls.base)
        T.install(cls.new)

    def pair(self, branch_slots=None):
        """(retail runner, rewritten runner); branch_slots {slot id: branch} written into BRANCH."""
        new = bytearray(self.new)
        for slot, branch in (branch_slots or {}).items():
            new[0x800 + T.BRANCH + slot - 0x80010000] = branch
        return Runner(self.base), Runner(new)

    def actor(self, runner, at, character, side=0, costume=0):
        runner.m.put(at + 4, character, 1)
        runner.m.put(at + 5, side, 1)
        runner.m.put(at + 6, costume, 1)

    # ---- static -------------------------------------------------------------------------------------------
    def test_guards_hold_on_retail_and_candidate(self):
        T.guard(bytearray(RETAIL.read_bytes()))
        T.guard(self.base)
        self.assertTrue(T.installed(self.new))
        with self.assertRaises(ValueError):
            T.guard(self.new)                                   # a second install stops at its guard

    def test_sizes_and_table(self):
        for name, (a, n) in T.SITES.items():
            self.assertEqual(len(T.site_words(self.base)[name][1]), n, name)
        self.assertTrue(T.FREED[0] <= T.BRANCH and T.BRANCH + T.BRANCH_SIZE <= T.FREED[1])
        at = 0x800 + T.BRANCH - 0x80010000
        self.assertEqual(bytes(self.new[at:at + 32]), bytes(range(32)))
        # nothing outside S4 branches into the freed id-5 body or the table
        code = self.new[0x800:]
        for k in range(0, len(code) - 4, 4):
            w = struct.unpack_from('<I', code, k)[0]
            pc = 0x80010000 + k
            if T.SITES['S4'][0] <= pc < T.SITES['S4'][0] + 4 * T.SITES['S4'][1]:
                continue
            op = w >> 26
            if op in (1, 4, 5, 6, 7):
                t = pc + 4 + (((w & 0xFFFF) ^ 0x8000) - 0x8000) * 4
            elif op in (2, 3):
                t = (pc & 0xF0000000) | (w & 0x3FFFFFF) << 2
            else:
                continue
            self.assertFalse(T.FREED[0] <= t < T.FREED[1], f'{pc:08X} -> {t:08X}')

    def test_built_image_carries_the_rewrite(self):
        """The build under test: its final executable has the rewrite and an identity BRANCH table (roster.install),
        its prelink copy does not."""
        if not FINAL.exists():
            self.skipTest('no built image')
        final = FINAL.read_bytes()
        self.assertTrue(T.installed(final))
        off = 0x800 + T.BRANCH - 0x80010000
        self.assertEqual(final[off:off + T.BRANCH_SIZE], bytes(range(T.BRANCH_SIZE)))
        self.assertEqual(word(final, T.POSE_RETARGET), T._branch(T.POSE_RETARGET, 0x8002C0EC, 5, V1, V0))
        if PRELINK.exists():
            self.assertFalse(T.installed(PRELINK.read_bytes()))

    def test_pose_entry_retargeted(self):
        self.assertEqual(word(self.new, T.POSE_RETARGET), T._branch(T.POSE_RETARGET, 0x8002C0EC, 5, V1, V0))

    def test_branch_value_and_roster_wiring(self):
        self.assertEqual(T.branch_value({'template': 5, 'template_branches': True}, 25), 5)
        self.assertEqual(T.branch_value({'template': 4}, 26), 26)
        src = (ROOT/'tools/roster.py').read_text(encoding='utf-8')
        self.assertIn('TB.BRANCH + slot', src)
        self.assertIn('TB.install(exe)', src)
        import port_registry
        kelly = next(p for p in port_registry.ROSTER if p['name'] == 'Kelly (BAG1)')
        # Kelly (1G) takes template 4's pose branch since 2026-11-10: BAG2 Kelly's id-4 entry (+0x3AEC) holds her own
        # pose with the hair spring (kelly1_pose). Until then that offset was inside kelly1_attack.c's code.
        import kelly1_overlay
        self.assertTrue(kelly.get('template_branches'))
        self.assertEqual(T.branch_value(kelly, 25), 4)
        self.assertEqual(kelly1_overlay.ROUTINES['kelly1_pose'][0], kelly1_overlay.POSE_ENTRY)
        for site, base in ((0x8002C164, kelly1_overlay.P1), (0x8002C19C, kelly1_overlay.P2)):
            self.assertEqual((0x80000000 | (word(self.base, site) & 0x3FFFFFF) << 2) - base, kelly1_overlay.POSE_ENTRY)

    # ---- S1 pose selector ---------------------------------------------------------------------------------
    POSE = {0x8002C1AC: 'id5', 0x8002C128: 'id4', 0x8002C20C: 'id7', 0x8002C2C4: 'generic'}
    COLUMBO = {0x801D0920: 'columbo P1', 0x801D7F74: 'columbo P2'}

    def pose(self, runner, character, entry=0x8002C0EC, side=0):
        self.actor(runner, ACTOR, character, side)
        calls, stop, _ = runner.run(entry, {S2: ACTOR, A0: side}, self.POSE, self.COLUMBO)
        return [c[0] for c in calls], stop

    def test_pose_selector_natives_unchanged(self):
        old, new = self.pair()
        for character in range(27):
            self.assertEqual(self.pose(old, character), self.pose(new, character), character)

    def test_pose_companion_entry_unchanged(self):
        """8002C0B8 (companions: id 12 calls the overlay's +0x4410, others fall into the selector)."""
        old, new = self.pair()
        for character in (5, 6, 10, 12, 14, 25):
            for side in (2, 3):
                self.assertEqual(self.pose(old, character, 0x8002C0B8, side),
                                 self.pose(new, character, 0x8002C0B8, side), (character, side))

    def test_pose_slot_takes_template_branch(self):
        old, new = self.pair({25: 5, 26: 26})
        self.assertEqual(self.pose(new, 25), self.pose(old, 5))
        self.assertEqual(self.pose(new, 26), self.pose(old, 26))

    # ---- S2 companion selector ----------------------------------------------------------------------------
    MAKE = {0x80030F28: 'pander', 0x80030EFC: 'columbo', 0x80030F64: 'capoeira', 0x8003100C: 'chichi',
            0x800310B4: 'none'}

    def make(self, runner, character):
        self.actor(runner, ACTOR, character)
        runner.m.put(SAVED + 4, 0xFFFFFFFF)
        _, stop, a2 = runner.run(0x80030EB8, {FP: ACTOR, S3: 0x1234, S6: SAVED, A2: 0x9999}, self.MAKE)
        # the Pander and Capoeira bodies set a2 = s3 as their first instruction: a2 is observable elsewhere only
        return stop, (a2 if stop in ('columbo', 'chichi', 'none') else None), runner.m.get(SAVED + 4)

    def test_companion_selector_natives_unchanged(self):
        old, new = self.pair()
        for character in range(27):
            self.assertEqual(self.make(old, character), self.make(new, character), character)

    def test_companion_slot_gets_columbo(self):
        old, new = self.pair({25: 5})
        stop, a2, _ = self.make(new, 25)
        self.assertEqual((stop, a2), ('columbo', 0x1234), 'a2 = s3 on the companion path, as retail')
        self.assertEqual(self.make(new, 25), self.make(old, 5))

    # ---- S3 dance-start placement --------------------------------------------------------------------------
    PLACE = {0x80027E3C: 'place companion', 0x80027EC0: 'other'}

    def place(self, runner, character, side=1):
        self.actor(runner, ACTOR, character, side)
        row = ROW + side * 0x98
        for k in range(4):
            runner.m.put(row + 0x74 + 4 * k, 0)
        _, stop, _ = runner.run(0x80027DFC, {S1: ACTOR, T0: ROW, V0: row, A0: 0xA0A0, A1: 0xA1A1, A2: 0xA2A2,
                                             A3: 0xA3A3}, self.PLACE)
        return stop, [runner.m.get(row + 0x74 + 4 * k) for k in range(4)]

    def test_placement_natives_unchanged(self):
        old, new = self.pair()
        for character in range(27):
            self.assertEqual(self.place(old, character), self.place(new, character), character)

    def test_placement_slot_takes_template_branch(self):
        old, new = self.pair({25: 5})
        self.assertEqual(self.place(new, 25), self.place(old, 5))

    def test_placement_keeps_the_raw_id_for_the_pair_split(self):
        """Capoeira (1G) (2026-11-13): BRANCH goes to at, so v1 still holds the raw id when the retail 10/14 test at
        80027EC0 runs; a slot on BRANCH 10 leaves the dance-start placement as any other id (no pair split)."""
        exe = image()
        address, words = T.site_words(exe)['S3']
        writes_v1 = [k for k, w in enumerate(words) if w >> 26 in (0x24, 0x09, 0x0F, 0x23) and (w >> 16) & 31 == V1
                     or w >> 26 == 0 and (w >> 11) & 31 == V1 and w != 0]
        self.assertEqual(writes_v1, [0], [hex(w) for w in words])
        self.assertEqual(words[14], 0x14220022, 'bne at, v0 (the BRANCH 5 test)')
        old, new = self.pair({25: 10})
        self.assertEqual(self.place(new, 25), self.place(old, 25))

    # ---- S4 companion clip request -------------------------------------------------------------------------
    def mirror(self, runner, character, side, game_type=0):
        gt = hi_lo_address(runner.exe, 0x800289C0, 0x800289C4)
        table = hi_lo_address(runner.exe, 0x80028A94, 0x80028A98)
        runner.m.put(gt, game_type, 2)
        runner.m.put(table + 4, COMPANION)
        runner.m.put(table + 12, COMPANION + 0x400)
        runner.m.put(COMPANION, 1, 1)
        runner.m.put(COMPANION + 0x400, 1, 1)
        self.actor(runner, ACTOR, character, side)
        # 80028B08 (lbu v1,4(s1); addiu v0,0xa) falls into 80028B10, where retail's other-id path enters
        runner.m.put(0x801FF000 + 0xE4, 0x77)
        calls, stop, _ = runner.run(0x800289C0, {S1: ACTOR, S7: 0x55, S0: 0x66, S6: 0x88}, {0x80028B10: 'end'},
                                    {0x8002ABA8: 'request'})
        return [(n, a[0]) for n, a in calls], stop

    def test_mirror_natives_unchanged(self):
        old, new = self.pair()
        for game_type in (0, 4):
            for side in (0, 1):
                for character in range(27):
                    self.assertEqual(self.mirror(old, character, side, game_type),
                                     self.mirror(new, character, side, game_type), (character, side, game_type))

    def test_mirror_slot_requests_on_companion(self):
        old, new = self.pair({25: 5, 26: 5})
        for side in (0, 1):
            got = self.mirror(new, 25 + side, side)
            self.assertEqual(got, self.mirror(old, 5, side), side)
            self.assertEqual(got[0][0][0], 'request')
            self.assertEqual(self.mirror(old, 6, side)[0][0][0], 'request', 'Pander mirrors too (sanity)')
            self.assertEqual(self.mirror(old, 4, side)[0], [], 'Kelly does not (sanity)')


S0, S7 = 16, 23


if __name__ == '__main__':
    unittest.main()
