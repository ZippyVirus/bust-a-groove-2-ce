"""BAG1 XA start: from the \\XA\\DANCEXA name pointers to the file table's user, the track routine and
its callers. Read-only."""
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


names = [BASE+at for at in range(0x4C00, 0x4D40) if exe[at:at+4] == b'\\XA\\']
print('names', [hex(a) for a in names], [exe[a-BASE:a-BASE+20].split(b'\0')[0] for a in names])
for n in names:
    print(' pointer words', [hex(BASE+i*4) for i, w in enumerate(words) if w == n], 'direct refs', [hex(x) for x in refs(n)])
tables = sorted({BASE+i*4 for n in names for i, w in enumerate(words) if w == n})
if tables:
    low = tables[0]
    print('table', hex(low), 'refs', [hex(x) for x in refs(low)])
    for a in refs(low):
        print('\n'.join(dis(a-0x50, 44)))
        print('---')
for n in names:
    for a in refs(n):
        print('\n'.join(dis(a-0x30, 30)))
        print('---')
