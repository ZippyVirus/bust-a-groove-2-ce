"""BAG1 Fever flow: code around both Xa_Play(14) sites and a dump argument. Read-only.
    python bag1_fever_find7.py ADDR COUNT [ADDR COUNT ...]"""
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
hi = {}
args = sys.argv[1:]
for k in range(0, len(args), 2):
    a, n = int(args[k], 16), int(args[k+1], 0)
    regs = {}
    for i in range(n):
        at = a+i*4
        off = at-BASE
        ins = list(md.disasm(exe[off:off+4], at))
        note = ''
        w = words[off//4]
        op = w >> 26
        if op == 15:
            regs[(w >> 16) & 31] = (w & 0xFFFF) << 16
        elif op in (9, 32, 33, 35, 36, 37, 40, 41, 43, 34, 38):
            base = (w >> 21) & 31
            if base in regs:
                imm = w & 0xFFFF
                note = f' ; {(regs[base] + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xFFFFFFFF:08X}'
        print(f'{at:08X} {ins[0].mnemonic} {ins[0].op_str}{note}' if ins else f'{at:08X} {w:08X} ?')
    print('=====')
