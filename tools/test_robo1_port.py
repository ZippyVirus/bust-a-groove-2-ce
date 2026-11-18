"""Static checks of Robo-Z (BAG1)'s port ("Robo-Z (1G)", roster id 38, BAG2 Robo-Z Gold template) in the built candidate.

NEW CE port test (2026-11-13), part of the mandatory port gate (check_port_compatibility.py), modelled on
test_kittyn1_port.py. His table rows are the blocks of his record, written into slot 25 (P1) or 26 (P2) when he
binds. Runtime evidence is separate (notes/robo1_port/HANDOFF.md). Stage checks: test_robo1_stage.py; overlay
checks: test_robo1_overlay.py; the Studio edits (BAG2 stage 11 in Debug Stage Select, Clip_RootOffset):
test_robo1_studio.py.
"""
import struct
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_paths
import archive_dir as D
import build_frida_model as f
import robo1_assets as K
import native_tables as N
import port_registry as P
import roster

ROOT = Path(__file__).resolve().parents[1]
ME = next(p for p in P.ROSTER if p['name'] == 'Robo-Z (BAG1)')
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


def songs():
    import build_robo1 as B
    return B


class RoboZBag1PortTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.prelink = (ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes()
        cls.game = f.kids(cls.prelink)
        cls.archive = (ce_paths.CANDIDATE/'files/BUST2.BIN').read_bytes()
        cls.retail = f.kids(f.BAG2_BIN.read_bytes())
        cls.exe = (ce_paths.CANDIDATE/'files/SLUS_011.59').read_bytes()

    def test_registry(self):
        B = songs()
        self.assertEqual((ID, ME['template'], ME['overlay']), (38, 11, 'robo1_overlay'))
        self.assertTrue(all(r >= D.RAM_ROWS for r in ROWS.values()), ROWS)
        self.assertEqual(sorted(ROWS.values()), list(range(624, 632)))
        self.assertEqual(ME['stage'], dict(id=25, track=B.TRACK, module='robo1_stage', name_from=11))
        self.assertEqual(ME['name_label'], list(K.label_record()))
        self.assertEqual(ME['draw_param'], K.draw_param())
        self.assertEqual(ME['vs_name']['text'], 'ROBO-Z')
        self.assertEqual(ME['winner_voice'], K.SFX[K.WIN_VOICE])
        self.assertEqual(ME['winner_voice'], 0x2D01)
        self.assertEqual(ME['hit_reaction'], {'0': 200, '1': 0})
        self.assertEqual(ME['prop'], 0, 'BAG1 Robo-Z has no prop')
        port = next(p for p in P.GATED_PORTS if p['name'] == 'Robo-Z (BAG1)')
        self.assertEqual((port['char_id'], port['stage_row'], port['xa_track'], port['bag1_id']),
                         (ID, ROWS['stage'], B.TRACK, 11))
        ring = P.STAGE_RING
        self.assertEqual(ring[ring.index(11) + 1], 25, "his stage follows BAG2 Robo-Z Gold's in the ring")
        self.assertIn([11, ID], P.POOL_ENTRIES)

    def test_bag2_robo_is_untouched(self):
        """BAG2 Robo-Z Gold (id 11, costumes 0/1) keeps his packages' sounds and his Fever row (28)."""
        self.assertEqual(self.game[K.FEVER_ROW], self.retail[K.FEVER_ROW])
        self.assertEqual(struct.unpack('<H', exe_row(self.exe, 'CharAnimBlock', 11, 0))[0], K.FEVER_ROW)
        for row in K.TEX_ROWS + K.ALT_TEX_ROWS:
            mine, retail = f.kids(self.game[row]), f.kids(self.retail[row])
            self.assertEqual(len(mine), len(retail), row)
            self.assertEqual([c for c in mine if c[:4] == b'SEDT'], [c for c in retail if c[:4] == b'SEDT'], row)

    def test_model_package_is_his(self):
        """Model and clips (no prop); costume 2 has its own geometry."""
        a = K.build_assets()
        for key in ('model', 'alt_model'):
            self.assertEqual(f.kids(self.game[ROWS[key]]), [a[key], a['clips']], key)
            self.assertLessEqual(len(self.game[ROWS[key]]), len(self.retail[K.MODEL_BUFFER_ROW]), key)
        self.assertNotEqual(a['model'], a['alt_model'])

    def test_textures_and_sounds_are_his(self):
        """His two BAG1 USA model TIMs (costume 2 changes the first), SFX 0x2Dxx only; Gold's effect TIM stays."""
        a = K.build_assets()
        for key in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'):
            kids = f.kids(self.game[ROWS[key]])
            bank = kids[-2]
            n = struct.unpack_from('<I', bank, 4)[0]
            ids = []
            for t in struct.unpack_from(f'<{n}I', bank, 8)[2 * (n // 3):]:
                ids += [struct.unpack_from('<H', bank, t + 4 + 8 * i)[0] for i in range(struct.unpack_from('<I', bank, t)[0])]
            self.assertTrue(ids and all(0x2D00 <= i < 0x2D10 for i in ids), [hex(i) for i in ids])
            tims = [kids[i] for i in K.model_tims(kids)]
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
            kids = f.kids(self.game[ROWS[key]])
            pix = K._tim_pixels(kids[K.model_tims(kids)[slot]])
            self.assertTrue((pix[v:v + h, u:u + w] == label).all(), key)

    def test_record_tables(self):
        for side in range(2):
            row = lambda name, *c: slot_row(self.archive, name, side, *c)
            self.assertEqual(struct.unpack('<H', row('WinnerVoiceId'))[0], 0x2D01)
            self.assertEqual(list(row('HitReactionClip', 0)) + list(row('HitReactionClip', 1)), [200, 0])
            self.assertEqual(row('CharDrawParam'), bytes([K.draw_param()]))
            for c in range(2):
                self.assertEqual(row('NameLabelRecords', c), K.label_record())
            name = struct.unpack('<I', row('VsNames'))[0]
            self.assertEqual(roster.bound_bytes(self.archive, ID, side, name, 7), b'ROBO-Z\0')
            self.assertEqual(struct.unpack('<H', row('CharAnimBlock', 0))[0], roster.window_row('fever', side))
            # no prop object
            self.assertEqual(roster.bound_bytes(self.archive, ID, side, N.reserved('PropClass') + roster.SLOT_FIRST
                                                + side - roster.PROP_FIRST, 1),
                             bytes([roster.PROP_CLASS[0] ^ (roster.SLOT_FIRST + side)]))

    def test_record_stage_and_song(self):
        """His record names his own stage row, its per-frame call and the USA track (no alternate)."""
        B = songs()
        head, _ = roster.parse_record(roster.record_of(self.archive, ID))
        _, rows = D.read_header(self.archive)
        self.assertEqual(head['stage'], roster.directory_entry(rows, ROWS['stage']))
        self.assertEqual((head['track'], head['has_stage'], head['alt_track']), (B.TRACK, 1, 0))
        self.assertEqual(head['values'], N.reserved('GasoValues'))

    def test_song_entries(self):
        import robo1_studio as St
        for track, (_, sectors, _, dur, old_level, level, end) in St.SONG_TRACKS.items():
            self.assertEqual(struct.unpack_from('<H', self.exe, at(St.DURATION(track)))[0], dur, track)
            self.assertGreater(dur * 60, end, track)
            self.assertEqual(self.exe[at(St.LEVEL(track))], old_level if level is None else level, track)

    def test_chart(self):
        _, timing = songs().song_chart('USA')
        self.assertEqual(timing[:3], (818, 6768, 264))

    def test_shipped_executable_keeps_the_root_motion_edit(self):
        """After the relink, Clip_RootOffset still reads g_AddedStageTrack 80052684 (native_tables.EXCLUDE) and
        the stage's tiny flags."""
        import robo1_stage, robo1_studio as St
        word = lambda a: struct.unpack_from('<I', self.exe, at(a))[0]
        self.assertEqual(word(0x8001296C), 0x3C098005)        # lui t1, 0x8005
        self.assertEqual(word(0x80012974), 0x91292684)        # lbu t1, 0x2684(t1)
        new = St.root_words(robo1_stage.TINY)
        for k in range(0, 0x80012998 - St.ROOT_EDIT, 4):
            if St.ROOT_EDIT + k in (0x8001295C, 0x80012960):  # g_StageObject operands: relinked
                continue
            self.assertEqual(self.exe[at(St.ROOT_EDIT) + k:at(St.ROOT_EDIT) + k + 4], new[k:k + 4], hex(St.ROOT_EDIT + k))

    def test_shipped_stage_reads_the_roster(self):
        """After the relink the stage still reads g_Roster where the roster writes it (native_tables.EXCLUDE)."""
        import robo1_stage as S
        _, rows = D.read_header(self.archive)
        a, size = rows[ROWS['stage']]
        body = f.kids(self.archive[a:a + size])[0][12:]
        built = S.build()[0]
        pre = f.kids(built)[0][12:]
        for pc in (0x801DB2F8, 0x801DB2FC):
            o = pc - S.BASE
            self.assertEqual(body[o:o + 4], pre[o:o + 4], hex(pc))

    def test_stage_package(self):
        import robo1_stage as S
        self.assertEqual(self.game[ROWS['stage']], S.build()[0])

    def test_fever_is_his(self):
        a = K.build_assets()
        clips, _ = f.anim.clip_list(f.kids(self.game[ROWS['fever']])[0])
        self.assertEqual(clips, [a['fever_a'], a['fever_b'], a['fever_a'], a['fever_b'], a['fever_a']])

    def test_overlay_routines_are_his(self):
        import robo1_overlay as O
        for key, base in (('tex1', O.P1), ('tex2', O.P2), ('alt_tex1', O.P1), ('alt_tex2', O.P2)):
            dbi = next(c for c in f.kids(self.game[ROWS[key]]) if c[:4] == b'DBI_')
            body = dbi[12:]
            for off, code in O.compile_side(base).items():
                self.assertEqual(body[off:off + len(code)], code, (key, hex(off)))

    def test_select_family_and_stage(self):
        import select_variants as V
        _, doc = V.load_registry()
        families, variants, _ = V.resolve(doc, V.build_facts())
        fam = next(x for x in families if x['object'] == 11)
        mine = variants[fam['first']:fam['first'] + fam['count']]
        self.assertEqual([(v['costume'], v['identity']) for v in mine], [(0, -1), (1, -1), (0, ID), (1, ID)])
        row = self.game[212]
        tim = songs().preview_tim()
        off = V.ROBO1_PREVIEW - V.ROW_BASE
        self.assertEqual(row[off:off + len(tim)], tim)
        self.assertLessEqual(V.ROBO1_PREVIEW + len(tim), V.ROW_LIMIT)

    def test_bag2_stage11_giant_dispatch_shipped(self):
        """BAG2 Robo-Z Gold's stage (row 241) carries the giant-Robo-Z dispatch (robo1_studio.stage11_edits, 2026-11-14:
        a Robo-Z side is the giant; supersedes the 2026-11-13 Debug Stage Select dispatch) and the retail 3/4 tail."""
        import robo1_studio as St
        body = f.kids(self.game[241])[0][12:]
        o = St.DISPATCH2 - 0x801DB1B8
        self.assertEqual(body[o:o + St.DONE - St.DISPATCH2], St.dispatch2_words() + St.TAIL_34)

    def test_select_name_drops_gold(self):
        """The select screen shows ROBO-Z, not ROBO-Z GOLD, for his variants (user request 2026-11-15): his variants
        draw the generated name image (select_variants name_image 'robo_z', 2026-11-16: the earlier 25-row crop cut
        ROBO-Z's bottom outline), placed as a 28-row name; nobody else has a crop or the image."""
        import select_variants as SV
        _, doc = SV.load_registry()
        families, variants, _ = SV.resolve(doc, SV.build_facts())
        mine = [v for v in variants if v['identity'] == ID]
        self.assertEqual([v['name_crop'] for v in mine], [(28, 0), (28, 0)])
        self.assertTrue(all(v['flags'] & SV.FLAG_NAME_IMAGE for v in mine))
        others = [v for v in variants if v['identity'] != ID]
        self.assertTrue(all(v['name_crop'] == (0, 0) and not v['flags'] & SV.FLAG_NAME_IMAGE for v in others))
        self.assertIn('{ 28, 0 },', SV.registry_c(families, variants))

    def test_select_name_image_is_robo_z_alone(self):
        """The name image keeps every ROBO-Z texel of the retail art (fill and outline away from GOLD), has no GOLD
        fill, and has ink on its last rows only where ROBO-Z's own outline is (no flat cut)."""
        import select_variants as SV
        img = SV.name_image_robo_z()
        self.assertEqual(len(img), 82 * 28)
        data = (ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
        off = struct.unpack_from('<I', data, 8 + 8 * SV.ROBO_NAME_ENTRY)[0] + SV.ROBO_NAME_OFFSET
        src = data[off:off + 82 * 50]
        at = lambda b, x, y: b[y * 82 + x // 2] >> 4 if x & 1 else b[y * 82 + x // 2] & 15
        for y in range(18):                                   # above any GOLD texel: identical
            self.assertEqual([at(img, x, y) for x in range(164)], [at(src, x, y) for x in range(164)], y)
        for y in range(18, 28):
            for x in range(164):
                if at(img, x, y) >= 6:
                    self.assertEqual(at(img, x, y), at(src, x, y))
        self.assertTrue(all(at(img, x, 27) <= 5 for x in range(164)))   # bottom row: outline only
        self.assertTrue(any(at(img, x, y) for y in range(24, 28) for x in range(164)))

    def test_select_name_clears_the_first_groove_label(self):
        """User report 2026-11-17 ("ROBO-Z cut off above 1st Groove"): the label sits at the overscan-safe floor and
        covered the image's bottom outline. select_variants.c lifts the image until its last ink row
        (NAME_IMAGE_INK - 1) is LABEL_GAP above the label; NAME_IMAGE_INK must match the generated image."""
        import re
        import select_variants as SV
        img = SV.name_image_robo_z()
        rows = [y for y in range(28) if any(img[y * 82:(y + 1) * 82])]
        src = (ROOT / 'decomp/character_select/readable/select_variants/select_variants.c').read_text()
        ink = int(re.search(r'#define NAME_IMAGE_INK\s+(\d+)', src).group(1))
        self.assertEqual(rows[-1] + 1, ink)
        self.assertIn('name_image_draw(side, object, x, y, scale, label_draw(side, object, x, y, scale));', src)

    def test_robo_slot_marks_its_template(self):
        """The record writes BRANCH[slot] = 11 for both slots, the stage-11 dispatch's Robo-Z test (template_branches)."""
        import roster as R
        import roster_template_branches as TB
        from port_registry import ROSTER
        me = next(p for p in ROSTER if p['id'] == ID)
        self.assertTrue(me.get('template_branches'))
        for side in (0, 1):
            self.assertEqual(TB.branch_value(me, R.SLOT_FIRST + side), 11)


if __name__ == '__main__':
    unittest.main()
