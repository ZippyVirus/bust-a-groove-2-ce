"""BAG1 JP (SLPS_012.32) <-> USA (SCUS_942.63) correspondence for everything the Strike overlay uses:
called functions (instruction similarity over the whole function, immediates and jump targets masked),
globals, per-id tables (by content)."""
import struct
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
JP = (ROOT / 'extracted/BAG1_JPN/SLPS_012.32').read_bytes()
US = (ROOT / 'extracted/BAG1_USA/SCUS_942.63').read_bytes()
BAG2 = (ROOT / 'extracted/USA/SLUS_011.59').read_bytes()

def w(exe, a):
    return struct.unpack_from('<I', exe, a - 0x80010000 + 0x800)[0]

def func(exe, a, limit=2000):
    out = []
    for k in range(limit):
        x = w(exe, a + 4 * k)
        out.append(x)
        if x == 0x03E00008:
            out.append(w(exe, a + 4 * k + 4))
            break
    return out

def mask(x):
    op = x >> 26
    if op in (2, 3):
        return op << 26
    if op == 0:
        return x            # R-type: registers, shift amounts, funct
    if op == 1 or op >= 4:
        return x & 0xFFFF0000   # I-type: opcode + registers
    return x

def compare(a_exe, a, b_exe, b):
    fa, fb = func(a_exe, a), func(b_exe, b)
    n = min(len(fa), len(fb))
    exact = sum(1 for x, y in zip(fa, fb) if x == y)
    masked = sum(1 for x, y in zip(fa, fb) if mask(x) == mask(y))
    return len(fa), len(fb), exact, masked

CALLS = {  # JP target: (USA target, name)
    0x8001B84C: (0x8001DED8, 'node matrix rebuild (gun spin)'),
    0x8003224C: (0x800350E4, 'Sfx_Play'),
    0x80032BDC: (0x80035A30, 'billboard sprite with world matrix'),
    0x8004662C: (0x8004A5BC, 'VectorNormal?'),
    0x80046E8C: (0x8004AE2C, 'ApplyMatrixSV'),
    0x8004704C: (0x8004AFFC, 'SetRotMatrix'),
    0x800470DC: (0x8004B08C, 'SetTransMatrix'),
    0x800474CC: (0x8004B47C, 'RotTransPers'),
    0x80047FDC: (0x8004BF7C, 'rotate (gun spin)'),
    0x80049ADC: (0x8004D044, 'MoveImage'),
    0x8004C758: (0x800500FC, 'rand'),
}

if __name__ == '__main__':
    print('JP -> USA functions (len JP, len US, exact words, masked words)')
    for j, (u, name) in CALLS.items():
        print(f'  {j:08X} -> {u:08X} {name:36s}', compare(JP, j, US, u))
        # best alternative in USA within +-0x4000 words of the expected shift, to show uniqueness
    # uniqueness: scan every USA function start (prologue or after jr ra) for a better masked match
    starts = [0x80010000 + 4 * i for i in range((len(US) - 0x800) // 4)
              if i == 0 or struct.unpack_from('<I', US, 0x800 + 4 * (i - 2))[0] == 0x03E00008]
    for j, (u, name) in CALLS.items():
        lj = func(JP, j)
        best = []
        for s in starts:
            lu = func(US, s, len(lj) + 2)
            if abs(len(lu) - len(lj)) > 2:
                continue
            m = sum(1 for x, y in zip(lj, lu) if mask(x) == mask(y))
            best.append((m, s))
        best.sort(reverse=True)
        print(f'  {j:08X} best USA candidates', [(f'{s:08X}', m) for m, s in best[:3]], 'of', len(lj))
