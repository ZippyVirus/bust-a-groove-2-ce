"""Disassemble the untouched USA executable (or a DBI overlay payload) with capstone.

usage: rdis.py exe <addr> [end|+count]        retail SLUS_011.59 from extracted/USA (read-only)
       rdis.py ovl <file> <base> <addr> [end]  overlay payload loaded at <base>
Resolves lui/addiu|lw|sw pairs into absolute addresses and marks function ends (jr ra + delay slot).
"""
import sys, struct, capstone
ROOT = r'C:/Bust a Groove 2 CE/extracted/USA/SLUS_011.59'

def load_exe(path=ROOT):
    d = open(path, 'rb').read()
    base = struct.unpack_from('<I', d, 0x18)[0]
    return base, d[0x800:]

def dis(base, data, start, end):
    md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 + capstone.CS_MODE_LITTLE_ENDIAN)
    md.detail = False
    lui = {}
    out = []
    def stream():
        a = start
        while a < end:
            got = False
            for i in md.disasm(data[a - base:end - base], a):
                got = True
                yield i
                a = i.address + 4
            if a < end:
                yield ('word', a); a += 4
    for i in stream():
        if isinstance(i, tuple):
            out.append('%08X: %08X  .word' % (i[1], struct.unpack_from('<I', data, i[1] - base)[0])); lui.clear(); continue
        note = ''
        ops = i.op_str.replace('$', '')
        if i.mnemonic == 'lui':
            r, v = [x.strip() for x in ops.split(',')]
            lui[r] = int(v, 0) << 16
        elif i.mnemonic in ('addiu', 'ori') and ops.count(',') == 2:
            d_, s, v = [x.strip() for x in ops.split(',')]
            if s in lui:
                iv = int(v, 0)
                if i.mnemonic == 'addiu' and iv >= 0x8000 and not v.startswith('-'): iv -= 0x10000
                note = '; =%08X' % ((lui[s] + iv) & 0xFFFFFFFF)
        elif '(' in ops and i.mnemonic[0] in 'ls':
            try:
                d_, rest = ops.split(',', 1)
                imm, reg = rest.strip().rstrip(')').split('(')
                if reg in lui:
                    note = '; [%08X]' % ((lui[reg] + int(imm, 0)) & 0xFFFFFFFF)
            except ValueError:
                pass
        out.append('%08X: %08X  %-7s %s %s' % (i.address, struct.unpack('<I', i.bytes)[0], i.mnemonic, ops, note))
    return out

if __name__ == '__main__':
    if sys.argv[1] == 'exe':
        base, data = load_exe()
        a = int(sys.argv[2], 16)
        e = sys.argv[3] if len(sys.argv) > 3 else '+64'
        e = a + 4 * int(e[1:]) if e.startswith('+') else int(e, 16)
    else:
        data = open(sys.argv[2], 'rb').read(); base = int(sys.argv[3], 16)
        a = int(sys.argv[4], 16); e = sys.argv[5] if len(sys.argv) > 5 else '+64'
        e = a + 4 * int(e[1:]) if e.startswith('+') else int(e, 16)
    print('\n'.join(dis(base, data, a, e)))
