"""Guards for user-reported ported-stage regressions (2026-10-29). Runs the candidate's own code.

- Ready/Go: the shared BAG1-stage banner helper draws only before the first dance beat; Fever Time
  restarts the XA clock, which reopened its window under the Fever banner and on the result.
- Retry: a restarted match (g_MatchTimer back to 0) replays the BAG1 fly-in, also when the pause
  came before the first beat (2026-10-30).
- Song level: an added stage's song reads its own track's volume byte, not host stage 0's.
- Campaign map: route value 21 (Pinky) has her own record; the node-blink read is relinked.
- DEBUG > P1/P2 CPU LEVEL stays chained after later Options imports.
"""
import importlib.util
import json
import struct
import unittest

import ce_paths
import relayout as R
import bag1_stage_presentation as shared
from build_frida_model import kids

spec = importlib.util.spec_from_file_location('camera_cpu', ce_paths.ROOT/'notes/frida_port_research/test_camera_director.py')
cpu = importlib.util.module_from_spec(spec)
spec.loader.exec_module(cpu)

PRELINK = ce_paths.CANDIDATE/'prelink'
FLOW_STEP, XA_CLOCK, INTRO_BEATS, MATCH_TIMER = 0x8005E7BC, 0x8008A354, 0x8005FBCC, 0x8006EE78
BEAT0, BEAT1, BEAT4 = 0x8005F7E0, 0x8005F7E2, 0x8005F7E8
BANNER_READY, BANNER_GO, MARK = 0x80092A10, 0x80092B28, 0x80100000


def stub(c, address, value=None):
    """`jr ra` at address; with value, also store it at MARK (records which banner ran)."""
    code = [0x03E00008, 0] if value is None else \
        [0x3C018010, 0x24190000 | value, 0x03E00008, 0xAC390000]        # lui at; li t9; jr ra; sw t9
    for i, w in enumerate(code):
        c.put(address + 4 * i, w)


class PortedStageGuards(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.exe = (PRELINK/'SLUS_011.59').read_bytes()[0x800:]
        cls.game = kids((PRELINK/'BUST2.BIN').read_bytes())

    def machine(self):
        c = cpu.CPU()
        c.blob(0x80010000, self.exe)
        return c

    def test_ready_go_only_before_the_first_beat(self):
        body = kids(self.game[49])[0][12:]                      # Hamm - Stage carries the shared helper
        for step, clock, want in ((1, 560, 1), (1, 590, 2), (2, 590, 2), (6, 560, 0), (7, 590, 0), (4, 590, 0)):
            c = self.machine()
            c.blob(0x801DB1B8, body)
            stub(c, BANNER_READY, 1)
            stub(c, BANNER_GO, 2)
            c.put(FLOW_STEP, step)
            c.put(XA_CLOCK, clock)
            c.put(INTRO_BEATS, 0, 2)
            for a, v in ((BEAT0, 600), (BEAT1, 620), (BEAT4, 680)):   # GO in the last 20 frames, READY 20..80
                c.put(a, v, 2)
            c.run(shared.READY)
            self.assertEqual(c.get(MARK), want, f'flow step {step}, clock {clock}')

    def test_camera_c_stages_guard_ready_go_by_flow_step(self):
        # Frida's and Pinky's stages inline the same helper from camera.c: the step load must be there.
        import pinky_stage
        # The compiler reaches g_FlowStep through whichever base is live (lui/ori, or an offset from
        # 8005F7E0), so look for the guard itself: `slti rX, rX, 3` (flow step < 3) near the entry.
        lw = lambda w: w >> 26 == 10 and (w & 0xFFFF) == 3
        frida = kids(self.game[41])[0][12:]
        a = 0x801DF000 - 0x801DB1B8                             # FridaCamera_Update (ce_c_functions RELOCATED)
        self.assertTrue(any(lw(w) for w in struct.unpack_from('<128I', frida, a)), 'Frida camera')
        report = pinky_stage.build()[2]['camera_c']
        pinky = kids(self.game[150])[0][12:]
        a = int(report['FridaCamera_Update'], 16) - 0x801DB1B8
        self.assertTrue(any(lw(w) for w in struct.unpack_from('<128I', pinky, a)), 'Pinky camera')

    def test_added_stage_song_reads_its_own_volume_byte(self):
        table = 0x80048E70
        for request, added, track in ((0, 29, 29), (16, 29, 29), (0, 26, 26), (0, 27, 27), (16, 26, 26), (0, 0, 0), (5, 26, 5), (0x1C, 26, 0x1C)):
            c = self.machine()
            stub(c, 0x800359A0)                                 # Xa_ApplyCdMixVolume
            c.put(0x8008A332, 127, 1)
            c.put(0x80052684, added, 1)
            c.put(0x8008A35C, 0xEE, 1)
            # run() starts with a0 = 0: enter through a two-word thunk that loads a0.
            c.put(0x80100100, 0x08000000 | (0x80035BE0 >> 2) & 0x3FFFFFF)
            c.put(0x80100104, 0x24040000 | request)
            c.run(0x80100100)
            self.assertEqual(c.get(0x8008A35C, 1), self.exe[table + track - 0x80010000], (request, added))
        for request in (0,16):
            c=self.machine();stub(c,0x800359A0)
            c.put(0x8008A332,127,1);c.put(0x80052684,0,1);c.put(0x80052F44,0x801DB214)
            c.put(0x80100100,0x08000000|(0x80035BE0>>2)&0x3FFFFFF)
            c.put(0x80100104,0x24040000|request);c.run(0x80100100)
            self.assertEqual(c.get(0x8008A35C,1),240,'Frida reads its own raised byte')
        self.assertEqual(self.exe[table + 26 - 0x80010000], 255, 'Pinky JP: measured -4.4 dB below native median')
        self.assertEqual(self.exe[table + 27 - 0x80010000], 255, 'Hamm JP: measured -8.4 dB below native median')

    def test_ported_stage_models_have_no_mesh_reusing_nodes(self):
        """BAG2 draws a stage through 80029F04 -> 80029DBC, which only draws type-1 nodes (80029E34), so a
        type-2 node (reuses another node's mesh; BAG1 draws those on stages) would silently vanish. Strike
        (BAG1)'s prison lost 30 of 44 nodes that way until bag1conv.expand_reused_meshes (2026-11-02)."""
        import bag2model
        import build_frida_model as f
        import native_tables
        check = (ce_paths.ROOT/'extracted/USA/SLUS_011.59').read_bytes()[0x800 + 0x80029E38 - 0x80010000:][:4]
        self.assertEqual(check, bytes.fromhex('01000224'), '80029E38: addiu v0, zero, 1 (the type-1-only check)')
        game = f.kids((ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes())
        for name, row in (('Frida', 41), ('Hamm', 49), ('Pinky', native_tables.PINKY_ROWS['stage']),
                          ('Gas-O', native_tables.GASO_ROWS['stage']), ('Heat (BAG1)', native_tables.HEAT1_ROWS['stage']),
                          ('Strike (BAG1)', native_tables.STRIKE1_ROWS['stage'])):
            parsed = None
            for child in f.kids(game[row]):
                if child[:4] in (b'DBI_', b'SEDT', bytes.fromhex('10000000')):
                    continue
                try:
                    nodes, _, end = bag2model.parse_model(child)
                except Exception:
                    continue
                if end == len(child):
                    parsed = nodes
                    break
            self.assertIsNotNone(parsed, name)
            self.assertEqual([i for i, n in enumerate(parsed) if n['type'] == 2], [], name)

    def test_campaign_map_has_pinky_record_and_relinked_blink(self):
        import campaign_icons as I
        for rival, want in ((22, I.GASO_INDEX), (21, I.PINKY_INDEX), (20, 19), (19, 13), (3, 3), (15, 12), (23, 0), (24, 1), (25, 12)):
            c = self.machine()
            # the routine it falls back to lives in the freed RAM: the linked image's bytes (tools/roster.py)
            import archive_dir as D
            linked = (ce_paths.CANDIDATE/'files/SLUS_011.59').read_bytes()
            for a in range(D.FREED_START, D.FREED_END, 4):
                c.put(a, struct.unpack_from('<I', linked, 0x800 + a - 0x80010000)[0])
            # harness: ra = 80100200; a0 = rival; a1 = visible; call; then store v0 at 80100400
            for i, w in enumerate([0x3C1F8010, 0x37FF0200, 0x24040000 | rival,
                                   0x08000000 | (I.CODE >> 2) & 0x3FFFFFF, 0x24050001]):
                c.put(0x80100300 + 4 * i, w)
            for i, w in enumerate([0x3C018010, 0xAC220400, 0x3C1FDEAD, 0x03E00008, 0]):
                c.put(0x80100200 + 4 * i, w)
            c.run(0x80100300)
            self.assertEqual(c.get(0x80100400), want, rival)
        record = self.exe[I.TABLE + I.PINKY_INDEX * 4 - 0x80010000:][:4]
        self.assertEqual(list(record), [36, 232, 35, 21])
        final = (ce_paths.CANDIDATE/'files/SLUS_011.59').read_bytes()
        word = lambda a: struct.unpack_from('<I', final, 0x800 + a - 0x80010000)[0]
        hi, lo = word(0x8003476C), word(0x80034770)                  # lui v0 ; lbu v1, x(v0)
        self.assertEqual(hi >> 16, 0x3C02, 'lui v0 after the bridge call')
        address = ((hi & 0xFFFF) << 16) + ((lo & 0xFFFF) ^ 0x8000) - 0x8000
        self.assertEqual(address & 0xFFFFFFFF, R.linked(0x8005FC7C, final), 'blink must read the linked g_RouteNode')

    def test_debug_cpu_level_page_stays_chained(self):
        _, _, modules = R.load({n: PRELINK/n for n in ('SLUS_011.59', 'BUST2.BIN')})
        base, body = next((b, d) for n, b, d in modules if n == 'CE Options Menus')
        for entry, key in ((0x800A0000, 'PreviousUpdate'), (0x800A0010, 'PreviousDispatch')):
            w = struct.unpack_from('<I', body, entry - base)[0]
            target = 0x80000000 | (w & 0x3FFFFFF) << 2
            self.assertEqual(w >> 26, 2, hex(entry))
            # SOUND OPTION > SOUNDTRACK (tools/options_menus/sound_soundtrack.py, 2026-11-18; it replaced the TWEAKS >
            # SOUNDTRACK pages in the same reservation) leads the update chain ahead of WIDESCREEN; it draws nothing, so
            # the dispatch head goes straight to WIDESCREEN. Its allocation must be its receipt.
            import options_menus.sound_soundtrack as SS
            if SS.MENU_BASE <= target < SS.MENU_LIMIT:
                receipt = json.loads(SS.RECEIPT.read_text())
                built = body[SS.MENU_BASE - base:SS.MENU_LIMIT - base]
                self.assertEqual(built.hex(), receipt['allocation'],
                                 'SOUNDTRACK row bytes differ from decomp/options/sound_soundtrack_import.json')
                self.assertEqual(key, 'PreviousUpdate', 'the SOUNDTRACK row has no dispatch wrapper')
                self.assertEqual(target, int(receipt['symbols']['CE_SoundtrackRowUpdate'], 16))
                target = int(receipt['previous'][key], 16)
            # TWEAKS > WIDESCREEN (tools/widescreen.py menu) wraps ahead of CPU LEVEL. Then the
            # built allocation must be exactly its import receipt, whose predecessors are the
            # CPU LEVEL entries, so CPU LEVEL is still reached on every frame.
            import widescreen as W
            if W.MENU_BASE <= target < W.MENU_LIMIT:
                receipt = json.loads(W.MENU_RECEIPT.read_text())
                built = body[W.MENU_BASE - base:W.MENU_LIMIT - base]
                self.assertEqual(built.hex(), receipt['allocation'],
                                 'WIDESCREEN menu bytes differ from decomp/widescreen/menu_import.json')
                self.assertEqual(target, int(receipt['symbols'][
                    'CE_WidescreenUpdate' if key == 'PreviousUpdate' else 'CE_WidescreenDispatch'], 16))
                target = receipt['previous'][key]
            self.assertTrue(0x800A7800 <= target < 0x800A7AC0,
                            f'{entry:08X} -> {target:08X}: rerun tools/options_menus/debug_page.py after Options imports')
            # The DEBUG page (tools/options_menus/debug_page.py, 2026-11-18, supersedes cpu_level.c's menu) keeps
            # its entries at those addresses; both pieces must be its receipt, chained to Controller Remap.
            import options_menus.debug_page as D
            receipt = json.loads(D.RECEIPT.read_text())
            self.assertEqual(target, D.UPDATE if key == 'PreviousUpdate' else D.DISPATCH)
            self.assertEqual(body[D.ENTRY - base:D.ENTRY_LIMIT - base].hex(), receipt['allocation']['entries'],
                             'DEBUG page entries differ from decomp/options/debug_page_import.json')
            self.assertEqual(body[D.BODY - base:D.BODY_LIMIT - base].hex(), receipt['allocation']['body'],
                             'DEBUG page body differs from decomp/options/debug_page_import.json')

    def camera_run(self, row, entry, extras, setup):
        """One frame of a stage's compiled camera.c with the stage's real path 0."""
        from build_frida_stage import clip_list
        c = self.machine()
        c.blob(0x801DB1B8, kids(self.game[row])[0][12:])
        path0 = clip_list(kids(self.game[row])[-1])[0]
        c.blob(0x80110000, path0)
        c.put(0x80100500, 0x80110000)                         # paths[0]
        c.put(0x800C0200 + 0xA4, 0x80100500)                  # stage object +0xA4
        c.put(0x8008A2C8, 0x800C0200)
        c.put(0x8006EE8C, 1)                                  # frame step
        c.put(0x8005FB5A, 600, 2)                             # first beat (XA ticks)
        setup(c)
        c.run(entry)
        return c

    def stages(self):
        import bag1_stage_presentation as P, pinky_stage, gaso_stage, frida_camera, hamm_stage, native_tables
        _, timing = hamm_stage.chart()
        hamm = frida_camera.build(P.HAMM_CAMERA_BASE, timing)[2]
        rep = pinky_stage.build()[2]
        gas = gaso_stage.build()[2]
        import heat1_stage
        heat = heat1_stage.build()[2]
        return ((49, P.HAMM_CAMERA_C, int(hamm['extras'], 16)),
                (150, int(rep['camera_c']['FridaCamera_Update'], 16), int(rep['camera']['extras'], 16)),
                (native_tables.GASO_ROWS['stage'], int(gas['camera_c']['FridaCamera_Update'], 16),
                 int(gas['camera']['extras'], 16)),
                (native_tables.HEAT1_ROWS['stage'], int(heat['camera_c']['FridaCamera_Update'], 16),
                 int(heat['camera']['extras'], 16)))

    def test_intro_ends_on_the_bag1_home_shot(self):
        # BAG1 80019774: path 0 over 300 ticks, 30-tick blend to eye (0,752,4000) -> (0,752,0), held.
        for row, entry, extras in self.stages():
            def setup(c, ticks=340):
                c.put(XA_CLOCK, 400)
                c.put(extras + 0xF0, ticks)
            c = self.camera_run(row, entry, extras, setup)
            eye = [cpu.signed(c.get(0x8005E538 + 4 * i)) for i in range(3)]
            target = [cpu.signed(c.get(0x8005E4A8 + 4 * i)) for i in range(3)]
            self.assertEqual((eye, target), ([0, 752, 4000], [0, 752, 0]), row)

    def test_song_end_wait_keeps_last_bag1_pose_before_result_event(self):
        # Runtime resets on the final beat advance while phase is still 3,
        # one frame BEFORE phase4. Test both boundaries, not only phase4.
        # 2026-11-27: no song-end freeze any more (BAG1 keeps its director); once BAG2 decides the result (Fever mode
        # set here) BAG1's last pose stays until BAG1's result / Fever handler takes over.
        for row, entry, extras in ((41, 0x801DF000, 0x801DE8DC), *self.stages()):
            for phase,beat in ((3,192),(3,193),(4,193)):
                eye=(-2359,424,-3457);target=(-1110,1087,157)
                def setup(c):
                    c.put(FLOW_STEP,phase);c.put(XA_CLOCK,6790)
                    c.put(0x8005F7C0,beat,2);c.put(0x8005FCA2,192,2)
                    c.put(0x8005E6A4,1,2);c.put(0x8005FBDA,193,2)
                    c.put(0x8005FBB0,1,1)
                    c.put(MATCH_TIMER,100);c.put(extras+0xF8,100)
                    for i in range(3):
                        c.put(extras-0x7D0+4*i,eye[i])
                        c.put(extras-0x850+4*i,target[i])
                        c.put(0x8005E538+4*i,(0,752,4000)[i])
                c=self.camera_run(row,entry,extras,setup)
                self.assertEqual(tuple(cpu.signed(c.get(0x8005E538+4*i)) for i in range(3)),eye,(row,phase,beat))
                self.assertEqual(tuple(cpu.signed(c.get(0x8005E4A8+4*i)) for i in range(3)),target,(row,phase,beat))

    def test_restarted_match_replays_the_intro(self):
        # Pause RETRY, CONTINUE and Practice RETRY restart the match without reloading the stage;
        # Match_ReplayReset zeroes g_MatchTimer. Retried before the first beat, the song clock was
        # below it on both sides of the retry, so the old song-clock test never fired and the retry
        # opened on the home shot (user report 2026-10-30, notes/gaso_port/RETRY_CAMERA.md).
        for row, entry, extras in ((41, 0x801DF000, 0x801DE8DC), *self.stages()):
            for timer, last, restarted in ((9, 433, True), (434, 433, False), (0, 0, False)):
                def setup(c):
                    c.put(XA_CLOCK, 0)
                    c.put(MATCH_TIMER, timer)
                    c.put(extras + 0xF0, 330)                 # intro ticks full: on the home shot
                    c.put(extras + 0xF8, last)
                c = self.camera_run(row, entry, extras, setup)
                eye = [cpu.signed(c.get(0x8005E538 + 4 * i)) for i in range(3)]
                case = (row, timer, last)
                self.assertEqual(c.get(extras + 0xF8), timer, case)
                self.assertEqual(c.get(extras + 0xF0), 1 if restarted else 330, case)
                self.assertEqual(eye == [0, 752, 4000], not restarted, case)

    def test_attacks_stay_with_the_bag1_director(self):
        # BAG1 mode 2 eases to the home two-shot while a side's record has bit 0x08 (attack) or 0x80 (knocked down).
        # 2026-11-27 (BAG1_CAMERA.md item 4): BAG1's per-side records from BAG2's per-side states, not the shared
        # owner byte 8005E525: attack_state +0x2C -> 0x08; last_attacker +0x2F != 0xFF with recover_bars +0x22 > 0 -> 0x80.
        MS = 0x8005FC18
        cases = [(side, kind) for side in (0, 1) for kind in ('idle', 'attack', 'down')]
        for row, entry, extras in self.stages():
            for side, kind in cases:
                def setup(c):
                    c.put(XA_CLOCK, 1000)
                    c.put(extras + 0x90, 0, 2)
                    for s in (0, 1):
                        c.put(MS + 0x32 * s + 0x2F, 0xFF, 1)
                    m = MS + 0x32 * side
                    if kind == 'attack':
                        c.put(m + 0x2C, 1, 1)
                    elif kind == 'down':
                        c.put(m + 0x2F, side ^ 1, 1); c.put(m + 0x22, 2, 2)
                c = self.camera_run(row, entry, extras, setup)
                want = {'idle': 0, 'attack': 8, 'down': 0x80}[kind]
                self.assertEqual(c.get(extras + 0x46 + 0x14 * side, 2), want, (row, side, kind))
                self.assertEqual(c.get(extras + 0x46 + 0x14 * (side ^ 1), 2), 0, (row, side, kind))
                self.assertNotEqual(c.get(extras + 0x90, 2), 0, f'row {row} {side} {kind}: director bypassed')

    def test_director_exit_delay_slots_stay_nop(self):
        # BAG1's event handlers start at 80018CB4 (user requests 2026-11-02: every ported stage uses
        # them). Where the block's range holds other code (Hamm's camera C) a `j` to their new home
        # stands there, and code placed in its delay slot would run on every solo exit and hide the
        # next instruction from the relink (Hamm, 2026-10-29). Elsewhere they start in place.
        import bag1_stage_presentation as P, pinky_stage, gaso_stage, native_tables
        from frida_camera import START
        rep = pinky_stage.build()[2]
        gas = gaso_stage.build()[2]
        import heat1_stage
        heat = heat1_stage.build()[2]
        for row, base in ((41, 0x801DB6D8), (49, P.HAMM_CAMERA_BASE), (150, int(rep['camera_base'], 16)),
                          (native_tables.GASO_ROWS['stage'], int(gas['camera_base'], 16)),
                          (native_tables.HEAT1_ROWS['stage'], int(heat['camera_base'], 16))):
            body = kids(self.game[row])[0][12:]
            for old in (0x80018CB4,):          # 800189C4's slot keeps original BAG1 code
                at = base + old - START - 0x801DB1B8
                jump, slot = struct.unpack_from('<II', body, at)
                if row == 49:
                    self.assertEqual(jump >> 26, 2, (row, hex(old)))
                    self.assertEqual(slot, 0, f'row {row}: delay slot after {base + old - START:08X} is not a nop')
                else:
                    self.assertEqual(jump >> 26, 15, (row, 'the handlers start with BAG1 lui v0'))

    def test_relinked_intro_matches_the_studio_code(self):
        # The intro on the RELINKED code that ships (globals at their linked homes) must give the
        # same poses as the Studio code, mid-path included: a reference the relink missed (Hamm's
        # stage-object pointer, 2026-10-29) decodes a wrong path.
        final_exe = (ce_paths.CANDIDATE/'files/SLUS_011.59').read_bytes()
        final = kids((ce_paths.CANDIDATE/'files/BUST2.BIN').read_bytes())
        from build_frida_stage import clip_list
        def poses(exe, game, row, entry, extras, L):
            c = cpu.CPU()
            c.blob(0x80010000, exe)
            c.blob(0x801DB1B8, kids(game[row])[0][12:])
            c.blob(0x80110000, clip_list(kids(game[row])[-1])[0])
            c.put(0x80100500, 0x80110000)
            c.put(0x800C0200 + 0xA4, 0x80100500)
            c.put(L(0x8008A2C8), 0x800C0200)
            c.put(L(0x8006EE8C), 1)
            c.put(L(0x8005FB5A), 600, 2)
            c.put(L(XA_CLOCK), 400)
            out = []
            for ticks in (0, 75, 150, 299, 315, 340):
                c.put(extras + 0xF0, ticks)
                c.run(entry)
                out.append([cpu.signed(c.get(L(a) + 4 * i)) for a in (0x8005E538, 0x8005E4A8) for i in range(3)])
            return out
        for row, entry, extras in self.stages():
            studio = poses(self.exe, self.game, row, entry, extras, lambda a: a)
            shipped = poses(final_exe[0x800:], final, row, entry, extras, lambda a: R.linked(a, final_exe))
            self.assertEqual(shipped, studio, f'row {row}: relinked camera differs')
            self.assertEqual(studio[-1], [0, 752, 4000, 0, 752, 0], row)

    def test_ported_dancers_use_bag1_soft_clamp(self):
        # BAG1 8003161C: outside radius 480 (actor scale 132) of spawn, anchor -= offset >> 5.
        # Ported dancers rebase at clip changes like BAG1 (8002A7DC native), so a travelling
        # finisher no longer snaps back; natives keep BAG2's hard clamp (2026-10-29).
        from frida_extasm import ExtAssembler
        final_exe = (ce_paths.CANDIDATE/'files/SLUS_011.59').read_bytes()
        self.assertEqual(final_exe[0x800 + 0x8002A7DC - 0x80010000:][:8], bytes.fromhex('d0ffbd272800b0af'),
                         'every dancer must run the native clip-change rebase')
        actor = 0x80100000
        native_origin = [-784]
        def clamp(ident, costume, x, base=132, camera=0x0C005E94):
            c = cpu.CPU()
            c.blob(0x80010000, final_exe[0x800:])
            c.put(0x80013E18, camera)
            stub(c, 0x8002A860, 1)       # BAG2's hard-clamp body (GTE sqrt is not emulated): mark entry
            c.put(actor + 4, ident, 1); c.put(actor + 6, costume, 1)
            c.put(actor + 0x1514, base); c.put(actor + 0x1524, -784); c.put(actor + 0x152C, 0)
            c.put(actor + 0x810, x); c.put(actor + 0x818, 0)
            c.put(actor + 0x14B8, 100); c.put(actor + 0x14C0, 0)
            c.put(0x80100500, native_origin[0]); c.put(0x80100508, 0)   # native origin (ctrl+0x28)
            a = ExtAssembler(0x80100300)
            a.add(f"""li a0, 0x80100500
 li a1, {actor + 0x810}
 li a2, 440
 li a3, {actor + 0x14B8}
 j 0x8002A858
 nop
""")
            c.blob(0x80100300, a.finish())
            c.run(0x80100300)
            self.last_mark = c.get(MARK)
            return cpu.signed(c.get(actor + 0x14B8))
        for ident, costume in ((0, 4), (0, 2), (21, 0)):
            self.assertEqual(clamp(ident, costume, -784 + 1200), 100 - (1200 >> 5), (ident, costume))
        # A BAG2 dancer on a BAG1-framed stage: spawn -784, clamp origin still -520 (2026-11-02).
        native_origin[0] = -520
        self.assertEqual(clamp(2, 0, -784 + 1200, camera=0x0C077880), 100 - (1200 >> 5), 'framed stage: BAG1 limit for natives')
        self.assertFalse(self.last_mark, 'framed stage: not the hard clamp')
        native_origin[0] = -784
        for ident, costume in ((0, 4), (0, 2), (21, 0)):
            self.assertEqual(clamp(ident, costume, -784 + 400), 100, 'inside radius 480: untouched')
            self.assertEqual(clamp(ident, costume, -784 + 400, base=85), 100 - (400 >> 5),
                             'radius scales with base scale (309 at 85)')
            self.assertEqual(self.last_mark, 0, 'ported dancers must not enter the native clamp')
        self.assertEqual(clamp(3, 0, -784 + 1200), 100, 'natives keep the hard clamp')
        self.assertEqual(self.last_mark, 1, 'natives must enter the native clamp body 8002A860')
        native_origin[0] = 0  # an ending script moves its origin independently of spawn
        self.assertEqual(clamp(7, 0, -4000), 100, 'native ending keeps its scripted origin')
        self.assertEqual(self.last_mark, 1, 'ending must use the original hard-clamp body')


if __name__ == '__main__':
    unittest.main()
