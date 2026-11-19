"""Disassemble a range of the arcade RAM dump with capstone; resolve lui+imm pairs."""
import struct
import sys
from pathlib import Path

import capstone

ROOT = Path(r'C:/Bust a Groove 2 CE')


def load(name='ram'):
    return (ROOT / 'notes/arcade_debug_20261028' / (name + '.bin')).read_bytes()


def dis(ram, a, b):
    md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)
    hi = {}
    for o in range(a & 0x3FFFFF, b & 0x3FFFFF, 4):
        w = struct.unpack_from('<I', ram, o)[0]
        ins = next(md.disasm(ram[o:o + 4], 0x80000000 + o), None)
        txt = f'{ins.mnemonic} {ins.op_str}' if ins else f'.word {w:08X}'
        note = ''
        op = w >> 26
        rs, rt, imm = (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
        if op == 0x0F:
            hi[rt] = imm << 16
        elif op in (0x09, 0x0D, 0x20, 0x21, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2B) and rs in hi:
            v = (hi[rs] | imm) if op == 0x0D else (hi[rs] + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xFFFFFFFF
            note = f'   ; {v:08X}'
            if 0x80000000 <= v < 0x80400000:
                s = ram[v & 0x3FFFFF:(v & 0x3FFFFF) + 24]
                e = s.find(b'\0')
                if e >= 3 and all(32 <= c < 127 for c in s[:e]):
                    note += f' "{s[:e].decode()}"'
        print(f'{0x80000000 + o:08X}: {w:08X}  {txt}{note}')


if __name__ == '__main__':
    name = sys.argv[1]
    dis(load(name), int(sys.argv[2], 16), int(sys.argv[3], 16))
