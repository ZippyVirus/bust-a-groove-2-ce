"""Byte-pattern scan of whole files for j/jal to the archive readers (catches code in rows that are not
Studio components or CODE_ROWS, e.g. the select-variants package in row 212). rawscan.py FILE..."""
import struct, sys
TARGETS = {0x8001F5E8: 'Archive_StartRead', 0x8001F6C0: 'Archive_LoadEntry', 0x8001F720: 'Archive_Seek'}
for p in sys.argv[1:]:
    b = open(p, 'rb').read()
    toc = None
    if b[:4] == b'DF2_':
        n = struct.unpack_from('<I', b, 4)[0]
        toc = [struct.unpack_from('<II', b, 8 + 8 * i) for i in range(n)]
    for t, name in TARGETS.items():
        for op in (2, 3):
            pat = struct.pack('<I', op << 26 | (t & 0x0FFFFFFF) >> 2)
            i = b.find(pat)
            while i >= 0:
                row = next((r for r, (o, s) in enumerate(toc) if o <= i < o + s), None) if toc else None
                print(f'{p}: {"jal" if op == 3 else "j"} {name} at file {i:#x} row {row} (+{i - toc[row][0]:#x})' if toc and row is not None
                      else f'{p}: {"jal" if op == 3 else "j"} {name} at file {i:#x}')
                i = b.find(pat, i + 1)
