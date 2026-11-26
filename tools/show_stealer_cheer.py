"""SHOW STEALER!'s crowd cheer as a common sound effect (NEW CE 2026-11-26; user requests 2026-11-26: "use a short crowd
cheer sound from the ending rather than the usual combo finisher sound"; the cheer is in the ending show's XA audio,
"Use number 1, but cut it down shorter, and have it fade out rather than be cut abruptly").

Source (retail, read-only): extracted/USA/XA/BUST2E04.XA channel 3 (the "Dancing Heroes" ending show, crowd under the
show's opening), from SRC_START s for CUT s, faded in over FADE_IN s and out over FADE_OUT s (cos^2), mixed to mono,
resampled to RATE and normalised to PEAK. Listening copies: notes/combat_rebalance_20261117/art/ (artifact "Ending
Cheer Candidates"; the bank sound effects there were not crowds).

Target: BUST2.BIN entry 1 child 0, the common SEDT bank (ids 0x00..0x18) that Game_Main (8001EC90..8001ECDC) loads
at boot and opens with Sound_OpenBankGroup; Sound_RegisterBankSfx (8002CBE0) copies its VAB header into the resident
header heap (8006EFB0, 0x116C0 bytes; error 0x56 past it), transfers the body to SPU RAM and appends the SEDT table to
g_SfxTable, so every SFX in it is playable in every match (Sfx_Play looks ids up in one flat table:
decomp/main_executable/readable/sfx_lookup.c). The cheer becomes program 25 / SFX id CHEER_ID: one tone, centre note
CENTER so that the SEDT pitch word's note 60 (every common entry's) plays it at RATE; volume TONE_VOL; the bank's
own ADSR and attributes (copied from program 24). The sample follows the bank's one-shot layout: a silent first block,
the data, the last data block flagged 1 (end), a silent block flagged 7. Growth: VAB header +512 bytes (one more
program's tone block), body + the sample, table + 8 bytes.

    python tools/show_stealer_cheer.py        # writes the listening WAV and prints the sizes
"""
import struct
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / 'extracted/USA/XA/BUST2E04.XA'
SRC_CHANNEL, SRC_START, CUT, FADE_IN, FADE_OUT = 3, 9.6, 1.2, 0.03, 0.5
RATE, PEAK = 11025, 26000
CHEER_ID = 0x0019
CENTER, TONE_VOL = 84, 0x60          # 44100 * 2 ** ((60 - 84) / 12) = 11025
COMMON = (1, 0)                      # BUST2.BIN entry 1, child 0
FILTERS = ((0, 0), (60, 0), (115, -52), (98, -55), (122, -60))
WAV = ROOT / 'notes/combat_rebalance_20261117/art/show_stealer_cheer.wav'


def _kids(b):
    n = struct.unpack_from('<I', b, 4)[0]
    return [b[o:o + s] for o, s in struct.iter_unpack('<II', b[8:8 + 8 * n])]


def source_pcm():
    """The cut, faded, mono, RATE-Hz clip as float samples."""
    import xa_split
    data = SRC.read_bytes()
    state, left, right, rate = [[0, 0], [0, 0]], [], [], None
    for i in range(len(data) // xa_split.SECTOR):
        sec = data[i * xa_split.SECTOR:(i + 1) * xa_split.SECTOR]
        if sec[1] != SRC_CHANNEL or not sec[2] & 4:
            continue
        stereo, rate = bool(sec[3] & 1), 18900 if sec[3] & 4 else 37800
        l, r = xa_split.decode_sector(sec[8:8 + 2304], stereo, state)
        left += l
        right += r if stereo else l
    x = (np.array(left, float) + np.array(right, float)) / 2
    seg = x[int(SRC_START * rate):int((SRC_START + CUT) * rate)]
    t = np.arange(int(CUT * RATE)) * rate / RATE
    out = np.interp(t, np.arange(len(seg)), seg)
    env = np.ones_like(out)
    fi, fo = int(FADE_IN * RATE), int(FADE_OUT * RATE)
    env[:fi] = np.linspace(0, 1, fi)
    env[-fo:] = np.cos(np.linspace(0, np.pi / 2, fo)) ** 2
    out = out * env
    return out * (PEAK / np.abs(out).max())


def _decode_block(header, nib, s1, s2):
    shift, f = header & 15, header >> 4
    f0, f1 = FILTERS[f]
    out = []
    for n in nib:
        v = ((n - 16 if n > 7 else n) << 12 >> shift) + (s1 * f0 + s2 * f1 + 32) // 64
        v = max(-32768, min(32767, v))
        out.append(v)
        s2, s1 = s1, v
    return out, s1, s2


def encode_vag(pcm):
    """SPU ADPCM (the decoder sfx samples use): per 28-sample block the filter/shift pair with the least squared error,
    each nibble chosen against the decoder's own running state. Layout as the bank's one-shots."""
    pcm = np.concatenate([pcm, np.zeros(-len(pcm) % 28)])
    out = bytearray(16)                                  # silent first block (flags 0)
    s1 = s2 = 0
    blocks = len(pcm) // 28
    for b in range(blocks):
        x = pcm[b * 28:(b + 1) * 28]
        best = None
        for f in range(5):
            f0, f1 = FILTERS[f]
            for shift in range(13):
                p1, p2, err, nib = s1, s2, 0.0, []
                for v in x:
                    pred = (p1 * f0 + p2 * f1 + 32) // 64
                    q = int(round((v - pred) * (1 << shift) / 4096))
                    q = max(-8, min(7, q))
                    d = max(-32768, min(32767, (q << 12 >> shift) + pred))
                    err += (v - d) ** 2
                    nib.append(q & 15)
                    p2, p1 = p1, d
                    if best is not None and err >= best[0]:
                        break
                else:
                    if best is None or err < best[0]:
                        best = (err, f << 4 | shift, nib)
        header, nib = best[1], best[2]
        _, s1, s2 = _decode_block(header, nib, s1, s2)
        flags = 1 if b == blocks - 1 else 0
        out += bytes([header, flags]) + bytes(nib[i] | nib[i + 1] << 4 for i in range(0, 28, 2))
    out += bytes([0, 7]) + bytes(14)                     # silent loop block: the voice ends here
    return bytes(out)


def decode_vag(vag):
    s1 = s2 = 0
    out = []
    for o in range(0, len(vag), 16):
        nib = [n for byte in vag[o + 2:o + 16] for n in (byte & 15, byte >> 4)]
        d, s1, s2 = _decode_block(vag[o], nib, s1, s2)
        out += d
    return np.array(out, np.int16)


def cheer_sample():
    return encode_vag(source_pcm())


def add_to_bank(sedt, vag):
    """The common SEDT with the cheer as program ps / SFX CHEER_ID (asserts the bank is retail's 25-program layout)."""
    assert sedt[:4] == b'SEDT' and struct.unpack_from('<4I', sedt, 4)[0] == 3
    h, body, tab = struct.unpack_from('<3I', sedt, 8)
    hdr, data, table = bytearray(sedt[h:body]), sedt[body:tab], sedt[tab:]
    ps, ts, vs = struct.unpack_from('<3H', hdr, 0x12)
    assert hdr[:4] == b'pBAV' and len(hdr) == 0x820 + 512 * ps + 512, 'unexpected VAB header'
    count = struct.unpack_from('<I', table, 0)[0]
    assert count == ps == 25, 'the common bank is not the retail 25-program layout'
    assert CHEER_ID not in [struct.unpack_from('<H', table, 4 + 8 * j)[0] for j in range(count)]
    prev = 0x820 + 512 * (ps - 1)                        # program 24's tone block: the template
    tone = bytearray(hdr[prev:prev + 32])
    tone[2], tone[3], tone[4], tone[5] = TONE_VOL, 0x40, CENTER, 0
    struct.pack_into('<hh', tone, 0x14, ps, vs + 1)      # program, VAG index (1-based)
    block = tone + bytes(512 - 32)
    vag_table = bytearray(hdr[0x820 + 512 * ps:])
    struct.pack_into('<H', vag_table, 2 * (vs + 1), len(vag) // 8)
    new_hdr = hdr[:0x820 + 512 * ps] + block + vag_table
    new_hdr[0x20 + 16 * ps:0x30 + 16 * ps] = hdr[0x20 + 16 * (ps - 1):0x30 + 16 * (ps - 1)]   # program attributes
    struct.pack_into('<3H', new_hdr, 0x12, ps + 1, ts + 1, vs + 1)
    struct.pack_into('<I', new_hdr, 12, struct.unpack_from('<I', hdr, 12)[0] + 512 + len(vag))
    last = table[4 + 8 * (count - 1):4 + 8 * count]
    _, attr, pitch, pad = struct.unpack('<4H', last)
    new_table = struct.pack('<I', count + 1) + table[4:4 + 8 * count] + struct.pack('<4H', CHEER_ID, attr, pitch, pad)
    head = 20
    out = b'SEDT' + struct.pack('<4I', 3, head, head + len(new_hdr), head + len(new_hdr) + len(data) + len(vag))
    return out + bytes(new_hdr) + data + vag + new_table


def install(archive):
    """Build step: entry 1 rebuilt with the grown common bank (the announcer child unchanged). Placement as
    tools/song_title.py does: in place when the entry's sector room holds it, else at the archive tail."""
    from build_frida_model import dfs
    from hiro_jp import table as toc_of, room
    import hashlib
    toc = toc_of(archive)
    off, size = toc[COMMON[0]]
    entry = archive[off:off + size]
    kids = _kids(entry)
    vag = cheer_sample()
    kids[COMMON[1]] = add_to_bank(kids[COMMON[1]], vag)
    new = dfs(kids)
    out = bytearray(archive)
    space = room(toc, COMMON[0], len(out))
    if len(new) <= space:
        where = off
        out[where:where + space] = new.ljust(space, b'\0')
    else:
        out.extend(b'\0' * (-len(out) & 0x7FF))
        where = len(out)
        out.extend(new)
        out.extend(b'\0' * (-len(out) & 0x7FF))
    struct.pack_into('<II', out, 8 + 8 * COMMON[0], where, len(new))
    return bytes(out), dict(cheer_id=f'{CHEER_ID:#06x}', sample_bytes=len(vag), entry_bytes=[size, len(new)],
                            moved=where != off, vh_growth=512, sample_sha256=hashlib.sha256(vag).hexdigest(),
                            source=f'{SRC.name} ch{SRC_CHANNEL} {SRC_START}+{CUT} s, fade {FADE_IN}/{FADE_OUT} s, {RATE} Hz')


if __name__ == '__main__':
    import wave
    vag = cheer_sample()
    pcm = decode_vag(vag)
    WAV.parent.mkdir(parents=True, exist_ok=True)
    with wave.open(str(WAV), 'wb') as w:
        w.setnchannels(1); w.setsampwidth(2); w.setframerate(RATE); w.writeframes(pcm.tobytes())
    src = source_pcm()
    n = min(len(src), len(pcm) - 28)
    snr = 10 * np.log10((src[:n] ** 2).sum() / ((src[:n] - pcm[28:28 + n]) ** 2).sum())
    print(f'sample {len(vag)} bytes ({len(pcm) / RATE:.2f} s at {RATE} Hz), ADPCM SNR {snr:.1f} dB; wrote {WAV}')
