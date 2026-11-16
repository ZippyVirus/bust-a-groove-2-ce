"""dis.py <exe> <addr> <count>: disassemble words of a PS-X EXE (header 0x800, base 0x80010000)."""
import sys, struct, capstone
exe = open(sys.argv[1], 'rb').read(); a = int(sys.argv[2], 16); n = int(sys.argv[3])
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)
for i in range(n):
    w = exe[a + 4*i - 0x80010000 + 0x800: a + 4*i - 0x80010000 + 0x804]
    ins = list(md.disasm(w, a + 4*i))
    print(f'{a+4*i:08X}  {w[::-1].hex()}  ' + (f'{ins[0].mnemonic:8}{ins[0].op_str}' if ins else '?'))
