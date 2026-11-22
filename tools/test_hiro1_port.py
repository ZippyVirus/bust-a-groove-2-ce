"""Static checks of Hiro (BAG1)'s port ("Hiro (1G)", roster id 35, BAG2 Hiro template) in the built candidate.

NEW CE port test (2026-11-13), part of the mandatory port gate (check_port_compatibility.py), modelled on
test_shorty1_port.py (roster record, own stage). His table rows are the blocks of his record, written into slot 25
(P1) or 26 (P2) when he binds. Runtime evidence is separate (notes/hiro1_port/HANDOFF.md). BAG2 Hiro (id 8) keeps
his packages as tools/hiro_jp.py leaves them (JPN cigarette restore). Stage checks: test_hiro1_stage.py; overlay
checks: test_hiro1_overlay.py.
"""
import struct
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_paths
import archive_dir as D
import build_frida_model as f
import hiro1_assets as K
import native_tables as N
import port_registry as P
import roster

ROOT = Path(__file__).resolve().parents[1]
ME = next(p for p in P.ROSTER if p['name'] == 'Hiro (BAG1)')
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


def songs():
    import build_hiro1 as B
    return B


class HiroBag1PortTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.prelink = (ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes()
        cls.game = f.kids(cls.prelink)
        cls.archive = (ce_paths.CANDIDATE/'files/BUST2.BIN').read_bytes()
        cls.retail = f.kids(f.BAG2_BIN.read_bytes())
        cls.exe = (ce_paths.CANDIDATE/'files/SLUS_011.59').read_bytes()

    def test_registry(self):
        B = songs()
        self.assertEqual((ID, ME['template'], ME['overlay']), (35, 8, 'hiro1_overlay'))
        self.assertTrue(all(r >= D.RAM_ROWS for r in ROWS.values()), ROWS)
        self.assertEqual(sorted(ROWS.values()), list(range(600, 608)))
        self.assertEqual(ME['stage'], dict(id=22, track=B.TRACK, module='hiro1_stage', name_from=8))
        self.assertEqual(ME['name_label'], list(K.label_record()))
        self.assertEqual(ME['draw_param'], K.draw_param())
        self.assertEqual(ME['vs_name']['text'], 'HIRO')
        self.assertEqual(ME['winner_voice'], K.SFX[K.WIN_VOICE])
        self.assertEqual(ME['winner_voice'], 0x2A05)
        self.assertEqual(ME['hit_reaction'], {'0': 201, '1': 2})
        self.assertNotIn('prop', ME, 'BAG1 Hiro\'s model package has no child 2')
        port = next(p for p in P.GATED_PORTS if p['name'] == 'Hiro (BAG1)')
        self.assertEqual((port['char_id'], port['stage_row'], port['xa_track'], port['bag1_id']),
                         (ID, ROWS['stage'], B.TRACK, 8))
        ring = P.STAGE_RING
        self.assertEqual(ring[ring.index(8) + 1], 22, 'his stage follows BAG2 Hiro\'s in the ring')
        self.assertIn([8, ID], P.POOL_ENTRIES)

    def test_bag2_hiro_is_untouched(self):
        """BAG2 Hiro (id 8, costumes 0/1) keeps his packages as tools/hiro_jp.py restores them (JPN meshes and
        textures, cigarette smoke calls) and his Fever row; nothing of the port lands in them."""
        import hiro_jp
        self.assertEqual(self.game[21], self.retail[21])
        for row, child, base in hiro_jp.OVERLAYS:
            import stage11_view as V              # the rider-view offset patches are kept under the smoke code
            want = hiro_jp.smoke_overlay(f.kids(self.retail[row])[child], base)
            import mix_review as R                # and the reviewed Mix rebalance (tools/mix_review.py)
            sys.path.insert(0, str(Path(__file__).resolve().parent / 'combat'))
            import fx_modules as FX               # and his effect module after the smoke code (Phase D)
            mine = FX.unmodule(f.kids(self.game[row])[child], want, base)
            self.assertEqual(V.unview(R.unlist(mine, want, 8, base), want), want, row)
        for row in (95, 96, 167, 168):
            mine, retail = f.kids(self.game[row]), f.kids(self.retail[row])
            self.assertEqual(len(mine), len(retail), row)
            self.assertEqual([c for c in mine if c[:4] == b'SEDT'], [c for c in retail if c[:4] == b'SEDT'], row)
        self.assertEqual(struct.unpack('<H', exe_row(self.exe, 'CharAnimBlock', 8, 0))[0], 21)

    def test_model_package_is_his(self):
        """Model and clips (BAG1's package has no prop); costume 2 has its own geometry."""
        a = K.build_assets()
        for key in ('model', 'alt_model'):
            self.assertEqual(f.kids(self.game[ROWS[key]]), [a[key], a['clips']], key)
            self.assertLessEqual(len(self.game[ROWS[key]]), len(self.retail[K.MODEL_BUFFER_ROW]), key)
        self.assertNotEqual(a['model'], a['alt_model'])

    def test_textures_and_sounds_are_his(self):
        """His three BAG1 JPN model TIMs (costume 2 changes the first and third), SFX 0x2Axx only."""
        a = K.build_assets()
        for key in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'):
            kids = f.kids(self.game[ROWS[key]])
            bank = kids[-2]
            n = struct.unpack_from('<I', bank, 4)[0]
            ids = []
            for t in struct.unpack_from(f'<{n}I', bank, 8)[2 * (n // 3):]:
                ids += [struct.unpack_from('<H', bank, t + 4 + 8 * i)[0] for i in range(struct.unpack_from('<I', bank, t)[0])]
            self.assertTrue(ids and all(0x2A00 <= i < 0x2A10 for i in ids), [hex(i) for i in ids])
            tims = model_tims(kids)
            self.assertEqual(len(tims), 3, key)
            u, v, w, h, slot = K.label_record()[:5]
            for k in range(3):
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
            self.assertEqual(struct.unpack('<H', row('WinnerVoiceId'))[0], 0x2A05)
            self.assertEqual(list(row('HitReactionClip', 0)) + list(row('HitReactionClip', 1)), [201, 2])
            self.assertEqual(row('CharDrawParam'), bytes([K.draw_param()]))
            for c in range(2):
                self.assertEqual(row('NameLabelRecords', c), K.label_record())
            name = struct.unpack('<I', row('VsNames'))[0]
            self.assertEqual(roster.bound_bytes(self.archive, ID, side, name, 5), b'HIRO\0')
            self.assertEqual(struct.unpack('<H', row('CharAnimBlock', 0))[0], roster.window_row('fever', side))
            # no prop class: his model package has no child 2
            self.assertEqual(roster.bound_bytes(self.archive, ID, side, N.reserved('PropClass') + roster.SLOT_FIRST
                                                + side - roster.PROP_FIRST, 1), bytes([roster.SLOT_FIRST + side]))

    def test_record_stage_and_songs(self):
        """His record names his own stage row, its per-frame call and the USA track; no alternate song."""
        B = songs()
        head, _ = roster.parse_record(roster.record_of(self.archive, ID))
        _, rows = D.read_header(self.archive)
        self.assertEqual(head['stage'], roster.directory_entry(rows, ROWS['stage']))
        self.assertEqual((head['track'], head['has_stage'], head['alt_bit']), (B.TRACK, 1, 0))
        self.assertEqual(head['values'], N.reserved('GasoValues'))

    def test_stage_package(self):
        import hiro1_stage as S
        package = S.build()[0]
        self.assertEqual(self.game[ROWS['stage']], package)

    def test_fever_is_his(self):
        a = K.build_assets()
        clips, _ = f.anim.clip_list(f.kids(self.game[ROWS['fever']])[0])
        self.assertEqual(clips[:4], [a['fever_a'], a['fever_b'], a['fever_a'], a['fever_b']])

    def test_overlay_routines_are_his(self):
        import hiro1_overlay as O
        for key, base in (('tex1', O.P1), ('tex2', O.P2), ('alt_tex1', O.P1), ('alt_tex2', O.P2)):
            dbi = next(c for c in f.kids(self.game[ROWS[key]]) if c[:4] == b'DBI_')
            sys.path.insert(0, str(Path(__file__).resolve().parent / 'combat'))
            import fx_modules as FX           # the 1G effect module (amendment s9) moves Setup's first two words
            body = FX.unmodule_inferred(dbi, base)[12:]
            for off, code in O.compile_side(base).items():
                self.assertEqual(body[off:off + len(code)], code, (key, hex(off)))

    def test_select_family_and_stage(self):
        import select_variants as V
        _, doc = V.load_registry()
        families, variants, _ = V.resolve(doc, V.build_facts())
        fam = next(x for x in families if x['object'] == 8)
        mine = variants[fam['first']:fam['first'] + fam['count']]
        self.assertEqual([(v['costume'], v['identity']) for v in mine], [(0, -1), (1, -1), (0, ID), (1, ID)])
        row = self.game[212]
        tim = songs().preview_tim()
        off = V.HIRO1_PREVIEW - V.ROW_BASE
        self.assertEqual(row[off:off + len(tim)], tim)


if __name__ == '__main__':
    unittest.main()
