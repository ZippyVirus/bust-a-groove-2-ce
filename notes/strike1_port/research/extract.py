"""Extract BAG1 Strike's DBI_ overlays (JP and USA, A1/B1) and BAG1 Heat's JP one, detect the load base."""
import struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
OUT = Path(__file__).resolve().parent / 'bin'
OUT.mkdir(exist_ok=True)
sys.path.insert(0, str(ROOT / 'notes/frida_port_research/overlays'))
import bag1ovl

def kids(b):
    n = struct.unpack_from('<I', b, 4)[0]
    return [b[o:o + s] for o, s in (struct.unpack_from('<II', b, 8 + 8 * i) for i in range(n))]

FILES = {
    'jp_a1': ROOT / 'extracted/BAG1_JPN/PLAYER1/P_STRIA1.DFS',
    'jp_b1': ROOT / 'extracted/BAG1_JPN/PLAYER1/P_STRIB1.DFS',
    'us_a1': ROOT / 'extracted/BAG1_USA/PLAYER1E/P_STRIA1.DFS',
    'us_b1': ROOT / 'extracted/BAG1_USA/PLAYER1E/P_STRIB1.DFS',
    'jp_heat_a1': ROOT / 'extracted/BAG1_JPN/PLAYER1/P_HEATA1.DFS',
    'us_heat_a1': ROOT / 'extracted/BAG1_USA/PLAYER1E/P_HEATA1.DFS',
}
for name, p in FILES.items():
    ks = kids(p.read_bytes())
    d = next(c for c in ks if c[:4] == b'DBI_')
    hdr = struct.unpack_from('<3I', d, 0)
    body = d[12:12 + hdr[1]]
    (OUT / f'{name}.bin').write_bytes(body)
    base, votes, nj = bag1ovl.detect(body)
    print(name, [hex(x) for x in hdr], 'children', len(ks), [len(k) for k in ks], 'base', hex(base or 0), votes, nj)
