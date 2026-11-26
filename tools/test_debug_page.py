"""Options > DEBUG paged page (tools/options_menus/debug_page.c, debug_page.py). NEW CE test (2026-11-18).

Runs the compiled MIPS (R3000 load and branch delays, tools/r3000_machine.py) with the resident calls it
makes spied on, and checks the Game Flow stage-skip loop against both values of the Options byte.
"""
import struct
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parent / 'options_menus'))
import debug_page as D
from r3000_machine import Machine

PREVIOUS = dict(PreviousUpdate=0x800A2360, PreviousDispatch=0x800A2C70)
STATE, ROW, PADS, POPUP_WH = 0x8009E58C, 0x80191AD5, (0x8005FD62, 0x8005FD6A), (0x80191AC4, 0x80191AC8)
SAVE, RAM = 0x80100000, 0x800527FC
UP, RIGHT, DOWN, LEFT, BACK, CROSS = 0x1000, 0x2000, 0x4000, 0x8000, 0x10, 0x40
Y = [62, 90, 118, 146, 174]


class Spy(list):
    """Records g_OptionsRow and pad 1 as the previous update link sees them."""
    def __init__(self, m):
        super().__init__()
        self.m = m

    def append(self, call):
        if call[0] == 'PreviousUpdate':
            call = call + (dict(row=self.m.get(ROW, 1), pad=self.m.get(PADS[0], 2)),)
        elif call[0] == 'Text':     # the CPU level digits are a stack buffer: read the string at call time
            call = call + (self.m.cstr(call[1][8]),)
        super().append(call)


def effects(calls):
    return [c[1][0] for c in calls if c[0] == 'Effect']


def texts(m, calls):
    return [(c[1][3], c[1][4], c[1][5], c[2]) for c in calls if c[0] == 'Text']


class Page(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        work = Path(tempfile.mkdtemp(prefix='debug_page_'))
        cls.body, cls.entries, cls.sym, cls.tc = D.compile_page(PREVIOUS, work)
        cls.skip = D.assemble_skip_loop(cls.tc, work)
        import hamm_studio as hs
        plan = hs.Plan()
        cls.pages = plan.get(D.PAGES, 0x8009E590, 0x8009E705 - 0x8009E590)

    def machine(self, row=0, keys=0, page=0, armed=0, popup=0, choice=0, ram=b'\xff\xff\x00\x00', save=None):
        m = Machine()
        m.calls = Spy(m)
        m.blob(D.BODY, self.body)
        m.blob(D.ENTRY, self.entries)
        m.blob(0x8009E590, self.pages)
        m.put(0x800A37E0, SAVE)
        m.blob(SAVE, save if save is not None else bytes(0x94))
        m.blob(RAM, ram)
        m.put(STATE, 3, 1)
        m.put(STATE + 1, popup, 1)
        m.put(STATE + 3, choice, 1)
        m.put(ROW, row, 1)
        m.put(PADS[0], keys, 2)
        m.put(POPUP_WH[0], 42)
        m.put(POPUP_WH[1], 10)
        m.put(self.sym['uploaded'], 1, 1)
        m.put(self.sym['page'], page, 1)
        m.put(self.sym['armed'], armed, 1)
        for name, address in (*D.BINDINGS.items(), *PREVIOUS.items()):
            if name in ('Text', 'Effect', 'LoadImage', 'DrawScaled', 'PreviousUpdate', 'PreviousDispatch'):
                m.hooks[address] = name
        return m

    def update(self, m):
        m.calls.clear()
        m.run(D.UPDATE)
        return list(m.calls)

    def dispatch(self, m):
        m.calls.clear()
        m.run(D.DISPATCH, 0x80093000)
        return list(m.calls)

    def test_entries_stay_where_widescreen_chains(self):
        self.assertEqual((self.sym['CE_DebugPageUpdate'], self.sym['CE_DebugPageDispatch']), (D.UPDATE, D.DISPATCH))

    def test_page_one_rows(self):
        # 2026-11-19: STAGE SELECT removed (user); VERSUS runs with one controller instead (versus_cpu.c)
        m = self.machine(row=2, ram=b'\x50\xff\x00')
        t = texts(m, self.dispatch(m))
        self.assertEqual(t, [(94, Y[0], 5, 'PAGE'), (t[1][0], Y[0], 5, '1'),
                             (94, Y[1], 5, 'ENDING VIEWER'),
                             (94, Y[2], 6, 'P1 CPU LEVEL'), (312, Y[2], 6, '80'),
                             (94, Y[3], 5, 'P2 CPU LEVEL'), (312, Y[3], 5, 'OFF'),
                             (94, Y[4], 5, 'UNLOCK ALL')])

    def test_page_two_rows_and_unlock(self):
        save = bytearray(0x94)
        save[0x1F + 24], save[0x1F + 27], save[0x1F + 28], save[0x47] = 0x0F, 0x85, 0x03, 0x10
        m = self.machine(row=4, page=0, save=bytes(save))
        self.assertEqual(texts(m, self.dispatch(m))[-1], (94, Y[4], 6, 'UNLOCK ALL'))
        m.put(PADS[0], CROSS, 2)
        self.assertEqual(effects(self.update(m)), [0x201])
        self.assertEqual(m.get(PADS[0], 2), 0, 'Cross must not reach the packed controller (ENDING VIEWER)')
        after = bytearray(m.mem[SAVE & 0x1FFFFF:(SAVE & 0x1FFFFF) + 0x94])
        expected = bytearray(save)
        expected[0x17:0x31] = b'\x01' * 26
        expected[0x41:0x45] = b'\x01' * 4
        self.assertEqual(after, expected, 'only unlocks, cleared[0..17] and route cleared change')
        self.assertIn((312, Y[4], 6, 'DONE'), texts(m, self.dispatch(m)))
        m = self.machine(row=1, page=1)
        self.assertEqual(texts(m, self.dispatch(m))[2:4], [(94, Y[1], 6, 'STAGE SKIP'), (312, Y[1], 6, 'OFF')])

    def test_combat_rules_toggle(self):
        """Page 2 row 2 (2026-11-20, moved from the retired cpu_level.c): COMBAT RULES, byte 800527FF, 0 REVISED
        (= REBALANCE), 1 CLASSIC; Left or Right toggles it, STAGE SKIP's byte is untouched."""
        m = self.machine(row=2, page=1)
        shown = texts(m, self.dispatch(m))
        self.assertIn((94, Y[2], 6, 'COMBAT RULES'), shown)
        self.assertIn((312, Y[2], 6, 'REVISED'), shown)
        for keys, want in ((RIGHT, 1), (LEFT, 0), (RIGHT, 1)):
            m.put(PADS[0], keys, 2)
            self.assertEqual(effects(self.update(m)), [0x200], keys)
            self.assertEqual(m.get(RAM + 3, 1), want, keys)
            self.assertEqual(m.get(RAM + 2, 1), 0, 'STAGE SKIP unchanged')
        self.assertIn((312, Y[2], 6, 'CLASSIC'), texts(m, self.dispatch(m)))

    def test_paging_wraps_and_navigation_stays_on_page(self):
        m = self.machine(row=0, armed=1, keys=RIGHT)
        self.update(m)
        self.assertEqual(m.get(self.sym['page'], 1), 1)
        m.put(PADS[0], RIGHT, 2)
        self.update(m)
        self.assertEqual(m.get(self.sym['page'], 1), 0, 'two pages: Right wraps')
        m.put(PADS[0], LEFT, 2)
        self.update(m)
        self.assertEqual(m.get(self.sym['page'], 1), 1)
        m.put(PADS[0], UP, 2)
        self.update(m)
        self.assertEqual((m.get(ROW, 1), m.get(self.sym['armed'], 1)), (2, 0),
                         'Up from PAGE wraps to page 2 row 2 (COMBAT RULES since 2026-11-20)')
        m.put(PADS[0], DOWN, 2)
        self.update(m)
        self.assertEqual(m.get(ROW, 1), 0)
        m.put(self.sym['page'], 0, 1)
        m.put(PADS[0], UP, 2)
        self.update(m)
        self.assertEqual(m.get(ROW, 1), 4, 'page 1 has four items')

    def test_armed_back_disarms_and_is_swallowed(self):
        m = self.machine(row=0, armed=1, keys=BACK)
        self.update(m)
        self.assertEqual((m.get(self.sym['armed'], 1), m.get(PADS[0], 2)), (0, 0))
        m.put(PADS[0], BACK, 2)
        calls = self.update(m)
        self.assertEqual(calls[-1][2]['pad'], BACK, 'unarmed Triangle leaves DEBUG (packed controller)')

    def test_launches_present_the_packed_rows(self):
        for row, packed in ((1, 1),):                  # ENDING VIEWER only (STAGE SELECT removed 2026-11-19)
            m = self.machine(row=row, keys=CROSS)
            calls = self.update(m)
            self.assertEqual(calls[-1][2], dict(row=packed, pad=CROSS))
            self.assertEqual(m.get(ROW, 1), row, 'cursor row restored after the packed controller')

    def test_cpu_level_steps(self):
        m = self.machine(row=2, keys=RIGHT)
        self.update(m)
        self.assertEqual(m.get(RAM, 1), 0)
        m.put(PADS[0], LEFT, 2)
        self.update(m)
        self.assertEqual(m.get(RAM, 1), 0xFF)
        m.put(PADS[0], LEFT, 2); m.put(ROW, 3, 1)
        self.update(m)
        self.assertEqual(m.get(RAM + 1, 1), 100)
        m.put(PADS[0], CROSS, 2)
        self.assertEqual(self.update(m)[-1][2]['pad'], 0, 'Cross on CPU LEVEL launches nothing')

    def test_stage_skip_box(self):
        m = self.machine(row=1, page=1, keys=CROSS)
        self.update(m)
        self.assertEqual((m.get(STATE + 1, 1), m.get(STATE + 3, 1)), (1, 0))
        for choice in (0, 1):
            m.put(STATE + 3, choice, 1)
            box = [t for t in texts(m, self.dispatch(m)) if t[1] in (Y[1] + 3, Y[1] + 14)]   # COMBAT RULES follows
            self.assertEqual(box, [(312, Y[1] + 3, 6 if choice else 5, 'ON'), (312, Y[1] + 14, 5 if choice else 6, 'OFF')])
        m.put(PADS[0], CROSS, 2)
        calls = self.update(m)
        self.assertEqual((m.get(RAM + 2, 1), calls[-1][2]['pad']), (1, CROSS), 'stored; packed closes the box')
        m.put(STATE + 1, 0, 1)
        self.assertIn((312, Y[1], 6, 'ON'), texts(m, self.dispatch(m)))

    def test_game_flow_loop(self):
        """GameFlow_Init 8009732C..8009735F: retail truth value with STAGE SKIP OFF, always enabled when ON."""
        enabled = 0x801CC4D4
        for flags, override, expect in ((b'\x01' * 18, 0, True), (b'\x01' * 17 + b'\x00', 0, False),
                                        (b'\x00' * 18, 0, False), (b'\x00' * 18, 1, True), (b'\x01' * 18, 1, True)):
            m = Machine()
            m.blob(D.SKIP_LOOP, self.skip + struct.pack('<2I', 0x03E00008, 0))
            m.blob(0x8004F66F, flags)
            m.put(0x800527FE, override, 1)
            m.put(enabled, 1, 1)
            # a0 = 0x801D0000, a1 = 0x80050000 as at 8009732C (Machine.run passes a0..a3)
            m.run(D.SKIP_LOOP, 0x801D0000, 0x80050000)
            self.assertEqual(m.get(enabled, 1) != 0, expect, (flags.hex(), override))


if __name__ == '__main__':
    unittest.main()


class Chain(unittest.TestCase):
    """The DEBUG page wraps Controller Remap's update / dispatch entries: its receipt and the built entry bytes
    must call the entries Remap's committed receipt records (2026-11-20: a stale generated symbols file made the
    page call 800A2338 instead of 800A2360, and Options crashed on entry)."""
    def test_predecessors_are_remaps_entries(self):
        import json
        root = Path(__file__).resolve().parents[1]
        remap = json.loads((root / 'decomp/controller_remapping/imported.json').read_text())['symbols']['menu']
        page = json.loads(D.RECEIPT.read_text())['previous']
        self.assertEqual({k: int(v, 16) for k, v in page.items()},
                         dict(PreviousUpdate=remap['CE_RemapUpdate'], PreviousDispatch=remap['CE_RemapDispatch']))
        import hamm_studio as hs
        p = hs.Plan()
        update = p.get(D.MENUS, D.UPDATE, 0x170)
        calls = {(w & 0x3FFFFFF) * 4 | 0x80000000 for w in struct.unpack(f'<{len(update) // 4}I', update) if w >> 26 == 3}
        self.assertIn(remap['CE_RemapUpdate'], calls, 'CE_DebugPageUpdate calls Remap\'s update')
