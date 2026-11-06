"""Listing of a BAG1 character overlay body (capstone, MIPS32 LE) with lui pairs resolved.
usage: python ovl_listing.py bin/USA_P_SHOPA1.bin 0x801da778 code_start > listing.txt
Function starts = exe table entries + jal targets inside the body. Read-only helper."""
import sys, struct, capstone
from capstone import mips
path, base = sys.argv[1], int(sys.argv[2], 16)
cstart = int(sys.argv[3], 16) if len(sys.argv) > 3 else base
starts = set(int(a, 16) for a in sys.argv[4:])
b = open(path, 'rb').read()
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 + capstone.CS_MODE_LITTLE_ENDIAN)
md.detail = True
end = base + len(b)
ins = []
for off in range(cstart - base, len(b), 4):
    w = struct.unpack_from('<I', b, off)[0]
    d = list(md.disasm(b[off:off+4], base + off))
    ins.append((base + off, w, d[0] if d else None))
for a, w, i in ins:
    if i and i.mnemonic == 'jal':
        t = i.operands[0].imm
        if base <= t < end: starts.add(t)
hi = {}
for a, w, i in ins:
    tag = ''
    if a in starts: print(f'\n;------------------------------ FUN_{a:08X}')
    if i is None:
        print(f'{a:08X}: {w:08X}  .word'); continue
    txt = f'{i.mnemonic} {i.op_str}'
    if i.mnemonic == 'lui':
        hi[i.operands[0].reg] = i.operands[1].imm << 16
    elif i.operands and len(i.operands) >= 2:
        ops = i.operands
        if i.mnemonic in ('addiu', 'ori') and ops[1].type == mips.MIPS_OP_REG and ops[1].reg in hi:
            v = hi[ops[1].reg] + (ops[2].imm if i.mnemonic == 'addiu' else ops[2].imm & 0xFFFF)
            tag = f'  ; ={v & 0xFFFFFFFF:08X}'
            if ops[0].reg != ops[1].reg: hi.pop(ops[0].reg, None)
            else: hi.pop(ops[0].reg, None)
        elif ops[-1].type == mips.MIPS_OP_MEM and ops[-1].mem.base in hi:
            v = hi[ops[-1].mem.base] + ops[-1].mem.disp
            tag = f'  ; [{v & 0xFFFFFFFF:08X}]'
            if ops[0].type == mips.MIPS_OP_REG and ops[0].reg == ops[-1].mem.base and not i.mnemonic.startswith('s'):
                hi.pop(ops[0].reg, None)
        elif ops[0].type == mips.MIPS_OP_REG and ops[0].reg in hi and not i.mnemonic.startswith('s') and not i.mnemonic.startswith('b'):
            hi.pop(ops[0].reg, None)
    if i.mnemonic in ('jr',) or i.mnemonic in ('j',):
        pass
    print(f'{a:08X}: {w:08X}  {txt}{tag}')
