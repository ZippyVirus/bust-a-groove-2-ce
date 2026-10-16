"""xa_split.py: split an interleaved PS1 XA file (dumpsxiso 'mixed' 2336-byte sectors)
into one WAV per channel, decoding the XA ADPCM audio.

Usage: python xa_split.py <file.XA> <outdir>

Format notes (from the CD-XA spec as documented in psx-spx):
  sector = 8-byte subheader (file, channel, submode, coding, repeated) + 2328 bytes
  audio payload = 18 sound groups x 128 bytes
  sound group  = 16 header bytes (filter/shift for 8 sound units) + 112 data bytes
  4-bit mode: 8 units x 28 samples per group; stereo alternates L,R,L,R units
"""
import sys, os, struct, wave

SECTOR = 2336
POS = (0, 60, 115, 98)
NEG = (0, 0, -52, -55)


def decode_sector(buf, stereo, state):
    out_l, out_r = [], []
    for g in range(18):
        grp = buf[g * 128:(g + 1) * 128]
        for unit in range(8):
            param = grp[4 + unit]
            filt = (param >> 4) & 0x03
            ch = (unit & 1) if stereo else 0
            old, older = state[ch]
            samples = []
            for j in range(28):
                byte = grp[16 + j * 4 + (unit >> 1)]
                nib = (byte >> 4) if (unit & 1) else (byte & 0x0F)
                if nib >= 8:
                    nib -= 16
                s = (nib << 12) >> (param & 0x0F)
                s += (old * POS[filt] + older * NEG[filt] + 32) >> 6
                s = max(-32768, min(32767, s))
                older, old = old, s
                samples.append(s)
            state[ch] = [old, older]
            if stereo:
                (out_l if unit & 1 == 0 else out_r).extend(samples)
            else:
                out_l.extend(samples)
    return out_l, out_r


def main(path, outdir):
    os.makedirs(outdir, exist_ok=True)
    data = open(path, 'rb').read()
    n = len(data) // SECTOR
    chans = {}
    for i in range(n):
        sec = data[i * SECTOR:(i + 1) * SECTOR]
        fno, ch, sm, ci = sec[0], sec[1], sec[2], sec[3]
        if not sm & 0x04:          # not an audio sector
            continue
        stereo = bool(ci & 1)
        rate = 18900 if ci & 4 else 37800
        c = chans.setdefault(ch, dict(stereo=stereo, rate=rate, state=[[0, 0], [0, 0]], l=[], r=[]))
        l, r = decode_sector(sec[8:8 + 2304], stereo, c['state'])
        c['l'].extend(l)
        c['r'].extend(r)
    base = os.path.splitext(os.path.basename(path))[0]
    for ch, c in sorted(chans.items()):
        name = os.path.join(outdir, f"{base}_ch{ch}.wav")
        w = wave.open(name, 'wb')
        w.setnchannels(2 if c['stereo'] else 1)
        w.setsampwidth(2)
        w.setframerate(c['rate'])
        if c['stereo']:
            frames = b''.join(struct.pack('<hh', a, b) for a, b in zip(c['l'], c['r']))
        else:
            frames = b''.join(struct.pack('<h', a) for a in c['l'])
        w.writeframes(frames)
        w.close()
        print(f"{name}: {len(c['l']) / c['rate']:.1f} s")


if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
