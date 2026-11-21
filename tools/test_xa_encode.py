"""Tests for the in-repo XA encoder (NEW CE, 2026-11-18; tools/xa_encode.py) and the arcade songs' pinned audio.

- round trip: the encoder's own decoded samples equal tools/xa_split.decode_sector on the written payloads, bit for bit
- sectors: retail song framing (submode 0x64, last 0xE4, coding 0x01 = stereo 37.8 kHz 4-bit, 20 zero bytes, EDC)
- resampler: a 1 kHz sine at 44.1 kHz comes out at 37.8 kHz within 3 LSB (phase-aligned, unity gain)
- quality: a music-like signal keeps more than 25 dB SNR through the encoder
- pins: every arcade song's WAV and cached XA match tools/audio_assets/arcade_songs.json (skipped without the inputs)
"""
import unittest

import numpy as np

import xa_encode as E
import xa_extend as X


def signal(n, seed=1):
    rng = np.random.default_rng(seed)
    t = np.arange(n) / E.RATE_OUT
    left = 9000 * np.sin(2 * np.pi * 220 * t) + 4000 * np.sin(2 * np.pi * 3100 * t) + rng.normal(0, 600, n)
    right = 7000 * np.sin(2 * np.pi * 330 * t + 1) + 3000 * np.sin(2 * np.pi * 5200 * t) + rng.normal(0, 600, n)
    return np.clip(np.stack((left, right), axis=1), -32768, 32767).astype(np.int16)


class Encoder(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.pcm = signal(E.SAMPLES_PER_SECTOR * 3 + 500)
        (cls.payloads, cls.decoded), = E.encode_songs([cls.pcm])

    def test_round_trip_is_bit_exact(self):
        back = E.decode_payloads(self.payloads)
        self.assertEqual(len(self.payloads), 4)
        self.assertTrue(np.array_equal(back[:len(self.decoded)], self.decoded))

    def test_quality(self):
        n = len(self.pcm)
        err = self.pcm.astype(float) - self.decoded[:n].astype(float)
        snr = 10 * np.log10((self.pcm.astype(float) ** 2).sum() / (err ** 2).sum())
        self.assertGreater(snr, 25)

    def test_sector_framing(self):
        secs = E.sectors(self.payloads, 1, 5)
        for i, s in enumerate(secs):
            self.assertEqual(len(s), X.SECTOR)
            self.assertEqual(s[:4], s[4:8])
            self.assertEqual(s[:4], bytes((1, 5, 0xE4 if i == len(secs) - 1 else 0x64, 0x01)))
            self.assertEqual(s[2312:2332], bytes(20))
            self.assertEqual(s[8:2312], self.payloads[i])
        self.assertEqual(X.relabel(secs, 1, 5), secs)         # the EDC is already right

    def test_params_are_in_range(self):
        for p in self.payloads:
            for g in range(18):
                head = p[g * 128:g * 128 + 16]
                self.assertEqual(head[0:4], head[4:8])
                self.assertEqual(head[12:16], head[8:12])
                for b in head[4:12]:
                    self.assertLessEqual(b & 15, 12)
                    self.assertLessEqual(b >> 4, 3)


class Resampler(unittest.TestCase):
    def test_sine(self):
        t = np.arange(44100) / 44100
        s = (np.stack([np.sin(2 * np.pi * 1000 * t)] * 2, axis=1) * 16000).astype(np.int16)
        r = E.resample(s)
        self.assertEqual(len(r), 37800)
        ref = np.sin(2 * np.pi * 1000 * np.arange(len(r)) / 37800) * 16000
        self.assertLess(np.abs(r[500:-500, 0] - ref[500:-500]).max(), 3)


class Pins(unittest.TestCase):
    def test_arcade_audio_matches_its_pins(self):
        import arcade_songs as A
        if not A.WAVS.exists() or not all(A.cached(s['hdd']).exists() for s in A.table()):
            self.skipTest('arcade WAVs or encoded cache not present')
        A.check_pins()


if __name__ == '__main__':
    unittest.main()
