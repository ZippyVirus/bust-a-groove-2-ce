"""BAG1: the user of the XA file locations 80097A48 (track start), its callers and their track values."""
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
            for j in range(1, 40):
                if i+j >= len(words):
                    break
                x = words[i+j]
                if (x & 0xFFFF) == lo and (x >> 21) & 31 == reg and x >> 26 in (9, 32, 33, 35, 36, 37, 40, 41, 43):
                    out.append(BASE+(i+j)*4)
                    break
    return out


def start_of(a):
    i = (a-BASE)//4
    while i > 0:
        w = words[i]
        if w >> 16 == 0x27BD and w & 0x8000:
            return BASE+i*4
        i -= 1
    return 0


seen = set()
for a in refs(0x80097A48):
    fn = start_of(a)
    print('ref', hex(a), 'in', hex(fn))
    if fn in seen or fn == 0x8003C664:
        continue
    seen.add(fn)
    print('\n'.join(dis(fn, 30)))
    sites = [BASE+i*4 for i, w in enumerate(words) if w == 0x0C000000 | (fn >> 2) & 0x3FFFFFF]
    print('callers', [hex(s) for s in sites])
    for s in sites:
        print('\n'.join(dis(s-0x2C, 14)))
        print('--')
