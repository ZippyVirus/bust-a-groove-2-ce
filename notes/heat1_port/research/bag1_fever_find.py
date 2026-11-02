"""Find BAG1's Fever start by the code shape of BAG2's FeverTime_Begin: LoopSfx_FadeDown(0x32, 0x14)
after loading a chart. Prints the routine around each hit. Read-only."""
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
        out.append(f'{at:08X} {words[off//4]:08X} {ins[0].mnemonic} {ins[0].op_str}' if ins else f'{at:08X} {words[off//4]:08X} ?')
    return out


hits = []
for i in range(len(words)-4):
    if words[i] == 0x24040032:            # li a0, 0x32
        for j in range(-3, 4):
            if words[i+j] == 0x24050014:  # li a1, 0x14
                hits.append(BASE+i*4)
print('li a0,0x32 + li a1,0x14:', [hex(x) for x in hits])
for a in hits:
    print('\n'.join(dis(a-0xD0, 0x50)))
    print('-----')
