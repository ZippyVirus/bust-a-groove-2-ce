"""Function-level match of BAG1 USA Robo-Z's overlay (P_KITYA1 child 3, 801DA778) against BAG2 Robo-Z's P2
overlay (row 104, 801D3B64), masked opcodes (jal/j targets, lui/immediate low halves). Read-only research helper
(Robo-Z (1G) port, 2026-11-13).

    python fdiff.py BUST2_ROW104_DBI.bin
"""
import difflib
import struct
import sys

E = str(__import__('pathlib').Path(__file__).resolve().parents[3] / 'extracted') + '/'


def kids(b):
    n = struct.unpack_from('<I', b, 4)[0]
    return [b[o:o + s] for o, s in (struct.unpack_from('<II', b, 8 + 8 * i) for i in range(n))]


def load(d, base, entries):
    size = struct.unpack_from('<I', d, 4)[0]
    b = d[12:12 + size] + b'\0' * 4
    ws = [struct.unpack_from('<I', b, o)[0] for o in range(0, size - 3, 4)]
    starts = set(entries)
    for w in ws:
        if w >> 26 == 3:
            t = (w & 0x3ffffff) << 2 | 0x80000000
            if base <= t < base + size:
                starts.add(t)
    for i in range(len(ws) - 2):
        if ws[i] == 0x03E00008:
            starts.add(base + 4 * (i + 2))
    starts = sorted(s for s in starts if base + 0x48 <= s < base + size - 4)
    fns = []
    for k, s in enumerate(starts):
        e = starts[k + 1] if k + 1 < len(starts) else base + 4 * len(ws)
        fns.append((s, [ws[(a - base) // 4] for a in range(s, e, 4)]))
    return fns


def mask(w):
    op = w >> 26
    if op in (2, 3):
        return op << 26
    if op in (15, 9, 13, 35, 43, 33, 37, 41, 32, 36, 40):
        return w & 0xFFFF0000
    return w


def main():
    bag1 = load(kids(open(E + 'BAG1_USA/PLAYER1E/P_ROBOA1.DFS', 'rb').read())[3], 0x801DA778,
                [0x801DA7C0, 0x801DA8B8, 0x801DA9A4, 0x801DACB8, 0x801DAD24])
    bag2 = load(open(sys.argv[1], 'rb').read(), 0x801D3B64,
                [0x801D81FC, 0x801D8314, 0x801D85AC, 0x801D85D4, 0x801D85F4, 0x801D8620])
    for s, ws in bag1:
        best = None
        for t, vs in bag2:
            r = difflib.SequenceMatcher(None, [mask(x) for x in ws], [mask(x) for x in vs], autojunk=False).ratio()
            if best is None or r > best[0]:
                best = (r, t, len(vs))
        print(f'BAG1 {s:08X} {len(ws) * 4:5d}  ~ BAG2 P2 {best[1]:08X} (+{best[1] - 0x801D3B64:#06x}) '
              f'{best[2] * 4:5d}  {best[0]:.2f}')


if __name__ == '__main__':
    main()
