"""JP <-> USA BAG1 function correspondence by instruction similarity that survives a re-compile:
a mnemonic multiset (cosine) plus the multiset of small immediates (shift amounts, constants, struct
offsets), over whole functions (boundaries = jal targets of each exe). Prints the best USA match and
the runner-up for every JP function the Strike overlay calls (and their callees, one level)."""
import math, struct, sys
from collections import Counter
from pathlib import Path
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
from jp_usa_map import JP, US, BAG2, CALLS
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 + CS_MODE_LITTLE_ENDIAN)

def words(exe):
    return struct.unpack_from('<%dI' % ((len(exe) - 0x800) // 4), exe, 0x800)

def starts(exe):
    W = words(exe)
    s = {0x80000000 | (x & 0x3FFFFFF) << 2 for x in W if x >> 26 == 3}
    s |= {0x80010000 + 4 * i for i, x in enumerate(W) if (x & 0xFFFF8000) == 0x27BD8000
          and not (i and (W[i - 1] & 0xFFFF8000) == 0x27BD8000)}
    end = 0x80010000 + 4 * len(W)
    s = sorted(a for a in s if 0x80010000 <= a < end)
    return {a: (b - a) // 4 for a, b in zip(s, s[1:] + [end])}

def feats(exe, a, n):
    W = words(exe)
    i0 = (a - 0x80010000) // 4
    mn, imm, calls = Counter(), Counter(), 0
    for x in W[i0:i0 + n]:
        ins = list(md.disasm(struct.pack('<I', x), 0))
        if not ins:
            continue
        m = ins[0].mnemonic
        mn[m] += 1
        op = x >> 26
        if op == 3:
            calls += 1
        if op == 0 and (x & 63) in (0, 2, 3):
            imm[('sh', (x >> 6) & 31)] += 1
        elif op not in (0, 2, 3, 15) and op != 1:
            v = x & 0xFFFF
            v = v - 0x10000 if v & 0x8000 else v
            if abs(v) < 0x1000:
                imm[('i', m, v)] += 1
    return mn, imm, calls

def cos(a, b):
    num = sum(a[k] * b[k] for k in a)
    den = math.sqrt(sum(v * v for v in a.values()) * sum(v * v for v in b.values()))
    return num / den if den else 0

def score(fa, fb, na, nb):
    return 0.5 * cos(fa[0], fb[0]) + 0.5 * cos(fa[1], fb[1]) - 0.5 * abs(na - nb) / max(na, nb)

if __name__ == '__main__':
    sj, su = starts(JP), starts(US)
    # the overlay's own call targets are function starts too (leaf functions without a jal elsewhere)
    keys = sorted(set(sj) | set(CALLS))
    end = 0x80010000 + 4 * len(words(JP))
    sj = {a: (b - a) // 4 for a, b in zip(keys, keys[1:] + [end])}
    fu = {a: feats(US, a, n) for a, n in su.items()}
    rows = []
    for j, (u, name) in CALLS.items():
        n = sj[j]
        f = feats(JP, j, n)
        WJ, WU = words(JP), words(US)
        i0 = (j - 0x80010000) // 4
        def exact(a):
            k0 = (a - 0x80010000) // 4
            return sum(1 for x, y in zip(WJ[i0:i0 + n], WU[k0:k0 + su[a]]) if x == y) / max(n, su[a])
        ranked = sorted(((round(score(f, fu[a], n, su[a]), 3), exact(a), a) for a in su), reverse=True)
        ranked = [(s, a) for s, e, a in ranked]
        (s1, a1), (s2, a2) = ranked[0], ranked[1]
        ok = 'OK' if a1 == u else 'CHECK'
        print(f'{j:08X} ({n:3d} w) -> {a1:08X} ({su[a1]:3d} w) score {s1:.3f}; next {a2:08X} {s2:.3f}; '
              f'expected {u:08X} {ok}  {name}')
