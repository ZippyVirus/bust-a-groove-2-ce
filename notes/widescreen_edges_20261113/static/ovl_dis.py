import sys, struct
from capstone import *
d = open(sys.argv[1], 'rb').read()
print('hdr', d[:12].hex())
body = d[12:]; base = 0x801DB1B8
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_LITTLE_ENDIAN)
def dis(a, n):
    o = a - base
    for i in md.disasm(body[o:o + n * 4], a):
        print('%08X  %-8s %s' % (i.address, i.mnemonic, i.op_str))
mode = sys.argv[2]
if mode == 'dis':
    dis(int(sys.argv[3], 16), int(sys.argv[4]))
elif mode == 'refs':
    # lui reg,hi ; later insn using lo with same reg -> resolved address in a window
    target_lo = int(sys.argv[3], 16); target_hi = int(sys.argv[4], 16)
    words = struct.unpack('<%dI' % (len(body) // 4), body[:len(body) // 4 * 4])
    for idx, w in enumerate(words):
        if (w >> 26) == 0x0F and (w & 0xFFFF) == target_hi:
            reg = (w >> 16) & 31
            for j in range(idx + 1, min(idx + 24, len(words))):
                x = words[j]
                op = x >> 26
                if ((x >> 21) & 31) == reg and (x & 0xFFFF) in (target_lo & 0xFFFF,) and op in (0x20,0x21,0x23,0x24,0x25,0x28,0x29,0x2B,0x09):
                    print('%08X lui / %08X use op %02X' % (base + idx * 4, base + j * 4, op))
elif mode == 'jals':
    words = struct.unpack('<%dI' % (len(body) // 4), body[:len(body) // 4 * 4])
    from collections import Counter
    c = Counter()
    for w in words:
        if (w >> 26) == 3:
            c[0x80000000 | ((w & 0x3FFFFFF) << 2)] += 1
    for a, n in sorted(c.items()):
        if a < base: print('%08X x%d' % (a, n))
