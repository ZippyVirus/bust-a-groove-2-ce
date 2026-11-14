"""Disassemble BAG1 USA SCUS_942.63 (or JP) ranges with lui pairs resolved: python b1dis.py ADDR [COUNT] [--jp]
   python b1dis.py --find HEXWORD-PATTERN ... ; --refs ADDR finds lui/addiu pairs (approximate) referencing ADDR."""
import struct, sys
from pathlib import Path
import capstone
ROOT = Path(__file__).resolve().parents[3]
jp = '--jp' in sys.argv
args = [a for a in sys.argv[1:] if a != '--jp']
p = ROOT/'extracted'/('BAG1_JPN/SLPS_012.32' if jp else 'BAG1_USA/SCUS_942.63')
d = p.read_bytes()
LOAD = struct.unpack_from('<I', d, 0x18)[0]
body = d[0x800:]
def u32(a): return struct.unpack_from('<I', body, a-LOAD)[0]
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)
def dis(a, n):
    hi = {}
    for pc in range(a, a+4*n, 4):
        w = u32(pc); op, rs, rt, imm = w>>26, (w>>21)&31, (w>>16)&31, w&0xFFFF
        s16 = imm-0x10000 if imm & 0x8000 else imm
        note = ''
        if op == 15: hi[rt] = imm << 16
        elif op in (9,13,32,33,35,36,37,40,41,43) and rs in hi:
            note = f'  ; -> {(hi[rs]+(s16 if op!=13 else imm))&0xFFFFFFFF:08X}'
        L = list(md.disasm(struct.pack('<I', w), pc))
        txt = f'{L[0].mnemonic} {L[0].op_str}' if L else f'.word {w:08x}'
        print(f'{pc:08X}  {w:08x}  {txt}{note}')
def refs(t):
    hi_t = (t + 0x8000) >> 16; lo = t & 0xFFFF
    end = LOAD + len(body)
    for pc in range(LOAD, end-4, 4):
        w = u32(pc)
        if w >> 26 == 15 and (w & 0xFFFF) == hi_t:
            r = (w>>16)&31
            for q in range(pc+4, min(pc+64, end-4), 4):
                v = u32(q)
                if (v>>21)&31 == r and (v & 0xFFFF) == lo and v>>26 in (9,13,32,33,35,36,37,40,41,43):
                    print(f'{pc:08X} .. {q:08X}'); break
if args[0] == '--refs':
    for a in args[1:]: print('refs', a); refs(int(a,16))
else:
    dis(int(args[0],16), int(args[1]) if len(args)>1 else 40)
