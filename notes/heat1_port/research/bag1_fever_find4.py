"""BAG1 charts past index 20, every load of the chart table, the fever chart's users. Read-only."""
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


def r32(a):
    return struct.unpack_from('<I', exe, a-BASE)[0]


def dis(a, n):
    out = []
    for i in range(n):
        at = a+i*4
        off = at-BASE
        ins = list(md.disasm(exe[off:off+4], at))
        out.append(f'{at:08X} {ins[0].mnemonic} {ins[0].op_str}' if ins else f'{at:08X} {words[off//4]:08X} ?')
    return out


def refs(target):
    hi = ((target+0x8000) >> 16) & 0xFFFF
    lo = target & 0xFFFF
    out = []
    for i, w in enumerate(words):
        if w >> 26 == 15 and w & 0xFFFF == hi:
            reg = (w >> 16) & 31
            for j in range(1, 32):
                if i+j >= len(words):
                    break
                x = words[i+j]
                if (x & 0xFFFF) == lo and (x >> 21) & 31 == reg and x >> 26 in (9, 32, 33, 35, 36, 37, 40, 41, 43):
                    out.append(BASE+(i+j)*4)
                    break
    return out


for i in range(20, 40):
    p = r32(0x800513DC+i*4)
    if not 0x80010000 <= p < 0x80070000:
        print(i, hex(p), 'stop')
        break
    start, frames, beats = struct.unpack_from('<3H', exe, p-BASE)
    print(i, hex(p), 'first', start, 'frames', frames, f'{frames/60:.1f}s', 'beats', beats)
print('refs to chart table', [hex(x) for x in refs(0x800513DC)])
for a in refs(0x800513DC):
    print('\n'.join(dis(a-0x60, 44)))
    print('---')
print('\n'.join(dis(0x800260F0, 50)))
for t in (3, 21, 25):
    for i, w in enumerate(words):
        if w == 0x0C000000 | (0x800260F0 >> 2) & 0x3FFFFFF:
            for j in (-2, -1, 1):
                if words[i+j] == 0x24040000 | t:
                    print('call 800260F0 a0', t, hex(BASE+i*4))
                    print('\n'.join(dis(BASE+(i-14)*4, 22)))
