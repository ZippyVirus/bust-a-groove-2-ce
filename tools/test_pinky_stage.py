"""Static checks of Pinky's stage, song and stage-ring wiring in the candidate (2026-10-28).

Runtime evidence is separate (notes/pinky_port/PORTING_LOG.md); these catch drift between the
C/plan sources and the built candidate.
"""
import struct
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_paths
import added_stages as A
import native_tables as N
import port_registry


def linked_exe():
    return (ce_paths.CANDIDATE/'files/SLUS_011.59').read_bytes()


def word(exe, address):
    return struct.unpack_from('<I', exe, 0x800 + address - 0x80010000)[0]


class PinkyStageTests(unittest.TestCase):
    def test_loader_installed_and_called(self):
        exe = linked_exe()
        code = A.compile_loader(A.linked_symbols(exe))
        at = 0x800 + A.LOAD - 0x80010000
        self.assertEqual(exe[at:at + len(code['.load'])], code['.load'])
        self.assertEqual(word(exe, A.WRAPPER_CALL), 0x0C000000 | (A.LOAD >> 2) & 0x3FFFFFF)
        values = A.pinky_values()
        at = 0x800 + A.VALUES - 0x80010000
        self.assertEqual(exe[at:at + len(values)], values)
        # the found path's tail (call store, track, archive read) in the rest of the dead padding
        at = 0x800 + A.FINISH - 0x80010000
        self.assertEqual(exe[at:at + len(code['.finish'])], code['.finish'])

    def test_pander_stage_read_takes_the_added_stage_loader(self):
        """NEW 2026-11-19: Scene_LoadStep's stage-6 read (Pander's random row) goes through the same Dance View
        wrapper as every other stage, so an earlier added/roster stage's per-frame jal (80013E18) and track are
        reset by the native path (Frida_StageLoad's host-word restore)."""
        exe = linked_exe()
        jal = lambda a: 0x0C000000 | (a >> 2) & 0x3FFFFFF
        self.assertEqual(word(exe, A.PANDER_READ), jal(A.WRAPPER))
        self.assertEqual(word(exe, 0x800341C0), jal(A.WRAPPER))
        self.assertEqual(word(exe, A.PANDER_READ - 4) >> 16, 0x9444)        # lhu a0, 0(v0): the row, before the call
        self.assertEqual(word(exe, A.PANDER_READ + 4), 0)                    # nop delay slot

    def test_song_route_reads_the_installed_track(self):
        exe = (ce_paths.CANDIDATE/'prelink/SLUS_011.59').read_bytes()
        for address, (old, new) in A.ROUTE_EDITS.items():
            self.assertEqual(word(exe, address), new, hex(address))
        self.assertIn(A.TRACK, N.STRINGS)

    def test_song_duration_outlasts_chart(self):
        exe = linked_exe()
        seconds = struct.unpack_from('<H', exe, 0x800 + 0x80048CB0 + 26 * 2 - 0x80010000)[0]
        self.assertEqual(seconds, 145)
        self.assertGreater(seconds * 60, 600 + 7670)

    def test_stage_row_and_alias(self):
        self.assertEqual(N.PINKY_ROWS['stage'], 150)
        self.assertEqual(N.ROW_ALIASES[150], 149)

    def test_campaign_route_value_reaches_her_stage(self):
        # Rivals pool: select object 20 -> campaign value 21. CE_RemapRouteMarker sends values >= 12
        # through the stage alias table (80052E08), so 21 must give host stage 0, where the loader
        # picks her stage from the CPU's packed byte 0x15 (runtime: notes/pinky_port/PORTING_LOG.md).
        exe = linked_exe()
        self.assertEqual(exe[0x800 + 0x80052E08 + 21 - 0x80010000], 0)
        entries = [exe[0x800 + A.LIST - 0x80010000 + i:][:4] for i in range(0, 36, 12)]
        self.assertIn(N.PINKY, [e[1] for e in entries])

    def test_camera_uses_shared_presentation(self):
        # Framing 132/85, Ready/Go and attack-camera yield come from the shared camera.c wrapper
        # (as Frida's); its pose helper copies BAG1's pose unclamped; the director keeps BAG1's score range (2026-11-27).
        import pinky_stage as P
        from bag1_camera_policy import capped_words   # 2026-11-27: BAG1's score range, no cap
        from test_stage_actor_scale import execute
        import build_frida_model as f
        _, slots, report = P.build()
        cam, c = int(report['camera_base'], 16), report['camera_c']
        update, angle = int(c['FridaCamera_Update'], 16), int(c['FridaCamera_Angle'], 16)
        self.assertEqual(slots[0x80013E18], 0x0C000000 | (update >> 2) & 0x3FFFFFF)
        body = f.kids(f.kids((ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes())[N.PINKY_ROWS['stage']])[0][12:]
        at = lambda a, n=4: body[a - P.BASE:a - P.BASE + n]
        for a, old, new in capped_words('Pinky - Stage', cam):
            self.assertEqual(at(a), old, hex(a))       # BAG1's own word
        old_angle = int(report['camera']['angle'], 16)
        self.assertEqual(struct.unpack('<II', at(old_angle, 8)), (0x08000000 | (angle >> 2) & 0x3FFFFFF, 0))
        # Her intro path has 135 frames: the hold must come from the path header, not Frida's 150.
        import build_frida_stage as bfs
        game = f.kids((ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes())
        self.assertEqual(struct.unpack_from('<H', bfs.clip_list(f.kids(game[N.PINKY_ROWS['stage']])[-1])[0])[0], 135)
        code = at(update, int(c.get('bytes', 0)) or 0x300)
        consts = {w & 0xFFFF for w in struct.unpack(f'<{len(code) // 4}I', code) if w >> 26 in (9, 10, 11)}
        self.assertFalse(consts & {149, 150}, 'intro hold must not be the fixed 150-frame length')
        state = int(report['camera']['state'], 16)
        shadow = lambda old: state + old - 0x800612B0
        for y in (-2548, 0, 127, 128, 900):
            m = {}
            def put(a, v):
                for i, b in enumerate(struct.pack('<I', v & 0xFFFFFFFF)): m[a + i] = b
            get = lambda a: int.from_bytes(bytes(m.get(a + i, 0) for i in range(4)), 'little', signed=True)
            for a, v in ((shadow(0x80061418), -811), (shadow(0x80061418) + 4, y), (shadow(0x80061418) + 8, 2100),
                         (shadow(0x80061398), -700), (shadow(0x80061398) + 4, 700), (shadow(0x80061438), 0)):
                put(a, v)
            calls = []
            execute(at(angle, 0x100), m, angle, calls, angle)
            self.assertEqual([get(0x8005E538 + i * 4) for i in range(3)], [-811, y, 2100])
            self.assertEqual(calls, [0x80017998])

    def test_code_rows_are_relinked(self):
        # Her rows are outside the Studio manifest; an unrelinked stage read the stage object
        # through 8008A2C8 instead of its linked home and took a bus error (2026-10-28).
        import ce_ghidra as g
        import relayout as R
        pre = (ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes()
        fin = (ce_paths.CANDIDATE/'files/BUST2.BIN').read_bytes()
        exe = linked_exe()
        _, _, modules = R.load({n: ce_paths.CANDIDATE/'prelink'/n for n in ('SLUS_011.59', 'BUST2.BIN')})
        relinked = {m for m, _, _ in modules}
        for name, base, key, child in N.CODE_ROWS:
            self.assertIn(name, relinked, f'{name}: not part of the relinked program')
            loc = dict(kind='overlay', path=[N.row_of(key), child])
            (a, n), (b, _) = g.span(pre, loc), g.span(fin, loc)
            old, new = pre[a:a + n], fin[b:b + n]
            keep = N.linked_ranges(name, base)
            for lo, hi in keep:
                self.assertEqual(new[lo:hi], old[lo:hi], f'{name}: compiled C must keep its linked bytes')
            changed = [i for i in range(0, n, 4) if old[i:i + 4] != new[i:i + 4]]
            # Gas-O's, Heat (BAG1)'s and Strike (BAG1)'s overlays keep almost no template code (their install()
            # zeroes the template's dead code; their C is linked as built), so few or no words move:
            # membership above is the check for them. Template-code rows must show the relink's work.
            if not (port_registry.overlay_module(name) != 'pinky_overlay' and not name.endswith('Stage')):
                self.assertGreater(len(changed), 50, f'{name}: not relinked')
        b, _ = g.span(fin, dict(kind='overlay', path=[N.PINKY_ROWS['stage'], 0]))
        hi, lo = (struct.unpack_from('<I', fin, b + at - 0x801DB1B8)[0] for at in (0x801E29B4, 0x801E29B8))
        self.assertEqual(((hi & 0xFFFF) << 16) + (lo & 0xFFFF) - ((lo & 0x8000) << 1), R.linked(0x8008A2C8, exe))


if __name__ == '__main__':
    unittest.main()
