import sys, struct
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
from jp_usa_map import JP, US, BAG2, w
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 + CS_MODE_LITTLE_ENDIAN)
EXE = {'jp': JP, 'us': US, 'b2': BAG2}
def dis(exe, a, n):
    out = []
    for k in range(n):
        x = w(exe, a + 4 * k)
        ins = list(md.disasm(struct.pack('<I', x), a + 4 * k))
        out.append(f'{a+4*k:08x} {x:08x} {ins[0].mnemonic + " " + ins[0].op_str if ins else ".word"}')
    return out
ea, a, eb, b, n = sys.argv[1], int(sys.argv[2], 16), sys.argv[3], int(sys.argv[4], 16), int(sys.argv[5])
for l, r in zip(dis(EXE[ea], a, n), dis(EXE[eb], b, n)):
    print(f'{l:55s} | {r}')
