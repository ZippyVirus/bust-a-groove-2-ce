"""Static checks of Heat (BAG1)'s port (native id 23, BAG2 Heat template) in the built candidate.

NEW CE port test (2026-11-02), part of the mandatory port gate (check_port_compatibility.py), modelled
on test_gaso_port.py. Runtime evidence is separate (notes/heat1_port/PORTING_LOG.md); these catch drift
between the sources/plans and the candidate. BAG2 Heat (id 0) must be untouched: his rows and table rows
are checked against retail.
"""
import struct
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_paths
import added_stages as A
import build_frida_model as f
import heat1_assets as H
import native_tables as N

HEAT1 = N.HEAT1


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


class Heat1PortTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.game = f.kids((ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes())
        cls.retail = f.kids(f.BAG2_BIN.read_bytes())
        cls.exe = linked_exe()

    def test_rows_and_aliases(self):
        for key, row in N.HEAT1_ROWS.items():
            self.assertEqual(N.ROW_ALIASES[row], row - 1, key)
            self.assertEqual(self.retail[row], self.retail[row - 1], key)
        for c in range(4):
            for s in range(2):
                self.assertEqual(struct.unpack('<H', table_row(self.exe, 'CharModelRows', c, s, HEAT1))[0],
                                 N.HEAT1_ROWS['alt_model' if c == 1 else 'model'])
                self.assertEqual(struct.unpack('<H', table_row(self.exe, 'CharOverlayRows', c, s, HEAT1))[0],
                                 N.HEAT1_ROWS[('alt_' if c == 1 else '') + f'tex{s + 1}'])

    def test_bag2_heat_is_untouched(self):
        """BAG2 Heat (id 0, costumes 0/1) keeps his retail packages and table rows."""
        for row in (129, 20):                          # 130 is Hamm's (a P2 copy of 129, aliased)
            self.assertEqual(self.game[row], self.retail[row], row)
        # texture/code rows: every child except the shared campaign-map sheet (VRAM x 960) that CE
        # rewrites in every P1 row (campaign_icons.install_assets)
        sheet = lambda c: c[:4] == b'\x10\0\0\0' and \
            struct.unpack_from('<4H', c, 12 + struct.unpack_from('<I', c, 8)[0])[0] == 960
        for k, row in enumerate((93, 94, 165, 166)):
            mine, retail = f.kids(self.game[row]), f.kids(self.retail[row])
            import stage11_view as V                  # the rider-view offset patches are the only change
            import mix_review as R                    # and the reviewed Mix rebalance (tools/mix_review.py)
            sys.path.insert(0, str(Path(__file__).resolve().parent / 'combat'))
            import fx_modules as FX                   # and his effect module (Phase D, tools/combat/fx_modules.py)
            base = (0x801CC510, 0x801D3B64)[k % 2]
            mine = [V.unview(R.unlist(FX.unmodule(m, r, base), r, 0, base) if m[:4] == b'DBI_' else m, r)
                    for m, r in zip(mine, retail)] if len(mine) == len(retail) else mine
            self.assertEqual([c for c in mine if not sheet(c)], [c for c in retail if not sheet(c)], row)
        for c in range(2):
            for s in range(2):
                self.assertNotIn(struct.unpack('<H', table_row(self.exe, 'CharModelRows', c, s, 0))[0],
                                 N.HEAT1_ROWS.values())
                self.assertNotIn(struct.unpack('<H', table_row(self.exe, 'CharOverlayRows', c, s, 0))[0],
                                 N.HEAT1_ROWS.values())
        self.assertEqual(struct.unpack('<H', table_row(self.exe, 'WinnerVoiceId', 0))[0], 0x1007)
        self.assertEqual(struct.unpack('<H', table_row(self.exe, 'CharAnimBlock', 0, 0))[0], 20)

    def test_model_package_is_his(self):
        a = H.build_assets()
        for key in ('model', 'alt_model'):
            self.assertEqual(f.kids(self.game[N.HEAT1_ROWS[key]]), [a[key], a['clips']], key)
        self.assertNotEqual(a['model'], a['alt_model'])

    def test_textures_and_sounds_are_his(self):
        """Three BAG1 model TIMs (costume 2 changes the first), SFX ids 0x25xx only, BAG1 name calls."""
        a = H.build_assets()
        for key in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'):
            kids = f.kids(self.game[N.HEAT1_ROWS[key]])
            bank = kids[-2]
            n = struct.unpack_from('<I', bank, 4)[0]
            ids = []
            for table in struct.unpack_from(f'<{n}I', bank, 8)[2 * (n // 3):]:
                ids += [struct.unpack_from('<H', bank, table + 4 + 8 * i)[0]
                        for i in range(struct.unpack_from('<I', bank, table)[0])]
            self.assertTrue(ids and all(0x2500 <= i < 0x2510 for i in ids), [hex(i) for i in ids])
            tims = [c for c in kids if c[:4] == b'\x10\0\0\0'
                    and struct.unpack_from('<4H', c, 12 + struct.unpack_from('<I', c, 8)[0])[0] != 960]
            self.assertEqual(len(tims), 3, key)
            first = 'tim_costume2' if key.startswith('alt') else 'tim_main0'
            self.assertEqual(H._tim_pixels(tims[0]).tobytes(), H._tim_pixels(a[first]).tobytes(), key)
            self.assertEqual(H._tim_pixels(tims[2]).tobytes(), H._tim_pixels(a['tim_main2']).tobytes(), key)

    def test_hud_label_in_his_texture(self):
        label = H.hud_label()
        u, v, w = H.label_record()[:3]
        for key in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'):
            kids = f.kids(self.game[N.HEAT1_ROWS[key]])
            tims = [c for c in kids if c[:4] == b'\x10\0\0\0'
                    and struct.unpack_from('<4H', c, 12 + struct.unpack_from('<I', c, 8)[0])[0] != 960]
            pix = H._tim_pixels(tims[1])
            self.assertTrue((pix[v:v + 7, u:u + w] == label).all(), key)

    def test_per_character_tables(self):
        self.assertEqual(struct.unpack('<H', table_row(self.exe, 'WinnerVoiceId', HEAT1))[0], 0x2504)
        self.assertEqual(struct.unpack('<H', table_row(self.exe, 'CharAnimBlock', HEAT1, 0))[0], N.HEAT1_ROWS['fever'])
        self.assertEqual(table_row(self.exe, 'CharDrawParam', HEAT1), bytes([85]))     # BAG1 128/128 x Heat 85
        name = struct.unpack('<I', table_row(self.exe, 'VsNames', HEAT1))[0]
        self.assertEqual(self.exe[at(name):at(name) + 5], b'HEAT\0')
        for c in range(2):
            self.assertEqual(table_row(self.exe, 'NameLabelRecords', c, HEAT1), H.label_record())
        for t in ('CharOverlay_Init', 'CharOverlay_Event', 'CharOverlay_Setup', 'CharOverlay_HandlerA',
                  'CharOverlay_HandlerB', 'CharOverlay_HandlerC'):
            for s in range(2):
                self.assertEqual(table_row(self.exe, t, s, HEAT1), table_row(self.exe, t, s, 0), (t, s))

    def test_fever_is_his(self):
        a = H.build_assets()
        clips, _ = f.anim.clip_list(f.kids(self.game[N.HEAT1_ROWS['fever']])[0])
        self.assertEqual(clips[:3], [a['fever_a'], a['fever_b'], a['fever_a']])

    def test_added_stage_entry_and_song(self):
        list_bytes = self.exe[at(A.LIST):at(A.LIST_END)]
        entries = [list_bytes[i:i + 12] for i in range(0, len(list_bytes), 12)]
        mine = [e for e in entries if e[0] == 0x91]
        self.assertEqual(len(mine), 1)
        self.assertEqual(tuple(mine[0][:4]), (0x91, HEAT1, N.HEAT1_ROWS['stage'], A.HEAT1_TRACK))
        values, stride, _, call = struct.unpack_from('<IBBH', mine[0], 4)
        self.assertEqual((values, stride), (A.GASO_VALUES, 4))
        self.assertEqual(call, A.heat1_call())
        self.assertEqual(struct.unpack_from('<H', self.exe, at(0x80048CB0 + A.HEAT1_TRACK * 2))[0], 139)
        self.assertGreater(139 * 60, 816 + 6565)
        for a in (0x800187B4, 0x800187D0):
            self.assertEqual(word(self.exe, a), 0x2C21006D, hex(a))   # routes 19..127 since the roster (2026-11-02)

    def test_stage_ring_and_names(self):
        import heat1_studio as S
        row43 = self.game[43]
        get = lambda a, n: row43[a - 0x800A8000:a - 0x800A8000 + n]
        names = struct.unpack('<18I', get(S.NAMES, 72))
        self.assertEqual(names[17], names[0])
        self.assertEqual(list(get(S.HOSTS, 18)), list(range(13)) + [0] * 5)    # Strike (BAG1)'s 18 follows

    def test_stage_preview_follows_the_variant_package(self):
        import build_heat1
        import select_variants as V
        row = self.game[N.GASO_ROWS['preview']]
        off = V.HEAT1_PREVIEW - V.ROW_BASE
        tim = build_heat1.preview_tim()
        self.assertEqual(row[off:off + len(tim)], tim)
        self.assertLessEqual(V.ROW_BASE + len(row), V.ROW_LIMIT)


if __name__ == '__main__':
    unittest.main()
