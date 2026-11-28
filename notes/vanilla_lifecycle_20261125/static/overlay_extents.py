"""Code/data/BSS extents of every retail overlay the scene loader can install (read-only).
Character packages: tables 80056778 (P1 costume0, P2 costume0, P1 costume1, P2 costume1; 18 ids each);
stages: 80056958 (13 + Pander variants 80056974). Prints [base, base+body) and BSS [.., +bss)."""
import struct, importlib.util, os, hashlib
REPO = r'C:/workspace/vanilla-render-20261125'
spec = importlib.util.spec_from_file_location('inv', os.path.join(REPO, 'tools', 'bust2inv.py'))
inv = importlib.util.module_from_spec(spec); spec.loader.exec_module(inv)
b = open(r'C:/Bust a Groove 2 CE/extracted/USA/BUST2.BIN', 'rb').read(); top = inv.table(b)
x = open(r'C:/Bust a Groove 2 CE/extracted/USA/SLUS_011.59', 'rb').read()
H = lambda a: struct.unpack_from('<H', x, 0x800 + a - 0x80010000)[0]
def ent(i): o, s = top[i]; return b[o:o + s]
def dbi_child(e):
    d = ent(e); t = inv.table(d)
    for j, (o, s) in enumerate(t):
        if d[o:o+4] == b'DBI_':
            body, bss = struct.unpack_from('<II', d, o + 4); return j, body, bss, hashlib.sha256(d[o:o+s]).hexdigest()[:16]
P1, P2, ST = 0x801CC510, 0x801D3B64, 0x801DB1B8
worst = {}
for slot, base, off in (('P1', P1, 0), ('P2', P2, 0x24)):
    for cos in (0, 1):
        for cid in range(18):
            e = H(0x80056778 + cos * 0x48 + off + 2 * cid)
            j, body, bss, h = dbi_child(e)
            end = base + body + bss
            worst[slot] = max(worst.get(slot, 0), end)
            print('%s cos%d id%-2d entry %3d /%d  code+data %08X..%08X  bss ..%08X  sha %s' % (slot, cos, cid, e, j, base, base + body, end, h))
for k in range(13):
    e = H(0x80056958 + 2 * k)
    if e == 0: continue
    j, body, bss, h = dbi_child(e)
    print('stage %2d entry %3d /%d  code+data %08X..%08X  bss ..%08X  sha %s' % (k, e, j, ST, ST + body, ST + body + bss, h))
    worst['stage'] = max(worst.get('stage', 0), ST + body + bss)
for k in range(3):
    e = H(0x80056974 + 2 * k); j, body, bss, h = dbi_child(e)
    print('pander variant %d entry %3d  ..%08X' % (k, e, ST + body + bss)); worst['stage'] = max(worst['stage'], ST + body + bss)
print('worst ends:', {k: '%08X' % v for k, v in worst.items()}, ' P2 base %08X stage base %08X' % (P2, ST))
