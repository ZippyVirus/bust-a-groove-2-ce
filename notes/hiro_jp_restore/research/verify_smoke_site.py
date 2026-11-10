"""Checks behind the smoke restore: the donor routine is unreachable in every Hiro overlay, sites match, data offsets agree."""
import struct, sys
from pathlib import Path
import capstone as c
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import hiro_jp as H
md = c.Cs(c.CS_ARCH_MIPS, c.CS_MODE_MIPS32 | c.CS_MODE_LITTLE_ENDIAN)
us = (Path(H.ROOT)/'extracted/USA/BUST2.BIN').read_bytes(); toc = H.table(us)
OV = (('C1 P1', 95, 1, 0x801CC510), ('C1 P2', 96, 0, 0x801D3B64), ('C2 P1', 167, 1, 0x801CC510), ('C2 P2', 168, 0, 0x801D3B64))
ROUTINE, DONOR = 0x52C, 0x4D4
for name, e, k, base in OV:
    d = H.children(H.entry(us, toc, e))[k]; size, bss = struct.unpack_from('<II', d, 4); b = d[12:]
    words = struct.unpack(f'<{len(b)//4}I', b[:len(b) & ~3])
    donor = base+DONOR; f = base+ROUTINE; L = lambda a: 0x0C000000 | (a >> 2) & 0x3FFFFFF
    J = lambda a: 0x08000000 | (a >> 2) & 0x3FFFFFF
    lo = donor & 0xFFFF; hi = ((donor+0x8000) >> 16) & 0xFFFF
    la = [base+i*4 for i, w in enumerate(words) if (w & 0xFFFF) == lo and w >> 26 in (9, 13)]
    print(name, f'size {size:#x} bss {bss:#x} routine head {words[ROUTINE//4]:08X} epilogue', [f'{w:08X}' for w in words[(ROUTINE+0x38)//4:(ROUTINE+0x48)//4]])
    print('   donor refs: jal', words.count(L(donor)), 'j', words.count(J(donor)), 'ptr', words.count(donor), 'lo-half', la)
    print('   smoke callees called from here: draw', words.count(L(base+0x920)), 'tex', words.count(L(base+0xF30)))
    print('   archive/exe refs to donor:', us.count(struct.pack('<I', L(donor))), us.count(struct.pack('<I', donor)))
    print('  ', [i.mnemonic+' '+i.op_str for i in md.disasm(b[DONOR:DONOR+88], donor)])
