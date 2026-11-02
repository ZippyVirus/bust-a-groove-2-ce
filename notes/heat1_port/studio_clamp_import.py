"""The clamp guard for dancers on BAG1-framed stages, as one guarded Studio transaction (Studio lock).

    python tools/multi_llm.py run --resource ghidra -- python notes/heat1_port/studio_clamp_import.py
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'notes/heat1_port'))
sys.path.insert(0, str(ROOT/'tools'))
from studio_arrows_import import export  # noqa: E402
from hamm_studio import Plan, request  # noqa: E402
import bag1_movement as M  # noqa: E402

export()
p = Plan()
main = next(c for c in p.m['components'] if c['name'] == 'Main Executable')
want = M.patches()
OLD_GUARD = 0x8002DA34                      # the 44-byte guard being replaced
assert not any(p.get('Main Executable', M.ANCHOR_GUARD, M.CLAMP_GUARD - M.ANCHOR_GUARD)), 'retired guard not empty'
assert not any(p.get('Main Executable', M.CLAMP_GUARD, OLD_GUARD - M.CLAMP_GUARD)), 'room not empty'
changes = []
for address, new in ((M.CLAMP_GUARD, want[M.CLAMP_GUARD]), (M.CLAMP_HOOK, want[M.CLAMP_HOOK])):
    old = p.get('Main Executable', address, len(new))
    if old != new:
        changes.append(dict(address=hex(address), old=old.hex(), new=new.hex(), disassemble=True))
print(request('patch_bytes', project='BAG2CE_Studio', path=main['project_path'], changes=json.dumps(changes)))
print(request('save_program', project='BAG2CE_Studio', path=main['project_path']))
export()
