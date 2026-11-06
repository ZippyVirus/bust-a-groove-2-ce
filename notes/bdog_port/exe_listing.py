"""Listing of a BAG1 USA exe range (SCUS_942.63, file offset = addr - 0x80010000 + 0x800), lui pairs
resolved. usage: python exe_listing.py START END [exe]. Read-only helper; run from notes/bdog_port."""
import sys, struct, capstone
from capstone import mips
a0, a1 = int(sys.argv[1], 16), int(sys.argv[2], 16)
exe = sys.argv[3] if len(sys.argv) > 3 else '../../extracted/BAG1_USA/SCUS_942.63'
x = open(exe, 'rb').read()
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 + capstone.CS_MODE_LITTLE_ENDIAN); md.detail = True
hi = {}
for a in range(a0, a1, 4):
    o = a - 0x80010000 + 0x800; w = struct.unpack_from('<I', x, o)[0]
    d = list(md.disasm(x[o:o+4], a)); tag = ''
    if not d: print(f'{a:08X}: {w:08X}  .word'); continue
    i = d[0]; ops = i.operands
    if i.mnemonic == 'lui': hi[ops[0].reg] = ops[1].imm << 16
    elif len(ops) >= 2 and i.mnemonic in ('addiu', 'ori') and ops[1].type == mips.MIPS_OP_REG and ops[1].reg in hi:
        v = hi[ops[1].reg] + (ops[2].imm if i.mnemonic == 'addiu' else ops[2].imm & 0xFFFF); tag = f'  ; ={v & 0xFFFFFFFF:08X}'
    elif ops and ops[-1].type == mips.MIPS_OP_MEM and ops[-1].mem.base in hi:
        tag = f'  ; [{(hi[ops[-1].mem.base] + ops[-1].mem.disp) & 0xFFFFFFFF:08X}]'
    print(f'{a:08X}: {w:08X}  {i.mnemonic} {i.op_str}{tag}')
