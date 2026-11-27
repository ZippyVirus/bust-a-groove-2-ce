"""Disassemble a range of an executable. usage: dis_exe.py <bag2|bag1> lo-hi ..."""
import capstone, struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
exe = (ROOT/('extracted/USA/SLUS_011.59' if sys.argv[1] == 'bag2' else 'extracted/BAG1_USA/SCUS_942.63')).read_bytes()
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32+capstone.CS_MODE_LITTLE_ENDIAN)
for r in sys.argv[2:]:
    lo, hi = (int(x, 16) for x in r.split('-'))
    for a in range(lo, hi, 4):
        o = a-0x80010000+0x800; L = list(md.disasm(exe[o:o+4], a))
        print('%08X  %s' % (a, f'{L[0].mnemonic} {L[0].op_str}' if L else '.word %08x' % struct.unpack_from('<I', exe, o)[0]))
    print()
