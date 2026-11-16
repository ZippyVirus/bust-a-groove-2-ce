"""xdis.py <SLUS> <addr> <count>: executable disassembly with GTE transfers and commands named."""
import sys, struct, capstone
exe = open(sys.argv[1], 'rb').read(); a = int(sys.argv[2], 16); n = int(sys.argv[3])
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)
R = 'zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra'.split()
CMD = {0x01: 'RTPS', 0x06: 'NCLIP', 0x0C: 'OP', 0x10: 'DPCS', 0x11: 'INTPL', 0x12: 'MVMVA', 0x13: 'NCDS', 0x14: 'CDP', 0x16: 'NCDT',
       0x1B: 'NCCS', 0x1C: 'CC', 0x1E: 'NCS', 0x20: 'NCT', 0x28: 'SQR', 0x29: 'DCPL', 0x2A: 'DPCT', 0x2D: 'AVSZ3', 0x2E: 'AVSZ4',
       0x30: 'RTPT', 0x3D: 'GPF', 0x3E: 'GPL', 0x3F: 'NCCT'}
for i in range(n):
    pc = a + 4 * i; w = struct.unpack_from('<I', exe, pc - 0x80010000 + 0x800)[0]
    op, rs, rt, rd = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    if op == 0x12 and rs & 0x10: t = f'cop2 {CMD.get(w & 63, hex(w & 63))}'
    elif op == 0x12: t = f"{ {0: 'mfc2', 2: 'cfc2', 4: 'mtc2', 6: 'ctc2'}.get(rs, 'cop2?') } {R[rt]}, ${rd}"
    elif op in (0x32, 0x3A): t = f"{'lwc2' if op == 0x32 else 'swc2'} ${rt}, {struct.unpack('<h', struct.pack('<H', w & 0xFFFF))[0]:#x}({R[rs]})"
    else:
        ins = list(md.disasm(struct.pack('<I', w), pc)); t = f'{ins[0].mnemonic:7} {ins[0].op_str}'.replace('$', '') if ins else f'.word {w:08x}'
    print(f'{pc:08X}  {w:08x}  {t}')
