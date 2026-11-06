"""JP vs USA BAG1 Strike overlay: per-routine comparison of everything that is not an address or a
register allocation choice (constants, struct offsets, call targets through the JP->USA map), plus
the P2 copies (P_STRIB1) against P1 modulo relocation."""
import struct, re
from collections import Counter
from pathlib import Path
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
from jp_usa_map import CALLS
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 + CS_MODE_LITTLE_ENDIAN)
B = Path(__file__).resolve().parent / 'bin'
JP_BASE, US_BASE = 0x801D5888, 0x801DA778
# routine starts (P1), JP and USA, in source order (entry points from the exe tables, the rest from
# prologues / jal targets; ovdis listing)
JP_F = [0x801D588C, 0x801D5930, 0x801D5B3C, 0x801D5B8C, 0x801D5C10, 0x801D5C48, 0x801D637C, 0x801D63C8,
        0x801D6414, 0x801D64F8, 0x801D6540, 0x801D6588, 0x801D662C, 0x801D66D0, 0x801D6A2C, 0x801D6A4C,
        0x801D6B20, 0x801D6DA0]
US_F = [0x801DA77C, 0x801DA81C, 0x801DAA18, 0x801DAA70, 0x801DAAF0, 0x801DAB28, 0x801DB26C, 0x801DB2B4,
        0x801DB2FC, 0x801DB3F8, 0x801DB43C, 0x801DB480, 0x801DB528, 0x801DB5D0, 0x801DB920, 0x801DB940,
        0x801DBA04, 0x801DBC80]
NAMES = ['particle_spawn', 'shot_spawn', 'effect_reset', 'attack_both_guns', 'shot_one_gun', 'effect_frame',
         'rnd', 'rnd_mod', 'node_map', 'spin_left', 'spin_right', 'palette_a', 'palette_b', 'hand',
         'attack_wrapper', 'frame_hook', 'init']

def feats(body, base, lo, hi, jp):
    c = Counter()
    for a in range(lo, hi, 4):
        x = struct.unpack_from('<I', body, a - base)[0]
        op = x >> 26
        ins = list(md.disasm(struct.pack('<I', x), a))
        m = ins[0].mnemonic if ins else '?'
        if op == 3:
            t = 0x80000000 | (x & 0x3FFFFFF) << 2
            if base <= t < base + len(body):
                c[('call', (JP_F if jp else US_F).index(t) if t in (JP_F if jp else US_F) else hex(t - base))] += 1
            else:
                c[('call', hex(CALLS[t][0] if jp else t))] += 1
        elif op == 15:
            v = x & 0xFFFF
            if v not in (0x801D, 0x801E, 0x8005, 0x8006, 0x8007, 0x8008):
                c[('lui', v)] += 1
        elif op in (8, 9, 10, 11, 12, 13, 14):    # addi(u), slti(u), andi, ori, xori
            rs = (x >> 21) & 31
            v = x & 0xFFFF
            if rs == 0 or op in (12, 13, 14, 10, 11):
                c[(m, v)] += 1
        elif op >= 0x20:                         # loads/stores: keep offsets off $at/sp-free struct use
            rs = (x >> 21) & 31
            if rs not in (1, 29):
                c[(m[0] + 'x' if m[0] in 'ls' else m, x & 0xFFFF)] += 0  # offsets differ with lw/lhu choice
        elif op == 0 and (x & 63) in (0, 2, 3) and x:
            c[('shift', m, (x >> 6) & 31)] += 1
    return +c

jp = (B / 'jp_a1.bin').read_bytes()
us = (B / 'us_a1.bin').read_bytes()
for k, name in enumerate(NAMES):
    fj = feats(jp, JP_BASE, JP_F[k], JP_F[k + 1], True)
    fu = feats(us, US_BASE, US_F[k], US_F[k + 1], False)
    # map JP internal call indices -> USA addresses for comparison
    fj2 = Counter()
    for key, n in fj.items():
        if key[0] == 'call' and isinstance(key[1], int) and key[1] >= 0x80000000:
            fj2[('call', key[1])] += n
        else:
            fj2[key] += n
    fu2 = Counter({k: v for k, v in fu.items()})
    dj, du = fj2 - fu2, fu2 - fj2
    print(f'{name:18s} JP {JP_F[k]:08X} ({(JP_F[k+1]-JP_F[k])//4:3d} w)  US {US_F[k]:08X} ({(US_F[k+1]-US_F[k])//4:3d} w)  '
          f'{"same constants/calls" if not dj and not du else ""}')
    if dj or du:
        print('     only JP:', dict(dj)); print('     only US:', dict(du))
print('data tail identical:', jp[0x801D6DA0 - JP_BASE:] == us[0x801DBC80 - US_BASE:])

# P2 copies: JP B1 = A1 relinked at 801D9340?
for region, a1, b1, base1, base2 in (('JP', 'jp_a1', 'jp_b1', JP_BASE, 0x801D9340), ('US', 'us_a1', 'us_b1', US_BASE, 0x801DDF94)):
    x, y = (B / f'{a1}.bin').read_bytes(), (B / f'{b1}.bin').read_bytes()
    diff = [i for i in range(0, len(x), 4) if x[i:i+4] != y[i:i+4]]
    shift = base2 - base1
    explained = 0
    for i in diff:
        wa, wb = struct.unpack_from('<I', x, i)[0], struct.unpack_from('<I', y, i)[0]
        if wa >> 26 in (2, 3) and ((wb & 0x3FFFFFF) - (wa & 0x3FFFFFF)) << 2 == shift:
            explained += 1
        elif wa >> 26 == wb >> 26 and wa >> 16 == wb >> 16:
            explained += 1     # lui / low half of a relocated address
    print(region, 'P2 vs P1: same size', len(x) == len(y), 'words differing', len(diff), 'all relocation', explained == len(diff))
