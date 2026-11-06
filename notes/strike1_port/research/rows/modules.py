"""Code modules of retail and of the built candidate.
retail: the executable, rows 2-6 and every DBI_ leaf of the retail archive (all of them are Studio
components, so bases come from the CE manifest; others get base None).
cand: tools/relayout.load(BAG2_build/candidate) (Studio components + native_tables.CODE_ROWS)."""
import json, struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(Path(__file__).resolve().parent))
import dbi_leaves

def manifest_bases():
    import ce_ghidra as g
    m = json.loads(g.MANIFEST.read_text())
    out = {}
    for c in m['components']:
        loc = c['locator']
        if loc.get('kind') == 'overlay' and 'path' in loc:
            out[tuple(loc['path'])] = (c['name'], int(c['base'], 16))
        elif loc.get('kind') == 'overlay' and 'entry' in loc:
            out[(loc['entry'],)] = (c['name'], int(c['base'], 16))
    return out

def retail():
    exe = (ROOT / 'extracted/USA/SLUS_011.59').read_bytes()
    size = struct.unpack_from('<I', exe, 0x1C)[0]
    mods = [('Main Executable', 0x80010000, exe[0x800:0x800 + size])]
    bases = manifest_bases()
    for path, b in dbi_leaves.leaves(ROOT / 'extracted/USA/BUST2.BIN'):
        body = struct.unpack_from('<I', b, 4)[0]
        name, base = bases.get(path, (f'DBI {path}', None))
        mods.append((name + f' {list(path)}', base, b[12:12 + body]))
    return mods

def cand(prelink=False):
    import relayout
    if prelink:
        d = ROOT / 'BAG2_build/candidate/prelink'
        m, files, mods = relayout.load({n: d / n for n in ('SLUS_011.59', 'BUST2.BIN')})
    else:
        m, files, mods = relayout.load(ROOT / 'BAG2_build/candidate')
    return mods

def get(which):
    return {'retail': retail, 'cand': cand, 'prelink': lambda: cand(True)}[which]()

if __name__ == '__main__':
    for n, b, d in (retail() if sys.argv[1:] == ['retail'] else cand()):
        print(n, hex(b) if b else None, len(d))
