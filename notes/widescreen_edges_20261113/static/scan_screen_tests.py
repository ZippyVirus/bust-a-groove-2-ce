import sys, struct
d = open(sys.argv[1], 'rb').read()
base = struct.unpack_from('<I', d, 0x18)[0]; body = d[0x800:]
n = len(body) // 4
w = struct.unpack('<%dI' % n, body[:n * 4])
PROJ = {0x800460AC: 'RotTransPers', 0x800460DC: 'f800460DC', 0x8004627C: 'f8004627C', 0x8004745C: 'f8004745C', 0x8004765C: 'f8004765C'}
starts = [i for i, x in enumerate(w) if (x & 0xFFFF8000) == 0x27BD8000 and base + i * 4 < 0x80045000]
starts.append(n)
for a, b in zip(starts, starts[1:]):
    calls = set(); imms = []
    for k in range(a, min(b, a + 4000)):
        x = w[k]
        if (x >> 26) == 3:
            t = 0x80000000 | ((x & 0x3FFFFFF) << 2)
            if t in PROJ: calls.add(PROJ[t])
        op = x >> 26
        if op in (9, 10, 11) and (x & 0xFFFF) in (0x200, 0x1FF, 0xF0, 0xEF, 0x220, 0x240):
            imms.append('%08X:%s%X' % (base + k * 4, {9: 'addiu ', 10: 'slti ', 11: 'sltiu '}[op], x & 0xFFFF))
    if calls and any('200' in i or '1FF' in i for i in imms):
        print('%08X' % (base + a * 4), sorted(calls), imms)
