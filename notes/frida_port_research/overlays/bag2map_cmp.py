"""bag2map_cmp.py: same emulation for BAG2 USA node-map functions (table 0x80054964, P1, index = char id)."""
import struct, glob, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import bag1map as B
m = open(r'C:\Bust a Groove 2 CE\extracted\USA\SLUS_011.59', 'rb').read()[0x800:]
T = struct.unpack_from('<19I', m, 0x80054964 - 0x80010000)
CHAR_ID = {87: 9, 89: 10, 91: 2, 93: 0, 95: 8, 97: 4, 99: 7, 101: 6, 103: 11, 105: 5, 107: 1, 109: 3,
           111: 14, 113: 12, 115: 17, 117: 16, 119: 15, 121: 13}
for ov, cid in sorted(CHAR_ID.items(), key=lambda x: x[1]):
    img = open(glob.glob(os.path.join(B.HERE, 'bag2', '%d_1_*.bin' % ov))[0], 'rb').read()
    for v in (0, 1):
        mem, st = B.emulate(img, 0x801CC510, T[cid], v, 6)
        L1, L2, ex = B.lists(mem, 0x7CC, 0)
        if v == 0 or (L1, L2, ex) != prev:
            print('id %2d ov %d v%d %s' % (cid, ov, v, st)); print('   +7CC:', B.fmt(L1)); print('   +7EA:', B.fmt(L2))
            if ex: print('   extra:', ex)
        prev = (L1, L2, ex)
