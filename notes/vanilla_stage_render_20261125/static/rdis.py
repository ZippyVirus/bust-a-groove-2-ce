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
    off = start - base
    GTE = {0x01:'RTPS',0x06:'NCLIP',0x0C:'OP',0x10:'DPCS',0x11:'INTPL',0x12:'MVMVA',0x13:'NCDS',0x14:'CDP',
           0x16:'NCDT',0x1B:'NCCS',0x1C:'CC',0x1E:'NCS',0x20:'NCT',0x28:'SQR',0x29:'DCPL',0x2A:'DPCT',
           0x2D:'AVSZ3',0x2E:'AVSZ4',0x30:'RTPT',0x3D:'GPF',0x3E:'GPL',0x3F:'NCCT'}
    for a in range(start, end, 4):
        w = struct.unpack_from('<I', data, a - base)[0]
        if (w >> 25) == 0x25:   # cop2 command
            out.append('%08X: %08X  %-7s sf=%d lm=%d mx=%d v=%d cv=%d' % (a, w, GTE.get(w & 0x3F, 'cop2?%02X' % (w & 0x3F)),
                       (w >> 19) & 1, (w >> 10) & 1, (w >> 17) & 3, (w >> 15) & 3, (w >> 13) & 3))
            continue
        if (w >> 26) == 0x12 and not (w >> 25) & 1:
            rs = (w >> 21) & 0x1F; rt = (w >> 16) & 0x1F; rd = (w >> 11) & 0x1F
            R = ['zero','at','v0','v1','a0','a1','a2','a3','t0','t1','t2','t3','t4','t5','t6','t7','s0','s1','s2','s3','s4','s5','s6','s7','t8','t9','k0','k1','gp','sp','fp','ra']
            nm = {0:'mfc2',2:'cfc2',4:'mtc2',6:'ctc2'}.get(rs)
            if nm:
                out.append('%08X: %08X  %-7s %s, %s%d' % (a, w, nm, R[rt], 'c' if rs in (2,6) else 'd', rd)); continue
        lst = list(md.disasm(data[a - base:a - base + 4], a))
        if not lst:
            out.append('%08X: %08X  .word' % (a, w)); continue
        i = lst[0]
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
