"""Extract the retail archive entries this lifecycle map uses and print headers + sha256 (read-only inputs).
usage: python extract.py <outdir> [entry ...]   (entries 0..11 always; listed entries also per child)"""
import sys, os, struct, hashlib, importlib.util
REPO = r'C:/workspace/vanilla-render-20261125'
spec = importlib.util.spec_from_file_location('inv', os.path.join(REPO, 'tools', 'bust2inv.py'))
inv = importlib.util.module_from_spec(spec); spec.loader.exec_module(inv)
BIN = r'C:/Bust a Groove 2 CE/extracted/USA/BUST2.BIN'
out = sys.argv[1]; os.makedirs(out, exist_ok=True)
b = open(BIN, 'rb').read()
top = inv.table(b)
def ent(i): o, s = top[i]; return b[o:o + s]
def show(name, d):
    h = hashlib.sha256(d).hexdigest()
    k = inv.kind(d)
    extra = ''
    if k == 'DBI_':
        body, third = struct.unpack_from('<II', d, 4)
        extra = 'body=0x%X third=0x%X' % (body, third)
        open(os.path.join(out, name.replace('/', '_') + '.ovl'), 'wb').write(d[12:12 + body])   # installed bytes
    elif k in ('DF2_', 'DFS_'):
        extra = 'children=%d' % len(inv.table(d) or [])
    print('%-12s %-10s size=0x%-7X %-28s sha256=%s' % (name, k, len(d), extra, h))
    open(os.path.join(out, name.replace('/', '_') + '.bin'), 'wb').write(d)
print('BUST2.BIN top entries:', len(top), 'TOC offsets of 0..11:', [hex(top[i][0]) for i in range(12)])
for i in range(0, 12):
    show('e%d' % i, ent(i))
for i in [int(x) for x in sys.argv[2:]]:
    d = ent(i); show('e%d' % i, d)
    t = inv.table(d) if inv.kind(d) in ('DFS_', 'DF2_') else None
    if t:
        for j, (o, s) in enumerate(t):
            show('e%d/%d' % (i, j), d[o:o + s])
