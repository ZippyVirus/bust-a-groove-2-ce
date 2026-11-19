"""Disassemble a range of a PS-X EXE (linked SLUS) with capstone; resolve lui+imm pairs. Research helper."""
import struct, sys
import capstone
def dis(img, a, b):
    md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)
    hi = {}
    for va in range(a, b, 4):
        o = 0x800 + va - 0x80010000
        w = struct.unpack_from('<I', img, o)[0]
        ins = next(md.disasm(img[o:o + 4], va), None)
        txt = f'{ins.mnemonic} {ins.op_str}' if ins else f'.word {w:08X}'
        op = w >> 26; rs, rt, imm = (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
        note = ''
        if op == 0x0F: hi[rt] = imm << 16
        elif op in (0x09, 0x0D, 0x20, 0x21, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2B) and rs in hi:
            v = (hi[rs] | imm) if op == 0x0D else (hi[rs] + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xFFFFFFFF
            note = f'   ; {v:08X}'
        print(f'{va:08X}: {w:08X}  {txt}{note}')
if __name__ == '__main__':
    dis(open(sys.argv[1], 'rb').read(), int(sys.argv[2], 16), int(sys.argv[3], 16))
