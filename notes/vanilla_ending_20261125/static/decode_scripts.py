"""Decode the ten ending script lists the USA ending init (Stage Play 80092540..80092704) points at.
usage: python decode_scripts.py   (reads bin/e320_0.ovl at 801D3B64 and bin/e245_0.ovl at 801DB1B8)
Record sizes from the ending update (Stage Play 800927F8..): slot 5 director 8 (80092A88), slot 0 music 8
(80092B80), slot 1 vibration 8 (80092DDC), slot 2 camera 12 (80092F7C), slot 3 display 16 (8009306C),
slot 9 sound 8 (80093148), slot 4 effects 24 (800932FC). Slots 6-8 are written by the init but never read."""
import struct
MODS = [('bin/e320_0.ovl', 0x801D3B64), ('bin/e245_0.ovl', 0x801DB1B8)]
mods = [(open(f, 'rb').read(), b) for f, b in MODS]
def word(a):
    for d, b in mods:
        if b <= a < b + len(d) - 3: return struct.unpack_from('<i', d, a - b)[0]
    raise KeyError(hex(a))
SLOTS = [('5 director', 0x801C9E70, 8, 0x801D9214, 0x801E5B24), ('0 music', 0x801C9D88, 8, 0x801D915C, 0x801E5A78),
         ('1 vibration', 0x801C9D90, 8, 0x801D916C, 0x801E5A88), ('2 camera', 0x801C9D94, 12, 0x801D9174, 0x801E5A90),
         ('3 display', 0x801C9D98, 16, 0x801D918C, 0x801E5ACC), ('4 effects', 0x801C9E6C, 24, 0x801D919C, 0x801E5ADC),
         ('9 sound', 0x801C9E74, 8, 0x801D929C, 0x801E5B94), ('6 unused', 0x801C9E78, 8, 0x801D92A4, 0x801E5B9C),
         ('7 unused', 0x801C9E7C, 8, 0x801D92AC, 0x801E5BA4), ('8 unused', 0x801C9E80, 8, 0x801D92B4, 0x801E5BAC)]
for who, col in (('winner != 6 (host overlay, e320 shown)', 3), ('winner == 6 Pander (stage-12 overlay e245)', 4)):
    print('==', who)
    for name, var, size, *lists in SLOTS:
        a = lists[col - 3]; recs = []
        for i in range(64):
            t = word(a)
            if t < 0: recs.append('end'); break
            recs.append('t=%d [%s]' % (t, ' '.join('%08X' % (word(a + k) & 0xFFFFFFFF) for k in range(4, size, 4))))
            a += size
        print('slot %-12s var %08X list %08X: %s' % (name, var, lists[col - 3], '; '.join(recs)))
