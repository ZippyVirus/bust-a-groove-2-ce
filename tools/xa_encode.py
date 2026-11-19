"""CD-XA ADPCM encoder: 16-bit PCM -> standard XA audio sectors (37.8 kHz stereo, 4-bit). NEW CE tool (2026-11-18).

Written for the arcade songs (notes/arcade_songs_20261118/PLAN.md s6.4) so builds need no outside encoder. The format is
the one the console's own songs use (retail BUST2_01.XA: submode 0x64, coding 0x01, last audio sector 0xE4):

  sector  = 8-byte subheader (file, channel, submode, coding, twice) + 18 sound groups x 128 bytes + 20 zero bytes + EDC
  group   = 16 header bytes (params of units 0..3, 0..7, 4..7) + 28 rows x 4 bytes (two 4-bit units per byte)
  unit    = 28 samples; stereo alternates L, R, L, R ...; param = filter << 4 | shift
  decode  = (nibble << 12 >> shift) + (old * K0[f] + older * K1[f] + 32 >> 6), clamped     (tools/xa_split.decode_sector)

Resampling 44.1 kHz -> 37.8 kHz is the rational 6/7 with a polyphase Kaiser-windowed sinc (768 taps, 128 per phase,
pass band to 16.9 kHz, about 90 dB stop band from 18.9 kHz), phase-aligned so output sample m is at time m / 37800 s.
Nothing lower than 37.8 kHz stereo 4-bit (user rule 2026-11-12: nothing more lossy than the PS1 releases).

The encoder is closed loop: every sound unit tries all 4 filters x 13 shifts, quantises sample by sample through the
decoder's own integer arithmetic, and keeps the candidate with the least squared error; the chosen candidate's
decoded samples are the next unit's history. All streams (every channel of every song) advance together in numpy, so
the result does not depend on how many songs are encoded at once. The decoded output of encode() is bit-identical to
tools/xa_split.decode_sector on the written sectors (tools/test_xa_encode.py).

    python tools/xa_encode.py IN.wav OUT.xa [channel]     # one song (file number 1, the channel given, default 0)
"""
import struct
import sys
import wave
from pathlib import Path

import numpy as np

SECTOR, PAYLOAD = 2336, 2304
RATE_IN, RATE_OUT, UP, DOWN = 44100, 37800, 6, 7
TAPS_PER_PHASE = 128
SAMPLES_PER_SECTOR = 18 * 4 * 28          # per channel (stereo): 2016
K0 = np.array((0, 60, 115, 98), np.int64)
K1 = np.array((0, 0, -52, -55), np.int64)
FILTERS = np.repeat(np.arange(4), 13)     # candidate c = filter * 13 + shift
SHIFTS = np.tile(np.arange(13), 4)
SUBMODE, SUBMODE_LAST, CODING = 0x64, 0xE4, 0x01


def read_wav(path):
    """int16 [n, 2] samples and the rate of a 16-bit PCM WAV (mono is duplicated)."""
    with wave.open(str(path), 'rb') as w:
        if w.getsampwidth() != 2:
            raise ValueError(f'{path}: not 16-bit PCM')
        ch, rate = w.getnchannels(), w.getframerate()
        pcm = np.frombuffer(w.readframes(w.getnframes()), '<i2').reshape(-1, ch)
    if ch == 1:
        pcm = np.repeat(pcm, 2, axis=1)
    elif ch != 2:
        raise ValueError(f'{path}: {ch} channels')
    return pcm, rate


def kernel():
    """The prototype low-pass at the upsampled rate (264.6 kHz), gain UP, as [UP phases, TAPS_PER_PHASE]."""
    n = UP * TAPS_PER_PHASE
    fu = RATE_IN * UP
    cutoff = 17900.0 / fu                                   # centre of the 16.9..18.9 kHz transition band
    t = np.arange(n - 1) - (n - 2) // 2                     # odd length, centred on tap (n - 2) / 2; last tap 0
    h = 2 * cutoff * np.sinc(2 * cutoff * t) * np.kaiser(n - 1, 9.0)
    h = np.append(h * UP / h.sum(), 0.0)
    return h, n


def resample(pcm):
    """int16 [n, 2] at 44.1 kHz -> int16 [m, 2] at 37.8 kHz (rounded, clipped)."""
    h, n = kernel()
    x = pcm.astype(np.float64)
    m = len(x) * RATE_OUT // RATE_IN
    delay = (n - 2) // 2
    pad = TAPS_PER_PHASE + 2
    xp = np.concatenate((np.zeros((pad, 2)), x, np.zeros((pad, 2))))
    out = np.empty((m, 2))
    i = np.arange(TAPS_PER_PHASE)
    for lo in range(0, m, 32768):
        mm = np.arange(lo, min(m, lo + 32768))
        t = mm * DOWN + delay                               # position in the upsampled stream
        p = t % UP
        n0 = t // UP                                        # input sample of tap 0
        taps = h[p[:, None] + UP * i[None, :]]              # [k, TAPS]
        idx = n0[:, None] - i[None, :] + pad
        for c in range(2):
            out[mm, c] = (taps * xp[idx, c]).sum(axis=1)
    return np.clip(np.rint(out), -32768, 32767).astype(np.int16)


def encode_streams(streams):
    """streams: list of int16 1-D arrays (one per audio channel). Returns (params, nibbles, decoded):
    params uint8 [S, units], nibbles int8 [S, units, 28], decoded int16 [S, units * 28]. Shorter streams are padded
    with silence to the longest."""
    s = len(streams)
    units = max((len(a) + 27) // 28 for a in streams)
    x = np.zeros((s, units * 28), np.int16)
    for k, a in enumerate(streams):
        x[k, :len(a)] = a
    x = x.reshape(s, units, 28)
    c = len(FILTERS)
    k0, k1 = K0[FILTERS][None, :], K1[FILTERS][None, :]
    step = (1 << (12 - SHIFTS)).astype(np.int64)[None, :]
    half = step >> 1
    params = np.zeros((s, units), np.uint8)
    nibbles = np.zeros((s, units, 28), np.int8)
    decoded = np.zeros((s, units, 28), np.int16)
    old = np.zeros(s, np.int64)
    older = np.zeros(s, np.int64)
    rows = np.arange(s)
    for u in range(units):
        o = np.repeat(old[:, None], c, axis=1)
        oo = np.repeat(older[:, None], c, axis=1)
        err = np.zeros((s, c), np.int64)
        nib = np.empty((28, s, c), np.int64)
        dec = np.empty((28, s, c), np.int64)
        xu = x[:, u, :].astype(np.int64)
        for j in range(28):
            pred = (o * k0 + oo * k1 + 32) >> 6
            r = xu[:, j:j + 1] - pred
            q = np.clip(np.floor_divide(r + half, step), -8, 7)
            d = np.clip(q * step + pred, -32768, 32767)
            e = xu[:, j:j + 1] - d
            err += e * e
            nib[j], dec[j] = q, d
            oo, o = o, d
        best = err.argmin(axis=1)
        params[:, u] = (FILTERS[best] << 4) | SHIFTS[best]
        nibbles[:, u, :] = nib[:, rows, best].T
        decoded[:, u, :] = dec[:, rows, best].T
        old, older = dec[27, rows, best], dec[26, rows, best]
    return params, nibbles, decoded.reshape(s, -1)


def pack_payloads(params, nibbles, left, right):
    """The 2304-byte sound-group payloads of one stereo song (stream indices left/right). Returns a list of bytes."""
    units = params.shape[1]
    sectors = (units + 71) // 72                           # 72 units per channel per sector (18 groups x 4)
    out = []
    for sec in range(sectors):
        buf = bytearray(PAYLOAD)
        for g in range(18):
            base = g * 128
            p = [0] * 8
            rows = [[0] * 4 for _ in range(28)]
            for slot in range(4):
                u = (sec * 18 + g) * 4 + slot
                for side, stream in ((0, left), (1, right)):
                    unit = 2 * slot + side
                    if u < units:
                        p[unit] = int(params[stream, u])
                        n = nibbles[stream, u]
                    else:
                        n = np.zeros(28, np.int8)
                    for j in range(28):
                        v = int(n[j]) & 0xF
                        rows[j][unit >> 1] |= v << 4 if unit & 1 else v
            buf[base:base + 16] = bytes(p[0:4] + p[0:8] + p[4:8])
            buf[base + 16:base + 128] = bytes(b for r in rows for b in r)
        out.append(bytes(buf))
    return out


def sectors(payloads, file_number=1, channel=0):
    """Full 2336-byte sectors: subheader, payload, 20 zero bytes, EDC (the last one flagged EOF like retail songs)."""
    import xa_extend
    raw = []
    for i, p in enumerate(payloads):
        sub = bytes((file_number, channel, SUBMODE_LAST if i == len(payloads) - 1 else SUBMODE, CODING))
        raw.append(sub + sub + p + bytes(20) + bytes(4))
    return xa_extend.relabel(raw, file_number, channel)


def encode_songs(pcms):
    """pcms: list of int16 [n, 2] arrays at 37.8 kHz. Returns [(payloads, decoded int16 [n_pad, 2])] per song."""
    streams = []
    for pcm in pcms:
        streams += [pcm[:, 0], pcm[:, 1]]
    params, nibbles, decoded = encode_streams(streams)
    out = []
    for k, pcm in enumerate(pcms):
        units = ((len(pcm) + SAMPLES_PER_SECTOR - 1) // SAMPLES_PER_SECTOR) * 72
        p = params[2 * k:2 * k + 2, :units]
        n = nibbles[2 * k:2 * k + 2, :units]
        if p.shape[1] < units:                               # pad a short stream's tail with silent units
            pad = units - p.shape[1]
            p = np.concatenate((p, np.zeros((2, pad), np.uint8)), axis=1)
            n = np.concatenate((n, np.zeros((2, pad, 28), np.int8)), axis=1)
        dec = np.stack((decoded[2 * k], decoded[2 * k + 1]), axis=1)[:units * 28]
        out.append((pack_payloads(p, n, 0, 1), dec))
    return out


def decode_payloads(payloads):
    """int16 [n, 2] through the project's decoder (tools/xa_split.decode_sector)."""
    from xa_split import decode_sector
    state = [[0, 0], [0, 0]]
    left, right = [], []
    for p in payloads:
        l, r = decode_sector(p, True, state)
        left += l
        right += r
    return np.stack((np.array(left, np.int16), np.array(right, np.int16)), axis=1)


def main():
    src, dst = Path(sys.argv[1]), Path(sys.argv[2])
    channel = int(sys.argv[3]) if len(sys.argv) > 3 else 0
    pcm, rate = read_wav(src)
    if rate == RATE_IN:
        pcm = resample(pcm)
    elif rate != RATE_OUT:
        raise ValueError(f'{src}: {rate} Hz (44100 or 37800 expected)')
    (payloads, _), = encode_songs([pcm])
    dst.write_bytes(b''.join(sectors(payloads, 1, channel)))
    print(f'{dst}: {len(payloads)} sectors, {len(pcm) / RATE_OUT:.2f} s')


if __name__ == '__main__':
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    main()
