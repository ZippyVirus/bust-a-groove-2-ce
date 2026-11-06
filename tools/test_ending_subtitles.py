"""Tests for tools/ending_subtitles.py (English ending subtitles, NEW CE 2026-11-05)."""
import json
import struct
import unittest

import numpy as np

import ending_subtitles as E


class EndingSubtitles(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.retail, cls.font = E.Retail(), E.Font()
        cls.script = json.loads(E.SCRIPT.read_text(encoding='utf-8'))
        cls.chars = [k for k in cls.script if not k.startswith('_')]

    def test_font_matches_retail_heading(self):
        """Rendering 'FAMILY TV PROGRAM!' with the CE font reproduces the retail heading on page 314/2."""
        item = self.retail.arc.item(314, 2)
        clut, pos, w, h = E.tim_layout(item)
        raw = np.frombuffer(item[pos:pos + w * 8], np.uint8)
        retail = np.empty(w * 16, np.uint8)
        retail[0::2], retail[1::2] = raw & 15, raw >> 4
        retail = retail.reshape(16, w)[:, :200]
        ours = E.quantise(self.font.render('FAMILY TV PROGRAM!', 200), clut)
        lum = np.array([0, 3, 7, 22, 23, 23, 23, 24, 27, 28, 29, 30, 31, 29, 30, 31]) / 31
        diff = np.abs(lum[ours] - lum[retail]).mean()
        self.assertLess(diff, 0.08, f'mean luminance difference {diff:.3f}')
        ink = lambda a: np.nonzero((a >= 5).any(0))[0]
        self.assertLessEqual(abs(ink(ours)[-1] - ink(retail)[-1]), 4, 'heading width differs')

    def test_every_character_lays_out(self):
        for key in self.chars:
            with self.subTest(character=self.script[key]['name']):
                info, sizes, keep, plan = E.layout(self.retail, self.font, int(key), self.script[key]['boxes'])
                self.assertEqual(len(plan) + sum(t is None for t in self.script[key]['boxes']), len(info['boxes']))
                live = E.residency(info, info['new_records'], info['order'])
                for j in plan:
                    t0, t1 = E.window(j['events'])
                    for r in j['rects']:
                        s0, s1 = live[r['page']]
                        self.assertTrue(s0 <= t0 and t1 <= s1, f'box {j["box"]} page {r["page"]} not resident')
                        self.assertLessEqual(r['u'] + r['w'], sizes[r['page']][0])
                        self.assertLessEqual(r['v'] + r['h'], sizes[r['page']][1])
                        self.assertGreaterEqual(j['events'][0]['y'] + r['dy'], 120)
                        self.assertLessEqual(j['events'][0]['y'] + r['dy'] + r['h'], E.BOX_BOTTOM)
                # the schedule keeps every record; only bank loads fire at new frames
                self.assertEqual(len(info['new_records']), len(info['records']))
                others = lambda rs: [e for r, e in zip(rs, E.effective(rs)) if not E.is_bank_load(r)]
                self.assertEqual(others(info['new_records']), others(info['records']))

    def test_edits_are_guarded_and_same_size(self):
        edits, _ = E.all_edits(self.retail, self.font, self.script)
        data = bytearray(self.retail.arc.data)
        E.apply(data, self.retail, edits)
        self.assertEqual(len(data), len(self.retail.arc.data))
        with self.assertRaises(ValueError):          # applying twice must fail the expected-bytes guard
            E.apply(bytearray(data), self.retail, [e for e in edits if e[2] != e[3]][:1])


if __name__ == '__main__':
    unittest.main()
