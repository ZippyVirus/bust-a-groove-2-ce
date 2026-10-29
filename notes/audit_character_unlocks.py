"""Read-only audit of USA retail unlock code against the exported CE workspace."""
from pathlib import Path
import sys
import json
import struct
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from bust2inv import table

archive = (ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
offset, size = table(archive)[4]
assert archive[offset:offset+4] == b'DBI_'
retail = archive[offset+12:offset+size]
manifest = json.loads((ROOT / 'BAG2_build/generated/ghidra/workspace.json').read_text())
component = next(c for c in manifest['components'] if c['name'] == 'Game Flow')
ce = bytearray(Path(component['baseline']).read_bytes())
edits = json.loads((ROOT / 'patches/ghidra/edits.json').read_text())
for comp in edits['components']:
    if comp['name'] == 'Game Flow':
        for edit in comp['changes']:
            start = edit['offset']
            old, new = bytes.fromhex(edit['old']), bytes.fromhex(edit['new'])
            assert ce[start:start+len(old)] == old
            ce[start:start+len(new)] = new
base = 0x8008F6C0
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_LITTLE_ENDIAN)
lines = ['USA retail SLUS_011.59, overlay 4; static audit, 2026-10-22.']
for name, start, end in [
    ('Campaign_RecordClearUnlocks', 0x800968CC, 0x80096A58),
    ('GameFlow_FinishMatch', 0x80096A94, 0x80096E04),
    ('MatchEnd_DecideWinner', 0x800988CC, 0x80098EC8),
]:
    a, b = start-base, end-base
    lines.append(f'\n{name}: retail == exported CE bytes: {retail[a:b] == ce[a:b]}')
    lines.extend(f'{i.address:08X}: {i.mnemonic:8} {i.op_str}' for i in md.disasm(retail[a:b], start))
for address, count in [(0x8009EC70, 16), (0x8009EC80, 24)]:
    a = address-base
    lines.append(f'\n{address:08X}: {retail[a:a+count].hex(" ")}')
exe = (ROOT / 'extracted/USA/SLUS_011.59').read_bytes()[0x800:]
lines.append('\nRetail route-map icon coordinates (80056A48, s16 x/y per node):')
for node in range(17):
    x, y = struct.unpack_from('<hh', exe, 0x80056A48-0x80010000+node*4)
    lines.append(f'node {node:2}: x={x}, y={y}')
for start, end in [(0x8002F6B0, 0x8002F6F0), (0x8002FD3C, 0x8002FD70)]:
    lines.append('\nRetail stage-event interpreter writes lamp match sentinel:')
    lines.extend(f'{i.address:08X}: {i.mnemonic:8} {i.op_str}'
                 for i in md.disasm(exe[start-0x80010000:end-0x80010000], start))
target = ROOT / 'notes/CHARACTER_UNLOCKS_DISASSEMBLY.txt'
target.write_text('\n'.join(lines)+'\n', encoding='utf-8')
print('\n'.join(line for line in lines if 'retail ==' in line or '8009EC' in line))
print(target)
