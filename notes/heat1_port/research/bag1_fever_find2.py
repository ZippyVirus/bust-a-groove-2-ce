"""BAG1 Xa_Play by the shape of BAG2's (file*8+channel: andi x,s1,7 after CdControl(0xB)); every call
with its constant track; the channels of the BAG1 XA files; clip-82/83 requests. Read-only."""
import collections
import struct
import sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
sys.stdout.reconfigure(encoding='utf-8')
import capstone
import build_frida_model as f

BASE = 0x80010000
exe = (f.BAG1/'SCUS_942.63').read_bytes()[0x800:]
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)
words = struct.unpack(f'<{len(exe)//4}I', exe[:len(exe) & ~3])


def dis(a, n):
    out = []
    for i in range(n):
        at = a+i*4
        off = at-BASE
        ins = list(md.disasm(exe[off:off+4], at))
        out.append(f'{at:08X} {ins[0].mnemonic} {ins[0].op_str}' if ins else f'{at:08X} {words[off//4]:08X} ?')
    return out


def start_of(i):
    while i > 0:
        w = words[i]
        if w >> 16 == 0x27BD and w & 0x8000:      # addiu sp, sp, -n
            return i
        i -= 1
    return 0


cands = collections.Counter()
for i, w in enumerate(words):
    if w == 0x2404000B:                            # li a0, 0xB (CdlPause-like CdControl)
        for j in range(1, 16):
            x = words[i+j]
            if x >> 26 == 12 and x & 0xFFFF == 7:  # andi ..., 7
                cands[BASE+start_of(i)*4] += 1
print('Xa_Play candidates', {hex(k): v for k, v in cands.items()})
for play in cands:
    sites = [BASE+i*4 for i, w in enumerate(words) if w == 0x0C000000 | (play >> 2) & 0x3FFFFFF]
    print('callers of', hex(play), [hex(s) for s in sites])
    for s in sites:
        print('\n'.join(dis(s-0x24, 11)))
        print('--')

# BAG1 XA channel lengths
for name in ('DANCEXA1', 'DANCEXA2', 'DANCEXA3', 'DANCEXA4', 'DANCEXA5'):
    p = f.BAG1/'XA'/(name+'.XA')
    if not p.exists():
        continue
    data = p.read_bytes()
    n = len(data)//2336
    counts = collections.Counter()
    eof = collections.Counter()
    for i in range(n):
        sub = data[i*2336:i*2336+8]
        ch, mode = sub[1], sub[2]
        if mode & 4:                                # audio
            counts[ch] += 1
    print(name, n, {c: (v, round(v/18.75, 1)) for c, v in sorted(counts.items())})

# Requests of clips 82/83 (BAG1 Fever routines): immediates near an actor clip request
lit = [BASE+i*4 for i, w in enumerate(words) if w >> 26 == 9 and (w >> 21) & 31 == 0 and w & 0xFFFF in (82, 83)]
print('li 82/83', [hex(x) for x in lit][:40])
