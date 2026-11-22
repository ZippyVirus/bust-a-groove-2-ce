"""Static checks of Kelly (BAG1)'s port ("Kelly (1G)", roster id 33, BAG2 Kelly template) in the built candidate.

NEW CE port test (2026-11-07), part of the mandatory port gate (check_port_compatibility.py), modelled on
test_bdog_port.py (roster record) and test_strike1_port.py (own stage and song). Her table rows are the blocks of
her record, written into slot 25 (P1) or 26 (P2) when she binds. Runtime evidence is separate
(notes/kelly1_port/HANDOFF.md). BAG2 Kelly (id 4) must be untouched.
"""
import struct
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_paths
import archive_dir as D
import build_frida_model as f
import kelly1_assets as K
import native_tables as N
import port_registry as P
import roster

ROOT = Path(__file__).resolve().parents[1]
ME = next(p for p in P.ROSTER if p['name'] == 'Kelly (BAG1)')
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


class KellyBag1PortTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.prelink = (ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes()
        cls.game = f.kids(cls.prelink)
        cls.archive = (ce_paths.CANDIDATE/'files/BUST2.BIN').read_bytes()
        cls.retail = f.kids(f.BAG2_BIN.read_bytes())
        cls.exe = (ce_paths.CANDIDATE/'files/SLUS_011.59').read_bytes()

    def test_registry(self):
        self.assertEqual((ID, ME['template']), (33, 4))
        self.assertTrue(all(r >= D.RAM_ROWS for r in ROWS.values()), ROWS)
        self.assertEqual(ME['stage'], dict(id=20, track=16, module='kelly1_stage', name_from=4))
        import soundtrack_songs as T          # her two songs: a song registry group (2026-11-18)
        self.assertEqual([e['track'] for e in T.group_of_default(T.load(), 16)['entries']], [16, 19])
        self.assertEqual(ME['name_label'], list(K.label_record()))
        self.assertEqual(ME['draw_param'], K.draw_param())
        self.assertEqual(ME['vs_name']['text'], 'KELLY')
        self.assertEqual(ME['winner_voice'], 0x2803)
        port = next(p for p in P.GATED_PORTS if p['name'] == 'Kelly (BAG1)')
        self.assertEqual((port['char_id'], port['stage_row'], port['xa_track']), (ID, ROWS['stage'], 16))
        ring = P.STAGE_RING
        self.assertEqual(ring[ring.index(4) + 1], 20, 'her stage follows BAG2 Kelly\'s in the ring')
        self.assertIn([4, ID], P.POOL_ENTRIES)

    def test_bag2_kelly_is_untouched(self):
        """BAG2 Kelly (id 4, costumes 0/1) keeps her retail packages and table rows."""
        for row in (133, 22):
            self.assertEqual(self.game[row], self.retail[row], row)
        sheet = lambda c: c[:4] == b'\x10\0\0\0' and \
            struct.unpack_from('<4H', c, 12 + struct.unpack_from('<I', c, 8)[0])[0] == 960
        for k, row in enumerate((97, 98)):
            mine, retail = f.kids(self.game[row]), f.kids(self.retail[row])
            import stage11_view as V                  # the rider-view offset patches are the only change
            import mix_review as R                    # and the reviewed Mix rebalance (tools/mix_review.py)
            base = (0x801CC510, 0x801D3B64)[k % 2]
            sys.path.insert(0, str(Path(__file__).resolve().parent / 'combat'))
            import fx_modules as FX                   # and her effect module (P4 group C, tools/combat/fx_modules.py)
            mine = [V.unview(R.unlist(FX.unmodule(m, r, base), r, 4, base) if m[:4] == b'DBI_' else m, r)
                    for m, r in zip(mine, retail)] if len(mine) == len(retail) else mine
            self.assertEqual([c for c in mine if not sheet(c)], [c for c in retail if not sheet(c)], row)
        self.assertEqual(struct.unpack('<H', exe_row(self.exe, 'CharAnimBlock', 4, 0))[0], 22)

    def test_model_package_is_hers(self):
        a = K.build_assets()
        for key in ('model', 'alt_model'):
            self.assertEqual(f.kids(self.game[ROWS[key]]), [a[key], a['clips']], key)
        self.assertNotEqual(a['model'], a['alt_model'])

    def test_textures_and_sounds_are_hers(self):
        """Two BAG1 model TIMs (costume 2 changes the first), BAG2 Kelly's third emptied, SFX 0x28xx only."""
        a = K.build_assets()
        for key in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'):
            kids = f.kids(self.game[ROWS[key]])
            bank = kids[-2]
            n = struct.unpack_from('<I', bank, 4)[0]
            ids = []
            for t in struct.unpack_from(f'<{n}I', bank, 8)[2 * (n // 3):]:
                ids += [struct.unpack_from('<H', bank, t + 4 + 8 * i)[0] for i in range(struct.unpack_from('<I', bank, t)[0])]
            self.assertTrue(ids and all(0x2800 <= i < 0x2810 for i in ids), [hex(i) for i in ids])
            tims = model_tims(kids)
            self.assertEqual(len(tims), 3, key)
            first = 'tim_costume2' if key.startswith('alt') else 'tim_main0'
            self.assertEqual(K._tim_pixels(tims[0]).tobytes(), K._tim_pixels(a[first]).tobytes(), key)
            self.assertFalse(K._tim_pixels(tims[2]).any(), key)

    def test_hud_label_in_her_texture(self):
        label = K.hud_label()
        u, v, w, h, slot = K.label_record()[:5]
        for key in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'):
            pix = K._tim_pixels(model_tims(f.kids(self.game[ROWS[key]]))[slot])
            self.assertTrue((pix[v:v + h, u:u + w] == label).all(), key)

    def test_record_tables(self):
        for side in range(2):
            row = lambda name, *c: slot_row(self.archive, name, side, *c)
            self.assertEqual(struct.unpack('<H', row('WinnerVoiceId'))[0], 0x2803)
            self.assertEqual(list(row('HitReactionClip', 0)) + list(row('HitReactionClip', 1)), [201, 2])
            self.assertEqual(row('CharDrawParam'), bytes([K.draw_param()]))
            for c in range(2):
                self.assertEqual(row('NameLabelRecords', c), K.label_record())
            name = struct.unpack('<I', row('VsNames'))[0]
            self.assertEqual(roster.bound_bytes(self.archive, ID, side, name, 6), b'KELLY\0')
            self.assertEqual(struct.unpack('<H', row('CharAnimBlock', 0))[0], roster.window_row('fever', side))
            # no prop: her model package has no child 2
            self.assertEqual(roster.bound_bytes(self.archive, ID, side, N.reserved('PropClass') + roster.SLOT_FIRST
                                                + side - roster.PROP_FIRST, 1), bytes([roster.SLOT_FIRST + side]))

    def test_record_stage_and_songs(self):
        """Her record names her own stage row, its per-frame call, track 16 and the JP alternate 19 on bit 0."""
        head, _ = roster.parse_record(roster.record_of(self.archive, ID))
        _, rows = D.read_header(self.archive)
        self.assertEqual(head['stage'], roster.directory_entry(rows, ROWS['stage']))
        self.assertEqual((head['track'], head['has_stage'], head['alt_track'], head['alt_bit']), (16, 1, 0, 0))   # alt fields retired 2026-11-18
        self.assertEqual(head['values'], N.reserved('GasoValues'))

    def test_stage_package(self):
        import kelly1_stage as S
        package = S.build()[0]
        self.assertEqual(self.game[ROWS['stage']], package)
        kids = f.kids(package)
        model = kids[-2]
        nodes, _, _ = f.conv.M.parse_model(model)
        self.assertFalse([n for n in nodes if n.get('type') == 2], 'type-2 stage nodes vanish in BAG2')

    def test_stage_node_scale_fix(self):
        """801E2080 (BAG1's node-scale branch, argument-borne stage object at BAG1's node stride) jumps to the BAG2-layout
        rewrite; runtime 2026-11-07: without it the first stage frame hung in DrawSync."""
        import kelly1_stage as S
        _, _, report = S.build()
        body = f.kids(self.game[ROWS['stage']])[0][12:]
        fix = int(report['node_scale_fix']['base'], 16)
        word = struct.unpack_from('<I', body, S.NODE_SCALE_BRANCH - S.BASE)[0]
        self.assertEqual(word, 0x08000000 | (fix >> 2) & 0x3FFFFFF)
        code = body[fix - S.BASE:fix - S.BASE + report['node_scale_fix']['bytes']]
        self.assertIn(struct.pack('<I', 0x8CCA0020), code, 'lw t2, 0x20(a2): BAG2 node list')
        self.assertIn(struct.pack('<I', 0x254A00B0), code, 'BAG2 node stride 0xB0')
        self.assertEqual(code[-8:-4], struct.pack('<I', 0x08000000 | (S.NODE_SCALE_END >> 2) & 0x3FFFFFF))

    def test_songs_on_disc(self):
        import build_kelly1 as B
        xa = (ce_paths.CANDIDATE/'files/BUST2_03.XA').read_bytes() if (ce_paths.CANDIDATE/'files/BUST2_03.XA').exists() \
            else (ROOT/'BAG2_build/generated/frida_model/BUST2_03.XA').read_bytes()
        for region, source, src_ch, track, channel in B.SONGS:
            want = B.song_sectors(source, src_ch)
            got = [xa[p * 2336:(p + 1) * 2336] for p in range(channel, len(xa) // 2336, 8)][:len(want)]
            self.assertEqual([g[8:2332] for g in got], [w[8:2332] for w in want], region)
            self.assertEqual(struct.unpack_from('<H', self.exe, at(0x80048CB0 + 2 * track))[0], 126, track)
        self.assertEqual((self.exe[at(0x80048E70 + 16)], self.exe[at(0x80048E70 + 19)]), (165, 255))

    def test_roster_loader_picks_the_jp_track(self):
        """Roster_StageLoad takes Song_Pick(track): the per-scene choice between her two songs (roster.c, 2026-11-18)."""
        import relayout as R
        import soundtrack_pick
        self.assertEqual(roster.symbols()['Song_Pick'], soundtrack_pick.SONG_PICK)
        src = (ROOT/'decomp/main_executable/c_build/roster.c').read_text(encoding='utf-8')
        self.assertIn('g_AddedStageTrack = Song_Pick(h->track);', src)

    def test_fever_is_hers(self):
        a = K.build_assets()
        clips, _ = f.anim.clip_list(f.kids(self.game[ROWS['fever']])[0])
        self.assertEqual(clips[:4], [a['fever_a'], a['fever_b'], a['fever_a'], a['fever_b']])

    def test_overlay_routines_are_hers(self):
        import kelly1_overlay as O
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
        fam = next(x for x in families if x['object'] == 4)
        mine = variants[fam['first']:fam['first'] + fam['count']]
        self.assertEqual([(v['costume'], v['identity']) for v in mine], [(0, -1), (1, -1), (0, ID), (1, ID)])
        row = self.game[212]
        tim = __import__('build_kelly1').preview_tim()
        off = V.KELLY1_PREVIEW - V.ROW_BASE
        self.assertEqual(row[off:off + len(tim)], tim)


    def test_options_parentheses(self):
        """font_parens: both glyphs in the built font sheet, their font-1 table entries, and no other TIM upload on
        the disc covers their cell (the font loads once at boot)."""
        import font_parens as F
        from bag2font import read_tim
        sheet = read_tim(f.kids(self.game[0])[0])[0]
        for u, a in zip((F.OPEN_U, F.CLOSE_U), F.glyphs()):
            self.assertTrue((sheet[F.GLYPH_V:F.GLYPH_V + F.HEIGHT, u:u + F.WIDTH] == a).all(), u)
        for address, entry in F.entries().items():
            self.assertEqual(tuple(self.exe[at(address):at(address) + 3]), entry, hex(address))
        font = f.kids(f.kids((ROOT/'extracted/USA/BUST2.BIN').read_bytes())[0])[0]
        fx, fy = struct.unpack_from('<2H', font, 8 + struct.unpack_from('<I', font, 8)[0] + 4)
        x0, y0 = fx + F.OPEN_U // 4, fy + F.GLYPH_V
        x1, y1 = x0 + 2 * F.CELL // 4, y0 + F.HEIGHT
        hits = []
        for name in ('BUST2.BIN', 'SLUS_011.59'):
            data = (ROOT/'extracted/USA'/name).read_bytes(); i = 0
            while (i := data.find(b'\x10\0\0\0', i)) >= 0 and i + 40 <= len(data):
                start = i; i += 4
                if struct.unpack_from('<I', data, start + 4)[0] not in (0, 1, 2, 3, 8, 9):
                    continue
                o = start + 8; rects = []
                if data[start + 4] & 8:
                    n, x, y, w, h = struct.unpack_from('<I4H', data, o)
                    if n != 12 + w * h * 2:
                        continue
                    rects.append((x, y, w, h)); o += n
                if o + 12 > len(data):
                    continue
                n, x, y, w, h = struct.unpack_from('<I4H', data, o)
                if n != 12 + w * h * 2 or not w or not h:
                    continue
                rects.append((x, y, w, h))
                if data[start:start + len(font)] == font:
                    continue
                hits += [(name, hex(start), r) for r in rects if r[0] < x1 and r[0] + r[2] > x0 and r[1] < y1 and r[1] + r[3] > y0]
        self.assertEqual(hits, [])
        exe = (ROOT/'extracted/USA/SLUS_011.59').read_bytes()
        for address in (0x800520D8, 0x800522BC, 0x800524A0):
            o = at(address); h = exe[o + 2]
            for c in range(96):
                u, v, w = exe[o + 4 + c * 3:o + 7 + c * 3]
                if u != 255 and w:
                    self.assertFalse(u < F.OPEN_U + 2 * F.CELL and v < F.GLYPH_V + F.HEIGHT and u + w > F.OPEN_U
                                     and v + h > F.GLYPH_V, (hex(address), c))


if __name__ == '__main__':
    unittest.main()
