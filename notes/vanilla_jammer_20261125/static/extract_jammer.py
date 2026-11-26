"""Extract the retail entries the jammer map uses (read-only inputs) and print sha256.
usage: python extract_jammer.py <outdir>
Writes e4.ovl (Game Flow payload), and the P1/P2 character-overlay DBI payloads for Heat (0) and Kitty-N (7)
picked from the exe package table 0x80056778 (u16 per char id, P2 row at +0x24)."""
import sys, os, struct, hashlib, importlib.util
REPO = r'C:/workspace/vanilla-render-20261125'
spec = importlib.util.spec_from_file_location('inv', os.path.join(REPO, 'tools', 'bust2inv.py'))
inv = importlib.util.module_from_spec(spec); spec.loader.exec_module(inv)
BIN = r'C:/Bust a Groove 2 CE/extracted/USA/BUST2.BIN'
EXE = r'C:/Bust a Groove 2 CE/extracted/USA/SLUS_011.59'
out = sys.argv[1]; os.makedirs(out, exist_ok=True)
b = open(BIN, 'rb').read(); x = open(EXE, 'rb').read()
print('BUST2.BIN sha256', hashlib.sha256(b).hexdigest())
print('SLUS_011.59 sha256', hashlib.sha256(x).hexdigest())
top = inv.table(b)
def ent(i): o, s = top[i]; return b[o:o + s]
def u16(a): return struct.unpack_from('<H', x, a - 0x80010000 + 0x800)[0]
def save(name, d, note=''):
    print('%-16s size=0x%-6X sha256=%s %s' % (name, len(d), hashlib.sha256(d).hexdigest(), note))
    open(os.path.join(out, name), 'wb').write(d)
e4 = ent(4); body = struct.unpack_from('<I', e4, 4)[0]
save('e4.bin', e4); save('e4.ovl', e4[12:12 + body], 'Game Flow payload @8008F6C0 body=0x%X' % body)
print('package table 0x80056778 P1:', [u16(0x80056778 + 2 * i) for i in range(18)])
print('package table 0x8005679C P2:', [u16(0x8005679C + 2 * i) for i in range(18)])
for ch, nm in ((0, 'heat'), (7, 'kitty')):
    for side, base in ((0, 0x801CC510), (1, 0x801D3B64)):
        e = u16(0x80056778 + side * 0x24 + 2 * ch)
        d = ent(e)
        k = inv.kind(d)
        if k == 'BPE_':
            d = inv.bpe.decompress(d); k = inv.kind(d)
        t = inv.table(d)
        print('char %d side %d -> entry %d kind %s children %d sha256=%s' % (ch, side, e, k, len(t), hashlib.sha256(ent(e)).hexdigest()))
        for j, (o, s) in enumerate(t):
            c = d[o:o + s]
            if inv.kind(c) == 'DBI_':
                bb, z = struct.unpack_from('<II', c, 4)
                save('%s_p%d_e%d_%d.ovl' % (nm, side + 1, e, j), c[12:12 + bb],
                     'DBI child %d body=0x%X zero=0x%X load %08X..%08X bss..%08X' % (j, bb, z, base, base + bb, base + bb + z))
