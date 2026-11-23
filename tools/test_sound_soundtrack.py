"""Options > SOUND OPTION > SOUNDTRACK row and TWEAKS without its SOUNDTRACK row (NEW CE 2026-11-18).

Runs the compiled tools/options_menus/sound_soundtrack.c under the R3000 interpreter (load and branch delays) with the
retail calls it makes spied on, and checks the guarded Studio plan of tools/options_menus/sound_soundtrack.py against
the exported edits: the row label, the zero-size BGM TEST sprite, the TWEAKS rows and the update chain.
"""
import json
import struct
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parent / 'options_menus'))
from r3000_machine import Machine
import sound_soundtrack as S

SUBMENU, POPUP, LEAVING, MAIN_ROW, SOUND_ROW = 0x80191AB8, 0x80191AB9, 0x80191AA8, 0x80191AD5, 0x80191AD6
TRANSITION, MARKER, PAGE = 0x80191BE4, 0x8002ED48, 0x8009E58C
PAD1_HELD, PAD1_NEW, PAD2_HELD, PAD2_NEW = 0x8005FD60, 0x8005FD62, 0x8005FD68, 0x8005FD6A
CROSS, START, LEFT, RIGHT, TRIANGLE, DOWN = 0x40, 0x800, 0x8000, 0x2000, 0x10, 0x4000
PREVIOUS = 0x800A7500


class Row(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.code, cls.sym = S.compile_row(dict(PreviousUpdate=PREVIOUS),
                                          work=S.ROOT / 'BAG2_build/generated/options_menus/sound_soundtrack/test')

    def machine(self, peak=0):
        m = Machine()
        m.blob(S.MENU_BASE, self.code)
        names = dict(PreviousUpdate=PREVIOUS, **{k: v for k, v in S.BINDINGS.items() if k != 'TransitionPeak'})
        m.hooks = {v: k for k, v in names.items()}
        m.blob(S.BINDINGS['TransitionPeak'], struct.pack('<3I', 0x03E00008, 0x24020000 | peak, 0))   # jr ra; li v0, peak
        return m

    def frame(self, m, pressed=0, held=0):
        m.put(PAD1_NEW, pressed, 2); m.put(PAD1_HELD, held, 2)
        m.put(PAD2_NEW, 0, 2); m.put(PAD2_HELD, 0, 2)
        m.calls.clear()
        m.run(self.sym['CE_SoundtrackRowUpdate'])
        return [c[0] for c in m.calls]

    def sound_row(self, m, row=2):
        m.put(SUBMENU, 1, 1); m.put(SOUND_ROW, row, 1)

    def test_return_from_the_select_reopens_the_row(self):
        m = self.machine()
        m.put(MARKER, 5, 1)
        self.assertEqual(self.frame(m), ['PreviousUpdate'])
        self.assertEqual((m.get(MARKER, 1), m.get(SUBMENU, 1), m.get(SOUND_ROW, 1), m.get(MAIN_ROW, 1)), (0, 1, 2, 0))

    def test_other_markers_and_rows_are_left_alone(self):
        for marker in (0, 1, 2, 4):
            m = self.machine()
            m.put(MARKER, marker, 1)
            self.sound_row(m, 1)
            self.assertEqual(self.frame(m, CROSS | LEFT, RIGHT), ['PreviousUpdate'])
            self.assertEqual(m.get(MARKER, 1), marker)
            self.assertEqual((m.get(PAD1_NEW, 2), m.get(PAD1_HELD, 2)), (CROSS | LEFT, RIGHT), 'row 1 keeps its keys')
        m = self.machine()
        m.put(SUBMENU, 0, 1); m.put(SOUND_ROW, 2, 1)            # main list
        self.assertEqual(self.frame(m, CROSS), ['PreviousUpdate'])
        self.assertEqual(m.get(PAD1_NEW, 2), CROSS)

    def test_bgm_test_keys_never_reach_the_retail_row(self):
        m = self.machine()
        self.sound_row(m)
        self.assertEqual(self.frame(m, LEFT, RIGHT | LEFT), ['PreviousUpdate'])
        self.assertEqual((m.get(PAD1_NEW, 2), m.get(PAD1_HELD, 2)), (0, 0))
        self.assertEqual(self.frame(m, DOWN | TRIANGLE), ['PreviousUpdate'], 'Up/Down and Triangle stay retail')
        self.assertEqual(m.get(PAD1_NEW, 2), DOWN | TRIANGLE)

    def test_cross_flashes_then_launches_at_the_peak(self):
        m = self.machine(peak=0)
        self.sound_row(m)
        self.assertEqual(self.frame(m, CROSS), ['TransitionStart', 'Effect', 'PreviousUpdate'])
        self.assertEqual(m.calls[1][1][0], 0x201)
        self.assertEqual(m.get(PAD1_NEW, 2), 0)
        m.put(TRANSITION, 1)
        self.assertEqual(self.frame(m, TRIANGLE, TRIANGLE), ['PreviousUpdate'], 'flashing: nothing else reacts')
        self.assertEqual((m.get(PAD1_NEW, 2), m.get(PAD1_HELD, 2)), (0, 0))
        m.blob(S.BINDINGS['TransitionPeak'], struct.pack('<3I', 0x03E00008, 0x24020001, 0))
        m.put(PAGE, 3, 1)
        self.assertEqual(self.frame(m), ['CloseAudio', 'PrepareMode', 'ResetMode'], 'launched: no retail update')
        self.assertEqual(m.get(MARKER, 1), 5)
        self.assertEqual((m.get(0x8005FC7C, 1), m.get(0x8005FB78, 1), m.get(0x8005FBB8, 1), m.get(0x8005E6A4, 2)),
                         (0, 1, 0, 1))
        self.assertEqual((m.get(0x8005E7B4), m.get(0x80060CC4, 1), m.get(0x80060CC0), m.get(PAGE, 1)), (33, 2, 12, 0))

    def test_peak_after_the_retail_page_still_launches(self):
        """The retail page sees the one-update peak inside PreviousUpdate and resets SUBMENU to the main list:
        the launch must follow the peak wherever it is first seen, and not depend on SUBMENU (runtime 2026-11-18)."""
        m = self.machine(peak=0)
        self.sound_row(m)
        self.frame(m, CROSS)
        m.put(TRANSITION, 1)
        # TransitionPeak returns 0 on its first call this frame and 1 on the next (lui t0; lw v0; addiu; sw; jr ra)
        counter = 0x80100000
        m.blob(S.BINDINGS['TransitionPeak'], struct.pack('<7I', 0x3C088010, 0x8D020000, 0, 0x24490001, 0xAD090000,
                                                        0x03E00008, 0))
        m.put(counter, 0)
        self.assertEqual(self.frame(m), ['PreviousUpdate', 'CloseAudio', 'PrepareMode', 'ResetMode'])
        self.assertEqual(m.get(MARKER, 1), 5)
        # and on a later frame after the retail page left the submenu (SUBMENU 0), a peak still launches
        m = self.machine(peak=0)
        self.sound_row(m)
        self.frame(m, CROSS)
        m.put(TRANSITION, 1); m.put(SUBMENU, 0, 1); m.put(MAIN_ROW, 0, 1)
        m.blob(S.BINDINGS['TransitionPeak'], struct.pack('<3I', 0x03E00008, 0x24020001, 0))
        self.assertEqual(self.frame(m), ['CloseAudio', 'PrepareMode', 'ResetMode'])
        self.assertEqual(m.get(MARKER, 1), 5)

    def test_flash_without_peak_gives_up(self):
        m = self.machine(peak=0)
        self.sound_row(m)
        self.frame(m, CROSS)
        m.put(TRANSITION, 0)                                    # the flash ended (no peak seen)
        self.assertEqual(self.frame(m), ['PreviousUpdate'])
        m.blob(S.BINDINGS['TransitionPeak'], struct.pack('<3I', 0x03E00008, 0x24020001, 0))
        m.put(SUBMENU, 0, 1)
        self.assertEqual(self.frame(m), ['PreviousUpdate'], 'not launching any more')
        self.assertEqual(m.get(MARKER, 1), 0)

    def test_start_also_opens_and_a_popup_or_exit_blocks(self):
        m = self.machine()
        self.sound_row(m)
        self.assertEqual(self.frame(m, START)[0], 'TransitionStart')
        for byte in (POPUP, LEAVING):
            m = self.machine()
            self.sound_row(m)
            m.put(byte, 1, 1)
            self.assertEqual(self.frame(m, CROSS), ['PreviousUpdate'])
        m = self.machine()
        self.sound_row(m)
        m.put(TRANSITION, 1)                                    # another flash is running (e.g. Triangle out)
        self.assertEqual(self.frame(m, CROSS), ['PreviousUpdate'])


class Plan(unittest.TestCase):
    """The exported edits hold the plan (a repeat plan changes nothing)."""

    def test_repeat_plan_changes_nothing(self):
        import hamm_studio as hs
        p = hs.Plan()
        receipt = S.plan(p)
        self.assertEqual({k: v for k, v in p.changes.items() if v}, {},
                         'run tools/options_menus/sound_soundtrack.py --offline (or --apply) before building')
        self.assertEqual(json.loads(S.RECEIPT.read_text()), receipt)

    def test_sound_option_and_tweaks_layout(self):
        import hamm_studio as hs
        p = hs.Plan()
        self.assertEqual(p.get(S.TITLE, S.LABEL, S.LABEL_SLOT), S.NEW_LABEL)
        for address, _, new in S.SPRITE:
            self.assertEqual(struct.unpack('<I', p.get(S.TITLE, address, 4))[0], new)
        ws = json.loads((S.ROOT / 'decomp/widescreen/menu_import.json').read_text())['symbols']
        rs = json.loads((S.ROOT / 'decomp/controller_remapping/imported.json').read_text())['symbols']['menu']
        self.assertEqual(struct.unpack('<5I', p.get(S.PAGES, S.TWEAKS_LABELS, 20)),
                         (S.RIVALS_STR, rs['CE_RemapLabel'], int(ws['CE_WidescreenLabel'], 16), S.EMPTY, S.EMPTY))
        self.assertEqual(p.get(S.PAGES, S.TWEAKS_LAST_ROW, 1), b'\x02')
        self.assertEqual(p.get(S.PAGES, S.RIVALS_PARENT_ROW, 1), b'\x00')
        self.assertEqual(struct.unpack('<I', p.get(S.PAGES, S.TWEAKS_ENTER, 4))[0], S.ENTER_RIVALS)


class Package(unittest.TestCase):
    """The select-screen package (select_soundtrack.c in row 212) and its preloader (tools/select_soundtrack.py)."""

    @classmethod
    def setUpClass(cls):
        import select_soundtrack as SS
        cls.SS = SS
        cls.parts = SS.compile_package(work=S.ROOT / 'BAG2_build/generated/select_soundtrack/test')
        cls.dis = (S.ROOT / 'BAG2_build/generated/select_soundtrack/test/select_soundtrack.dis.txt').read_text()

    def test_header_parts_and_budgets(self):
        SS = self.SS
        address, blob = self.parts[0]
        self.assertEqual(address, SS.PACKAGE_ADDR)
        self.assertLessEqual(address + len(blob), SS.PACKAGE_LIMIT)
        magic, frame, offered = struct.unpack_from('<3I', blob)
        self.assertEqual(magic, SS.MAGIC)
        self.assertEqual(blob[12:14], b'\0\0', 'card and open start at zero (row reloaded every select init)')
        homes = [(SS.PACKAGE_ADDR, SS.PACKAGE_LIMIT)] + list(SS.GAPS.values())
        for pointer in (frame, offered):
            self.assertTrue(any(lo <= pointer < hi for lo, hi in homes), hex(pointer))
        for a, data in self.parts[1:]:
            lo, hi = next((lo, hi) for lo, hi in SS.GAPS.values() if lo == a)
            self.assertLessEqual(a + len(data), hi)

    def test_lists_by_stage(self):
        """The stage select (2026-11-19): one list per stage with two or more songs; the variant package is offered no
        character variants on this screen; the offered-stage mask holds exactly those stages, RANDOM excluded."""
        m = Machine()
        for a, data in self.parts:
            m.blob(a, data)
        offered = struct.unpack_from('<I', self.parts[0][1], 8)[0]
        for obj in range(24):
            m.run(offered, obj, 0xFFFFFFFF)
            self.assertEqual(m.regs[2], 0, obj)
        stages = [s for s, _ in self.SS.stage_lists()]
        self.assertEqual(stages, sorted(set(stages)))
        self.assertEqual(set(stages), {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 20, 21, 23, 24})
        header = self.SS.data_header()
        mask = sum(1 << s for s in stages)
        self.assertIn(f'#define ST_STAGES 0x{mask:08X}u', header)
        self.assertFalse(mask >> 31 & 1, 'stage bit 31 stands for RANDOM on this screen')
        ring = self.SS.port_registry_ring()
        self.assertIn(f'#define ST_RING_SLOTS {len(ring)}', header)
        for s in stages:
            self.assertIn(s, ring[:-1], s)                             # every listed stage is on the ring

    def test_every_group_has_two_songs_and_titles(self):
        for stage, g in self.SS.stage_lists():
            self.assertGreaterEqual(len(g['entries']), 2, g['name'])
        header = self.SS.data_header()
        # the bar end labels the user chose (2026-11-18): RARELY at the left end, OFTEN at the right
        self.assertIn('#define ST_LEFT_LABEL "RARELY"', header)
        self.assertIn('#define ST_RIGHT_LABEL "OFTEN"', header)

    def test_every_song_and_the_select_music_have_a_tempo(self):
        """The note pulses on each song's measured beat (rt_tempo.json, xa_tempo.py; 2026-11-18): 90..170 BPM (170 since
        2026-11-19: Pander's chart is 160.5 BPM, its Korean arcade song's 164.2), and the first beat fits the package's
        u16 8.8 after the modulo."""
        doc = json.loads((S.ROOT / 'tools/soundtrack_songs.json').read_text(encoding='utf-8'))
        entries = [e for g in doc['groups'] for e in g['entries']] + [doc['select_music']]
        for e in entries:
            first, length = e['tempo']
            self.assertTrue(3600 / 170 <= length <= 3600 / 90, e)
            f, n = self.SS.beat(e)
            self.assertTrue(0 <= f < n < 0x10000, e)
        self.assertEqual(doc['select_music']['track'], self.SS.SELECT_MUSIC)

    def test_no_load_delay_hazards(self):
        """A loaded register must not be read by the next instruction (the R3000 load delay)."""
        prev = None
        for line in self.dis.splitlines():
            parts = line.split('\t')
            if len(parts) < 3:
                continue
            op, args = parts[2].strip(), parts[3].strip() if len(parts) > 3 else ''
            if prev and op != 'nop':
                srcs = args.split(',')[1:] if op not in ('sw', 'sh', 'sb', 'beq', 'bne', 'jr', 'jalr') else args.split(',')
                self.assertFalse(any(prev == s.strip().split('(')[-1].rstrip(')') for s in srcs), line)
            prev = args.split(',')[0].strip() if op in ('lw', 'lh', 'lhu', 'lb', 'lbu') else None

    def test_preload_plan_is_exported(self):
        import hamm_studio as hs
        p = hs.Plan()
        receipt = self.SS.plan(p)
        self.assertEqual({k: v for k, v in p.changes.items() if v}, {},
                         'run tools/select_soundtrack.py --offline (or --apply) before building')
        self.assertEqual(json.loads(self.SS.RECEIPT.read_text()), receipt)


class Versus(unittest.TestCase):
    """The VERSUS stage select runs the same package (pool_frame calls it in game type 2; 2026-11-19, user): Select opens
    the stage's songs, Cross in the list makes the focused song the match's, Circle backs out (the native Triangle) and
    is never a second confirm."""

    SCREEN, STAGE_CURSOR = 0x80096CBC, 0x80096F3C
    SELECT, TRIANGLE, CIRCLE, CROSS, SQUARE, DOWN = 0x100, 0x10, 0x20, 0x40, 0x80, 0x4000

    @classmethod
    def setUpClass(cls):
        import relayout
        import select_soundtrack as SS
        import soundtrack_pick
        cls.SS = SS
        cls.parts = SS.compile_package(work=S.ROOT / 'BAG2_build/generated/select_soundtrack/test')
        cls.resident = [(SS.GAPS[n][0], SS.RESIDENT[n]) for n in SS.RESIDENT_GAPS]   # gaps r, q, s, t (2026-11-22)
        cls.g = {k: relayout.linked(v) for k, v in SS.GLOBALS.items()}
        cls.song_ram = soundtrack_pick.song_ram()
        cls.lists = SS.stage_lists()

    def machine(self, stage):
        m = Machine()
        for a, data in self.parts:
            m.blob(a, data)
        for a, data in self.resident:
            m.blob(a, data)
        m.hooks = {v: k for k, v in self.SS.ROUTINES.items()}
        m.put(0x80052E10, 0x80180000)                       # g_PrimNext
        m.put(self.g['LINKED_ORDERING_TABLE'], 0x80170000)
        m.put(self.g['LINKED_XA_TRACK'], 13, 2)             # the select music plays
        m.put(self.g['LINKED_CE_MARKER'], 0, 1)
        m.put(self.SCREEN, 3)                               # SelectState_StageSelect
        m.put(self.SCREEN + 0x10, 0xFFFFFF)
        m.put(self.STAGE_CURSOR + 0x18, 99, 1)
        m.put(self.STAGE_CURSOR + 0x1D, stage, 1)
        m.put(self.STAGE_CURSOR + 0x1E, 1, 1)               # CURSOR_CHOOSING
        return m

    def frame(self, m, p1=0, p2=0):
        pad = self.g['LINKED_PAD']
        m.put(pad + 2, p1, 2); m.put(pad + 10, p2, 2); m.put(pad, 0, 2); m.put(pad + 8, 0, 2)
        m.calls.clear()
        m.run(struct.unpack_from('<I', self.parts[0][1], 4)[0])
        return m.calls

    def is_open(self, m):
        return m.get(self.SS.PACKAGE_ADDR + 13, 1)

    def test_select_opens_the_songs_and_cross_picks_one_for_the_match(self):
        stage, g = self.lists[2]
        tracks = [e['track'] for e in g['entries']]
        m = self.machine(stage)
        self.frame(m, p2=self.SELECT)                       # either player steers, as the native stage select
        self.assertEqual(m.get(self.STAGE_CURSOR + 0x18, 1), 0, 'the preview shakes as a decided stage does')
        for _ in range(8):                                  # the box opens; the ring and native keys are stripped
            self.frame(m, p1=self.CROSS)
            self.assertEqual(m.get(self.g['LINKED_PAD'] + 2, 2), 0)
            self.assertEqual(self.is_open(m), 1)            # (the flag follows the box from the next frame)
        self.assertEqual(m.get(self.STAGE_CURSOR + 0x1E, 1), 1)
        self.frame(m, p1=self.DOWN)
        self.frame(m, p1=self.CROSS)
        self.assertEqual(m.get(self.song_ram + 2, 2), tracks[1] | (tracks[0] + 1) << 8)
        self.assertEqual(m.get(self.STAGE_CURSOR + 0x1E, 1), 3, 'the stage is decided as Cross decides it')
        self.frame(m)
        self.assertEqual(self.is_open(m), 0)

    def test_soundtrack_takes_the_versus_stage_select(self):
        # 2026-11-23 (user: "Soundtrack should take the stage select, its layout, and how the track menu pops open and
        # closes, moving the stage select up"): the stage at the VERSUS rest (76), Select opens its songs (Cross still
        # does), the box pushing the stage up to STAGE_Y, and it comes back down as the box closes
        panel_y = 0x80096F5C + 2 * 0xC + 2
        stage, _ = self.lists[0]
        for key in (self.SELECT, self.CROSS):
            m = self.machine(stage)
            m.put(self.g['LINKED_CE_MARKER'], 5, 1)
            m.put(self.SCREEN, 1)                           # the select set up: enter() places the stage select
            self.frame(m)
            m.put(self.SCREEN, 3)
            self.frame(m)
            self.assertEqual(m.get(panel_y, 2), 76)
            self.frame(m, p1=key)
            ys = []
            for _ in range(8):
                self.frame(m)
                ys.append(m.get(panel_y, 2))
            self.assertEqual(ys[-1], self.SS.STAGE_Y, ys)
            self.assertEqual(ys, sorted(ys, reverse=True), ys)  # it rises with the box
            self.assertEqual(self.is_open(m), 1)
            self.frame(m, p1=self.TRIANGLE)                 # the list closes
            for _ in range(9):
                self.frame(m)
            self.assertEqual(m.get(panel_y, 2), 76, key)
            self.assertEqual(self.is_open(m), 0)

    def test_circle_closes_the_list_without_a_choice(self):
        stage, _ = self.lists[0]
        m = self.machine(stage)
        self.frame(m, p1=self.SELECT)
        for _ in range(8):
            self.frame(m)
        self.assertEqual(self.is_open(m), 1)
        self.frame(m, p1=self.CIRCLE)
        for _ in range(9):                                  # the box closes, then the ring is back
            self.frame(m)
        self.assertEqual(self.is_open(m), 0)
        self.assertEqual(m.get(self.song_ram + 2, 2), 0)
        self.assertEqual(m.get(self.STAGE_CURSOR + 0x1E, 1), 1)

    def test_circle_is_back_on_the_stage_ring(self):
        stage, _ = self.lists[0]
        for p1, p2 in ((self.CIRCLE, 0), (0, self.CIRCLE), (self.CIRCLE | self.CROSS, 0)):
            m = self.machine(stage)
            self.frame(m, p1=p1, p2=p2)
            pad = self.g['LINKED_PAD']
            for side, p in ((0, p1), (1, p2)):
                got = m.get(pad + 2 + 8 * side, 2)
                self.assertEqual(got, (p & ~self.CIRCLE) | (self.TRIANGLE if p & self.CIRCLE else 0), (p1, p2))
            self.assertEqual(self.is_open(m), 0)

    def test_random_offers_no_list_whatever_stage_it_shows(self):
        """RANDOM (the ring's last slot): the native select cycles the cursor's stage id there every frame; Select must
        not open the songs of whichever stage it shows (runtime 2026-11-19)."""
        last = len(self.SS.port_registry_ring()) - 1
        for stage, _ in self.lists[:3]:
            m = self.machine(stage)
            m.put(self.STAGE_CURSOR + 0x1A, last, 1)
            self.frame(m, p1=self.SELECT)
            self.frame(m)
            self.assertEqual(self.is_open(m), 0, stage)
            m.put(self.STAGE_CURSOR + 0x1A, last - 1, 1)  # the slot before it, same stage id: the list opens
            self.frame(m, p1=self.SELECT)
            self.frame(m)
            self.assertEqual(self.is_open(m), 1, stage)

    def test_a_stage_without_songs_and_a_new_select_offer_nothing(self):
        stages = {s for s, _ in self.lists}
        lone = next(s for s in range(31) if s not in stages)
        m = self.machine(lone)
        self.frame(m, p1=self.SELECT)
        self.assertEqual(self.is_open(m), 0)
        m = self.machine(self.lists[0][0])
        m.put(self.song_ram + 2, 0x0312, 2)                # an earlier select's choice
        self.frame(m)
        self.assertEqual(m.get(self.song_ram + 3, 1), 0, 'a new select clears the forced song')


if __name__ == '__main__':
    unittest.main()
