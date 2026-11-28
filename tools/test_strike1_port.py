"""Static checks of Strike (BAG1)'s port (native id 24, BAG2 Strike template) in the built candidate.

NEW CE port test (2026-11-02), part of the mandatory port gate (check_port_compatibility.py), modelled
on test_heat1_port.py. Runtime evidence is separate (notes/strike1_port/PORTING_LOG.md); these catch
drift between the sources/plans and the candidate. BAG2 Strike (id 1) must be untouched: his rows and
table rows are checked against retail. His assets come from the Japanese BAG1 disc.
"""
import struct
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_paths
import added_stages as A
import build_frida_model as f
import strike1_assets as S
import native_tables as N

STRIKE1 = N.STRIKE1
SHEET = ((960, 200), (960, 176))     # the HUD sheet: retail, and extended upward (campaign_icons)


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


def model_tims(kids):
    """His two model TIMs: every TIM but the HUD sheet. BAG2 Strike's second model TIM also sits at
    x 960, so x alone does not tell them apart."""
    return [c for c in kids if c[:4] == b'\x10\0\0\0'
            and struct.unpack_from('<4H', c, 12 + struct.unpack_from('<I', c, 8)[0])[:2] not in SHEET]


class Strike1PortTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.game = f.kids((ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes())
        cls.retail = f.kids(f.BAG2_BIN.read_bytes())
        cls.exe = linked_exe()

    def test_clip_start_puts_his_guns_away(self):
        """Beta report 2026-11-27 (guns stay in his hands for the whole stage): the clip start's per-character prop
        reset (jump table 80010CE0, ids 0..16) sends Strike (1G) (id 24) to Strike's case 8002B090 (0x44D, 0x44F,
        0x457, 0x459, as BAG1 USA 80031DF4 does for its Strike) through the stub 8002DA08; every other id >= 17
        still skips (tools/port_clip_reset.py). Runs the shipped branch and stub in unicorn."""
        import port_clip_reset as P
        from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN
        from unicorn import mips_const as M
        self.assertEqual(word(self.exe, P.RANGE_BRANCH), P.NEW_BRANCH)
        self.assertEqual(self.exe[at(P.STUB):at(P.STUB) + 4 * len(P.STUB_WORDS)], P.words(P.STUB_WORDS))
        table = struct.unpack_from('<17I', self.exe, at(0x80010CE0))
        self.assertEqual(table[1], P.STRIKE_CASE)
        hits = {}

        def hook(uc, address, size, data):
            if address in (P.SKIP, P.STRIKE_CASE) or address in table:
                hits['to'] = address
                uc.emu_stop()
        for cid in list(range(17)) + [18, 19, 20, 21, 22, 23, 24, 25, 26]:
            mu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 + UC_MODE_LITTLE_ENDIAN)
            mu.mem_map(0, 0x200000)
            mu.mem_write(0x10000, self.exe[0x800:])
            mu.mem_write(0x100000, bytes((0, 0, 0, 0, cid)))
            mu.reg_write(M.UC_MIPS_REG_S0, 0x80100000)
            hits.clear()
            mu.hook_add(1 << 2, hook)                      # UC_HOOK_CODE
            mu.emu_start(0x8002B060, 0x80030000, count=40)
            want = table[cid] if cid < 17 else (P.STRIKE_CASE if cid == STRIKE1 else P.SKIP)
            self.assertEqual(hits.get('to'), want, cid)
    def test_rows_are_his_and_their_old_readers_use_the_twin(self):
        for key, row in N.STRIKE1_ROWS.items():
            twin = N.ROW_ALIASES[row]
            self.assertEqual(self.retail[row], self.retail[twin], key)
        for c in range(4):
            for s in range(2):
                self.assertEqual(struct.unpack('<H', table_row(self.exe, 'CharModelRows', c, s, STRIKE1))[0],
                                 N.STRIKE1_ROWS['alt_model' if c == 1 else 'model'])
                self.assertEqual(struct.unpack('<H', table_row(self.exe, 'CharOverlayRows', c, s, STRIKE1))[0],
                                 N.STRIKE1_ROWS[('alt_' if c == 1 else '') + f'tex{s + 1}'])
        # no other character's row in the moved row tables names one of his rows
        mine = set(N.STRIKE1_ROWS.values())
        for name in ('CharModelRows', 'CharOverlayRows'):
            for c in range(4):
                for s in range(2):
                    for cid in range(N.ID_MAJOR_CAPACITY):
                        if cid != STRIKE1:
                            v = struct.unpack('<H', table_row(self.exe, name, c, s, cid))[0]
                            self.assertNotIn(v, mine, (name, c, s, cid))

    def test_bag2_strike_is_untouched(self):
        """BAG2 Strike (id 1, costumes 0/1) keeps his retail packages and table rows."""
        for row in (143, 215, 30):
            self.assertEqual(self.game[row], self.retail[row], row)
        sheet = lambda c: c[:4] == b'\x10\0\0\0' and \
            struct.unpack_from('<4H', c, 12 + struct.unpack_from('<I', c, 8)[0])[:2] in SHEET
        for k, row in enumerate((107, 108, 179, 180)):
            mine, retail = f.kids(self.game[row]), f.kids(self.retail[row])
            import stage11_view as V                  # the rider-view offset patches are the only change
            import mix_review as R                    # and the reviewed Mix rebalance (tools/mix_review.py)
            sys.path.insert(0, str(Path(__file__).resolve().parent / 'combat'))
            import fx_modules as FX                   # and his effect module (P4 group A, tools/combat/fx_modules.py)
            base = (0x801CC510, 0x801D3B64)[k % 2]
            mine = [V.unview(R.unlist(FX.unmodule(m, r, base), r, 1, base) if m[:4] == b'DBI_' else m, r)
                    for m, r in zip(mine, retail)] if len(mine) == len(retail) else mine
            self.assertEqual([c for c in mine if not sheet(c)], [c for c in retail if not sheet(c)], row)
        self.assertEqual(struct.unpack('<H', table_row(self.exe, 'WinnerVoiceId', 1))[0], 0x110B)
        self.assertEqual(struct.unpack('<H', table_row(self.exe, 'CharAnimBlock', 1, 0))[0], 30)
        self.assertEqual(table_row(self.exe, 'CharDrawParam', 1), bytes([98]))

    def test_model_package_is_his_japanese_one(self):
        a = S.build_assets()
        for key in ('model', 'alt_model'):
            self.assertEqual(f.kids(self.game[N.STRIKE1_ROWS[key]]), [a[key], a['clips']], key)
        self.assertNotEqual(a['model'], a['alt_model'])
        import bag1conv
        jp = S.source('PLAYER2/P_STRIA2.DFS')[0]
        self.assertEqual(a['model'], bag1conv.convert(jp))
        us = f.kids((S.ROOT/'extracted/BAG1_USA/PLAYER2/P_STRIA2.DFS').read_bytes())[0]
        self.assertNotEqual(jp, us, 'the JP model differs from the USA one')

    def test_textures_and_sounds_are_his(self):
        """Two BAG1 JP model TIMs (costume 2 changes the first), SFX ids 0x26xx only, BAG1 name calls."""
        a = S.build_assets()
        jp = S.source('PLAYER1/P_STRIA1.DFS')
        self.assertEqual(a['tim_main1'], jp[5], 'his second model TIM is the JP one')
        for key in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'):
            kids = f.kids(self.game[N.STRIKE1_ROWS[key]])
            bank = kids[-2]
            n = struct.unpack_from('<I', bank, 4)[0]
            ids = []
            for table in struct.unpack_from(f'<{n}I', bank, 8)[2 * (n // 3):]:
                ids += [struct.unpack_from('<H', bank, table + 4 + 8 * i)[0]
                        for i in range(struct.unpack_from('<I', bank, table)[0])]
            self.assertTrue(ids and all(0x2600 <= i < 0x2610 for i in ids), [hex(i) for i in ids])
            tims = model_tims(kids)
            self.assertEqual(len(tims), 2, key)
            first = 'tim_costume2' if key.startswith('alt') else 'tim_main0'
            slot = S.label_record()[4]
            skip = (slice(None),) if slot else None
            p0, q0 = S._tim_pixels(tims[0]), S._tim_pixels(a[first])
            p1, q1 = S._tim_pixels(tims[1]), S._tim_pixels(a['tim_main1'])
            u, v, w, h = S.label_record()[:4]
            for p, q, s in ((p0, q0, 0), (p1, q1, 1)):
                p, q = p.copy(), q.copy()
                if s == slot:
                    p[v:v + h, u:u + w] = 0; q[v:v + h, u:u + w] = 0
                self.assertEqual(p.tobytes(), q.tobytes(), (key, s))

    def test_hud_label_in_his_texture(self):
        label = S.hud_label()
        u, v, w, h, slot = S.label_record()[:5]
        for key in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'):
            pix = S._tim_pixels(model_tims(f.kids(self.game[N.STRIKE1_ROWS[key]]))[slot])
            self.assertTrue((pix[v:v + h, u:u + w] == label).all(), key)

    def test_per_character_tables(self):
        self.assertEqual(struct.unpack('<H', table_row(self.exe, 'WinnerVoiceId', STRIKE1))[0], 0x2607)
        self.assertEqual(struct.unpack('<H', table_row(self.exe, 'CharAnimBlock', STRIKE1, 0))[0],
                         N.STRIKE1_ROWS['fever'])
        self.assertEqual(table_row(self.exe, 'CharDrawParam', STRIKE1), bytes([84]))   # 85 x BAG1 127/128
        name = struct.unpack('<I', table_row(self.exe, 'VsNames', STRIKE1))[0]
        self.assertEqual(self.exe[at(name):at(name) + 7], b'STRIKE\0')
        for c in range(2):
            self.assertEqual(table_row(self.exe, 'NameLabelRecords', c, STRIKE1), S.label_record())
        for t in ('CharOverlay_Init', 'CharOverlay_Event', 'CharOverlay_Setup', 'CharOverlay_HandlerA',
                  'CharOverlay_HandlerB', 'CharOverlay_HandlerC'):
            for s in range(2):
                self.assertEqual(table_row(self.exe, t, s, STRIKE1), table_row(self.exe, t, s, 1), (t, s))

    def test_fever_is_his(self):
        a = S.build_assets()
        clips, _ = f.anim.clip_list(f.kids(self.game[N.STRIKE1_ROWS['fever']])[0])
        self.assertEqual(clips[:5], [a['fever_' + x] for x in S.FEVER_ORDER])
        self.assertEqual(table_row(self.exe, 'FeverClipCount', STRIKE1), table_row(self.exe, 'FeverClipCount', 1))

    def test_added_stage_entry_and_song(self):
        list_bytes = self.exe[at(A.LIST):at(A.LIST_END)]
        entries = [list_bytes[i:i + 12] for i in range(0, len(list_bytes), 12)]
        mine = [e for e in entries if e[0] == 0x92]
        self.assertEqual(len(mine), 1)
        self.assertEqual(tuple(mine[0][:4]), (0x92, STRIKE1, N.STRIKE1_ROWS['stage'], A.STRIKE1_TRACK))
        values, stride, _, call = struct.unpack_from('<IBBH', mine[0], 4)
        self.assertEqual((values, stride), (A.GASO_VALUES, 4))
        self.assertEqual(call, A.strike1_call())
        self.assertEqual(struct.unpack_from('<H', self.exe, at(0x80048CB0 + A.STRIKE1_TRACK * 2))[0], 133)
        self.assertGreater(133 * 60, 920 + 6264)
        self.assertEqual(self.exe[at(0x80048E70 + A.STRIKE1_TRACK)], 251, 'his song is -3.67 dB against native (strike1_studio)')
        for a in (0x800187B4, 0x800187D0):
            self.assertEqual(word(self.exe, a), 0x2C21006D, hex(a))   # routes 19..127 since the roster (2026-11-02)

    def test_song_is_the_japanese_one(self):
        import build_strike1 as B
        xa = (ce_paths.CANDIDATE/'files/XA/BUST2_03.XA')
        if not xa.exists():
            xa = B.ROOT/'BAG2_build/generated/frida_model/BUST2_03.XA'
        data = xa.read_bytes()
        got = [data[p * 2336:(p + 1) * 2336] for p in range(B.XA_CHANNEL, len(data) // 2336, 8)][:B.XA_SECTORS]
        src = B.song_sectors()
        self.assertEqual([g[8:2332] for g in got], [s[8:2332] for s in src])

    def test_stage_ring_and_names(self):
        import strike1_studio as T
        row43 = self.game[43]
        get = lambda a, n: row43[a - 0x800A8000:a - 0x800A8000 + n]
        names = struct.unpack('<19I', get(T.NAMES, 76))
        self.assertEqual(names[18], names[1])
        self.assertEqual(list(get(T.HOSTS, 19)), list(range(13)) + [0] * 6)

    def test_stage_preview_in_the_select_row(self):
        import build_strike1
        import select_variants as V
        row = self.game[N.GASO_ROWS['preview']]
        off = V.STRIKE1_PREVIEW - V.ROW_BASE
        tim = build_strike1.preview_tim()
        self.assertEqual(row[off:off + len(tim)], tim)
        self.assertLessEqual(V.ROW_BASE + len(row), V.ROW_LIMIT)


if __name__ == '__main__':
    unittest.main()
