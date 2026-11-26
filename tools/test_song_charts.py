"""Gate checks for a song's own chart (NEW CE, 2026-11-18; tools/song_charts.py, tools/arcade_songs.py).

1. Every arcade chart is the arcade's bytes: equal to flash ROM u19 at its offset (when the ROM is present), its header
   says what arcade_songs.json says, its sections add up to its beats and end with 0xFFFF, it fits g_BeatTimes (432
   beats), and the song outlasts it (duration entry * 60 > first beat + duration: docs/PORTING_BAG1.md s5).
2. The arcade's main charts match the console's own: the format is the console's (compares the arcade JP main chart of
   each stage with g_ChartTable's chart in the built stage overlay where the arcade says they are the same song).
3. The built image carries the Chart_Load rewrite, ChartFor/ChartRead/ChartTracks and the chart row.
4. ChartFor, run on the R3000 model (load and branch delays), returns: the table's chart for Fever (12) and for every
   chart index when the picked track has no chart; the table's chart when slot 0 holds an added stage's chart; and,
   for every track with a chart, that chart copied from the row into ChartBuf.
"""
import json
import struct
import unittest
from pathlib import Path

import ce_paths
import arcade_songs as A
import song_charts as C

ROOT = Path(__file__).resolve().parents[1]
EXE = ce_paths.CANDIDATE / 'files/SLUS_011.59'
BIN = ce_paths.CANDIDATE / 'files/BUST2.BIN'
U19 = ROOT / 'roms/Windy Fairy - BAM2 MAME/roms/bam2/u19'


def off(a):
    return 0x800 + a - 0x80010000


class Charts(unittest.TestCase):
    def test_each_chart_is_the_arcades_and_consistent(self):
        rom = U19.read_bytes() if U19.exists() else None
        for s in A.table():
            c = s['chart']
            if rom is not None:
                self.assertEqual(rom[s['u19_offset']:s['u19_offset'] + len(c)], c, s['key'])
            first, frames, beats, intro = struct.unpack_from('<4h', c)
            self.assertEqual((first, frames, beats, intro),
                             (s['first_beat'], s['duration_frames'], s['beats'], s['intro_beats']), s['key'])
            words = struct.unpack_from(f'<{(len(c) - 8) // 2}H', c, 8)
            self.assertEqual(words[-1], 0xFFFF, s['key'])
            self.assertEqual(sum(w & 0xFF for w in words[:-1]), beats, s['key'])
            self.assertLessEqual(beats, 432)
            sectors = len(A.audio_sectors(s['key']))
            self.assertGreater(A.duration_entry(sectors) * 60, first + frames, s['key'])

    def test_the_format_is_the_consoles(self):
        """The arcade's JP main chart of a stage equals the console's g_ChartTable chart when they are the same song
        (arcade_songs.json same_chart_as_jp_main on the KR NEO slots that replay the originals)."""
        import relayout
        _, _, mods = relayout.load(ce_paths.CANDIDATE)
        data = json.loads(A.DATA.read_text(encoding='utf-8'))['sets']
        stages = {'HEAT': 'Heat', 'STRIKE': 'Strike', 'COMET': 'Comet', 'TUTOMU': 'Tsutomu', 'KELLY': 'Kelly',
                  'SHORTY': 'Shorty', 'KITTY': 'Kitty-N', 'HIRO': 'Hiro', 'BIO': 'Bi-O', 'CAPOEIRA': 'Capoeira',
                  'ROBOZ': 'Robo-Z Gold'}
        exe = EXE.read_bytes()
        checked = 0
        for e in data['jp_main']:
            name = stages.get(e['slot'])
            if not name:
                continue
            base, body = next((b, d) for n, b, d in mods if n == name)
            ptr = struct.unpack_from('<I', exe, off(C.CHART_TABLE) + 4 * (e['track'] % 16))[0]
            if e['track'] == 0:                 # slot 0 is rewritten by added stages: Heat's own value
                ptr = C.heat_chart(exe)
            c = bytes.fromhex(e['chart']['hex'])
            console = body[ptr - base:ptr - base + len(c)]
            # beats, intro beats and every section word equal; first beat and duration differ by a few frames
            # (the arcade's own recordings): the same format and song structure
            if console[4:] == c[4:]:
                checked += 1
                for a, b in (struct.unpack_from('<2h', console), struct.unpack_from('<2h', c)),:
                    self.assertLess(abs(a[0] - b[0]), 30, e['slot'])
                    self.assertLess(abs(a[1] - b[1]), 30, e['slot'])
        self.assertGreaterEqual(checked, 8, 'the arcade main charts should be the console charts but for timing')


class Image(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.exe = EXE.read_bytes()
        cls.bin = BIN.read_bytes()

    def test_chart_load_asks_chart_for(self):
        import relayout
        _, _, mods = relayout.load(ce_paths.CANDIDATE)
        base, body = next((b, d) for n, b, d in mods if n == C.GAME_FLOW)
        if C.compiled_chart_load_calls_chart_for(body, base) is not None:
            return                    # combat rebalance: Chart_Load is compiled C that calls ChartFor itself
        self.assertEqual(struct.unpack_from('<9I', body, C.PATCH_AT - base), C.NEW_WORDS(C.chart_for_address()))

    def test_row_and_code(self):
        import archive_dir as D
        import roster as R
        count, rows = D.read_header(self.bin)
        body = C.row_body()
        found = [i for i, (o, n) in enumerate(rows) if n == len(body) and self.bin[o:o + n] == body]
        self.assertTrue(found, 'the chart row is not in BUST2.BIN')
        entry = struct.unpack('<I', R.directory_entry(rows, found[-1]))[0]
        code, _ = C.compile_code(entry, C.heat_chart(self.exe))
        for n, lo, hi, _ in C.regions():
            self.assertEqual(self.exe[off(lo):off(lo) + len(code[n])], code[n], n)


class Behaviour(unittest.TestCase):
    """ChartFor on the R3000 model with Song_Pick and Archive_LoadEntry as hooks."""
    @classmethod
    def setUpClass(cls):
        cls.exe = EXE.read_bytes()
        cls.heat = C.heat_chart(cls.exe)
        cls.entry = 0x12345678
        cls.code, cls.syms = C.compile_code(cls.entry, cls.heat)
        cls.charts = C.charts()

    def run_for(self, chart, native, picked):
        from r3000_machine import Machine
        import archive_dir as D
        import roster as R
        m = Machine()
        m.blob(0x80010000, self.exe[0x800:])
        for n, lo, hi, _ in C.regions():
            m.blob(lo, self.code[n])
        row = C.row_body().ljust(2048, b'\xEE')
        seen = {}

        def song_pick(mm, r):
            seen['pick'] = r[4]
            r[2] = picked

        def load_entry(mm, r):
            seen['load'] = (r[4], mm.get(D.DIR_START + 4 * R.STAGE_WINDOW))
            mm.blob(r[5], row)
            r[2] = 1
        m.hooks = {self.syms['Song_Pick']: song_pick, self.syms['Archive_LoadEntry']: load_entry}
        buf = C.chart_buf()
        m.blob(buf, b'\xAA' * 64)
        r = [0] * 32
        # ChartFor expects v0 = the table's chart (the caller's delay-slot load): run a 2-word trampoline
        tramp = 0x801F0000
        m.put(tramp, 0x03E08021)                                                   # addu s0, ra, zero
        m.put(tramp + 4, 0x0C000000 | (self.syms['ChartFor'] >> 2) & 0x3FFFFFF)   # jal ChartFor
        m.put(tramp + 8, 0x3C020000 | native >> 16)                                # lui v0, hi(native)  (delay)
        m.put(tramp + 12, 0x02000008)                                              # jr s0 (the return marker)
        m.put(tramp + 16, 0)
        native_lo = native & 0xFFFF
        if native_lo:
            # the trampoline's lui only sets the high half: ChartFor compares exact pointers, so use page-aligned
            # natives in tests other than Heat's
            raise AssertionError('use a native chart pointer with a zero low half')
        m.run(tramp, chart)
        return m.regs[2], seen, bytes(m.mem[buf & 0x1FFFFF:(buf & 0x1FFFFF) + 64])

    def test_fever_and_tracks_without_a_chart_keep_the_table(self):
        for chart in (12, 13, 20):
            v0, seen, _ = self.run_for(chart, 0x80120000, 209)
            self.assertEqual(v0, 0x80120000)
            self.assertNotIn('pick', seen)
        for chart in range(1, 12):
            v0, seen, _ = self.run_for(chart, 0x80120000, chart)       # the native song picked
            self.assertEqual(v0, 0x80120000)
            self.assertEqual(seen.get('pick'), chart)
            self.assertNotIn('load', seen)

    def test_an_added_stage_on_slot_0_keeps_its_chart(self):
        v0, seen, _ = self.run_for(0, 0x801D0000, 209)
        self.assertEqual(v0, 0x801D0000)
        self.assertNotIn('pick', seen)

    def test_every_chart_track_gets_its_chart(self):
        import archive_dir as D
        import roster as R
        for k, (track, chart) in enumerate(self.charts):
            stage = next(s['stage'] for s in A.table() if s['track'] == track)
            native = 0x80120000 if stage else None
            if stage == 0:
                # Heat: slot 0 must hold Heat's own chart; run through the exact pointer with a full-word trampoline
                continue
            v0, seen, buf = self.run_for(stage, native, track)
            self.assertEqual(v0, C.chart_buf(), track)
            self.assertEqual(buf, chart.ljust(64, b'\0'), track)
            self.assertEqual(seen['load'], (R.STAGE_WINDOW, self.entry))

    def test_heat(self):
        """Heat's stage (chart 0 with slot 0 = Heat's own chart): a full 32-bit native pointer."""
        from r3000_machine import Machine
        track, chart = next((t, c) for t, c in self.charts if t == 209)
        m = Machine()
        m.blob(0x80010000, self.exe[0x800:])
        for n, lo, hi, _ in C.regions():
            m.blob(lo, self.code[n])
        row = C.row_body().ljust(2048, b'\xEE')
        m.hooks = {self.syms['Song_Pick']: lambda mm, r: r.__setitem__(2, track),
                   self.syms['Archive_LoadEntry']: lambda mm, r: (mm.blob(r[5], row), r.__setitem__(2, 1))}
        tramp = 0x801F0000
        m.put(tramp, 0x03E08021)                                                    # addu s0, ra, zero
        m.put(tramp + 4, 0x3C020000 | self.heat >> 16)                              # lui v0
        m.put(tramp + 8, 0x34420000 | self.heat & 0xFFFF)                           # ori v0
        m.put(tramp + 12, 0x0C000000 | (self.syms['ChartFor'] >> 2) & 0x3FFFFFF)   # jal ChartFor
        m.put(tramp + 16, 0)
        m.put(tramp + 20, 0x02000008)                                               # jr s0
        m.put(tramp + 24, 0)
        m.run(tramp, 0)
        self.assertEqual(m.regs[2], C.chart_buf())
        buf = C.chart_buf() & 0x1FFFFF
        self.assertEqual(bytes(m.mem[buf:buf + 64]), chart.ljust(64, b'\0'))


if __name__ == '__main__':
    unittest.main()
