"""bag1ovl.py: extract BAG1 character DBI_ overlays (child 3 of P_xxxx[AB][13].DFS), detect load base."""
import struct, sys, os, glob
ROOT = r'C:\Bust a Groove 2 CE\extracted\BAG1_USA'
def child(path, i):
    b = open(path, 'rb').read()
    o, s = struct.unpack_from('<II', b, 8 + 8 * i)
    return b[o:o + s]
def find_dbi(path):
    b = open(path, 'rb').read(); n = struct.unpack_from('<I', b, 4)[0]
    for i in range(n):
        o, s = struct.unpack_from('<II', b, 8 + 8 * i)
        if b[o:o+4] == b'DBI_': return b[o:o+s]
def detect(body, lo=0x80080000, hi=0x80200000):
    W = struct.unpack_from('<%dI' % (len(body)//4), body)
    pro = {4*i for i, w in enumerate(W) if (w & 0xFFFF8000) == 0x27BD8000}
    jals = [0x80000000 | ((w & 0x3FFFFFF) << 2) for w in W if w >> 26 == 3]
    votes = {}
    for t in jals:
        for p in pro:
            b = t - p
            if lo <= b < hi: votes[b] = votes.get(b, 0) + 1
    if not votes: return None, 0, len(jals)
    base = max(votes, key=votes.get); return base, votes[base], len(jals)
if __name__ == '__main__':
    out = sys.argv[1] if len(sys.argv) > 1 else None
    for p in sorted(glob.glob(ROOT + r'\PLAYER[13]E\*.DFS')):
        d = find_dbi(p)
        hdr = struct.unpack_from('<3I', d, 0)
        body = d[12:]
        base, sc, nj = detect(body)
        print(os.path.basename(p), len(d), 'body', hdr[1], 'w3', hdr[2], 'base %08X' % base if base else None, sc, nj)
        if out:
            open(os.path.join(out, os.path.basename(p)[:-4] + '.bin'), 'wb').write(body)
