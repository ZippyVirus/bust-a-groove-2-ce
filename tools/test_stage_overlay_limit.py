"""Stage overlays end below the per-frame draw work area (tools/stage_overlay_limit.py), NEW CE 2026-11-23.

Part of the port gate (tools/check_port_compatibility.py). The built candidate's prelink and disc archives must
pass; the checker must still catch the two packages that crashed VS stages 21 and 23 on image combat-rebalance-n
(rows 49 and 210, rebuilt here at their old sizes), and the Hamm cut must keep the Studio component's bytes.
"""
import json
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_paths
import stage_overlay_limit as S
from hiro_jp import table, entry, with_child


def with_dbi(archive, row, body_len, bss=0, fill=b'\0'):
    """The archive with row's stage DBI_ grown or shrunk to body_len (old bytes kept, new ones `fill`)."""
    toc = table(archive)
    blob = bytes(entry(archive, toc, row))
    off, size = table(blob)[0]
    dbi = blob[off:off + size]
    body = (dbi[12:] + fill * body_len)[:body_len]
    new = with_child(blob, 0, b'DBI_' + struct.pack('<II', body_len, bss) + body)
    out = bytearray(archive) + bytes(-len(archive) & 0x7FF)
    where = len(out)
    out += new + bytes(-len(new) & 0x7FF)
    struct.pack_into('<II', out, 8 + 8 * row, where, len(new))
    return bytes(out)


class Limit(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.retail = S.retail_ends()
        cls.prelink = (ce_paths.CANDIDATE / 'prelink/BUST2.BIN').read_bytes()
        cls.final = (ce_paths.CANDIDATE / 'files/BUST2.BIN').read_bytes()

    def test_limit_value(self):
        self.assertEqual(S.LIMIT, 0x801EA000)
        self.assertLessEqual(S.HAMM_CUT, S.LIMIT)

    def test_built_archives_pass(self):
        for name, data in (('prelink', self.prelink), ('files', self.final)):
            self.assertEqual(S.violations(data, self.retail), [], name)
            ends = {row: end for row, end, _, _ in S.stage_overlays(data)}
            self.assertTrue(S.registered_rows() <= set(ends), name)
            for row, end in ends.items():
                self.assertTrue(end <= S.LIMIT or self.retail.get(row) == end, (name, row, hex(end)))

    def test_retail_only_241_passes_the_limit(self):
        past = {row: end for row, end in self.retail.items() if end > S.LIMIT}
        self.assertEqual(past, {241: 0x801EA098}, 'retail stage 11 keeps its layout; nothing else may pass')

    def test_catches_the_stage_21_and_23_packages(self):
        """Rows 49 and 210 at their combat-rebalance-n sizes (69,348 / 61,764 bytes, no bss) fail the check."""
        bad = with_dbi(with_dbi(self.prelink, S.hamm_row(), 69348), 210, 61764)
        rows = {v['row']: v['end'] for v in S.violations(bad, self.retail)}
        self.assertEqual(rows, {49: '801EC09C', 210: '801EA2FC'})
        with self.assertRaises(ValueError):
            S.check(bad)

    def test_catches_a_grown_retail_stage_and_bss(self):
        row = 245                                            # retail 801E9520: grow its bss past the limit
        body = S.LIMIT - S.STAGE_BASE - 56563 + 0x40
        bad = with_dbi(self.prelink, row, 56563, bss=body)
        self.assertEqual([v['row'] for v in S.violations(bad, self.retail)], [row])
        bad = with_dbi(self.prelink, 241, 46100, bss=15052 + 4)  # retail 241 one word longer
        self.assertEqual([v['row'] for v in S.violations(bad, self.retail)], [241])

    def test_hamm_cut_keeps_the_studio_bytes(self):
        import ce_ghidra as g
        doc = json.loads(g.EDITS.read_text())
        m = json.loads(g.MANIFEST.read_text())
        c = next(x for x in m['components'] if x['name'] == S.HAMM_COMPONENT)
        img = bytearray(Path(c['baseline']).read_bytes())
        self.assertEqual(len(img), S.HAMM_SIZE)
        for ch in next(x for x in doc['components'] if x['name'] == S.HAMM_COMPONENT)['changes']:
            img[ch['offset']:ch['offset'] + len(ch['new']) // 2] = bytes.fromhex(ch['new'])
        dbi = S.stage_candidates(self.prelink)[S.hamm_row()]
        n = S.HAMM_CUT - S.STAGE_BASE
        self.assertEqual(struct.unpack_from('<II', dbi, 4), (n, 0))
        self.assertEqual(dbi[12:], bytes(img[:n]))
        self.assertEqual(g.disc_trims()[S.HAMM_COMPONENT], n)

    def test_floor_reject_lives_below_the_cut(self):
        import hamm_floor as HF
        self.assertTrue(S.HAMM_EVENTS_END <= HF.FAR and HF.FAR_END <= S.HAMM_CUT)
        data = HF.receipt()
        self.assertEqual(int(data['far_address'], 16), HF.FAR)
        self.assertLessEqual(HF.FAR + len(bytes.fromhex(data['far'])), HF.FAR_END)

    def test_reference_scan(self):
        """The scanner sees jal, plain pointers and lui pairs into a range, and ignores sources inside it."""
        base, lo, hi = 0x801E0000, 0x801E0100, 0x801E0200
        words = [0x0C000000 | (0x801E0120 >> 2) & 0x3FFFFFF,   # jal 801E0120
                 0x801E0180,                                    # pointer
                 0x3C08801E, 0x25080140,                        # lui t0, 0x801E; addiu t0, t0, 0x140
                 0x3C09801E, 0x8D2A01F0,                        # lui t1; lw t2, 0x1F0(t1)
                 0x3C0B801E, 0x8D6C0300]                        # lui t3; lw t4, 0x300(t3): outside
        body = struct.pack(f'<{len(words)}I', *words) + bytes(0x200)
        kinds = sorted(k for _, k, _ in S.references(body, base, lo, hi))
        self.assertEqual(kinds, ['jal', 'pair', 'pair', 'word'])
        inside = bytes(0x100) + struct.pack('<I', 0x801E0180) + bytes(0xFC)
        self.assertEqual(S.references(inside, base, lo, hi), [])


if __name__ == '__main__':
    unittest.main()
