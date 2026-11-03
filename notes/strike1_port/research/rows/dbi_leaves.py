"""Every DBI_ code block in a BUST2.BIN (recursive through DFS_), with its path and size."""
import struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[4]

def kids(b):
    n = struct.unpack_from('<I', b, 4)[0]
    return [b[o:o + s] for o, s in (struct.unpack_from('<II', b, 8 + 8 * i) for i in range(n))]

def walk(b, path, out):
    if b[:4] == b'DBI_':
        out.append((tuple(path), b))
    elif b[:4] in (b'DFS_', b'DF2_'):
        for i, k in enumerate(kids(b)):
            walk(k, path + [i], out)

def leaves(p):
    out = []
    for i, r in enumerate(kids(Path(p).read_bytes())):
        walk(r, [i], out)
    return out

if __name__ == '__main__':
    p = sys.argv[1] if len(sys.argv) > 1 else ROOT / 'extracted/USA/BUST2.BIN'
    for path, b in leaves(p):
        body, bss = struct.unpack_from('<II', b, 4)
        print(path, hex(body), hex(bss))
