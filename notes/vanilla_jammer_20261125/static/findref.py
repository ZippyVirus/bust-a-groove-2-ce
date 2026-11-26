"""Find references to an address in the retail exe, Game Flow payload, and a char overlay:
raw words, jal targets and lui/addiu (or ori) pairs.  usage: findref.py <addr> [ovl base ...]"""
import sys, struct
EXE = r'C:/Bust a Groove 2 CE/extracted/USA/SLUS_011.59'
def scan(name, data, base, target):
    lui = {}
    for off in range(0, len(data) - 3, 4):
        a = base + off; w = struct.unpack_from('<I', data, off)[0]
        if w == target: print('%s %08X word' % (name, a))
        if w == (0x0C000000 | ((target >> 2) & 0x3FFFFFF)): print('%s %08X jal' % (name, a))
        if w == (0x08000000 | ((target >> 2) & 0x3FFFFFF)): print('%s %08X j' % (name, a))
        op = w >> 26; rt = (w >> 16) & 31; rs = (w >> 21) & 31; imm = w & 0xFFFF
        if op == 0xF: lui[rt] = (imm << 16, a)
        elif op in (0x9, 0x23, 0x21, 0x25, 0x24, 0x20, 0x2B, 0x29, 0x28, 0xD) and rs in lui:
            hi, la = lui[rs]
            v = (hi + (imm if op == 0xD else (imm - 0x10000 if imm & 0x8000 else imm))) & 0xFFFFFFFF
            if v == target: print('%s %08X lui@%08X op%02X' % (name, a, la, op))
t = int(sys.argv[1], 16)
x = open(EXE, 'rb').read()
scan('exe', x[0x800:], 0x80010000, t)
scan('e4', open('ovl/e4.ovl', 'rb').read(), 0x8008F6C0, t)
args = sys.argv[2:]
for i in range(0, len(args), 2):
    scan(args[i].split('/')[-1], open(args[i], 'rb').read(), int(args[i + 1], 16), t)
