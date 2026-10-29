"""Byte evidence for every BAG1 exe routine Gas-O's stage calls (P1 lesson: no fuzzy funcmap).
For each target: function length (to its first `jr ra` + delay slot, or the funcmap size), then
a search of the BAG2 exe for (a) identical bytes, (b) bytes identical once j/jal targets and
lui/lo immediates are masked. Prints every hit."""
import struct, sys, csv
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
B1 = (ROOT/'extracted/BAG1_USA/SCUS_942.63').read_bytes()[0x800:]
B2 = (ROOT/'extracted/USA/SLUS_011.59').read_bytes()[0x800:]
BASE = 0x80010000
sizes = {}
with open(ROOT/'notes/frida_port_research/overlays/funcmap_BAG1_BAG2.csv', encoding='utf-8') as fh:
    for r in csv.DictReader(fh):
        sizes[int(r['a_addr'], 16)] = (int(r['a_size']), r['b_addr'])
CALLS = [0x80019D0C, 0x80019DC0, 0x8002A2B8, 0x8002ACA0, 0x8004ACCC, 0x8004AFFC, 0x8004B02C,
         0x8004B08C, 0x8004B408, 0x8004B50C, 0x8004BA5C, 0x8004C11C, 0x8004D044, 0x8004FB0C,
         0x800500EC, 0x800500FC, 0x80035F10]


def length(e, a):
    o = a-BASE
    while struct.unpack_from('<I', e, o)[0] != 0x03E00008: o += 4
    return o+8-(a-BASE)


def mask(words):
    out = []
    for w in words:
        op = w >> 26
        if op in (2, 3): w &= 0xFC000000
        elif op == 15 or op in (9, 13, 32, 33, 35, 36, 37, 40, 41, 43): w &= 0xFFFF0000
        out.append(w)
    return out


def find(e1, a, n):
    pat = e1[a-BASE:a-BASE+n]
    w1 = mask(struct.unpack(f'<{n//4}I', pat))
    exact = [BASE+i for i in range(0, len(B2)-n, 4) if B2[i:i+n] == pat]
    masked = []
    first = w1[0]
    for i in range(0, len(B2)-n, 4):
        if mask([struct.unpack_from('<I', B2, i)[0]])[0] != first: continue
        if mask(struct.unpack_from(f'<{n//4}I', B2, i)) == w1: masked.append(BASE+i)
    return exact, masked


if __name__ == '__main__':
    for a in CALLS:
        n = length(B1, a); fm = sizes.get(a)
        exact, masked = find(B1, a, n)
        print(f'{a:08X} len {n:4} funcmap {fm}  exact {[hex(x) for x in exact]}  masked {[hex(x) for x in masked[:4]]}')

    print('\nwords that differ in the masked matches')
    for a, b, n in ((0x80019DC0, 0x80035CFC, 192), (0x8004D044, 0x800482F4, 184), (0x800500EC, 0x8004B5CC, 12),
                    (0x80019D0C, 0x80035C48, 84)):
        for k in range(0, n, 4):
            x, y = struct.unpack_from('<I', B1, a-BASE+k)[0], struct.unpack_from('<I', B2, b-BASE+k)[0]
            if x != y: print(f'  {a:08X}+{k:#x}: {x:08X}  BAG2 {b+k:08X}: {y:08X}')
        print(f'  {a:08X} vs {b:08X}: checked {n} bytes')
