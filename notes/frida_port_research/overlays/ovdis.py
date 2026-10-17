"""ovdis.py: disassemble an overlay body at a base; mark function starts, list external call targets.
usage: ovdis.py body.bin BASE [out.txt]"""
import sys, struct
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
img = open(sys.argv[1], 'rb').read(); base = int(sys.argv[2], 16)
W = struct.unpack_from('<%dI' % (len(img) // 4), img)
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 + CS_MODE_LITTLE_ENDIAN)
starts = set(); ext = {}
for i, w in enumerate(W):
    if (w & 0xFFFF8000) == 0x27BD8000: starts.add(base + 4 * i)
    if w >> 26 == 3:
        t = 0x80000000 | ((w & 0x3FFFFFF) << 2)
        if base <= t < base + len(img): starts.add(t)
        else: ext.setdefault(t, []).append(base + 4 * i)
out = open(sys.argv[3], 'w') if len(sys.argv) > 3 else sys.stdout
for i in range(len(W)):
    a = base + 4 * i
    if a in starts: out.write('\n---- func %08x\n' % a)
    ins = list(md.disasm(img[4*i:4*i+4], a))
    out.write('%08x: %08x  %s\n' % (a, W[i], ('%s %s' % (ins[0].mnemonic, ins[0].op_str)) if ins else '.word'))
print('external calls:', file=sys.stderr)
for t in sorted(ext): print('  %08x x%d  from %s' % (t, len(ext[t]), ' '.join('%08x' % x for x in ext[t][:6])), file=sys.stderr)
