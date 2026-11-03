"""Align the JP and USA Strike overlays (normalized: overlay addresses -> offsets, exe call targets via
the call map) and print the differing regions."""
import difflib, re, struct, sys
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 + CS_MODE_LITTLE_ENDIAN)
JP, US = 0x801D5888, 0x801DA778
CALLS = {0x8001b84c: 0x8001ded8, 0x8003224c: 0x800350e4, 0x80032bdc: 0x80035a30, 0x8004662c: 0x8004a5bc,
         0x80046e8c: 0x8004ae2c, 0x8004704c: 0x8004affc, 0x800470dc: 0x8004b08c, 0x800474cc: 0x8004b47c,
         0x80047fdc: 0x8004bf7c, 0x80049adc: 0x8004d044, 0x8004c758: 0x800500fc}
def lines(path, base, jp):
    b = open(path, 'rb').read()
    out = []
    for i in range(len(b) // 4):
        a = base + 4 * i
        ins = list(md.disasm(b[4*i:4*i+4], a))
        t = f'{ins[0].mnemonic} {ins[0].op_str}' if ins else f'.word {struct.unpack_from("<I", b, 4*i)[0]:08x}'
        def rep(m):
            v = int(m.group(0), 16)
            if base <= v < base + len(b) + 0x800:
                return f'@{v - base:x}'
            if jp and v in CALLS:
                return f'{CALLS[v]:x}'
            return m.group(0)
        t = re.sub(r'0x[0-9a-f]{8}', rep, t)
        out.append((a, t))
    return out
j = lines('bin/jp_a1.bin', JP, True)
u = lines('bin/us_a1.bin', US, False)
sm = difflib.SequenceMatcher(None, [t for a, t in j], [t for a, t in u], autojunk=False)
for tag, i1, i2, k1, k2 in sm.get_opcodes():
    if tag == 'equal':
        print(f'== JP {j[i1][0]:08x}..{j[i2-1][0]:08x}  US {u[k1][0]:08x}..{u[k2-1][0]:08x}  ({i2-i1})')
        continue
    print(f'-- {tag} JP {i1*4:#x}..{i2*4:#x} US {k1*4:#x}..{k2*4:#x}')
    for a, t in j[i1:i2]:
        print(f'   JP {a:08x}  {t}')
    for a, t in u[k1:k2]:
        print(f'   US {a:08x}  {t}')

if len(sys.argv) > 1 and sys.argv[1] == 'struct':
    norm = lambda t: re.sub(r'-?0x[0-9a-f]+|@[0-9a-f]+|\b\d+\b', 'N', t)
    sm = difflib.SequenceMatcher(None, [norm(t) for a, t in j], [norm(t) for a, t in u], autojunk=False)
    print('\n######## structural')
    for tag, i1, i2, k1, k2 in sm.get_opcodes():
        if tag == 'equal':
            imm = [(j[i1+x], u[k1+x]) for x in range(i2 - i1) if j[i1+x][1] != u[k1+x][1]]
            print(f'== JP {j[i1][0]:08x}..{j[i2-1][0]:08x}  US {u[k1][0]:08x}..{u[k2-1][0]:08x}  ({i2-i1}), {len(imm)} immediates differ')
            for (a, t), (b, s) in imm:
                print(f'      {a:08x} {t:40s} | {b:08x} {s}')
            continue
        print(f'-- {tag} JP {i1*4:#x}..{i2*4:#x} US {k1*4:#x}..{k2*4:#x}')
        for a, t in j[i1:i2]:
            print(f'   JP {a:08x}  {t}')
        for a, t in u[k1:k2]:
            print(f'   US {a:08x}  {t}')
