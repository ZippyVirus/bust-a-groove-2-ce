"""Summarise a dumpsxiso 'mixed' XA file (2336-byte sectors: 8-byte subheader + 2328 data).

Subheader: file_no, channel, submode, coding_info (then repeated).
submode bits: 0x01 EOR, 0x02 video, 0x04 audio, 0x08 data, 0x20 form2, 0x80 EOF
coding bits (audio): bit0 stereo, bit2 18.9kHz (else 37.8kHz), bit4 8-bit (else 4-bit)
"""
import sys, collections, hashlib

SECTOR = 2336

def info(path):
    d = open(path, 'rb').read()
    n = len(d) // SECTOR
    chans = collections.OrderedDict()
    for i in range(n):
        fno, ch, sm, ci = d[i*SECTOR:i*SECTOR+4]
        key = (fno, ch)
        c = chans.setdefault(key, dict(audio=0, other=0, first=i, last=i, coding=set(), eof=0))
        c['last'] = i
        if sm & 0x04:
            c['audio'] += 1
            c['coding'].add(ci)
        else:
            c['other'] += 1
        if sm & 0x80:
            c['eof'] += 1
    print(f"{path}: {n} sectors, md5 {hashlib.md5(d).hexdigest()}")
    for (fno, ch), c in chans.items():
        cod = c['coding']
        desc = ','.join(f"{'stereo' if x&1 else 'mono'} {'18.9' if x&4 else '37.8'}kHz" for x in cod)
        # each 4-bit ADPCM audio sector = 18 groups x 224 samples... use 4032 mono / 2016 stereo samples
        secs = 0.0
        for x in cod:
            rate = 18900 if x & 4 else 37800
            spf = 2016 if x & 1 else 4032
            secs = c['audio'] * spf / rate
        print(f"  file {fno:3d} ch {ch:2d}: audio sectors {c['audio']:6d}  other {c['other']:5d}  "
              f"span {c['first']}-{c['last']}  [{desc}]  ~{secs/60:.2f} min")
    # interleave pattern of first 16 sectors
    print("  first 16 sectors (ch):", [d[i*SECTOR+1] for i in range(min(16, n))])

for p in sys.argv[1:]:
    info(p)
