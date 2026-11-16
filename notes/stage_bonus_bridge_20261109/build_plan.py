"""Write studio_edits.json: the guarded Studio edits of the 2026-11-09 groove bonus fix. NEW CE tool.

  Frida and Hamm stages get the bonus-request update callback (tools/stage_bonus_bridge.py), and their slot tables in
     Main Executable point at it. The other ported stages are generated and install the same routine themselves.

Old bytes come from the built prelink image; the apply tool re-checks them against Studio.
    python notes/stage_bonus_bridge_20261109/build_plan.py
"""
import json, struct, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(ROOT/'tools'))
import ce_ghidra as g
import stage_bonus_bridge as bonus

PRE = ROOT/'BAG2_build/candidate/prelink'
B, E = (PRE/'BUST2.BIN').read_bytes(), (PRE/'SLUS_011.59').read_bytes()
STAGE = 0x801DB1B8
plan = []
def add(path, address, old, new, code):
    assert len(old) == len(new)
    plan.append(dict(project_path=path, address=f'{address:08X}', old=old.hex(), new=new.hex(), disassemble=code))
def body(row, child):
    off, size = g.span(B, dict(kind='overlay', path=[row, child]))
    return B[off:off+size]
def code(*words):
    return struct.pack(f'<{len(words)}I', *words)

# 1. Bonus request callback
for path, row in (('/CE Workspace/CE Additions/Frida/Frida - Stage', 41), ('/CE Workspace/CE Additions/Hamm/Hamm - Stage', 49)):
    b = body(row, 0); at = bonus.ADDRESS-STAGE
    old = b[at:at+len(bonus.CODE)]
    assert old == bytes(len(old)) and not any(b[at:bonus.END-STAGE])
    add(path, bonus.ADDRESS, old, bonus.CODE, True)
MAIN = '/CE Workspace/Main Executable'
for slot_table, value_at, stub in ((0x80018880, 0x800188B4, 0x801DB1F8), (0x800396DC, 0x800396E0, 0x801DB2B8)):
    w = lambda a: struct.unpack_from('<I', E, 0x800+a-0x80010000)[0]
    assert w(slot_table) == bonus.UPDATE_SLOT and w(value_at) == stub, hex(value_at)
    add(MAIN, value_at, struct.pack('<I', stub), struct.pack('<I', bonus.ADDRESS), False)

(HERE/'studio_edits.json').write_text(json.dumps(plan, indent=1)+'\n')
for p in plan:
    print(p['project_path'].split('/')[-1], p['address'], len(p['new'])//2, 'bytes')
