import sys, struct
d = open(sys.argv[1], 'rb').read(); body = d[12:]; base = 0x801DB1B8
n = len(body) // 4
w = struct.unpack('<%dI' % n, body[:n * 4])
names = {0x8004AE6C:'SetPolyFT4',0x8004AD9C:'SetSemiTrans',0x800460AC:'RotTransPers',0x8002DB48:'Spr3D_a',0x8002DDE4:'Spr3D_FT4',
 0x8002E2E4:'Spr3D_bottom',0x80045F4C:'SetRotMatrix',0x80045FDC:'SetTransMatrix',0x800482F4:'f800482F4',0x80046AEC:'f80046AEC',
 0x80046C8C:'f80046C8C',0x8004627C:'f8004627C',0x800460DC:'f800460DC',0x8004AEAC:'f8004AEAC',0x8004B5DC:'rand',0x8004745C:'f8004745C',
 0x8004765C:'f8004765C',0x80045E0C:'f80045E0C',0x8004572C:'f8004572C',0x8004588C:'f8004588C',0x8004540C:'f8004540C',0x80046E2C:'f80046E2C'}
starts = [i for i, x in enumerate(w) if (x & 0xFFFF8000) == 0x27BD8000]   # addiu sp,sp,-N
starts.append(n)
for a, b in zip(starts, starts[1:]):
    calls = {}; imms = set(); gte = 0
    for x in w[a:b]:
        if (x >> 26) == 3:
            t = 0x80000000 | ((x & 0x3FFFFFF) << 2)
            if t < base: calls[names.get(t, '%08X' % t)] = calls.get(names.get(t, '%08X' % t), 0) + 1
        if (x >> 26) in (9, 13) and (x & 0xFFFF) in (0x200, 0x1FF, 0x100, 0xF0, 0xEF, 0x140, 0x280, 0x1FE, 0x78):
            imms.add(hex(x & 0xFFFF))
        if (x >> 25) == 0x25: gte += 1
    if any(k in calls for k in ('SetPolyFT4', 'Spr3D_a', 'Spr3D_FT4', 'Spr3D_bottom', 'RotTransPers', 'f800460DC', 'f8004627C')) or gte:
        print('%08X..%08X' % (base + a * 4, base + b * 4), calls, 'imm', sorted(imms), 'gteops', gte)
