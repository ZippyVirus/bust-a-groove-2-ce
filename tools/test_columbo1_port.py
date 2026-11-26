"""Static checks of Columbo (BAG1)'s port ("Columbo (1G)", roster id 40, BAG2 Columbo template) in the built candidate.

NEW CE port test (2026-11-25), part of the mandatory port gate (check_port_compatibility.py), modelled on
test_shorty1_port.py (roster record, 1st Groove variant of a BAG2 character) and test_bdog_port.py (a character on
another port's stage). His table rows are the blocks of his record, written into slot 25 (P1) or 26 (P2) when he
binds. Runtime evidence is separate (notes/columbo1_port/HANDOFF.md). BAG2 Columbo (id 12) must be untouched.
Overlay checks: test_columbo1_overlay.py.
"""
import struct
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_paths
import archive_dir as D
import build_frida_model as f
import columbo1_assets as K
import native_tables as N
import port_registry as P
import roster

ROOT = Path(__file__).resolve().parents[1]
ME = next(p for p in P.ROSTER if p['name'] == 'Columbo (BAG1)')
HOST = next(p for p in P.ROSTER if p['name'] == 'Shorty (BAG1)')
ID, ROWS = ME['id'], ME['rows']


def at(address):
    return 0x800 + address - 0x80010000


def table(name):
    N.layout()
    return next(t for t in N.TABLES if t.name == name)


def slot_row(archive, name, side, *coords):
    t = table(name)
    c = list(coords)
    c.insert(t.char_axis, roster.SLOT_FIRST + side)
    return roster.bound_bytes(archive, ID, side, t.new + sum(a * s for a, s in zip(c, t.strides(t.new_dims))), t.elem)


def exe_row(exe, name, *coords):
    t = table(name)
    o = t.new + sum(a * s for a, s in zip(coords, t.strides(t.new_dims)))
    return exe[at(o):at(o) + t.elem]


def model_tims(kids):
    return [c for c in kids if c[:4] == b'\x10\0\0\0'
            and struct.unpack_from('<4H', c, 12 + struct.unpack_from('<I', c, 8)[0])[0] != 960]


class ColumboBag1RegistryTests(unittest.TestCase):
    """Registry facts (no candidate needed)."""

    def test_registry(self):
        self.assertEqual((ID, ME['template'], ME['overlay']), (40, 12, 'columbo1_overlay'))
        self.assertTrue(all(r >= D.RAM_ROWS for r in ROWS.values()), ROWS)
        self.assertEqual(sorted(ROWS.values()), list(range(640, 647)))
        self.assertNotIn('stage', ROWS, 'no stage row: he dances on Shorty (BAG1)\'s stage')
        self.assertEqual(ME['stage'], {'shared': 'Shorty (BAG1)'})
        self.assertEqual(ME['name_label'], list(K.label_record()))
        self.assertEqual(ME['draw_param'], K.draw_param())
        self.assertEqual(ME['draw_param'], 85 * 34 // 128)
        self.assertEqual(ME['bag1_draw_offset'], -64)
        self.assertEqual(ME['vs_name']['text'], 'COLUMBO')
        self.assertEqual(ME['vs_screen'], 'portrait')
        self.assertEqual(ME['winner_voice'], K.SFX[K.WIN_VOICE])
        self.assertEqual(ME['winner_voice'], 0x0F03)
        self.assertEqual(ME['hit_reaction'], {'0': 202, '1': 1})
        self.assertEqual(ME['prop'], 0, 'no prop: his BAG1 package is [model, clips]')
        self.assertFalse(ME.get('template_branches'), 'BAG2\'s id-12 branches belong to Shorty\'s companion')
        port = next(p for p in P.GATED_PORTS if p['name'] == 'Columbo (BAG1)')
        self.assertEqual((port['char_id'], port['stage_row'], port['xa_track'], port['bag1_id']),
                         (ID, HOST['rows']['stage'], HOST['stage']['track'], 12))
        # User 2026-11-25 ("expand the pool"): the ninth rival-pool entry (pool bit 31, save +0x3A bit 7)
        self.assertEqual(P.POOL_ENTRIES[8], [12, ID])
        import soundtrack_songs as T
        group = T.group_of_default(T.load(), HOST['stage']['track'])
        self.assertIn({'object': 12, 'variant': 'Columbo (BAG1)'}, group['owners'])

    def test_shared_stage_resolves_to_shortys(self):
        """His record names exactly the stage Shorty (BAG1)'s record names (BAG1 80032264: stage 12 -> 5)."""
        mine, hers = roster.stage_entry(ME)['stage'], roster.stage_entry(HOST)['stage']
        for key in ('row', 'call', 'track', 'values', 'stride'):
            self.assertEqual(mine[key], hers[key], key)

    def test_bag1_facts(self):
        exe = (ROOT/'extracted/BAG1_USA/SCUS_942.63').read_bytes()
        w = lambda a, fmt: struct.unpack_from(fmt, exe, at(a))[0]
        self.assertEqual(w(0x800558FC + 12, '<B'), K.BAG1_SCALE)
        self.assertEqual(w(0x80054E3C + 24, '<H'), K.WIN_VOICE)
        self.assertEqual((w(0x80054E78 + 24, '<B'), w(0x80054E79 + 24, '<B')), (202, 1))
        self.assertEqual((w(0x80059B78 + 48, '<H'), w(0x80059B7A + 48, '<H')), K.BAG1_NAME_CALLS)
        # bind 800309D0: lbu v1, 2(s0); li v0, 12; bne v1, v0, ...; ...; j 80030A04; li v0, -64
        self.assertEqual(w(0x800309D8, '<I') & 0xFFFF0000, 0x14620000)
        self.assertEqual(w(0x800309E4, '<I'), 0x2402FFC0)
        files = lambda n: f.kids((ROOT/f'extracted/BAG1_USA/{n}').read_bytes())
        self.assertEqual(files('PLAYER1E/P_PET_A1.DFS')[4:6], files('PLAYER1E/P_SYOWA1.DFS')[4:6],
                         'his costume-1 model TIMs are Shorty\'s sheets')
        self.assertEqual(files('PLAYER2/P_PET_A2.DFS')[0], files('PLAYER2/P_SYOWA2.DFS')[2], 'model = her child 2')


@unittest.skipUnless((ce_paths.CANDIDATE/'prelink/BUST2.BIN').exists(), 'no built candidate')
class ColumboBag1PortTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.prelink = (ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes()
        cls.game = f.kids(cls.prelink)
        cls.archive = (ce_paths.CANDIDATE/'files/BUST2.BIN').read_bytes()
        cls.retail = f.kids(f.BAG2_BIN.read_bytes())
        cls.exe = (ce_paths.CANDIDATE/'files/SLUS_011.59').read_bytes()

    def test_bag2_columbo_is_untouched(self):
        """BAG2 Columbo (id 12, costumes 0/1) keeps his retail packages and table rows. Since the combat rebalance
        merged into candidate (2026-11-26) every BAG2 dancer's code overlay (the DBI_ child) carries CE combat edits
        (rebalanced Mix lists, the effect-module register stub), so that child is left out here, as the other
        1st Groove ports' checks leave it out; every other child is still compared with retail."""
        # 150 (his costume-2 model row) is a twin of 149 and reused by a native port (port_registry.row_table)
        for row in (149, 18):
            self.assertEqual(self.game[row], self.retail[row], row)
        sheet = lambda c: c[:4] == b'\x10\0\0\0' and \
            struct.unpack_from('<4H', c, 12 + struct.unpack_from('<I', c, 8)[0])[0] == 960
        for row in (113, 114, 185, 186):
            mine, retail = f.kids(self.game[row]), f.kids(self.retail[row])
            import stage11_view as V                  # the rider-view offset patches are the only change
            mine = [V.unview(m, r) for m, r in zip(mine, retail)] if len(mine) == len(retail) else mine
            self.assertEqual(len(mine), len(retail), row)
            keep = lambda c: not sheet(c) and c[:4] != b'DBI_'
            self.assertEqual([c for c in mine if keep(c)], [c for c in retail if keep(c)], row)
        self.assertEqual(struct.unpack('<H', exe_row(self.exe, 'CharAnimBlock', 12, 0))[0], 18)

    def test_model_package_is_his(self):
        """Model and clips (no child 2); costume 2 has no geometry of its own (BAG1 A4 == A2)."""
        a = K.build_assets()
        for key in ('model', 'alt_model'):
            self.assertEqual(f.kids(self.game[ROWS[key]]), [a['model'], a['clips']], key)
            self.assertLessEqual(len(self.game[ROWS[key]]), len(self.retail[K.MODEL_BUFFER_ROW]), key)

    def test_textures_and_sounds_are_his(self):
        """His two BAG1 model TIMs (costume 2 changes both), SFX 0x0Fxx only."""
        a = K.build_assets()
        for key in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'):
            kids = f.kids(self.game[ROWS[key]])
            bank = kids[-2]
            n = struct.unpack_from('<I', bank, 4)[0]
            ids = []
            for t in struct.unpack_from(f'<{n}I', bank, 8)[2 * (n // 3):]:
                ids += [struct.unpack_from('<H', bank, t + 4 + 8 * i)[0] for i in range(struct.unpack_from('<I', bank, t)[0])]
            self.assertTrue(ids and all(0x0F00 <= i < 0x2E10 for i in ids), [hex(i) for i in ids])
            tims = model_tims(kids)
            self.assertEqual(len(tims), 2, key)
            u, v, w, h, slot = K.label_record()[:5]
            for k in range(2):
                name = f'tim_costume2_{k}' if key.startswith('alt') else f'tim_main{k}'
                got, want = K._tim_pixels(tims[k]).copy(), K._tim_pixels(a[name]).copy()
                if k == slot:
                    got[v:v + h, u:u + w] = 0; want[v:v + h, u:u + w] = 0
                self.assertEqual(got.tobytes(), want.tobytes(), (key, k))

    def test_hud_label_in_his_texture(self):
        label = K.hud_label()
        u, v, w, h, slot = K.label_record()[:5]
        for key in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'):
            pix = K._tim_pixels(model_tims(f.kids(self.game[ROWS[key]]))[slot])
            self.assertTrue((pix[v:v + h, u:u + w] == label).all(), key)

    def test_record_tables(self):
        for side in range(2):
            row = lambda name, *c: slot_row(self.archive, name, side, *c)
            self.assertEqual(struct.unpack('<H', row('WinnerVoiceId'))[0], 0x0F03)
            self.assertEqual(list(row('HitReactionClip', 0)) + list(row('HitReactionClip', 1)), [202, 1])
            self.assertEqual(row('CharDrawParam'), bytes([K.draw_param()]))
            for c in range(2):
                self.assertEqual(row('NameLabelRecords', c), K.label_record())
            name = struct.unpack('<I', row('VsNames'))[0]
            self.assertEqual(roster.bound_bytes(self.archive, ID, side, name, 8), b'COLUMBO\0')
            self.assertEqual(struct.unpack('<H', row('CharAnimBlock', 0))[0], roster.window_row('fever', side))
            self.assertEqual(roster.bound_bytes(self.archive, ID, side, N.reserved('PropClass') + roster.SLOT_FIRST
                                                + side - roster.PROP_FIRST, 1), bytes([roster.SLOT_FIRST + side]))
            self.assertEqual(roster.bound_bytes(self.archive, ID, side, roster.DRAW_OFFSET_TABLE + roster.SLOT_FIRST
                                                + side - roster.DRAW_OFFSET_FIRST, 1),
                             bytes([roster.draw_offset_value(ME)]))

    def test_record_stage_is_shortys(self):
        """His record names Shorty (BAG1)'s stage row, per-frame call, track and host values."""
        mine, _ = roster.parse_record(roster.record_of(self.archive, ID))
        hers, _ = roster.parse_record(roster.record_of(self.archive, HOST['id']))
        for key in ('stage', 'call', 'track', 'has_stage', 'values', 'stride', 'alt_track', 'alt_bit'):
            self.assertEqual(mine[key], hers[key], key)
        _, rows = D.read_header(self.archive)
        self.assertEqual(mine['stage'], roster.directory_entry(rows, HOST['rows']['stage']))

    def test_fever_is_his(self):
        a = K.build_assets()
        clips, _ = f.anim.clip_list(f.kids(self.game[ROWS['fever']])[0])
        self.assertEqual(clips[:3], [a['fever_a'], a['fever_b'], a['fever_a']])

    def test_overlay_routines_are_his(self):
        import columbo1_overlay as O
        for key, base in (('tex1', O.BASES[0]), ('tex2', O.BASES[1]), ('alt_tex1', O.BASES[0]), ('alt_tex2', O.BASES[1])):
            dbi = next(c for c in f.kids(self.game[ROWS[key]]) if c[:4] == b'DBI_')
            body = dbi[12:]
            for off, code in O.compile_side(base).items():
                self.assertEqual(body[off:off + len(code)], code, (key, hex(off)))

    def test_select_family(self):
        import select_variants as V
        _, doc = V.load_registry()
        families, variants, _ = V.resolve(doc, V.build_facts())
        fam = next(x for x in families if x['object'] == 12)
        mine = variants[fam['first']:fam['first'] + fam['count']]
        self.assertEqual([(v['costume'], v['identity']) for v in mine], [(0, -1), (1, -1), (0, ID), (1, ID)])


if __name__ == '__main__':
    unittest.main()
