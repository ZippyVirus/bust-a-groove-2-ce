"""Static checks of Burger Dog's port (roster id 32, BAG2 Heat template) in the built candidate.

NEW CE port test (2026-11-05), part of the mandatory port gate (check_port_compatibility.py), modelled on
test_heat1_port.py. He is the first registered roster character (docs/PORTING_BAG1.md s7a): his table
rows are the blocks of his record, written into slot 25 (P1) or 26 (P2) when he binds, so these read
his record (tools/roster.py bound_bytes) where Heat (BAG1)'s test reads the executable. Runtime evidence
is separate (notes/bdog_port/HANDOFF.md). BAG2 Heat (id 0) must be untouched.
"""
import struct
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_paths
import added_stages as A
import archive_dir as D
import bdog_assets as H
import build_frida_model as f
import native_tables as N
import port_registry as P
import roster

ME = next(p for p in P.ROSTER if p['name'] == 'Burger Dog')
ID, ROWS = ME['id'], ME['rows']


def at(address):
    return 0x800 + address - 0x80010000


def table(name):
    N.layout()
    return next(t for t in N.TABLES if t.name == name)


def slot_row(archive, name, side, *coords):
    """What his record writes in slot 25 + side's row of a table, coords around the character axis."""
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


class BurgerDogPortTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.prelink = (ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes()
        cls.game = f.kids(cls.prelink)
        cls.archive = (ce_paths.CANDIDATE/'files/BUST2.BIN').read_bytes()
        cls.retail = f.kids(f.BAG2_BIN.read_bytes())
        cls.exe = (ce_paths.CANDIDATE/'files/SLUS_011.59').read_bytes()

    def test_registry(self):
        self.assertEqual((ID, ME['template']), (32, 0))
        self.assertTrue(all(r >= D.RAM_ROWS for r in ROWS.values()), ROWS)
        self.assertNotIn('stage', ROWS)                      # he dances on Hamm's stage
        self.assertEqual(ME['stage'], {'shared': 'Hamm'})
        self.assertEqual(ME['name_label'], list(H.label_record()))
        self.assertEqual(ME['draw_param'], H.draw_param())
        self.assertEqual(ME['vs_name']['text'], 'B-DOG')     # user decision 2026-11-05: BAG1's own string
        port = next(p for p in P.GATED_PORTS if p['name'] == 'Burger Dog')
        self.assertEqual((port['char_id'], port['stage_row'], port['xa_track']),
                         (ID, P.stage_row(P.added_stage('Hamm')), P.added_stage('Hamm')['track']))

    def test_bag2_heat_is_untouched(self):
        """BAG2 Heat (id 0, costumes 0/1) keeps his retail packages and table rows."""
        for row in (129, 20):
            self.assertEqual(self.game[row], self.retail[row], row)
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
        self.assertEqual(struct.unpack('<H', exe_row(self.exe, 'WinnerVoiceId', 0))[0], 0x1007)
        self.assertEqual(struct.unpack('<H', exe_row(self.exe, 'CharAnimBlock', 0, 0))[0], 20)

    def test_model_package_is_his(self):
        a = H.build_assets()
        for key in ('model', 'alt_model'):
            self.assertEqual(f.kids(self.game[ROWS[key]]), [a[key], a['clips'], a['prop']], key)
        self.assertNotEqual(a['model'], a['alt_model'])

    def test_textures_and_sounds_are_his(self):
        """Two BAG1 model TIMs (costume 2 changes the first), BAG2 Heat's third emptied, SFX 0x27xx only."""
        a = H.build_assets()
        for key in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'):
            kids = f.kids(self.game[ROWS[key]])
            bank = kids[-2]
            n = struct.unpack_from('<I', bank, 4)[0]
            ids = []
            for t in struct.unpack_from(f'<{n}I', bank, 8)[2 * (n // 3):]:
                ids += [struct.unpack_from('<H', bank, t + 4 + 8 * i)[0] for i in range(struct.unpack_from('<I', bank, t)[0])]
            self.assertTrue(ids and all(0x2700 <= i < 0x2710 for i in ids), [hex(i) for i in ids])
            tims = model_tims(kids)
            self.assertEqual(len(tims), 3, key)
            first = 'tim_costume2' if key.startswith('alt') else 'tim_main0'
            self.assertEqual(H._tim_pixels(tims[0]).tobytes(), H._tim_pixels(a[first]).tobytes(), key)
            self.assertFalse(H._tim_pixels(tims[2]).any(), key)

    def test_hud_label_in_his_texture(self):
        label = H.hud_label()
        u, v, w = H.label_record()[:3]
        for key in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'):
            pix = H._tim_pixels(model_tims(f.kids(self.game[ROWS[key]]))[1])
            self.assertTrue((pix[v:v + 7, u:u + w] == label).all(), key)

    def test_record_tables(self):
        """Both slots get his values; the rest are BAG2 Heat's (test_port_identity reviews those)."""
        for side in range(2):
            row = lambda name, *c: slot_row(self.archive, name, side, *c)
            self.assertEqual(struct.unpack('<H', row('WinnerVoiceId'))[0], 0x2705)
            self.assertEqual(list(row('HitReactionClip', 0)) + list(row('HitReactionClip', 1)), [202, 1])
            self.assertEqual(row('CharDrawParam'), bytes([H.draw_param()]))
            for c in range(2):
                self.assertEqual(row('NameLabelRecords', c), H.label_record())
            name = struct.unpack('<I', row('VsNames'))[0]
            self.assertEqual(name, N.reserved('RosterNames') + side * 12)
            self.assertEqual(roster.bound_bytes(self.archive, ID, side, name, 6), b'B-DOG\0')
            self.assertEqual(struct.unpack('<H', row('CharAnimBlock', 0))[0], roster.window_row('fever', side))
            for t in ('CharOverlay_Init', 'CharOverlay_Event', 'CharOverlay_Setup', 'CharOverlay_HandlerA',
                      'CharOverlay_HandlerB', 'CharOverlay_HandlerC'):
                self.assertEqual(row(t, side), exe_row(self.exe, t, side, 0), (t, side))
            self.assertEqual(roster.bound_bytes(self.archive, ID, side, N.reserved('PropClass') + roster.SLOT_FIRST
                                                + side - roster.PROP_FIRST, 1), bytes([4 ^ (roster.SLOT_FIRST + side)]))

    def test_floor_offset(self):
        """BAG1 lowers him 80 (BAG1 bind 800309D0..80030A04, id 13): his record writes -52 (byte -13 x 4) into the
        slot's floor-offset byte, and Actor_BindData reads ids 12..26 from that table (tools/roster.py)."""
        self.assertEqual(ME['bag1_draw_offset'], -80)
        for side in range(2):
            got = roster.bound_bytes(self.archive, ID, side, roster.DRAW_OFFSET_TABLE + roster.SLOT_FIRST + side
                                     - roster.DRAW_OFFSET_FIRST, 1)
            self.assertEqual(struct.unpack('b', got)[0] * 4, -52, side)
        t = roster.DRAW_OFFSET_TABLE
        self.assertEqual(struct.unpack_from('<15I', self.exe, at(roster.DRAW_OFFSET_HOOK)),
                         (0x92220004, 0, 0x2442FFF4, 0x2C41000F, 0x1020000A, 0x3C038005,
                          0x3C010000 | (t + 0x8000) >> 16, 0x24210000 | t & 0xFFFF, 0x00220821, 0x80240000, 0,
                          0x00042080, 0xAFA40014, 0, 0x3C038005))
        table = struct.unpack_from('15b', self.exe, at(t))
        self.assertEqual([v * 4 for v in table], [-88, -80, -88, -40, -236, -144] + [0] * 9)

    def test_record_window_rows_are_his_rows(self):
        _, rows = D.read_header(self.archive)
        for side in range(2):
            mine = dict(tex=ROWS[f'tex{side + 1}'], alt_tex=ROWS[f'alt_tex{side + 1}'], model=ROWS['model'],
                        alt_model=ROWS['alt_model'], fever=ROWS['fever'])
            for key, row in mine.items():
                w = roster.window_row(key, side)
                self.assertEqual(roster.bound_bytes(self.archive, ID, side, D.DIR_START + w * 4, 4),
                                 roster.directory_entry(rows, row), (side, key))

    def test_record_stage_is_hamms(self):
        """His record names Hamm's added stage: its row, per-frame call, track and host values (stride 8 in
        Hamm's slot table), so the CPU Burger Dog's campaign node loads Hamm's stage and song."""
        head, _ = roster.parse_record(roster.record_of(self.archive, ID))
        e = P.added_stage('Hamm')
        _, rows = D.read_header(self.archive)
        self.assertEqual(head['stage'], roster.directory_entry(rows, P.stage_row(e)))
        self.assertEqual((head['call'], head['track'], head['has_stage']), (A.entry_call(e), e['track'], 1))
        self.assertEqual((head['values'], head['stride']), (A.linked_symbols(self.exe)['HammSlots'] + 4, 8))
        values = [struct.unpack_from('<I', self.exe, at(head['values'] + i * 8))[0] for i in range(14)]
        self.assertEqual(values[A.CALL_SLOT] & 0xFFFF, head['call'])

    def test_prop_class_hook(self):
        """Ids 19..26 (22..26 until 2026-11-18) take their prop class from PropClass (Hamm 20 the burger as
        id 4's class, Gas-O 2 objects, 19/21/23/24 none, slots by record); lower ids keep id | (costume & 4)."""
        prop = N.reserved('PropClass')
        words = struct.unpack_from('<10I', self.exe, at(roster.PROP_HOOK))
        base = prop - roster.PROP_FIRST
        self.assertEqual(words, (0x93C30004, 0x93C80006, 0x2C690000 | roster.PROP_FIRST, 0x15200004, 0x31080004,
                                 0x3C090000 | (base + 0x8000) >> 16, 0x01234821, 0x91280000 | base & 0xFFFF,
                                 0x0800C443, 0x00681826))
        self.assertEqual(self.exe[at(prop):at(prop) + 8], roster.prop_table())
        self.assertEqual([x ^ i for i, x in enumerate(roster.prop_table(), roster.PROP_FIRST)], [0, 4, 0, 7, 0, 0, 0, 0])

    def test_fever_is_his(self):
        a = H.build_assets()
        clips, _ = f.anim.clip_list(f.kids(self.game[ROWS['fever']])[0])
        self.assertEqual(clips[:3], [a['fever_a'], a['fever_b'], a['fever_a']])

    def test_overlay_routines_are_his(self):
        import bdog_overlay as O
        for key, base in (('tex1', O.P1), ('tex2', O.P2), ('alt_tex1', O.P1), ('alt_tex2', O.P2)):
            dbi = next(c for c in f.kids(self.game[ROWS[key]]) if c[:4] == b'DBI_')
            sys.path.insert(0, str(Path(__file__).resolve().parent / 'combat'))
            import fx_modules as FX           # his trap module (P4 group A) moves Setup's first two words
            body = FX.unmodule_inferred(dbi, base)[12:]
            for off, code in O.compile_side(base).items():
                self.assertEqual(body[off:off + len(code)], code, (key, hex(off)))

    def test_select_family_is_his(self):
        import select_variants as V
        _, doc = V.load_registry()
        families, variants, _ = V.resolve(doc, V.build_facts())
        fam = next(x for x in families if x['object'] == 22)
        mine = variants[fam['first']:fam['first'] + fam['count']]
        self.assertEqual([(v['costume'], v['identity']) for v in mine], [(0, ID), (1, ID)])


if __name__ == '__main__':
    unittest.main()
