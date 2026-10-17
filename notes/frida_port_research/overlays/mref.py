"""mref.py: find code references (lui hi + addiu/lw/sw lo) to data addresses in a PS-X EXE; also disassemble.
usage: mref.py exe refs ADDR [ADDR...]       (matches ADDR exactly or within +range via --range N)
       mref.py exe dis ADDR [COUNT]
       mref.py exe calls ADDR                (jal sites calling ADDR)
       mref.py exe func ADDR                 (start of function containing ADDR, by prologue scan)"""
import sys, struct
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN

def load(path):
    b = open(path, 'rb').read()
    base = struct.unpack_from('<I', b, 0x18)[0]
    return base, b[0x800:]

def words(img): return struct.unpack_from('<%dI' % (len(img) // 4), img)

def funcstart(W, base, addr):
    i = (addr - base) // 4
    while i > 0:
        if (W[i] & 0xFFFF8000) == 0x27BD8000: return base + 4 * i
        i -= 1

def refs(W, base, targets, rng=0):
    out = []
    his = {}
    for i, w in enumerate(W):
        op = w >> 26
        if op == 0x0F: his[(w >> 16) & 31] = (w & 0xFFFF) << 16; continue
        if op in (0x09, 0x23, 0x2B, 0x21, 0x25, 0x20, 0x24, 0x28, 0x29):
            rs = (w >> 21) & 31
            if rs in his:
                imm = w & 0xFFFF; imm -= 0x10000 if imm & 0x8000 else 0
                v = (his[rs] + imm) & 0xFFFFFFFF
                for t in targets:
                    if t <= v <= t + rng: out.append((base + 4 * i, v, t))
        # crude: forget hi regs at function boundaries
        if w == 0x03E00008: his = {}
    return out

def dis(img, base, addr, n):
    md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 + CS_MODE_LITTLE_ENDIAN)
    o = addr - base
    for ins in md.disasm(img[o:o + 4 * n], addr):
        print('%08x: %s %s' % (ins.address, ins.mnemonic, ins.op_str))

if __name__ == '__main__':
    base, img = load(sys.argv[1]); W = words(img); cmd = sys.argv[2]
    rng = int(sys.argv[sys.argv.index('--range') + 1], 0) if '--range' in sys.argv else 0
    args = [a for a in sys.argv[3:] if not a.startswith('--') and a != str(rng)]
    if cmd == 'refs':
        for a, v, t in refs(W, base, [int(x, 16) for x in args], rng):
            print('%08x -> %08x  (func %08x)' % (a, v, funcstart(W, base, a) or 0))
    elif cmd == 'dis':
        dis(img, base, int(args[0], 16), int(args[1]) if len(args) > 1 else 40)
    elif cmd == 'calls':
        for x in args:
            t = int(x, 16); enc = 0x0C000000 | ((t & 0x0FFFFFF) >> 2)
            for i, w in enumerate(W):
                if w == enc: print('%08x calls %08x (func %08x)' % (base + 4 * i, t, funcstart(W, base, base + 4 * i)))
    elif cmd == 'func':
        print('%08x' % funcstart(W, base, int(args[0], 16)))
