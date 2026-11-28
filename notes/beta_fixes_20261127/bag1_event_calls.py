"""BAG1 USA (SCUS_942.63): the character event dispatcher (reads table 800593B4) and every constant event code its
callers pass, to see what BAG1's clip start sends (beta report 2026-11-27: Strike (1G) keeps his guns out)."""
import struct
from pathlib import Path
import capstone

exe = Path(r'C:\Bust a Groove 2 CE\extracted\BAG1_USA\SCUS_942.63').read_bytes()
load = struct.unpack_from('<I', exe, 0x18)[0]
body = exe[0x800:]
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 + capstone.CS_MODE_LITTLE_ENDIAN)
W = lambda a: struct.unpack_from('<I', body, a - load)[0]
# the dispatcher: a function that builds 0x800593B4
hits = []
for o in range(0, len(body) - 8, 4):
    a, b = struct.unpack_from('<2I', body, o)
    if a >> 16 in (0x3C02, 0x3C03, 0x3C04, 0x3C05, 0x3C06, 0x3C07, 0x3C08, 0x3C01) and (a & 0xFFFF) == 0x8006:
        for k in range(1, 6):
            c = struct.unpack_from('<I', body, o + 4 * k)[0]
            if (c & 0xFFFF) == 0x93B4:
                hits.append(load + o)
print('table refs', [hex(h) for h in hits])
for h in hits:
    print('--', hex(h))
    for i in md.disasm(body[h - load - 0x40:h - load + 0x60], h - 0x40):
        print(f'  {i.address:08X} {i.mnemonic} {i.op_str}')

# every jal 80039080 and the a1 set before / in its delay slot
target = 0x0C000000 | ((0x80039080 >> 2) & 0x3FFFFFF)
for o in range(0, len(body) - 4, 4):
    if struct.unpack_from('<I', body, o)[0] == target:
        a = load + o
        ctx = list(md.disasm(body[o - 0x18:o + 8], a - 0x18))
        print(hex(a), ' | '.join(f'{i.mnemonic} {i.op_str}' for i in ctx))