"""Gate checks for tools/xa_extend.py (extended BUST2Exx channels) and Shorty (1G)'s two songs (NEW CE, 2026-11-09)."""
import struct
import unittest
from pathlib import Path

import xa_extend as X

ROOT = Path(__file__).resolve().parents[1]
S = X.SECTOR


def sector(file_number, channel, submode, fill):
    head = bytes((file_number, channel, submode, 1 if submode & 4 else 0)) * 2
    return head + bytes((fill,)) * (S - 8)


def synthetic(rows=4, audio=(1,), clip_rows=3):
    """A small ending-like file: channels in `audio` hold clip_rows audio sectors, other slots are silent-slot
    fillers, the last sector is the EOF sector."""
    out = []
    for i in range(rows * 8):
        ch, row = i % 8, i // 8
        if ch in audio and row < clip_rows:
            out.append(sector(1, ch, 0x64 if row < clip_rows - 1 else 0xE4, 0x10 + row))
        else:
            out.append(sector(1, 0, 0, 0xEE))
    out[-1] = sector(1, 0, 0x80, 0x77)
    return b''.join(out)


def song(n, channel=5, file_number=1):
    return [sector(file_number, channel, 0x64 if k < n - 1 else 0xE4, 0x40 + k % 100) for k in range(n)]


def edc(b):
    import build_frida_xa
    return build_frida_xa.edc(b)


class Extend(unittest.TestCase):
    def test_original_sectors_kept_song_laid_and_eof_moved(self):
        data = synthetic()
        tune = song(10)
        ext = X.extend(data, {0: tune, 3: tune[:6]})
        X.check_extended(data, ext, {0: tune, 3: tune[:6]})
        new = X.sectors_of(ext)
        rows = X.rows_for(10)                    # duration entry 1 s = 19 rows, + the 150 guard rows
        self.assertEqual((rows, len(new)), (169, 169 * 8))
        self.assertEqual(new[-1], X.sectors_of(data)[-1])
        for i, s in enumerate(X.sectors_of(data)[:-1]):
            if i % 8 not in (0, 3):
                self.assertEqual(new[i], s)
        got = X.channel_audio(ext, 0)
        self.assertEqual([s[8:2332] for s in got], [s[8:2332] for s in tune])
        for s in got:
            self.assertEqual((s[0], s[1], s[4], s[5]), (1, 0, 1, 0))
            self.assertEqual(struct.unpack_from('<I', s, 2332)[0], edc(s[:2332]))
        self.assertEqual(got[-1][2], 0xE4, "the song's own EOF flag is kept")
        # every slot that is neither original nor song is the file's silent filler
        filler = X.filler_of(X.sectors_of(data))
        for i in range(len(X.sectors_of(data)) - 1, len(new) - 1):
            if not (i % 8 == 0 and i // 8 < 10) and not (i % 8 == 3 and i // 8 < 6):
                self.assertEqual(new[i], filler)

    def test_channel_7_song_keeps_the_last_slot_free(self):
        data = synthetic()
        ext = X.extend(data, {7: song(10)})
        self.assertEqual(len(ext) // S, 169 * 8)          # the guard rows already keep the last slot free
        self.assertFalse(X.is_audio(X.sectors_of(ext)[-1]))
        X.check_extended(data, ext, {7: song(10)})

    def test_short_song_does_not_grow_the_file(self):
        data = synthetic(rows=180)               # longer than the song's cutoff + guard (169 rows)
        self.assertEqual(len(X.extend(data, {2: song(4)})), len(data))

    def test_file_never_ends_at_the_song(self):
        """A song that would fill the file to its last row gets silent rows up to its cutoff and the guard."""
        data = synthetic()
        tune = song(300)                         # 16 s exactly: duration entry 16, cutoff row 300
        new = X.sectors_of(X.extend(data, {0: tune}))
        self.assertEqual(len(new) // 8, 300 + X.GUARD_ROWS)
        self.assertFalse(any(X.is_audio(new[row * 8]) for row in range(300, len(new) // 8)))
        with self.assertRaises(ValueError):      # the old layout (file ends with the song) is refused
            short = b''.join(new[:300 * 8 - 1]) + X.sectors_of(data)[-1]
            X.check_extended(data, short, {0: tune})

    def test_refusals(self):
        data = synthetic()
        with self.assertRaises(ValueError):
            X.extend(data, {1: song(3)})                       # channel 1 holds a clip
        with self.assertRaises(ValueError):
            X.extend(data[:-S] + sector(1, 0, 0, 0), {0: song(3)})   # no EOF sector
        with self.assertRaises(ValueError):
            X.extend(data, {0: []})

    def test_track_numbers(self):
        self.assertEqual(X.track_of('BUST2E22.XA', 0), 200)
        self.assertEqual(X.track_of('BUST2_03.XA', 3), 19)
        self.assertEqual(X.file_name(25), 'BUST2E22.XA')


class Policy(unittest.TestCase):
    def test_eligible_channels_are_silent_in_retail(self):
        """Silent in the retail file; for a file a moved clip left (tools/xa_track_map.py SOURCES, 2026-11-18), silent in
        its cleared copy: exactly the retail-silent channels plus the channels the clips left."""
        import xa_track_map as M
        for n in range(1, 25):
            name = f'BUST2E{n:02d}.XA'
            counts = X.audio_counts((X.RETAIL / name).read_bytes())
            left = {ch for _, src, ch, _, _, _ in M.MOVES if src == name}
            self.assertEqual(X.eligible(name), sorted({ch for ch in range(8) if not counts[ch]} | left))
        self.assertIn(0, X.eligible('BUST2E22.XA'))
        self.assertIn(3, X.eligible('BUST2E22.XA'))
        self.assertIn(1, X.eligible('BUST2E22.XA'))           # Bi-O's backstory clip (track 201) moved to BUST2E02


class ShortySongs(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        import build_shorty1 as B
        cls.B = B
        cls.placements = B.song_placements()

    def test_sources_and_targets(self):
        self.assertEqual([(p['file'], p['channel'], len(p['sectors'])) for p in self.placements],
                         [('BUST2E22.XA', 0, 2907), ('BUST2E22.XA', 3, 2834)])
        self.assertEqual((self.B.TRACK, self.B.ALT_TRACK), (200, 203))
        for p in self.placements:
            self.assertIn(p['channel'], X.eligible(p['file']))

    def test_one_chart_for_both_and_durations(self):
        data, (start, frames, beats, sections) = self.B.song_chart()
        self.assertEqual((start, frames, beats), (871, 7953, 292))
        self.assertEqual(sum(n for n, _ in sections), 292)
        self.assertEqual(len(data), 0x40)
        import shorty1_studio as St
        for track, (_, sectors, _, duration, _, _) in St.SONG_TRACKS.items():
            self.assertGreater(duration * 60, start + frames)

    def test_studio_entries_match_the_measured_report(self):
        import shorty1_studio as St
        report = {s['track']: s for s in self.B.song_report()['songs']}
        for track, (version, sectors, _, duration, _, level) in St.SONG_TRACKS.items():
            self.assertEqual((report[track]['region'], report[track]['sectors'], report[track]['duration_entry'],
                              report[track]['level']), (version, sectors, duration, level))

    def test_no_ending_requests_her_tracks(self):
        import bag2endings
        read, table, _ = bag2endings.load('USA', str(ROOT / 'extracted/USA'))
        for c in range(18):
            d, _ = read(c, table(0, c), 8 * 32)
            for i in range(0, len(d) - 7, 8):
                t, tr = struct.unpack_from('<ii', d, i)
                if t < 0:
                    break
                self.assertNotIn(tr, (200, 203), f'ending {c}')

    def test_generated_file(self):
        path = X.OUT / 'BUST2E22.XA'
        if not path.exists():
            self.skipTest('port songs not generated (python tools/xa_extend.py)')
        ext = path.read_bytes()
        base = X.base_path('BUST2E22.XA').read_bytes()
        # every registered song in this file (Shorty (1G)'s two, Hiro (1G)'s channel 6 since 2026-11-13)
        songs = {ch: secs for ch, (_, _, secs) in X.placements()['BUST2E22.XA'].items()}
        self.assertTrue({p['channel'] for p in self.placements} <= set(songs))
        X.check_extended(base, ext, songs)
        self.assertEqual(len(ext) // S, 24600)

    def test_songs_are_cut_off_inside_the_file(self):
        """The track is stopped when its clock reaches the duration entry, up to a second after the song's last
        sector; the drive reads on until then and the XA filter would pass the next file's same channel (BUST2E23
        channel 0, Heat's ending clip, follows BUST2E22 on the disc). So the file keeps silent rows past the cutoff."""
        import shorty1_studio as St
        durations = {t: v[3] for t, v in St.SONG_TRACKS.items()}
        for p in self.placements:
            n = len(p['sectors'])
            track = X.track_of(p['file'], p['channel'])
            self.assertEqual(X.duration_entry(n), durations[track])
            self.assertGreaterEqual(X.rows_for(n), durations[track] * 18.75 + 8 * 18.75)
        # 2026-11-10 runtime log: with track 200 still playing the read position reached row 2952 (sector 23,615)
        self.assertGreater(max(X.rows_for(len(p['sectors'])) for p in self.placements), 2952 + 100)
        self.assertEqual(max(X.rows_for(len(p['sectors'])) for p in self.placements), 3075)
        path = X.OUT / 'BUST2E22.XA'
        if not path.exists():
            self.skipTest('port songs not generated (python tools/xa_extend.py)')
        sectors = X.sectors_of(path.read_bytes())
        rows = len(sectors) // 8
        for p in self.placements:
            n, ch = len(p['sectors']), p['channel']
            self.assertGreaterEqual(rows, X.rows_for(n))
            tail = [sectors[row * 8 + ch] for row in range(n, rows)]
            self.assertTrue(tail and not any(X.is_audio(t) for t in tail), ch)


if __name__ == '__main__':
    unittest.main()
