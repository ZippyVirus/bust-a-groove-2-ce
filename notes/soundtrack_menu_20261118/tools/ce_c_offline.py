"""Offline equivalent of the Studio C import (BAG2CE_CompileC.java) for this worktree: no live Studio.

Runs the real planner (tools/ce_c.py compile, against this checkout's patches/ghidra/edits.json), checks every binding's
bytes and every change's old bytes against that image, writes the changes into edits.json (widescreen.write_offline,
the offline path the other importers use) and records BAG2_build/generated/c_source/applied.json as the Java import
does. What it cannot do: Ghidra's "reference into a replaced entry" check (it needs Ghidra's reference manager); the
live import at integration (python tools/ce_c.py sync under the ghidra lock) runs it. NEW CE tool, 2026-11-18.

    python notes/soundtrack_menu_20261118/tools/ce_c_offline.py
"""
import json
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
import ce_c                         # noqa: E402
import hamm_studio as hs            # noqa: E402
import widescreen                   # noqa: E402

edits = ROOT / 'patches/ghidra/edits.json'
plan = ce_c.plan_import(edits)
_, components, images = ce_c.workspace_bytes(edits)
for name, b in plan['functions'].get('bindings', {}).items():
    base = int(components[b['component']]['base'], 16)
    a = int(b['address'], 16) - base
    want = bytes.fromhex(b['bytes'])
    if bytes(images[b['component']][a:a + len(want)]) != want:
        raise SystemExit(f'binding changed: {name}')
p = hs.Plan()
for c in plan['changes']:
    address, old, new = int(c['address'], 16), bytes.fromhex(c['old']), bytes.fromhex(c['new'])
    if p.get(c['component'], address, len(old)) != old:
        raise SystemExit(f"conflict: {c['name']} ({c['component']} {c['address']})")
    p.put(c['component'], address, new, f"Compiled C: {c['name']}", True)
widescreen.write_offline(p)
shutil.copyfile(ce_c.PLAN, ce_c.APPLIED)
print('imported', len(plan['changes']), 'regions offline:', sorted({c['name'] for c in plan['changes']}))
