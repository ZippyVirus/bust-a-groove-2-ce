"""TWEAKS > SOUNDTRACK pages (tools/options_menus/soundtrack_ports.c, soundtrack_rows.py, soundtrack_pages.py).

Runs the compiled MIPS (R3000 load and branch delays) with the resident calls it makes spied on, against
the real registry and fixture registries, and checks the guarded Studio plan. NEW CE test (2026-11-09).
"""
import copy
import json
import shutil
import struct
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parent / 'options_menus'))
import soundtrack_rows as R
import soundtrack_pages as S

ROOT = Path(__file__).resolve().parents[1]
PREVIOUS = dict(PreviousUpdate=0x800A7500, PreviousDispatch=0x800A7630)
STATE, ROW, PADS, POPUP_WH = 0x8009E58C, 0x80191AD5, (0x8005FD62, 0x8005FD6A), (0x80191AC4, 0x80191AC8)
TRANSITION, SAVE = 0x80191BE4, 0x80100000
UP, RIGHT, DOWN, LEFT, BACK, CROSS = 0x1000, 0x2000, 0x4000, 0x8000, 0x10, 0x40


def s32(v):
    return v - (1 << 32) if v & 0x80000000 else v


class Machine:
    """A small R3000 interpreter (load delay, branch delay) with Python hooks at resident addresses."""

    def __init__(self):
        self.mem = bytearray(0x200000)
        self.hooks = {}
        self.calls = []

    def put(self, a, v, n=4):
        a &= 0x1FFFFF
        self.mem[a:a + n] = (v & ((1 << 8 * n) - 1)).to_bytes(n, 'little')

    def get(self, a, n=4):
        a &= 0x1FFFFF
        return int.from_bytes(self.mem[a:a + n], 'little')

    def blob(self, a, b):
        a &= 0x1FFFFF
        self.mem[a:a + len(b)] = b

    def cstr(self, a):
        a &= 0x1FFFFF
        return bytes(self.mem[a:self.mem.index(0, a)]).decode()

    def run(self, pc, *args):
        r = [0] * 32
        r[29], r[31] = 0x801FF000, 0xDEAD0000
        for i, v in enumerate(args):
            r[4 + i] = v
        hi = lo = 0
        load = branch = None
        for _ in range(200000):
            if pc == 0xDEAD0000:
                return
            if pc in self.hooks:
                stack = [self.get(r[29] + 16 + 4 * i) for i in range(12)]
                self.calls.append((self.hooks[pc], r[4:8] + stack))
                if load:
                    r[load[0]] = load[1]
                load = branch = None
                pc = r[31]
                continue
            w = self.get(pc)
            op, rs, rt, rd, sh, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, w & 63
            imm = w & 0xFFFF
            sim = imm - 0x10000 if imm & 0x8000 else imm
            x, y = r[rs], r[rt]
            wr = new_load = jump = None
            ea = (x + sim) & 0xFFFFFFFF
            if op == 0:
                if fn == 0: wr = (rd, y << sh)
                elif fn == 2: wr = (rd, y >> sh)
                elif fn == 3: wr = (rd, s32(y) >> sh)
                elif fn == 4: wr = (rd, y << (x & 31))
                elif fn == 6: wr = (rd, y >> (x & 31))
                elif fn == 7: wr = (rd, s32(y) >> (x & 31))
                elif fn == 8: jump = x
                elif fn == 9: jump = x; wr = (rd, pc + 8)
                elif fn == 16: wr = (rd, hi)
                elif fn == 18: wr = (rd, lo)
                elif fn in (24, 25):
                    p = (s32(x) * s32(y) if fn == 24 else x * y) & 0xFFFFFFFFFFFFFFFF
                    lo, hi = p & 0xFFFFFFFF, p >> 32
                elif fn == 26:
                    a, b = s32(x), s32(y)
                    q = int(a / b) if b else 0
                    lo, hi = q & 0xFFFFFFFF, (a - q * b) & 0xFFFFFFFF
                elif fn == 27: lo, hi = (x // y if y else 0xFFFFFFFF), (x % y if y else x)
                elif fn in (32, 33): wr = (rd, x + y)
                elif fn in (34, 35): wr = (rd, x - y)
                elif fn == 36: wr = (rd, x & y)
                elif fn == 37: wr = (rd, x | y)
                elif fn == 38: wr = (rd, x ^ y)
                elif fn == 39: wr = (rd, ~(x | y))
                elif fn == 42: wr = (rd, int(s32(x) < s32(y)))
                elif fn == 43: wr = (rd, int(x < y))
                else: raise AssertionError(f'{pc:08X}: {w:08X}')
            elif op == 1:
                taken = s32(x) < 0 if rt in (0, 16) else s32(x) >= 0
                if rt in (16, 17): wr = (31, pc + 8)
                jump = (pc + 4 + 4 * sim) & 0xFFFFFFFF if taken else pc + 8
            elif op in (2, 3):
                jump = (pc & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
                if op == 3: wr = (31, pc + 8)
            elif op in (4, 5, 6, 7):
                taken = {4: x == y, 5: x != y, 6: s32(x) <= 0, 7: s32(x) > 0}[op]
                jump = (pc + 4 + 4 * sim) & 0xFFFFFFFF if taken else pc + 8
            elif op in (8, 9): wr = (rt, x + sim)
            elif op == 10: wr = (rt, int(s32(x) < sim))
            elif op == 11: wr = (rt, int(x < (sim & 0xFFFFFFFF)))
            elif op == 12: wr = (rt, x & imm)
            elif op == 13: wr = (rt, x | imm)
            elif op == 14: wr = (rt, x ^ imm)
            elif op == 15: wr = (rt, imm << 16)
            elif op in (32, 33, 35, 36, 37):
                n = {32: 1, 33: 2, 35: 4, 36: 1, 37: 2}[op]
                v = self.get(ea, n)
                if op in (32, 33) and v & (1 << (8 * n - 1)):
                    v -= 1 << (8 * n)
                new_load = (rt, v & 0xFFFFFFFF)
            elif op in (40, 41, 43): self.put(ea, y, {40: 1, 41: 2, 43: 4}[op])
            else: raise AssertionError(f'{pc:08X}: {w:08X}')
            if load and load[0]:
                r[load[0]] = load[1]
            if wr and wr[0]:
                r[wr[0]] = wr[1] & 0xFFFFFFFF
            pc = branch if branch is not None else pc + 4
            load, branch = new_load, jump
        raise AssertionError('step limit')


class Fixture:
    """The page code loaded once, with resident state set up as Options has it."""

    def __init__(self, registry=None):
        self.work = Path(tempfile.mkdtemp(prefix='soundtrack_pages_'))
        self.code, self.sym = S.compile_menu(PREVIOUS, registry, self.work)
        self.rows = R.rows(registry)
        import hamm_studio as hs
        plan = hs.Plan()
        self.tim = plan.get(S.MENUS, S.ARROW_TIM, 208)
        self.pages = plan.get(S.PAGES, 0x8009E590, 0x8009E705 - 0x8009E590)

    def machine(self, state=2, row=1, keys=0, saved=(0, 0), popup=0, choice=0, ready=True):
        m = Machine()
        m.blob(S.MENU_BASE, self.code)
        m.blob(0x8009E590, self.pages)
        m.blob(S.ARROW_TIM, self.tim)
        m.put(0x800A37E0, SAVE)
        m.put(SAVE + R.SAVE_TWEAKS, saved[0], 1)
        m.put(SAVE + R.SAVE_PORTS, saved[1], 1)
        m.put(STATE, state, 1)
        m.put(STATE + 1, popup, 1)
        m.put(STATE + 3, choice, 1)
        m.put(ROW, row, 1)
        m.put(PADS[0], keys, 2)
        if ready:
            m.put(POPUP_WH[0], 42)
            m.put(POPUP_WH[1], 10)
        for name, address in (*S.BINDINGS.items(), *PREVIOUS.items()):
            if name in ('Text', 'Effect', 'LoadImage', 'DrawScaled', 'PreviousUpdate', 'PreviousDispatch'):
                m.hooks[address] = name
        return m

    def settle(self, m, page=0, armed=0):
        """Mark the page as already entered (no upload) and set page / armed."""
        m.put(self.sym['last_state'], 2, 1)
        m.put(self.sym['page'], page, 1)
        m.put(self.sym['armed'], armed, 1)
        return m

    def update(self, m):
        m.calls.clear()
        m.run(self.sym['CE_SoundtrackPortsUpdate'])
        return [c for c in m.calls]

    def dispatch(self, m):
        m.calls.clear()
        m.run(self.sym['CE_SoundtrackPortsDispatch'], 0x80093000)
        return [c for c in m.calls]


def texts(m, calls):
    return [(a[3], a[4], a[5], m.cstr(a[8])) for name, a in calls if name == 'Text']


def effects(calls):
    return [a[0] for name, a in calls if name == 'Effect']


class Rows(unittest.TestCase):
    def test_registry_rows(self):
        rows = R.rows()
        self.assertEqual([r[0] for r in rows], ['COMET', 'SHORTY', 'KITTY-N', 'KELLY', 'KELLY (1G)', 'SHORTY (1G)',
                                                'KITTY-N (1G)', 'CAPOEIRA (1G)'])
        self.assertEqual([(r[2], r[3]) for r in rows[4:]], [(0x3B, 1), (0x3B, 2), (0x3B, 4), (0x3B, 8)])
        self.assertEqual([(r[2], r[3]) for r in rows[:4]], [(0x47, 8), (0x47, 4), (0x47, 1), (0x47, 2)])

    def test_native_offset_matches_the_relinked_readers(self):
        """The absolute readers (XA swap 8002ECF4, ce_pages.c, rivals) use Studio 8004F687, which the save relink
        retargets with save_block.remap; the base-pointer writer must land on the same byte, not cleared[24]."""
        import save_block
        self.assertEqual(R.SAVE_TWEAKS, save_block.remap(0x8004F687 - 0x8004F650))
        self.assertEqual(R.SAVE_TWEAKS, 0x47)

    def test_bad_registry_rows(self):
        doc = json.loads(R.REGISTRY.read_text())
        # the last record with an alternate song (later roster ports may have one song only, Hiro (BAG1) 2026-11-13)
        k = max(i for i, e in enumerate(doc['roster']) if 'alt_track' in (e.get('stage') or {}))
        bad = copy.deepcopy(doc)
        bad['roster'][k]['stage']['alt_bit'] = 1
        self.assertRaises(ValueError, R.port_rows, bad)
        bad = copy.deepcopy(doc)
        bad['roster'][k]['stage']['soundtrack_label'] = 'Shorty (1G)'
        self.assertRaises(ValueError, R.port_rows, bad)
        bad = copy.deepcopy(doc)
        bad['roster'][k]['stage']['alt_bit'] = 3
        self.assertRaises(ValueError, R.port_rows, bad)
        none = copy.deepcopy(doc)
        for e in none['roster']:
            (e.get('stage') or {}).pop('alt_track', None)
        self.assertEqual(len(R.rows(none)), 4)

    def test_popup_row_y_covers_every_visible_row(self):
        # The packed controller draws the box choices at its six-entry table (then CE_MenuText's -28).
        for row in range(1, 6):
            self.assertEqual(S.ROWY_VALUES[row] - 28, 62 + (row - 1) * 28)


class Pages(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.f = Fixture()

    def test_fits_with_room_for_more_ports(self):
        self.assertLessEqual(len(self.f.code), S.MENU_LIMIT - S.MENU_BASE)
        doc = json.loads(R.REGISTRY.read_text())
        for k, bit in enumerate((16, 32, 64, 128)):         # bits 1, 2, 4, 8: Kelly, Shorty, Kitty-N, Capoeira (1G)
            e = copy.deepcopy(doc['roster'][-1])
            e['name'], e['stage']['alt_bit'], e['stage']['soundtrack_label'] = f'X{k}', bit, f'PORT {k} (1G)'
            doc['roster'].append(e)
        work = Path(tempfile.mkdtemp(prefix='soundtrack_pages_'))
        code, _ = S.compile_menu(PREVIOUS, doc, work)       # 13 songs, 4 pages: every alt bit in use
        self.assertLessEqual(len(code), S.MENU_LIMIT - S.MENU_BASE)
        shutil.rmtree(work, ignore_errors=True)

    def test_ghidra_annotations_name_the_linked_entries(self):
        doc = json.loads((ROOT / 'decomp/options/menus_annotations.json').read_text())
        named = {f['name']: int(f['entry'], 16) for s in doc['sections'] for f in s['functions']}
        for name in ('CE_SoundtrackPortsUpdate', 'CE_SoundtrackPortsDispatch'):
            self.assertEqual(named[name], self.f.sym[name], f'{name}: refresh menus_annotations.json')

    def test_entry_starts_on_page_one_and_uploads_the_arrows(self):
        m = self.f.machine(row=1)
        m.put(self.f.sym['page'], 1, 1)
        m.put(self.f.sym['armed'], 1, 1)
        calls = self.f.update(m)
        loads = [a[:2] for n, a in calls if n == 'LoadImage']
        self.assertEqual(loads, [[S.ARROW_TIM + 12, S.ARROW_TIM + 20], [S.ARROW_TIM + 56, S.ARROW_TIM + 64]])
        self.assertEqual((m.get(self.f.sym['page'], 1), m.get(self.f.sym['armed'], 1)), (0, 0))
        self.assertEqual(calls[-1][0], 'PreviousUpdate')
        self.assertFalse([n for n, a in self.f.update(m) if n == 'LoadImage'], 'once per entry')

    def test_up_down_wrap_within_each_page(self):
        f = self.f
        for page, last in ((0, 5), (1, 5)):
            for row, key, want in ((1, UP, last), (last, DOWN, 1), (1, DOWN, 2), (2, UP, 1)):
                m = f.settle(f.machine(row=row, keys=key), page)
                calls = f.update(m)
                self.assertEqual(m.get(ROW, 1), want, (page, row, key))
                self.assertEqual(effects(calls), [0x200])
                self.assertEqual(m.get(PADS[0], 2), 0, 'Up/Down swallowed from the packed controller')

    def test_page_row_arms_and_pages_with_left_right(self):
        f = self.f
        m = f.settle(f.machine(row=1, keys=RIGHT))
        f.update(m)
        self.assertEqual(m.get(f.sym['page'], 1), 0, 'not armed: Right does nothing')
        m.put(PADS[0], CROSS, 2)
        self.assertEqual(effects(f.update(m)), [0x201])
        self.assertEqual((m.get(f.sym['armed'], 1), m.get(PADS[0], 2)), (1, 0))
        for key, want in ((RIGHT, 1), (RIGHT, 0), (LEFT, 1), (LEFT, 0)):
            m.put(PADS[0], key, 2)
            self.assertEqual(effects(f.update(m)), [0x200])
            self.assertEqual(m.get(f.sym['page'], 1), want)
        m.put(PADS[0], BACK, 2)
        f.update(m)
        self.assertEqual((m.get(f.sym['armed'], 1), m.get(PADS[0], 2)), (0, 0), 'Triangle disarms, kept here')
        m.put(PADS[0], BACK, 2)
        f.update(m)
        self.assertEqual(m.get(PADS[0], 2), BACK, 'unarmed Triangle goes on to leave SOUNDTRACK')
        m.put(f.sym['armed'], 1, 1)
        m.put(PADS[0], DOWN, 2)
        f.update(m)
        self.assertEqual((m.get(f.sym['armed'], 1), m.get(ROW, 1)), (0, 2), 'Down disarms and moves')

    def test_draws_page_one(self):
        f = self.f
        m = f.settle(f.machine(row=3, saved=(0x08 | 0x01, 0)))
        calls = f.dispatch(m)
        self.assertEqual(calls[0][0], 'PreviousDispatch')
        self.assertEqual(texts(m, calls), [
            (94, 62, 5, 'PAGE'), (325 - 11 // 2, 62, 5, '1'),
            (94, 90, 5, 'COMET'), (312, 90, 5, 'JP'), (94, 118, 6, 'SHORTY'), (312, 118, 6, 'US'),
            (94, 146, 5, 'KITTY-N'), (312, 146, 5, 'JP'), (94, 174, 5, 'KELLY'), (312, 174, 5, 'US')])
        self.assertFalse([n for n, a in calls if n == 'DrawScaled'], 'no arrows unless armed')

    def test_draws_page_two_with_arrows_when_armed(self):
        f = self.f
        m = f.settle(f.machine(row=1, saved=(0xFF, 0x02)), page=1, armed=1)
        calls = f.dispatch(m)
        arrows = [a for n, a in calls if n == 'DrawScaled']
        self.assertEqual([n for n, a in calls][:3], ['DrawScaled', 'DrawScaled', 'PreviousDispatch'],
                         'arrows before the panel, as the Controller Remap selector')
        self.assertEqual([(a[3], a[4], a[5], a[6], a[7], a[8], a[9]) for a in arrows],
                         [(288, 62, 0, 48, (502 << 6) | 60, 12, 12), (350, 62, 12, 48, (502 << 6) | 60, 12, 12)])
        self.assertEqual(texts(m, calls), [
            (94, 62, 6, 'PAGE'), (325 - 15 // 2, 62, 6, '2'),
            (94, 90, 5, 'KELLY (1G)'), (312, 90, 5, 'US'), (94, 118, 5, 'SHORTY (1G)'), (312, 118, 5, 'JP'),
            (94, 146, 5, 'KITTY-N (1G)'), (312, 146, 5, 'US'), (94, 174, 5, 'CAPOEIRA (1G)'), (312, 174, 5, 'US')])

    def test_open_box_and_store_a_port_song(self):
        f = self.f
        m = f.settle(f.machine(row=3, keys=CROSS, saved=(0x0F, 0x01)), page=1)
        self.assertEqual(effects(f.update(m)), [0x201])
        self.assertEqual((m.get(STATE + 1, 1), m.get(STATE + 3, 1), m.get(PADS[0], 2)), (1, 0, 0))
        calls = f.dispatch(m)
        self.assertNotIn((312, 118, 6, 'US'), texts(m, calls), 'the packed controller draws the open box')
        m.put(STATE + 3, 1, 1)
        m.put(PADS[0], CROSS, 2)
        self.assertEqual(effects(f.update(m)), [0x201])
        self.assertEqual((m.get(SAVE + 0x3B, 1), m.get(SAVE + 0x47, 1)), (0x03, 0x0F))
        self.assertEqual((m.get(STATE + 1, 1), m.get(PADS[0], 2)), (0, 0), 'closed here, Cross swallowed')

    def test_open_box_and_store_a_native_song(self):
        f = self.f
        m = f.settle(f.machine(row=2, keys=CROSS, saved=(0x08 | 0x02, 0x03)))
        f.update(m)
        self.assertEqual((m.get(STATE + 1, 1), m.get(STATE + 3, 1)), (1, 1), 'COMET opens on JP')
        m.put(STATE + 3, 0, 1)
        m.put(PADS[0], CROSS, 2)
        f.update(m)
        self.assertEqual((m.get(SAVE + 0x47, 1), m.get(SAVE + 0x3B, 1)), (0x02, 0x03))
        self.assertEqual(m.get(SAVE + 0x37, 1), 0, 'cleared[24] (Strike (1G)) untouched')

    def test_box_not_grown_keeps_cross_and_triangle_for_the_controller(self):
        f = self.f
        m = f.settle(f.machine(row=4, keys=CROSS, popup=1, choice=1, ready=False))
        f.update(m)
        self.assertEqual((m.get(SAVE + 0x47, 1), m.get(STATE + 1, 1), m.get(PADS[0], 2)), (0, 1, CROSS))
        m = f.settle(f.machine(row=4, keys=BACK | UP, popup=1, choice=1))
        f.update(m)
        self.assertEqual((m.get(STATE + 1, 1), m.get(PADS[0], 2)), (1, BACK | UP), 'cancel / choose: packed')

    def test_other_pages_and_transitions_pass_through(self):
        f = self.f
        m = f.settle(f.machine(state=1, row=1, keys=CROSS | DOWN))
        calls = f.update(m) + f.dispatch(m)
        self.assertEqual([n for n, a in calls], ['PreviousUpdate', 'PreviousDispatch'])
        self.assertEqual(m.get(PADS[0], 2), CROSS | DOWN)
        m = f.settle(f.machine(row=1, keys=DOWN))
        m.put(TRANSITION, 1)
        f.update(m)
        self.assertEqual((m.get(ROW, 1), m.get(PADS[0], 2)), (1, DOWN))


class StudioPlan(unittest.TestCase):
    def test_guarded_edits_and_repeat(self):
        import hamm_studio as hs
        tmp = Path(tempfile.mkdtemp(prefix='soundtrack_pages_'))
        receipt = tmp / 'receipt.json'
        shutil.copy(S.RECEIPT, receipt)
        p = hs.Plan()
        first = S.options_edits(p, receipt_path=receipt, work=tmp)
        self.assertEqual(p.get(S.PAGES, S.LABEL_POINTERS, 16), struct.pack('<4I', *[S.EMPTY] * 4))
        self.assertEqual(p.get(S.PAGES, S.BITS, 4), bytes(4))
        self.assertEqual(p.get(S.MENUS, S.MENU_BASE, S.MENU_LIMIT - S.MENU_BASE).hex(), first['allocation'])
        for entry, symbol in zip(S.CHAIN, ('CE_SoundtrackPortsUpdate', 'CE_SoundtrackPortsDispatch')):
            w = struct.unpack('<I', p.get(S.MENUS, entry, 4))[0]
            self.assertEqual((w & 0x3FFFFFF) << 2 | 0x80000000, int(first['symbols'][symbol], 16))
        old = json.loads(S.RECEIPT.read_text())['previous']
        self.assertEqual(first['previous'], {k: int(v) for k, v in old.items()}, 'predecessors kept')
        self.assertEqual([r['label'] for r in first['rows']][4:], ['KELLY (1G)', 'SHORTY (1G)', 'KITTY-N (1G)', 'CAPOEIRA (1G)'])
        S.write_receipt(first, receipt)
        count = {k: len(v) for k, v in p.changes.items()}
        again = S.options_edits(p, receipt_path=receipt, work=tmp)
        self.assertEqual({k: len(v) for k, v in p.changes.items()}, count, 'a repeat run changes nothing')
        self.assertEqual(again['allocation'], first['allocation'])
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == '__main__':
    unittest.main()
