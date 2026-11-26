"""Find exe tables of character-overlay pointers (P1 slot 801CC510.., P2 801D3B64..) in retail SLUS_011.59
and print, per table, the Heat (0) and Kitty-N (7) entries for both slots.
Tables are rows of 19 words: [slot*19 + id]."""
import struct
EXE = r'C:/Bust a Groove 2 CE/extracted/USA/SLUS_011.59'
x = open(EXE, 'rb').read(); base = 0x80010000; d = x[0x800:]
def w(a): return struct.unpack_from('<I', d, a - base)[0]
hits = [a for a in range(base, base + len(d) - 3, 4) if 0x801CC510 <= w(a) < 0x801DB1B8]
# group runs
runs = []; 
for a in hits:
    if runs and a - runs[-1][-1] <= 8: runs[-1].append(a)
    else: runs.append([a])
for r in runs:
    print('run %08X..%08X (%d ptrs)' % (r[0], r[-1], len(r)))
print()
for t in (0x80052CE0, 0x80052D78, 0x80054964, 0x800549FC, 0x800565DC):
    print('table %08X' % t, ' '.join('%s/P%d=%08X' % (n, s + 1, w(t + 4 * (s * 19 + c))) for c, n in ((0, 'Heat'), (7, 'Kitty')) for s in (0, 1)))
