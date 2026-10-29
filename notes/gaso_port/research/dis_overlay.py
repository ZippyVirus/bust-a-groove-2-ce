"""Disassemble Gas-O's BAG1 P1 overlay (P_GAS_A1 DBI_, body at 801DA778) with entry labels."""
import sys, struct
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import build_frida_model as f
import capstone
BASE = 0x801DA778
ENTRIES = {0x801DA7BC: 'node_map', 0x801DA8B0: 'hand', 0x801DB078: 'init', 0x801DAAA4: 'attack', 0x801DAF54: 'frame'}
k = f.kids((f.BAG1/'PLAYER1E/P_GAS_A1.DFS').read_bytes())
d = next(c for c in k if c[:4] == b'DBI_')
size, bss = struct.unpack_from('<II', d, 4)
body = d[12:12+size]
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)
out = [f'; body {BASE:08X}..{BASE+size:08X}, bss {bss} to {BASE+size+bss:08X}']
for i in range(0, size, 4):
    a = BASE + i; w = struct.unpack_from('<I', body, i)[0]
    if a in ENTRIES: out.append(f'\n{ENTRIES[a]}:')
    ins = list(md.disasm(body[i:i+4], a))
    txt = f'{ins[0].mnemonic} {ins[0].op_str}' if ins else f'.word 0x{w:08X}'
    out.append(f'{a:08X} {w:08X}  {txt}')
(Path(__file__).parent/'gas_overlay.asm').write_text('\n'.join(out) + '\n')
print(len(out))
