import json, struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import hiro_jp as H
EX = Path(H.ROOT)/'extracted'
us, jp = (EX/'USA/BUST2.BIN').read_bytes(), (EX/'JPN/BUST2.BIN').read_bytes()
toc = H.table(us)
print('overlay headers (size, bss) and the routine at +0x52C:')
for name, e in (('main P1', 95), ('main P2', 96), ('alt P1', 167), ('alt P2', 168)):
    d = H.children(H.entry(us, toc, e))[1]
    size, bss = struct.unpack_from('<II', d, 4); b = d[12:]
    w = struct.unpack_from('<4I', b, 0x52C)
    zero = []; k = 0
    n = len(b)//4
    while k < n:
        if struct.unpack_from('<I', b, k*4)[0] == 0:
            s = k
            while k < n and struct.unpack_from('<I', b, k*4)[0] == 0: k += 1
            if k-s >= 8: zero.append((hex(s*4), (k-s)))
        else: k += 1
    print(' ', name, hex(size), hex(bss), len(b), [hex(x) for x in w], 'zero runs', zero[:12], 'tail', b[-16:].hex())
# who else references the uncalled neighbours? exe and every overlay in the USA archive, for each load base
UB = 0x801CC510
exe = (EX/'USA/SLUS_011.59').read_bytes()
for f in (0x801CC9E4, 0x801CE57C, 0x801CFA54, 0x801D0238, 0x801D04E4, 0x801D050C, 0x801D05D0):
    jal = struct.pack('<I', 0x0C000000 | (f >> 2) & 0x3FFFFFF); j = struct.pack('<I', 0x08000000 | (f >> 2) & 0x3FFFFFF); ptr = struct.pack('<I', f)
    print(hex(f), 'exe jal', exe.count(jal), 'j', exe.count(j), 'ptr', exe.count(ptr), 'archive jal', us.count(jal), 'ptr', us.count(ptr))
m = json.load(open(ROOT/'patches/ghidra/edits.json'))
for c in m['components']:
    if 'Hiro' in c['name']:
        print(c['name'], len(c.get('changes', [])), c.get('locator'))
