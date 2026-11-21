"""Offline equivalent of BAG2CE_CompileC.java 'sync' for an isolated worktree (NEW CE tool, 2026-11-19).

Reads BAG2_build/generated/c_source/plan.json (python tools/ce_c.py compile), checks every input hash and every guarded
region's old bytes against this checkout's patches/ghidra/edits.json (as the Studio script checks live Ghidra), writes
the new bytes into edits.json (widescreen.write_offline's run format) and the plan as applied.json. No Studio: the live
Studio import stays a separate integration step.
"""
import json, sys, types
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import ce_c, widescreen
from ce_ghidra import sha

plan = json.loads(ce_c.PLAN.read_text(encoding='utf-8'))
for name, digest in plan['inputs'].items():
    if sha((ROOT / name).read_bytes()) != digest:
        raise SystemExit(f'C input changed since compile: {name}')
manifest, components, images = ce_c.workspace_bytes(ROOT / 'patches/ghidra/edits.json')
for name, b in plan['functions'].get('bindings', {}).items():
    c = components[b['component']]; at = int(b['address'], 16) - int(c['base'], 16)
    want = bytes.fromhex(b['bytes'])
    if bytes(images[b['component']][at:at + len(want)]) != want:
        raise SystemExit(f'symbol binding changed: {name}')
touched = {}
for ch in plan['changes']:
    c = components[ch['component']]; at = int(ch['address'], 16) - int(c['base'], 16)
    old, new = bytes.fromhex(ch['old']), bytes.fromhex(ch['new'])
    if not old or len(old) != len(new) or bytes(images[ch['component']][at:at + len(old)]) != old:
        raise SystemExit(f'conflict: {ch["name"]}')
for ch in plan['changes']:
    c = components[ch['component']]; at = int(ch['address'], 16) - int(c['base'], 16)
    new = bytes.fromhex(ch['new'])
    images[ch['component']][at:at + len(new)] = new
    touched[ch['component']] = (None, images[ch['component']])
    print('imported', ch['name'], ch['address'])
widescreen.write_offline(types.SimpleNamespace(changes=touched, data=touched))
(ce_c.WORK / 'applied.json').write_text(json.dumps(plan, indent=2) + '\n', encoding='utf-8')
print('applied.json written;', len(plan['changes']), 'regions')
