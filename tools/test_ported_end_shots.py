"""Guards for the 2026-11-02 user requests on ported BAG1 characters and stages. Part of the mandatory
port gate (check_port_compatibility.py). Do not weaken them to pass a build.

  - Every ported stage: BAG1's Fever Time theme and timing, BAG1's win, lose and Fever cameras.
  - Heat (BAG1): his voices are BAG1 USA's English bank, in the Fever routines too.
  - The per-frame call of every added stage is its live camera, below the VS stack.
  - Character select: label height, L1/R1 uses the character-move transition, 1st Groove only where a
    BAG2 version exists.
  - Character Pool: the editor shares the select variants; one entry per identity.
"""
import re
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import bag1_event_camera as E
import bag1_fever as F
import build_frida_model as f
import ce_paths
import frida_camera as fc
import native_tables as N

ROOT = Path(__file__).resolve().parents[1]
BASE = 0x801DB1B8
FILES = ce_paths.CANDIDATE/'files'
VS_STACK = 0x801EAD00                  # docs/PORTING_BAG1.md: the VS loading screen's call stack
EVENT_BYTES = fc.EVENTS_END - fc.EVENTS_START


def exe():
    return (FILES/'SLUS_011.59').read_bytes()


def at(address):
    return 0x800 + address - 0x80010000


def stage_body(row, prelink=False):
    """prelink: the bytes the generators and Studio describe; the final link moves globals."""
    archive = ce_paths.CANDIDATE/'prelink/BUST2.BIN' if prelink else FILES/'BUST2.BIN'
    dbi = f.kids(f.kids(archive.read_bytes())[row])[0]
    return dbi[12:12 + struct.unpack_from('<I', dbi, 4)[0]]


def word(blob, offset):
    return struct.unpack_from('<I', blob, offset)[0]


def clip_list(blob):
    out, pos = [], 0
    while pos + 4 <= len(blob):
        n = struct.unpack_from('<I', blob, pos)[0]
        if not n:
            break
        out.append(blob[pos + 4:pos + 4 + n])
        pos += 4 + n
    return out


def sounds(clip):
    if len(clip) < 8 or not (o := struct.unpack_from('<I', clip)[0]) or o + 4 > len(clip):
        return []
    r = o + struct.unpack_from('<I', clip, o)[0]
    p = r + 4 + 2 * struct.unpack_from('<H', clip, r + 2)[0]
    found = []
    while struct.unpack_from('<H', clip, p)[0]:
        typ, _, value = struct.unpack_from('<3H', clip, p)
        p += 6
        if typ == 2:
            found.append(value)
    return found


def builders():
    """(name, stage row, camera block base, timing, handlers moved to) of all five ported stages."""
    import gaso_stage
    import hamm_stage
    import heat1_stage
    import pinky_stage
    out = [('Frida', 41, E.FRIDA_BASE, None, None),
           ('Hamm', 49, E.HAMM_BASE, hamm_stage.chart()[1], E.HAMM_EVENTS)]
    for name, row, module in (('Pinky', N.PINKY_ROWS['stage'], pinky_stage), ('Gas-O', N.GASO_ROWS['stage'], gaso_stage),
                              ('Heat (BAG1)', N.HEAT1_ROWS['stage'], heat1_stage)):
        report = module.build()[2]
        out.append((name, row, int(report['camera_base'], 16), report['chart'], None))
    return out


class StartPositions(unittest.TestCase):
    """Every dancer on a ported stage starts where BAG1 starts them, and stays spaced as BAG1 spaces them."""

    def test_bag1_start_is_the_framing_target(self):
        bag1 = (f.BAG1/'SCUS_942.63').read_bytes()[0x800:]
        self.assertEqual(word(bag1, 0x80030990 - 0x80010000), 0x2402FCF0, 'P1: addiu v0,zero,-0x310')
        self.assertEqual(word(bag1, 0x800309AC - 0x80010000), 0x24020310, 'P2: addiu v0,zero,0x310')
        header = (ROOT/'decomp/frida_stage/readable/bag1_presentation.h').read_text(encoding='utf8')
        self.assertIn('(slot ? 520 : -520)', header)
        self.assertIn('slot ? 264 : -264', header, '520 + 264 = 784')

    def test_clamp_guard_uses_the_installed_stage_camera(self):
        import bag1_movement as M
        e = exe()
        guard = M.patches()[M.CLAMP_GUARD]
        self.assertEqual(e[at(M.CLAMP_GUARD):at(M.CLAMP_GUARD) + len(guard)], guard)
        words = struct.unpack(f'<{len(guard)//4}I', guard)
        self.assertIn(0x8D4A3E18, words, 'lw t2,0x3e18(t2): final stage-camera call')
        self.assertNotIn(0x8CAA0D14, words, 'scripted origins need not equal spawn')
        self.assertLessEqual(M.CLAMP_GUARD+len(guard),0x8002DA6C, 'preserve the select fix-up')
        self.assertEqual(word(e, at(M.CLAMP_HOOK)), 0x08000000 | (M.CLAMP_GUARD >> 2) & 0x3FFFFFF)


class FeverTheme(unittest.TestCase):
    def test_track_22_is_bag1s_fever_and_nothing_else_moved(self):
        built = (ROOT/'BAG2_build/generated/frida_model/BUST2_03.XA').read_bytes()
        retail = (ROOT/F.ORIGINAL).read_bytes()
        self.assertEqual(len(built), len(retail))
        src = (ROOT/F.SOURCE).read_bytes()
        audio = [src[i:i+2336] for i in range(0, len(src), 2336) if src[i+1] == F.SOURCE_CHANNEL and src[i+2] & 4]
        self.assertEqual(len(audio), 676)
        for k, sector in enumerate(audio):
            pos = (F.CHANNEL + k * 8) * 2336
            self.assertEqual(built[pos+8:pos+2332], sector[8:2332], f'sector {k}')
        # channel 1 is Strike (BAG1)'s song (test_strike1_port), 0 and 3 Kelly (BAG1)'s USA/JP songs (test_kelly1_port)
        for channel in {2, 4, 5, 7}:
            pos = channel * 2336
            self.assertEqual(built[pos:pos+2336], retail[pos:pos+2336])

    def test_bag1_really_plays_this_track_at_this_timing(self):
        bag1 = (f.BAG1/'SCUS_942.63').read_bytes()[0x800:]
        for site in (0x800201F4, 0x80024E34):
            self.assertEqual(word(bag1, site - 0x80010000), 0x2404000E, 'Xa_Play(14), file 1 channel 6')
        times = struct.unpack_from('<129H', bag1, 0x800519AC - 0x80010000)
        self.assertEqual((times[0], times[128] - times[0]), (F.FIRST_BEAT, F.FRAMES))

    def test_tables_chart_and_stub_are_installed(self):
        e = exe()
        self.assertEqual(struct.unpack_from('<H', e, at(F.DURATION))[0], F.SECONDS)
        self.assertEqual(e[at(F.VOLUME)], F.LEVEL)
        # The retail chart stays on disc: native stages must keep Fever's own timing.
        self.assertEqual(struct.unpack_from('<4H', e, at(F.CHART)), (98, 778, 32, 0))
        code = F.stub_code()
        self.assertEqual(e[at(F.STUB):at(F.STUB) + len(code)], code)
        self.assertEqual(word(e, at(F.SITE)), 0x08000000 | (F.STUB >> 2) & 0x3FFFFFF)
        self.assertLessEqual(F.STUB + len(code), F.STUB_END)

    def test_stub_has_its_own_reserved_data_area_allocation(self):
        self.assertEqual(F.STUB, N.reserved('FeverStub'))
        self.assertEqual(F.STUB_END - F.STUB, dict(N.RESERVED)['FeverStub'])
        self.assertGreaterEqual(F.STUB, N.R.BSS_START)
        self.assertLessEqual(F.STUB_END, N.R.BSS_START + N.R.SHIFT)
        for table in N.TABLES:
            self.assertTrue(table.new + table.new_size <= F.STUB or F.STUB_END <= table.new,
                            f'Fever playback overlaps {table.name}')
        import widescreen
        for lo, hi, _ in widescreen.SLOTS.values():
            self.assertTrue(hi <= F.STUB or F.STUB_END <= lo, 'the widescreen code owns this slot')

    def test_stub_does_not_overlap_runtime_save_buffers(self):
        import save_block
        for s in save_block.INSTANCES:
            self.assertTrue(s.new + save_block.NEW_SIZE <= F.STUB or F.STUB_END <= s.new,
                            f'Fever playback overlaps runtime {s.name}')

    def test_feverbegin_stays_retail(self):
        """The native routine is untouched: only the stub decides."""
        from hamm_studio import Plan
        plan = Plan()
        calls = {0x800990E8: 0x80035BE0, 0x800990F4: 0x80035760, 0x80099150: 0x8009999C}
        for site, target in calls.items():
            self.assertEqual(word(plan.get('Game Flow', site, 4), 0), 0x0C000000 | (target >> 2) & 0x3FFFFFF)

    def test_stub_chooses_by_the_per_frame_call(self):
        """Runs the stub: every other song restores retail's chart; Fever on a ported stage is BAG1's."""
        sys.path.insert(0, str(ROOT/'BAG2_build/generated/controller_remapping/test_deps'))
        from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
        import unicorn.mips_const as r
        e = exe()

        def run(call, track, chart=(F.FIRST_BEAT, F.FRAMES)):
            u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
            u.mem_map(0, 0x200000)                # the MIPS model maps kseg0 onto physical memory
            u.mem_write(0x10000, e[0x800:])
            # Ordinary campaign completion/card activity writes the backup buffers.
            # Their zero initial image is not a valid code-allocation test.
            import save_block
            backup = next(s for s in save_block.INSTANCES if s.name == 'g_SaveBackupB')
            saved = b'BUST_A_GROOVE_2\0'.ljust(save_block.NEW_SIZE, b'\0')
            u.mem_write(backup.new & 0x1FFFFFFF, saved)
            u.mem_write(0x13E18, struct.pack('<I', call))
            u.mem_write(F.CHART & 0x1FFFFFFF, struct.pack('<2H', *chart))
            u.reg_write(r.UC_MIPS_REG_A0, track)
            u.reg_write(r.UC_MIPS_REG_A1, 0x55)
            u.reg_write(r.UC_MIPS_REG_RA, 0x80012340)
            u.reg_write(r.UC_MIPS_REG_SP, 0x801ff000)
            volume, route = [], []

            def hook(uc, address, size, data):
                if address == F.APPLY_VOLUME:
                    volume.append(uc.reg_read(r.UC_MIPS_REG_A0))
                    uc.reg_write(r.UC_MIPS_REG_PC, uc.reg_read(r.UC_MIPS_REG_RA))
                elif address == F.ROUTE:
                    route.append(uc.reg_read(r.UC_MIPS_REG_A0))
                    uc.emu_stop()
            u.hook_add(UC_HOOK_CODE, hook)
            u.emu_start(F.STUB, 0, count=80)
            head = struct.unpack('<2H', u.mem_read(F.CHART & 0x1FFFFFFF, 4))
            self.assertEqual(u.reg_read(r.UC_MIPS_REG_A1), 0x55, 'Xa_Play keeps its second argument')
            self.assertEqual(u.reg_read(r.UC_MIPS_REG_RA), 0x80012340, 'and its return address')
            self.assertEqual(u.reg_read(r.UC_MIPS_REG_SP), 0x801ff000)
            self.assertEqual(bytes(u.mem_read(backup.new & 0x1FFFFFFF, len(saved))), saved)
            return route, volume, head
        native, ported = F.NATIVE_FRAME_CALL, 0x0C077DC0
        retail = (98, 778)
        self.assertEqual(run(native, 28), ([28], [], retail), 'native Fever is retail')
        self.assertEqual(run(ported, 28), ([F.TRACK], [F.TRACK], (F.FIRST_BEAT, F.FRAMES)), 'ported Fever is BAG1')
        self.assertEqual(run(ported, 0), ([0], [], retail), 'a ported stage song leaves the chart retail')
        self.assertEqual(run(native, 5), ([5], [], retail), 'and any song restores it')


class EndCameras(unittest.TestCase):
    def test_every_ported_stage_holds_bag1s_win_lose_fever_handlers(self):
        for name, row, base, timing, moved in builders():
            with self.subTest(name):
                body = stage_body(row, prelink=True)
                blob, _, report = fc.build(base, timing, events_at=moved)
                # The director's solo exit reaches them, with its delay slot: that `lui v0` is the high
                # half of the flags word the handlers read first (2026-11-11: a frozen baseline's BAG1
                # 0x8007 there stopped Hamm's director on every return to the duo shot).
                site = base + 0x800189C4 - fc.START
                self.assertEqual(body[site - BASE:site - BASE + 8], blob[0x800189C4 - fc.START:0x800189C4 - fc.START + 8])
                if moved:
                    code = bytes.fromhex(report['events_code'])
                    self.assertEqual(body[moved - BASE:moved - BASE + len(code)], code)
                    self.assertLessEqual(moved + len(code), E.LIMIT)
                    jump = base + fc.EVENTS_START - fc.START
                    self.assertEqual(word(body, jump - BASE), 0x08000000 | (moved >> 2) & 0x3FFFFFF)
                else:
                    start = base + fc.EVENTS_START - fc.START
                    self.assertEqual(body[start - BASE:start - BASE + EVENT_BYTES],
                                     blob[fc.EVENTS_START - fc.START:fc.EVENTS_END - fc.START])

    def test_handlers_keep_bag1s_shots(self):
        """Not stubs: BAG1's own flag tests and shot-picking calls survive the relocation."""
        blob = fc.build(E.FRIDA_BASE)[0]
        code = blob[fc.EVENTS_START - fc.START:fc.EVENTS_END - fc.START]
        words = struct.unpack(f'<{len(code)//4}I', code)
        self.assertIn(0x30420100, words, 'andi v0,v0,0x100: win/lose')
        self.assertIn(0x30420200, words, 'andi v0,v0,0x200: Fever')
        start_path = 0x0C000000 | (E.FRIDA_BASE + 0x80018504 - fc.START) >> 2 & 0x3FFFFFF
        self.assertGreaterEqual(words.count(start_path), 3, 'win/lose + two Fever shot starts')

    def test_camera_c_enters_them_outside_practice(self):
        source = (ROOT/'decomp/frida_stage/readable/camera.c').read_text(encoding='utf8')
        self.assertIn('Bag1Camera_Event(paths, 0x200)', source)
        self.assertIn('Bag1Camera_Event(paths, 0x100)', source)
        fever = source.index('Bag1Camera_Event(paths, 0x200)')
        self.assertLess(source.index('0x8005E6A4) - 3) >= 3'), fever, 'types 3..5 have no such shots')
        self.assertLess(fever, source.index('if (!started ||'), 'before the pre-roll hold: Fever restarts the clock')

    def test_every_added_stage_calls_its_live_camera(self):
        import added_stages as A
        from hamm_studio import Plan
        e = exe()
        slot = word(Plan().get('Main Executable', A.STUDIO['HammSlots'] + A.CALL_SLOT * 8 + 4, 4), 0)
        self.assertEqual(word(Plan().get('Main Executable', A.STUDIO['HammSlots'] + A.CALL_SLOT * 8, 4), 0), 0x80013E18)
        self.assertEqual(A.hamm_call(), slot & 0xFFFF, "Hamm's list entry must call the installed wrapper")
        rows = {0: 49, 1: N.PINKY_ROWS['stage'], 2: N.GASO_ROWS['stage'], 3: N.HEAT1_ROWS['stage'],
                4: N.STRIKE1_ROWS['stage']}
        for i, row in rows.items():
            call = struct.unpack_from('<H', e, at(A.LIST) + i * 12 + 10)[0]
            target = 0x80000000 | (0x0C070000 | call) << 2 & 0x0FFFFFFF
            with self.subTest(row=row):
                self.assertLess(target, VS_STACK, 'the VS loading stack overwrites code above it')
                self.assertNotEqual(word(stage_body(row), target - BASE), 0, 'the call lands on code')

    def test_packages_stay_below_the_vs_stack(self):
        for name, row in (('Pinky', N.PINKY_ROWS['stage']), ('Gas-O', N.GASO_ROWS['stage']),
                          ('Heat (BAG1)', N.HEAT1_ROWS['stage']), ('Strike (BAG1)', N.STRIKE1_ROWS['stage'])):
            with self.subTest(name):
                self.assertLess(BASE + len(stage_body(row)), VS_STACK)


class Heat1Voices(unittest.TestCase):
    def test_his_bank_is_bag1_usa_english(self):
        import heat1_assets as H
        english = f.kids((f.BAG1/'PLAYER1E/P_HEATA1.DFS').read_bytes())[7]
        expected = H.sound_bank(english)
        archive = f.kids((FILES/'BUST2.BIN').read_bytes())
        for key in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'):
            kids = f.kids(archive[N.HEAT1_ROWS[key]])
            self.assertIn(expected, kids, key)

    def test_no_bag2_heat_voice_in_his_clips(self):
        archive = f.kids((FILES/'BUST2.BIN').read_bytes())
        fever = clip_list(f.kids(archive[N.HEAT1_ROWS['fever']])[0])
        ids = {v for clip in fever for v in sounds(clip)}
        self.assertIn(0x2506, ids, 'BAG1 Heat Fever voice 0x1006, renumbered')
        self.assertFalse({v for v in ids if v >= 0x100 and v >> 8 != 0x25}, 'only his own bank or common sounds')

    def test_fever_row_table_is_his_own(self):
        import native_tables
        self.assertEqual(native_tables.OVERRIDES['CharAnimBlock'][(native_tables.HEAT1, 0)], N.HEAT1_ROWS['fever'])


class SelectScreen(unittest.TestCase):
    def source(self):
        return (ROOT/'decomp/character_select/readable/select_variants/select_variants.c').read_text(encoding='utf8')

    def test_label_height(self):
        self.assertEqual(int(re.search(r'#define LABEL_RAISE\s+(\d+)', self.source()).group(1)), 7,
                         'user 2026-11-02: slightly lower than 10; change only on request')

    def test_l1_r1_uses_the_character_move_transition(self):
        s = self.source()
        switch = s.index('Sfx_Play(SFX_SWITCH')
        window = s[switch:switch + 500]
        self.assertIn('c->anim_timer = 0', window)
        self.assertIn('c->prev_index = (s8)object', window)
        self.assertIn('c->repeat_timer[k] = 0', window)
        cursor = (ROOT/'decomp/character_select/readable/character_select/select_cursor.c').read_text(encoding='utf8')
        move = cursor[cursor.index('s8 prev = c->index;'):]
        self.assertIn('c->anim_timer = 0', move[:200], 'the native move this copies')

    def test_first_groove_only_with_a_bag2_version(self):
        import select_variants as sv
        import json
        registry = json.loads((ROOT/'tools/select_variants.json').read_text(encoding='utf8'))
        labelled = [fam['name'] for fam in registry['families']
                    if any(v.get('game') == 'bag1' for v in fam['variants'])
                    and any(v.get('game') == 'bag2' for v in fam['variants'])
                    and any(v.get('identity') == 'port' for v in fam['variants'])]
        self.assertIn('Heat', labelled)
        for name in ('Frida', 'Hamm', 'Pinky', 'Gas-O', 'Burger Dog'):
            self.assertNotIn(name, labelled)
        self.assertTrue(sv.FLAG_FIRST_GROOVE)


class Pool(unittest.TestCase):
    def test_editor_shares_the_variants(self):
        s = (ROOT/'decomp/character_select/readable/select_variants/select_variants.c').read_text(encoding='utf8')
        # 2026-11-18: the SOUNDTRACK select (CE marker 5) shares the pool editor's entry walk (marker 4)
        self.assertIn('in_pool = CE_MARKER >= 4', s)
        self.assertIn('static void pool_frame(', s)
        # entry_ok = pool_entry (2026-11-19: SOUNDTRACK left the character select for the stage select, so its
        # two-or-more-songs filter went; 2026-11-18 to -19 entry_ok also applied it on marker 5)
        self.assertIn('in_pool ? entry_ok(f, object, i)', s, 'L1/R1 step over the alternate costumes')
        self.assertIn('    return pool_entry(f, i);', s)
        self.assertIn('in_pool ? pool_entries(f, object, st.variant[side])', s, 'the number counts entries, not costumes')
        p = (ROOT/'decomp/character_select/readable/character_select/select_pool.c').read_text(encoding='utf8')
        self.assertIn('VARIANT_PACKAGE->pool_frame(pool_load, pool_store)', p)
        self.assertNotIn('static void pool_frame', p)

    def test_one_entry_per_identity(self):
        """select_variants.c pool_entry over the registry: Heat 2 entries; a costume-only family 1."""
        import json
        families = {f_['name']: f_['variants'] for f_ in
                    json.loads((ROOT/'tools/select_variants.json').read_text(encoding='utf8'))['families']}

        def entries(variants):
            variants = [v for v in variants if 'requires' not in v or all(
                not r.startswith('port:') or r.split(':')[1].split('/')[0] in
                {p['name'] for p in json.loads((ROOT/'tools/bag1_ports.json').read_text())['ports']}
                for r in v['requires'])]
            return sum(i == 0 or v.get('identity') != variants[i - 1].get('identity') for i, v in enumerate(variants))
        self.assertEqual(entries(families['Heat']), 2)
        self.assertEqual(entries(families['Kelly']), 2)     # BAG2 Kelly and Kelly (BAG1), 2026-11-07
        self.assertEqual(entries(families['Shorty']), 2)    # BAG2 Shorty and Shorty (BAG1), 2026-11-09
        self.assertEqual(entries(families['Hiro']), 2)      # BAG2 Hiro and Hiro (BAG1), 2026-11-13
        self.assertEqual(entries(families['Kitty-N']), 2)   # BAG2 Kitty-N and Kitty-N (BAG1), 2026-11-13
        self.assertEqual(entries(families['Capoeira']), 2)  # BAG2 Capoeira and Capoeira (BAG1), 2026-11-13
        self.assertEqual(entries(families['Columbo']), 2)   # BAG2 Columbo and Columbo (BAG1), 2026-11-25
        for name in ('Frida', 'Hamm', 'Pinky', 'Gas-O', 'Burger Dog'):
            self.assertEqual(entries(families[name]), 1, name)


if __name__ == '__main__':
    unittest.main()
