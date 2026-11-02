"""Linear xref search in an exe: every load/store/addiu with immediate lo(X) whose base register was set
by `lui hi(X)` within the previous 12 instructions. Usage:
  python notes/heat1_port/research/exe_xrefs.py bag1|bag2 ADDR [ADDR...]"""
import struct, sys
from pathlib import Path
import capstone
ROOT = Path(__file__).resolve().parents[3]
EXES = {'bag1': ROOT/'extracted/BAG1_USA/SCUS_942.63', 'bag2': ROOT/'extracted/USA/SLUS_011.59'}
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)


def xrefs(which, addr):
    e = EXES[which].read_bytes()[0x800:]
    hi, lo = ((addr+0x8000) >> 16) & 0xFFFF, addr & 0xFFFF
    out = []
    n = len(e)//4
    for i in range(n):
        w = struct.unpack_from('<I', e, 4*i)[0]
        op = w >> 26
        if op not in (9, 32, 33, 35, 36, 37, 40, 41, 43) or w & 0xFFFF != lo:
            continue
        rs = (w >> 21) & 31
        for k in range(1, 13):
            v = struct.unpack_from('<I', e, 4*(i-k))[0]
            if v >> 26 == 15 and (v >> 16) & 31 == rs:
                if v & 0xFFFF == hi:
                    ins = next(md.disasm(e[4*i:4*i+4], 0x80010000+4*i))
                    out.append((0x80010000+4*i, f'{ins.mnemonic} {ins.op_str}'))
                break
    return out


if __name__ == '__main__':
    which = sys.argv[1]
    for a in sys.argv[2:]:
        for pc, t in xrefs(which, int(a, 16)):
            print(f'{a} {pc:08X} {t}')
