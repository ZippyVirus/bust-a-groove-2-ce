"""Byte evidence for every BAG1 exe routine BAG1 Heat's stage (ST_HEAT) calls (P1 lesson: no fuzzy
funcmap). For each target: function length (to its first `jr ra` + delay slot), the funcmap hint, then
a search of the BAG2 exe for (a) identical bytes, (b) bytes identical once j/jal targets and lui/lo
immediates are masked. Gas-O's script, with his call list. Imported by tools/test_heat1_stage.py."""
import struct, csv
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
B1 = (ROOT/'extracted/BAG1_USA/SCUS_942.63').read_bytes()[0x800:]
B2 = (ROOT/'extracted/USA/SLUS_011.59').read_bytes()[0x800:]
BASE = 0x80010000
CALLS = [0x8001E1A4, 0x8002A2B8, 0x8002ACA0, 0x80034F40, 0x80035A30, 0x80036AE8, 0x8004A5BC, 0x8004A86C,
         0x8004AFFC, 0x8004B02C, 0x8004B08C, 0x8004B47C, 0x8004B4AC, 0x8004B56C, 0x8004C45C, 0x8004FA0C,
         0x8004FB0C, 0x800500FC]


def funcmap():
    sizes = {}
    with open(ROOT/'notes/frida_port_research/overlays/funcmap_BAG1_BAG2.csv', encoding='utf-8') as fh:
        for r in csv.DictReader(fh):
            sizes[int(r['a_addr'], 16)] = (int(r['a_size']), r['b_addr'])
    return sizes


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
    sizes = funcmap()
    for a in CALLS:
        n = 12 if a in (0x800500EC, 0x800500FC) else length(B1, a); fm = sizes.get(a)
        exact, masked = find(B1, a, n)
        print(f'{a:08X} len {n:4} funcmap {fm}  exact {[hex(x) for x in exact]}  masked {[hex(x) for x in masked[:4]]}')
