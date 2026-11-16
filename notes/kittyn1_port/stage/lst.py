"""Listing of BAG1 USA ST_KITY's DBI_ at 801E17B0 (lui pairs resolved): python lst.py > usa_kity_stage.lst"""
import struct, sys
from pathlib import Path
import capstone
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import bag1_stage_research as R
s = R.Stage('KITY')
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)
hi = {}
for pc in range(R.OLD, R.OLD+s.size, 4):
    w = s.u32(pc)
    op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
    s16 = imm-0x10000 if imm & 0x8000 else imm
    note = ''
    if op == 15:
        hi[rt] = imm << 16
    elif op in (9, 13, 32, 33, 35, 36, 37, 40, 41, 43) and rs in hi:
        note = f'  ; -> {(hi[rs]+(s16 if op != 13 else imm)) & 0xFFFFFFFF:08X}'
    wr = R.reloc.writes(w)
    if wr and op != 15 and not (op == 9 and rs == wr and wr in hi and False):
        hi.pop(wr, None)
    if op == 9 and rs in hi and rt == rs:
        pass
    L = list(md.disasm(struct.pack('<I', w), pc))
    txt = f'{L[0].mnemonic} {L[0].op_str}' if L else f'.word {w:08x}'
    tag = ' <DRAW' if pc == s.draw else ' <INIT' if pc == s.init else ''
    print(f'{pc:08X}  {w:08x}  {txt}{note}{tag}')
    if L and L[0].mnemonic in ('jr',) and rs == 31:
        hi = {}
