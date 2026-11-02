"""BAG1 charts (table 800513DC) to identify the Fever chart; code around the 82/83 literal; XA track
constants in calls. Read-only."""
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


print('charts 800513DC[]')
for i in range(20):
    p = r32(0x800513DC+i*4)
    if not 0x80010000 <= p < 0x80070000:
        print(i, hex(p), 'stop')
        break
    start, frames, beats = struct.unpack_from('<3H', exe, p-BASE)
    print(i, hex(p), 'first', start, 'frames', frames, f'{frames/60:.1f}s', 'beats', beats)

print('\n'.join(dis(0x80033BF0-0x50, 44)))

# Calls with a constant first argument from 0x20..0x2F or near: XA track shape search
target_counter = collections.Counter()
for i in range(2, len(words)-2):
    w = words[i]
    if w >> 26 == 3:
        for j in (-2, -1, 1):
            x = words[i+j]
            if x >> 16 == 0x2404 and x & 0xFFFF < 0x30:        # li a0, small
                target_counter[(0x80000000 | (w & 0x3FFFFFF) << 2, x & 0xFFFF)] += 1
per = collections.defaultdict(list)
for (t, v), n in target_counter.items():
    per[t].append(v)
for t in sorted(per):
    if len(per[t]) >= 3:
        print(hex(t), sorted(per[t]))
