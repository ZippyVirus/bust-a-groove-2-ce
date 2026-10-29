"""Rebuild the review's component images (read-only inputs; writes only to OUT).

Run from the repository root:  python <this> OUT_DIR
Live = Studio baseline + patches/ghidra/edits.json. The stage picker (entry 43,
not a Studio program) and other overlays come from the existing candidate
BUST2.BIN / baselines. Game bytes: keep OUT_DIR outside version control.
"""
import hashlib, json, os, struct, sys
out = sys.argv[1]
os.makedirs(out, exist_ok=True)
w = json.load(open('BAG2_build/generated/ghidra/workspace.json'))
e = json.load(open('patches/ghidra/edits.json'))
base = {c['name']: c for c in w['components']}
for name in ['Main Executable', 'Game Flow', 'Character Select', 'Select Extension',
             'Title and Options', 'Stage Play', 'Mode 1']:
    c = base[name]; b = bytearray(open(c['baseline'], 'rb').read())
    nb = bytearray(b)
    for ec in (x for x in e['components'] if x['name'] == name):
        assert ec['baseline_sha256'] == hashlib.sha256(b).hexdigest(), name
        for ch in ec['changes']:
            o = ch['offset']; old = bytes.fromhex(ch['old']); new = bytes.fromhex(ch['new'])
            assert nb[o:o + len(old)] == old, (name, hex(o))
            nb[o:o + len(new)] = new
    f = os.path.join(out, name.replace(' ', '_'))
    open(f + '.base.bin', 'wb').write(b); open(f + '.live.bin', 'wb').write(nb)
    print(name, 'live sha256', hashlib.sha256(nb).hexdigest())
binf = open('BAG2_build/candidate/files/BUST2.BIN', 'rb').read()
o, s = struct.unpack_from('<II', binf, 8 + 8 * 43)
open(os.path.join(out, 'Picker.live.bin'), 'wb').write(binf[o:o + s])
print('Picker (entry 43) sha256', hashlib.sha256(binf[o:o + s]).hexdigest())
