"""Cold boot and compare the RAM directory with the file's 8-byte entries, row by row, and the image's freed RAM
with the executable. Proves Archive_OpenToc's conversion at runtime on the image under test."""
import os
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('STRIKE1_MCP_URL', 'http://127.0.0.1:2361/mcp')
sys.path.insert(0, str(ROOT/'notes/css_variants_20261101/runtime'))
from css import *            # noqa: F401,F403
import drv
sys.path.insert(0, str(ROOT/'tools'))
import archive_dir as D

image = Path(os.environ['BAG2CE_CANDIDATE'])
data = (image/'files/BUST2.BIN').read_bytes()
exe = (image/'files/SLUS_011.59').read_bytes()
count, rows = D.read_header(data)
boot(speed=2)
time.sleep(6)
ram = rt(D.DIR_START, D.RAM_ROWS * 4)
bad = []
for i in range(D.RAM_ROWS):
    sector, size16 = struct.unpack_from('<HH', ram, i * 4)
    want = (rows[i][0] >> 11, (rows[i][1] + 15) >> 4) if i < count else (0, 0)
    if (sector, size16) != want:
        bad.append((i, sector, size16, want))
print(('PASS' if not bad else 'FAIL'), f'directory: {count} rows compared with the file, {len(bad)} differ', bad[:5])
freed = rt(D.FREED_START, D.FREED_END - D.FREED_START)
wanted = exe[0x800 + D.FREED_START - 0x80010000:0x800 + D.FREED_END - 0x80010000]
same = sum(a == b for a, b in zip(freed, wanted))
print('INFO', f'freed RAM: {same} of {len(freed)} bytes equal the executable image (0 means cleared by startup)')
print(('PASS' if freed == wanted else 'FAIL'), 'freed RAM holds the image bytes (not cleared by startup)')
print('INFO', 'image size', hex(struct.unpack_from('<I', exe, 0x1C)[0]), 'file', len(exe))
