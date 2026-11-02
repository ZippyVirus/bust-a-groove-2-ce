"""List jal/j sites in every candidate code module that target the given addresses.

Usage: python callers.py ADDR [ADDR...]   (also prints the module map to stderr)
"""
import struct
import sys
from pathlib import Path

MAIN_CHECKOUT = Path(r'C:\Bust a Groove 2 CE')
sys.path.insert(0, str(MAIN_CHECKOUT / 'tools'))
import relayout  # noqa: E402

_, files, modules = relayout.load(MAIN_CHECKOUT / 'BAG2_build/candidate')
want = {int(a, 16) for a in sys.argv[1:]}
for name, base, body in modules:
    print(f'module {name} {base:08X} {len(body)}', file=sys.stderr)
    n = len(body) // 4
    for i, w in enumerate(struct.unpack_from('<%dI' % n, body)):
        if w >> 26 in (2, 3):
            t = ((base + i * 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
            if t in want:
                print(name, hex(base + i * 4), 'jal' if w >> 26 == 3 else 'j', hex(t))
