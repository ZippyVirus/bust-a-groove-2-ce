"""Who references an address range? Research helper (arcade songs, 2026-11-18).

Scans the linked SLUS and every DBI_ overlay of BUST2.BIN of a built candidate for
  - 32-bit words inside the range (pointer tables),
  - lui + addiu/ori/load/store pairs (same base register, within 96 bytes) forming an address inside it,
  - j/jal targets inside it (exe only; data words look like jumps in overlays).
Overlays are reported by their DFS path; their link base is unknown here, so only absolute references count.

    python ref_scan.py <candidate dir> <lo> <hi> [<lo> <hi> ...]
"""
import struct
import sys
from pathlib import Path


def blobs(cand):
    exe = (cand / 'files/SLUS_011.59').read_bytes()
    bin_ = (cand / 'files/BUST2.BIN').read_bytes()
    out = [('exe', 0x80010000, exe[0x800:])]

    def walk(b, path):
        if b[:4] == b'DFS_':
            for i in range(struct.unpack_from('<I', b, 4)[0]):
                o, n = struct.unpack_from('<II', b, 8 + 8 * i)
                walk(b[o:o + n], path + [i])
        elif b[:4] == b'DBI_':
            out.append((f'dbi{path}', None, b[12:12 + struct.unpack_from('<I', b, 4)[0]]))
    for i in range(struct.unpack_from('<I', bin_, 4)[0]):
        o, n = struct.unpack_from('<II', bin_, 8 + 8 * i)
        if o + n <= len(bin_):
            walk(bin_[o:o + n], [i])
    return out


def scan(cand, ranges):
    hits = []
    for name, base, b in blobs(cand):
        lui = {}
        for o in range(0, len(b) - 3, 4):
            w = struct.unpack_from('<I', b, o)[0]
            where = f'{base + o:08X}' if base else hex(o)
            for lo, hi in ranges:
                if lo <= w < hi:
                    hits.append((name, where, 'word', w))
            op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
            if base and op in (2, 3):
                t = 0x80000000 | (w & 0x3FFFFFF) << 2
                for lo, hi in ranges:
                    if lo <= t < hi:
                        hits.append((name, where, 'jal' if op == 3 else 'j', t))
            if op == 0xF:
                lui[rt] = (imm << 16, o)
            elif op in (9, 0xD, 0x20, 0x21, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2B) and rs in lui and o - lui[rs][1] < 96:
                sx = imm - 0x10000 if imm & 0x8000 else imm
                v = (lui[rs][0] + (imm if op == 0xD else sx)) & 0xFFFFFFFF
                for lo, hi in ranges:
                    if lo <= v < hi:
                        hits.append((name, where, 'pair', v))
    return hits


if __name__ == '__main__':
    cand = Path(sys.argv[1])
    a = [int(x, 16) for x in sys.argv[2:]]
    for h in scan(cand, list(zip(a[::2], a[1::2]))):
        print(h[0], h[1], h[2], f'{h[3]:08X}')
