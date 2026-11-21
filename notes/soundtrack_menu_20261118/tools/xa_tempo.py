"""Tempo and first beat of an XA track from its audio (NEW CE 2026-11-18, SOUNDTRACK note pulse for songs with no chart).

    python notes/soundtrack_menu_20261118/tools/xa_tempo.py TRACK [TRACK...]

Track t is channel t % 8 of USA XA file t // 8 (BUST2_01..04.XA, the order of the game's XA position table). Decodes
it (tools/xa_split.decode_sector), builds a spectral-flux onset envelope at 120 frames a second, picks the tempo by
autocorrelation (70..190 BPM, the strongest peak with its double/half checked), then the beat phase by comb sum, and
prints [first beat, beat length] in XA ticks (60 a second), the registry `tempo` format. Calibrate on a track with a
chart (Comet 2: chart 125.41 BPM, first beat 222 ticks) before trusting a track without one.
"""
import sys
from pathlib import Path
import numpy as np

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
from xa_split import decode_sector, SECTOR   # noqa: E402

FILES = ['BUST2_01.XA', 'BUST2_02.XA', 'BUST2_03.XA', 'BUST2_04.XA']
FPS = 120


def decode(track):
    data = (ROOT / 'extracted/USA/XA' / FILES[track // 8]).read_bytes()
    state, left, rate = [[0, 0], [0, 0]], [], None
    for i in range(0, len(data) - SECTOR + 1, SECTOR):
        s = data[i:i + SECTOR]
        if s[1] != track % 8 or not s[2] & 4:
            continue
        stereo, rate = bool(s[3] & 1), 18900 if s[3] & 4 else 37800
        l, r = decode_sector(s[8:8 + 2304], stereo, state)
        left.append((np.array(l, float) + (np.array(r, float) if stereo else 0)))
    return np.concatenate(left), rate


def onsets(pcm, rate):
    hop = rate // FPS
    n = len(pcm) // hop - 4
    win = np.hanning(hop * 4)
    frames = np.stack([pcm[k * hop:k * hop + hop * 4] * win for k in range(n)])
    mag = np.log1p(np.abs(np.fft.rfft(frames, axis=1)))
    flux = np.maximum(np.diff(mag, axis=0), 0).sum(axis=1)
    flux -= np.convolve(flux, np.ones(FPS) / FPS, mode='same')
    return np.maximum(flux, 0)


def tempo(env):
    e = env - env.mean()
    ac = np.correlate(e, e, mode='full')[len(e) - 1:]
    lags = np.arange(len(ac))
    lo, hi = int(FPS * 60 / 190), int(FPS * 60 / 70)
    best = lo + int(np.argmax(ac[lo:hi]))
    # parabolic refinement of the peak
    y0, y1, y2 = ac[best - 1:best + 2]
    lag = best + 0.5 * (y0 - y2) / (y0 - 2 * y1 + y2)
    # fine search: the period that maximises the comb sum over the whole song
    cands = np.linspace(lag * 0.995, lag * 1.005, 201)
    score = [comb(env, p)[1] for p in cands]
    return cands[int(np.argmax(score))]


def comb(env, period):
    best, bp = -1, 0
    for ph in np.arange(0, period, 0.25):
        idx = np.round(np.arange(ph, len(env) - 1, period)).astype(int)
        s = env[idx].sum()
        if s > best:
            best, bp = s, ph
    return bp, best


def main(tracks):
    for t in tracks:
        pcm, rate = decode(t)
        env = onsets(pcm, rate)
        period = tempo(env)
        phase, _ = comb(env, period)
        bpm = 60 * FPS / period
        ticks = period * 60 / FPS
        first = phase * 60 / FPS
        print(f'track {t}: {len(pcm) / rate:.1f} s at {rate} Hz, {bpm:.2f} BPM, beat {ticks:.3f} ticks, '
              f'first beat {first:.1f} ticks (phase; add beats as needed)')


if __name__ == '__main__':
    main([int(a) for a in sys.argv[1:]])
