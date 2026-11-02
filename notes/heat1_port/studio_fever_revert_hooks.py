"""Take the first Fever hooks back out of canonical Studio (Studio lock). They sat in Main 8003898C, which
the game overwrites with its XA position table at boot (runtime crash 2026-11-02). Guarded: restores the
exact retail calls in FeverTime_Begin and zeros the hook bytes, then resyncs C and exports. Safe to rerun.
"""
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'notes/heat1_port'))
sys.path.insert(0, str(ROOT/'tools'))
from studio_arrows_import import export, run  # noqa: E402
from hamm_studio import Plan, request  # noqa: E402

export()
p = Plan()
flow = next(c for c in p.m['components'] if c['name'] == 'Game Flow')
main = next(c for c in p.m['components'] if c['name'] == 'Main Executable')
changes = []
for site, retail, hook in ((0x800990E8, 0x80035BE0, 0x800389C0), (0x800990F4, 0x80035760, 0x800389CC),
                           (0x80099150, 0x8009999C, 0x8003898C)):
    old = p.get('Game Flow', site, 4)
    want = struct.pack('<I', 0x0C000000 | (retail >> 2) & 0x3FFFFFF)
    if old == want:
        continue
    assert struct.unpack('<I', old)[0] == 0x0C000000 | (hook >> 2) & 0x3FFFFFF, hex(site)
    changes.append(dict(address=hex(site), old=old.hex(), new=want.hex(), disassemble=True))
if changes:
    print(request('patch_bytes', project='BAG2CE_Studio', path=flow['project_path'], changes=json.dumps(changes)))
    print(request('save_program', project='BAG2CE_Studio', path=flow['project_path']))
old = p.get('Main Executable', 0x8003898C, 0x6C)
if any(old):
    print(request('patch_bytes', project='BAG2CE_Studio', path=main['project_path'],
                  changes=json.dumps([dict(address='0x8003898C', old=old.hex(), new=bytes(0x6C).hex(), disassemble=True)])))
    print(request('save_program', project='BAG2CE_Studio', path=main['project_path']))
export()
run('tools/ce_c.py', 'sync')
export()
