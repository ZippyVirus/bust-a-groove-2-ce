"""Find id comparisons with a literal (default 12) after an lbu of the actor id (+4) in an executable."""
import capstone, struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
which, lit = sys.argv[1], int(sys.argv[2]) if len(sys.argv) > 2 else 12
exe = (ROOT/('extracted/USA/SLUS_011.59' if which == 'bag2' else 'extracted/BAG1_USA/SCUS_942.63')).read_bytes()
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32+capstone.CS_MODE_LITTLE_ENDIAN); md.detail = False; md.skipdata = True
text = exe[0x800:]
ins = list(md.disasm(text, 0x80010000))
for i, x in enumerate(ins):
    if x.mnemonic == 'lbu' and x.op_str.endswith(', 4($s0)') or (x.mnemonic == 'lbu' and ', 4($' in x.op_str):
        win = ins[i+1:i+6]
        if any(y.mnemonic in ('addiu', 'ori') and y.op_str.endswith(f'$zero, {hex(lit) if lit > 9 else lit}') for y in win) or \
           any(y.mnemonic in ('xori',) and y.op_str.endswith(hex(lit)) for y in win):
            print('%08X %s %s | ' % (x.address, x.mnemonic, x.op_str) + ' ; '.join(f'{y.mnemonic} {y.op_str}' for y in win))
