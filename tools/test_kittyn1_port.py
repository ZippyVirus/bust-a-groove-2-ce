"""Static checks of Kitty-N (BAG1)'s port ("Kitty-N (1G)", roster id 36, BAG2 Kitty-N template) in the built candidate.

NEW CE port test (2026-11-13), part of the mandatory port gate (check_port_compatibility.py), modelled on
test_hiro1_port.py (roster record, own stage) and test_shorty1_port.py (two songs). Her table rows are the blocks of
her record, written into slot 25 (P1) or 26 (P2) when she binds. Runtime evidence is separate
(notes/kittyn1_port/HANDOFF.md). Stage checks: test_kittyn1_stage.py; overlay checks: test_kittyn1_overlay.py.
"""
import struct
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_paths
import archive_dir as D
import build_frida_model as f
import kittyn1_assets as K
import native_tables as N
import port_registry as P
import roster

ROOT = Path(__file__).resolve().parents[1]
ME = next(p for p in P.ROSTER if p['name'] == 'Kitty-N (BAG1)')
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
    import build_kittyn1 as B
    return B


class KittyNBag1PortTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.prelink = (ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes()
        cls.game = f.kids(cls.prelink)
        cls.archive = (ce_paths.CANDIDATE/'files/BUST2.BIN').read_bytes()
        cls.retail = f.kids(f.BAG2_BIN.read_bytes())
        cls.exe = (ce_paths.CANDIDATE/'files/SLUS_011.59').read_bytes()

    def test_registry(self):
        B = songs()
        self.assertEqual((ID, ME['template'], ME['overlay']), (36, 7, 'kittyn1_overlay'))
        self.assertTrue(all(r >= D.RAM_ROWS for r in ROWS.values()), ROWS)
        self.assertEqual(sorted(ROWS.values()), list(range(608, 616)))
        self.assertEqual(ME['stage'], dict(id=23, track=B.TRACK, module='kittyn1_stage', name_from=7))
        self.assertEqual(ME['name_label'], list(K.label_record()))
        self.assertEqual(ME['draw_param'], K.draw_param())
        self.assertEqual(ME['vs_name']['text'], 'KITTY-N')
        self.assertEqual(ME['winner_voice'], K.SFX[K.WIN_VOICE])
        self.assertEqual(ME['winner_voice'], 0x2B05)
        self.assertEqual(ME['hit_reaction'], {'0': 201, '1': 2})
        self.assertEqual(ME['prop'], 1, "BAG1 Kitty-N's model package child 2 is one object")
        port = next(p for p in P.GATED_PORTS if p['name'] == 'Kitty-N (BAG1)')
        self.assertEqual((port['char_id'], port['stage_row'], port['xa_track'], port['bag1_id']),
                         (ID, ROWS['stage'], B.TRACK, 7))
        ring = P.STAGE_RING
        self.assertEqual(ring[ring.index(7) + 1], 23, "her stage follows BAG2 Kitty-N's in the ring")
        self.assertIn([7, ID], P.POOL_ENTRIES)
        # both songs are one group of the song registry (Options > SOUND OPTION > SOUNDTRACK, 2026-11-18; was a
        # TWEAKS > SOUNDTRACK bit of save +0x3B): the default first, then the JP version
        import soundtrack_songs as T
        group = T.group_of_default(T.load(), B.TRACK)
        self.assertEqual([e['track'] for e in group['entries']], [B.TRACK, B.ALT_TRACK])

    def test_bag2_kitty_is_untouched(self):
        """BAG2 Kitty-N (id 7, costumes 0/1) keeps her packages' sounds and her Fever row."""
        self.assertEqual(self.game[K.FEVER_ROW], self.retail[K.FEVER_ROW])
        for row in K.TEX_ROWS + K.ALT_TEX_ROWS:
            mine, retail = f.kids(self.game[row]), f.kids(self.retail[row])
            self.assertEqual(len(mine), len(retail), row)
            self.assertEqual([c for c in mine if c[:4] == b'SEDT'], [c for c in retail if c[:4] == b'SEDT'], row)
        self.assertEqual(struct.unpack('<H', exe_row(self.exe, 'CharAnimBlock', 7, 0))[0], K.FEVER_ROW)

    def test_model_package_is_hers(self):
        """Model, clips and her prop; costume 2 has its own geometry."""
        a = K.build_assets()
        for key in ('model', 'alt_model'):
            self.assertEqual(f.kids(self.game[ROWS[key]]), [a[key], a['clips'], a['prop']], key)
            self.assertLessEqual(len(self.game[ROWS[key]]), len(self.retail[K.MODEL_BUFFER_ROW]), key)
        self.assertNotEqual(a['model'], a['alt_model'])

    def test_textures_and_sounds_are_hers(self):
        """Her two BAG1 USA model TIMs (costume 2 changes both), SFX 0x2Bxx only."""
        a = K.build_assets()
        for key in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'):
            kids = f.kids(self.game[ROWS[key]])
            bank = kids[-2]
            n = struct.unpack_from('<I', bank, 4)[0]
            ids = []
            for t in struct.unpack_from(f'<{n}I', bank, 8)[2 * (n // 3):]:
                ids += [struct.unpack_from('<H', bank, t + 4 + 8 * i)[0] for i in range(struct.unpack_from('<I', bank, t)[0])]
            self.assertTrue(ids and all(0x2B00 <= i < 0x2B10 for i in ids), [hex(i) for i in ids])
            tims = model_tims(kids)
            self.assertEqual(len(tims), 2, key)
            u, v, w, h, slot = K.label_record()[:5]
            for k in range(2):
                name = f'tim_costume2_{k}' if key.startswith('alt') else f'tim_main{k}'
                got, want = K._tim_pixels(tims[k]).copy(), K._tim_pixels(a[name]).copy()
                if k == slot:
                    got[v:v + h, u:u + w] = 0; want[v:v + h, u:u + w] = 0
                self.assertEqual(got.tobytes(), want.tobytes(), (key, k))

    def test_hud_label_in_her_texture(self):
        label = K.hud_label()
        u, v, w, h, slot = K.label_record()[:5]
        for key in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'):
            pix = K._tim_pixels(model_tims(f.kids(self.game[ROWS[key]]))[slot])
            self.assertTrue((pix[v:v + h, u:u + w] == label).all(), key)

    def test_record_tables(self):
        for side in range(2):
            row = lambda name, *c: slot_row(self.archive, name, side, *c)
            self.assertEqual(struct.unpack('<H', row('WinnerVoiceId'))[0], 0x2B05)
            self.assertEqual(list(row('HitReactionClip', 0)) + list(row('HitReactionClip', 1)), [201, 2])
            self.assertEqual(row('CharDrawParam'), bytes([K.draw_param()]))
            for c in range(2):
                self.assertEqual(row('NameLabelRecords', c), K.label_record())
            name = struct.unpack('<I', row('VsNames'))[0]
            self.assertEqual(roster.bound_bytes(self.archive, ID, side, name, 8), b'KITTY-N\0')
            self.assertEqual(struct.unpack('<H', row('CharAnimBlock', 0))[0], roster.window_row('fever', side))
            # one-object prop class
            self.assertEqual(roster.bound_bytes(self.archive, ID, side, N.reserved('PropClass') + roster.SLOT_FIRST
                                                + side - roster.PROP_FIRST, 1),
                             bytes([roster.PROP_CLASS[1] ^ (roster.SLOT_FIRST + side)]))

    def test_record_stage_and_songs(self):
        """Her record names her own stage row, its per-frame call, the USA track and the JP alternate."""
        B = songs()
        head, _ = roster.parse_record(roster.record_of(self.archive, ID))
        _, rows = D.read_header(self.archive)
        self.assertEqual(head['stage'], roster.directory_entry(rows, ROWS['stage']))
        self.assertEqual((head['track'], head['has_stage'], head['alt_track'], head['alt_bit']),
                         (B.TRACK, 1, 0, 0))                      # alt fields retired 2026-11-18 (Song_Pick)
        self.assertEqual(head['values'], N.reserved('GasoValues'))

    def test_song_entries(self):
        """Durations outlast each region's own chart; levels as measured (kittyn1_studio)."""
        import kittyn1_studio as St
        for track, (_, sectors, _, dur, _, level, end) in St.SONG_TRACKS.items():
            self.assertEqual(struct.unpack_from('<H', self.exe, at(St.DURATION(track)))[0], dur, track)
            self.assertGreater(dur * 60, end, track)
            self.assertEqual(self.exe[at(St.LEVEL(track))], level, track)

    def test_two_charts(self):
        """The regions' charts differ only in first beat and length."""
        B = songs()
        usa, jp = B.song_chart('USA'), B.song_chart('JP')
        self.assertEqual((usa[1][:3], jp[1][:3]), ((870, 7397, 272), (1065, 7393, 272)))
        self.assertEqual(usa[1][3], jp[1][3])

    def test_shipped_stage_reads_the_track(self):
        """After the relink the stage init still reads g_AddedStageTrack 80052684 and writes the chart slot 8004F280
        (the relink once moved the read to BaseCharacter's new home)."""
        import kittyn1_stage as S
        _, rows = D.read_header(self.archive)
        at, size = rows[ROWS['stage']]
        body = f.kids(self.archive[at:at + size])[0][12:]
        word = lambda a: struct.unpack_from('<I', body, a - S.BASE)[0]
        self.assertEqual(word(S.TRACK_READ), 0x912A2684)
        self.assertEqual(word(S.TRACK_READ - 4), 0x3C098005)

    def test_stage_package(self):
        import kittyn1_stage as S
        package = S.build()[0]
        self.assertEqual(self.game[ROWS['stage']], package)

    def test_fever_is_hers(self):
        a = K.build_assets()
        clips, _ = f.anim.clip_list(f.kids(self.game[ROWS['fever']])[0])
        self.assertEqual(clips[:5], [a['fever_a'], a['fever_b'], a['fever_a'], a['fever_b'], a['fever_a']])

    def test_overlay_routines_are_hers(self):
        import kittyn1_overlay as O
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
        fam = next(x for x in families if x['object'] == 7)
        mine = variants[fam['first']:fam['first'] + fam['count']]
        self.assertEqual([(v['costume'], v['identity']) for v in mine], [(0, -1), (1, -1), (0, ID), (1, ID)])
        row = self.game[212]
        tim = songs().preview_tim()
        off = V.KITTYN1_PREVIEW - V.ROW_BASE
        self.assertEqual(row[off:off + len(tim)], tim)
        self.assertLessEqual(V.KITTYN1_PREVIEW + len(tim), V.ROW_LIMIT)


if __name__ == '__main__':
    unittest.main()
