"""Static checks of Gas-O's port (native id 22, Bi-O template) in the built candidate (2026-10-29).

Part of the mandatory port gate (check_port_compatibility.py). Runtime evidence is separate
(notes/gaso_port/PORTING_LOG.md); these catch drift between the sources/plans and the candidate.
"""
import struct
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_paths
import added_stages as A
import build_frida_model as f
import gaso_assets as G
import native_tables as N

GASO = N.GASO


def linked_exe():
    return (ce_paths.CANDIDATE/'files/SLUS_011.59').read_bytes()


def at(address):
    return 0x800 + address - 0x80010000


def word(exe, address):
    return struct.unpack_from('<I', exe, at(address))[0]


def table_row(exe, name, *coords):
    N.layout()
    t = next(t for t in N.TABLES if t.name == name)
    o = t.new + sum(c * s for c, s in zip(coords, t.strides(t.new_dims)))
    return exe[at(o):at(o) + t.elem]


class GasoPortTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.game = f.kids((ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes())
        cls.exe = linked_exe()

    def test_rows_and_aliases(self):
        for key, row in N.GASO_ROWS.items():
            self.assertEqual(N.ROW_ALIASES[row], row - 1, key)
        self.assertLessEqual(len(self.game[N.GASO_ROWS['preview']]), 0x800F8CF8 - 0x800C7800)
        for c in range(4):
            for s in range(2):
                self.assertEqual(struct.unpack('<H', table_row(self.exe, 'CharModelRows', c, s, GASO))[0],
                                 N.GASO_ROWS['alt_model' if c == 1 else 'model'])
                self.assertEqual(struct.unpack('<H', table_row(self.exe, 'CharOverlayRows', c, s, GASO))[0],
                                 N.GASO_ROWS[('alt_' if c == 1 else '') + f'tex{s + 1}'])

    def test_model_package_is_his(self):
        """Model, clips and prop are Gas-O's (Bi-O's head prop is gone)."""
        a = G.build_assets()
        retail = f.kids(f.BAG2_BIN.read_bytes())
        for key in ('model', 'alt_model'):
            kids = f.kids(self.game[N.GASO_ROWS[key]])
            self.assertEqual(kids, [a[key], a['clips'], a['prop']], key)
            self.assertNotIn(f.kids(retail[G.MODEL_ROW])[2], kids)

    def test_sounds_are_his(self):
        """His SFX bank holds only 0x24xx ids (no Bi-O 0x19xx), in every texture/code row."""
        for key in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'):
            bank = f.kids(self.game[N.GASO_ROWS[key]])[-2]
            n = struct.unpack_from('<I', bank, 4)[0]
            ids = []
            for table in struct.unpack_from(f'<{n}I', bank, 8)[2 * (n // 3):]:
                ids += [struct.unpack_from('<H', bank, table + 4 + 8 * i)[0]
                        for i in range(struct.unpack_from('<I', bank, table)[0])]
            self.assertTrue(ids and all(0x2400 <= i < 0x2410 for i in ids), [hex(i) for i in ids])

    def test_per_character_tables(self):
        self.assertEqual(struct.unpack('<H', table_row(self.exe, 'WinnerVoiceId', GASO))[0], 0x2404)
        self.assertEqual(struct.unpack('<H', table_row(self.exe, 'CharAnimBlock', GASO, 0))[0], N.GASO_ROWS['fever'])
        self.assertEqual(table_row(self.exe, 'CharDrawParam', GASO), bytes([77]))
        name = struct.unpack('<I', table_row(self.exe, 'VsNames', GASO))[0]
        self.assertEqual(self.exe[at(name):at(name) + 6], b'GAS-O\0')
        for c in range(2):
            self.assertEqual(table_row(self.exe, 'NameLabelRecords', c, GASO), bytes(G.LABEL))

    def test_victim_chokes_in_bag1_pose(self):
        """BAG1's victim of the jar plays attacker-9 state 0x7B = clip 70, a choking pose every
        BAG1 dancer carries (runtime: notes/gaso_port/runtime/bag1_jar/). BAG2 dancers have no
        such clip: state 0x6C plays slot 70 (state table 80052C00), which gaso_attack.c lends
        BAG1's pose clip from his attack until the jar goes. Not 202 (Bi-O's: the victim
        crumpled to the floor) nor 0x6A (the still stance, clip 71: not BAG1's pose). No
        exe-side effect (his own smoke). The overlay test checks the pose bytes against BAG1."""
        self.assertEqual(table_row(self.exe, 'HitReactionClip', GASO, 0), bytes([0x6C]))
        self.assertEqual(table_row(self.exe, 'HitReactionClip', GASO, 1), bytes([0]))
        self.assertEqual(self.exe[at(0x80052BF8 + 0x6C - 100)], 70)
        src = (ce_paths.ROOT/'decomp/gaso/overlay/gaso_attack.c').read_text()
        self.assertIn('#define POSE_CLIP        70', src)
        for call in ('pose_lend(c);', 'pose_watch();', 'pose_return_all();'):
            self.assertIn(call, src)
        self.assertNotIn('victim_hold', src)

    def test_hud_label_lettered_in_his_texture(self):
        label = G.hud_label()
        u, v, w = G.LABEL[:3]
        for key in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'):
            kids = f.kids(self.game[N.GASO_ROWS[key]])
            # model TIMs only: P1 rows also carry the campaign map sheet at VRAM x 960 (moved from
            # (960,200) to (960,176) by campaign_icons.install_assets)
            tims = [c for c in kids if c[:4] == b'\x10\0\0\0'
                    and struct.unpack_from('<4H', c, 12 + struct.unpack_from('<I', c, 8)[0])[0] != 960]
            pix = G._tim_pixels(tims[1])
            self.assertTrue((pix[v:v + 7, u:u + w] == label).all(), key)

    def test_added_stage_entry(self):
        list_bytes = self.exe[at(A.LIST):at(A.LIST_END)]
        entries = [list_bytes[i:i + 12] for i in range(0, len(list_bytes) - 11, 12)]
        mine = [e for e in entries if e[0] == 0x90]
        self.assertEqual(len(mine), 1)
        self.assertEqual(tuple(mine[0][:4]), (0x90, GASO, N.GASO_ROWS['stage'], 25))
        # 2026-11-02 list format: values, u8 stride, pad, u16 call (the low half of his own per-frame
        # jal, stored after the values); a count of A entries, no terminator
        values, stride, _, call = struct.unpack_from('<IBBH', mine[0], 4)
        self.assertEqual((values, stride), (A.GASO_VALUES, 4))
        self.assertEqual(call, struct.unpack_from('<I', A.gaso_values(), 4 * A.CALL_SLOT)[0] & 0xFFFF)
        self.assertEqual(len(entries), (A.LIST_END - A.LIST) // 12)   # 8 entries' room since 2026-11-02
        values = A.gaso_values()
        self.assertEqual(self.exe[at(A.GASO_VALUES):at(A.GASO_VALUES) + len(values)], values)

    def test_route_song_and_remap(self):
        self.assertEqual(struct.unpack_from('<H', self.exe, at(0x80048CB0 + 25 * 2))[0], 153)
        self.assertGreater(153 * 60, 612 + 8204)
        for a in (0x800187B4, 0x800187D0):         # routes 19..23 (Heat (BAG1) 23 since 2026-11-02)
            self.assertEqual(word(self.exe, a), 0x2C21006D, hex(a))   # routes 19..127 since the roster (2026-11-02)

    def test_campaign_record(self):
        import campaign_icons as C
        assets = C.compiled()[4]
        self.assertEqual(self.exe[at(C.GASO_RECORD):at(C.GASO_RECORD) + 4], assets['campaign_gaso_rect'])
        self.assertEqual(C.TABLE + C.GASO_INDEX * 4, C.GASO_RECORD)

    def test_select_wiring(self):
        import gaso_select as S
        row43 = self.game[43]
        get = lambda a, n: row43[a - 0x800A8000:a - 0x800A8000 + n]
        setup = S.compile_setup()
        self.assertEqual(get(S.SETUP, len(setup)), setup)
        # Burger Dog's tail enters the SOUNDTRACK preloader (2026-11-18), which calls this setup.
        import select_soundtrack as ST
        self.assertEqual(get(S.BURGER_TAIL, 4), struct.pack('<I', 0x08000000 | (ST.PRELOAD >> 2) & 0x3FFFFFF))
        preload = ST.compile_preload()
        self.assertEqual(get(ST.PRELOAD, len(preload)), preload)
        self.assertEqual(ST.PRELOAD_BINDINGS['Gaso_SelectSetup'], S.SETUP)
        row = self.game[N.GASO_ROWS['preview']]
        label = S.label_block()
        self.assertEqual(row[S.LABEL_OFFSET:S.LABEL_OFFSET + len(label)], label)
        # Row 212 is the select extras row: preview, Gas-O's label, then the character-select
        # variant package (tools/select_variants.py) at its fixed offset, exactly as built.
        import select_variants as V
        # 2026-11-21: the package's section ext2 (select_variants.EXT_SECTIONS) in the label's tail, zeros around it
        ext2, ext2_end = V.EXT_SECTIONS['.ext2']
        gap = row[S.LABEL_OFFSET + len(label):V.PACKAGE_OFFSET]
        at = ext2 - V.ROW_BASE - S.LABEL_OFFSET - len(label)
        self.assertGreaterEqual(at, 0)
        part = (V.WORK / 'select_variants.ext2.bin').read_bytes()   # written with package.bin by the build
        self.assertEqual(gap, bytes(at) + part + bytes(len(gap) - at - len(part)))
        package = (V.WORK / 'package.bin').read_bytes()
        self.assertEqual(row[V.PACKAGE_OFFSET:V.PACKAGE_OFFSET + len(package)], package)
        # then Heat (BAG1)'s stage preview at HEAT1_PREVIEW (test_heat1_port checks its bytes)
        rest = row[V.PACKAGE_OFFSET + len(package):V.HEAT1_PREVIEW - V.ROW_BASE]
        self.assertEqual(rest, bytes(len(rest)))
        self.assertEqual(struct.unpack_from('<I', row, V.PACKAGE_OFFSET)[0], V.MAGIC)
        self.assertLessEqual(V.ROW_BASE + len(row), V.ROW_LIMIT)
        for gap, first, rows in S.OLD_PARTS:            # the first import's misplaced copy is gone
            # 2026-11-18: the freed 800A8330 copy now holds the SOUNDTRACK preloader (and zeros after it)
            n = 8 + 88 * rows
            # 2026-11-18: the freed 800A8330 copy now holds the SOUNDTRACK preloader (and zeros after it)
            want = (preload + bytes(n))[:n] if gap == ST.PRELOAD else bytes(n)
            self.assertEqual(get(gap, 8 + 88 * rows), want)
        self.assertEqual(get(S.IDENTITY, len(S.identity_code())), S.identity_code())
        # Select Extension package (row 40, a DFS_ image) is loaded at 80098000; its tables are C.
        ext, base = self.game[40], 0x80098000
        prof = ext[0x800A3000 - base + 21 * 12:0x800A3000 - base + 22 * 12]
        self.assertEqual(struct.unpack('<bbhhhhh', prof[:12]), (0, 15, 160, 560, 82, 66, 82))
        for a in S.CLAMPS:
            self.assertEqual(struct.unpack_from('<I', ext, a - base)[0], 0x2D2A0017, hex(a))

    def test_stage_ring_names(self):
        import gaso_studio as St
        row43 = self.game[43]
        get = lambda a, n: row43[a - 0x800A8000:a - 0x800A8000 + n]
        self.assertEqual(struct.unpack_from('<I', get(St.NAMES + 4 * 16, 4))[0], St.GASO_NAME)
        self.assertEqual(get(St.GASO_NAME, 6), b'GAS-O\0')
        self.assertEqual(list(get(St.HOSTS, 17)), list(range(13)) + [0, 0, 0, 0])


if __name__ == '__main__':
    unittest.main()
