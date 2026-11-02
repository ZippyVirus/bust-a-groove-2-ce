"""Zero runs inside each ported stage's DBI (room for the Fever camera), from the built archive, plus
chart 12 and the chart table. Read-only."""
import struct
import sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
sys.stdout.reconfigure(encoding='utf-8')
import build_frida_model as f
BASE = 0x801DB1B8
b = f.kids((ROOT/'BAG2_build/tests/heat1/files/BUST2.BIN').read_bytes())
for name, row in (('Frida', 41), ('Hamm', 49), ('Pinky', 150), ('Gas-O', 210), ('Heat1', 230)):
    d = f.kids(b[row])[0]
    size, bss = struct.unpack_from('<II', d, 4)
    body = d[12:12+size]
    runs = []
    i = 0
    while i < len(body):
        if body[i] == 0:
            j = i
            while j < len(body) and body[j] == 0:
                j += 1
            if j-i >= 0x180:
                runs.append((BASE+i, j-i))
            i = j
        else:
            i += 1
    print(name, 'row', row, 'size', hex(size), 'bss', hex(bss), 'end', hex(BASE+size+bss), [(hex(a), hex(n)) for a, n in runs])
exe = (ROOT/'BAG2_build/tests/heat1/files/SLUS_011.59').read_bytes()
