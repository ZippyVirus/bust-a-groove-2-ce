"""bag1ids.py: map BAG1 character id -> overlay file by checking which overlay has a function start at each table entry."""
import struct, glob, os
EXE = r'C:\Bust a Groove 2 CE\extracted\BAG1_USA\SCUS_942.63'
m = open(EXE, 'rb').read()[0x800:]
def tbl(a, n=14): return struct.unpack_from('<%dI' % n, m, a - 0x80010000)
TABLES = {'T1_frame': 0x80055924, 'T2_map': 0x80057EC4, 'T3_init': 0x80057F34}
BASE = 0x801DA778
ovs = {os.path.basename(p)[2:6]: open(p, 'rb').read() for p in glob.glob(os.path.join(os.path.dirname(__file__), 'bin', 'P_*A1.bin'))}
def is_start(img, off):
    if off < 0 or off >= len(img): return False
    w = struct.unpack_from('<I', img, off)[0]
    prev = struct.unpack_from('<I', img, off - 8)[0] if off >= 8 else 0x03E00008
    return (w & 0xFFFF8000) == 0x27BD8000 or prev == 0x03E00008 or off == 0
res = {}
for cid in range(14):
    cands = None
    for tn, ta in TABLES.items():
        a = tbl(ta)[cid]
        ok = {n for n, img in ovs.items() if is_start(img, a - BASE)}
        cands = ok if cands is None else cands & ok
    print(cid, sorted(cands), ['%s=%08X' % (tn, tbl(ta)[cid]) for tn, ta in TABLES.items()])
