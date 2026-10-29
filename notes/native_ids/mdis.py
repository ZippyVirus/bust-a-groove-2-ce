"""mdis.py MODULE START END : disassemble a prelink module range (Studio addresses)."""
import sys, struct
sys.path.insert(0, 'tools')
import capstone, relayout as R
P = {n: R.ROOT/'BAG2_build/candidate/prelink'/n for n in ('SLUS_011.59','BUST2.BIN')}
manifest, files, mods = R.load(P)
prog = R.Program(mods, fixes=False)
name = sys.argv[1]; a, b = int(sys.argv[2], 16), int(sys.argv[3], 16)
mod = next(m for m in prog.mods if m.name == name)
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)
i0 = (a - mod.base)//4; i1 = (b - mod.base)//4
code = struct.pack('<%dI' % (i1-i0), *mod.W[i0:i1])
for ins in md.disasm(code, a):
    print(f'{ins.address:08X} {ins.mnemonic:8s} {ins.op_str}')
