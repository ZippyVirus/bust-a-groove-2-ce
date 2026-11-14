"""Listing of a BAG2 USA native stage overlay DBI_ (body at 801DB1B8): python b2stage.py DBI.bin > out.lst"""
import struct, sys
import capstone
d = open(sys.argv[1], 'rb').read()[12:]
BASE = 0x801DB1B8
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)
hi = {}
for i in range(0, len(d) & ~3, 4):
    pc = BASE + i; w = struct.unpack_from('<I', d, i)[0]
    op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
    s16 = imm - 0x10000 if imm & 0x8000 else imm
    note = ''
    if op == 15: hi[rt] = imm << 16
    elif op in (9, 13, 32, 33, 35, 36, 37, 40, 41, 43) and rs in hi:
        note = f'  ; -> {(hi[rs] + (s16 if op != 13 else imm)) & 0xFFFFFFFF:08X}'
    L = list(md.disasm(struct.pack('<I', w), pc))
    txt = f'{L[0].mnemonic} {L[0].op_str}' if L else f'.word {w:08x}'
    print(f'{pc:08X}  {w:08x}  {txt}{note}')
    if L and L[0].mnemonic == 'jr' and rs == 31: hi = {}
