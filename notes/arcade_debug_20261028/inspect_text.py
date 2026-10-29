from pathlib import Path
import re
b = Path('notes/arcade_debug_20261028/ram.bin').read_bytes()
for m in re.finditer(rb'[^\x00]{5,}', b[0x148e0:0x14f48]):
    print(hex(0x800148e0+m.start()),m[0].decode('shift_jis',errors='replace'))
print('ALL LONG ASCII')
for m in re.finditer(rb'[ -~]{8,}', b):
    if b'\\' not in m[0] and m.start()<0x20000:
        print(hex(0x80000000+m.start()),m[0].decode())
