"""Every jal to the archive readers (and found wrappers) and every reference to the TOC globals, in
every code module of retail and of the built candidate.  callers.py [retail|cand] [ctx]"""
import struct, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import modules
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 + CS_MODE_LITTLE_ENDIAN)

TARGETS = {0x8001F5E8: 'Archive_StartRead', 0x8001F6C0: 'Archive_LoadEntry', 0x8001F720: 'Archive_Seek'}
EXTRA = {int(a, 16): 'arg' for a in sys.argv[3:]}
TARGETS.update(EXTRA)

def scan(mods, ctx):
    for name, base, data in mods:
        W = struct.unpack_from(f'<{len(data) // 4}I', data)
        b = base or 0
        for i, w in enumerate(W):
            hit = None
            if w >> 26 == 3:
                t = 0x80000000 | (w & 0x3FFFFFF) << 2
                if t in TARGETS:
                    hit = f'jal {TARGETS[t]} {t:08X}'
            elif w >> 26 == 2:
                t = 0x80000000 | (w & 0x3FFFFFF) << 2
                if t in TARGETS:
                    hit = f'j (tail) {TARGETS[t]}'
            # TOC globals: lui x,0x8006 ; then a -0x1810 / -0x1808 / -0x1828 offset
            elif w >> 26 in (0x23, 0x09, 0x2B) and (w & 0xFFFF) in (0xE7F0, 0xE7F8, 0xE7FC):
                rs = (w >> 21) & 31
                for k in range(i - 1, max(-1, i - 12), -1):
                    x = W[k]
                    if x >> 26 == 0x0F and (x >> 16) & 31 == rs:
                        if x & 0xFFFF == 0x8006:
                            hit = f'TOC ref {0x80060000 - 0x10000 + (w & 0xFFFF):08X} op {w >> 26:#x}'
                        break
            if hit:
                print(f'{name} @ {b + 4 * i:08X}: {hit}')
                if ctx:
                    lo = max(0, i - ctx)
                    for ins in md.disasm(data[4 * lo:4 * (i + 3)], b + 4 * lo):
                        print(f'      {ins.address:08X}  {ins.mnemonic:8} {ins.op_str}')

if __name__ == '__main__':
    which = sys.argv[1] if len(sys.argv) > 1 else 'cand'
    ctx = int(sys.argv[2]) if len(sys.argv) > 2 else 0
    scan(modules.get(which), ctx)
