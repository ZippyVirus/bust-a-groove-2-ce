"""Step E of studio_sync.py on its own (2026-11-26), after the receipt reconciliation: under the ghidra lock, run the
Studio C sync (BAG2CE_CompileC.java 'sync'), export, and require every component to equal the merged edits.json.
Reconciliation before it: BAG2_build/generated/c_source/applied.json lost DebugSceneCall_80096574 / _80096584 (the
jal CE_DebugScene_LoadStep hooks in native Match_Prepare; those addresses are timing-pool slots since 2026-11-19,
match_load.c calls it itself, and tools/ce_c_functions.py skips them since a0c0b8c). Backup: applied_before_reconcile.json.
"""
import json, os, sys, time
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
os.environ['BAG2CE_SCRIPT_ROOT'] = 'C:/Bust a Groove 2 CE'
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_c
from studio_sync import ghidra_lock, differing

EDITS = ROOT / 'patches/ghidra/edits.json'
raw = EDITS.read_bytes()
merged = json.loads(raw)
with ghidra_lock():
    ce_c.run_studio(False)
    ce_c.run_studio_script('BAG2CE_ExportEdits.java', [str(ROOT)])
    synced = json.loads(EDITS.read_text())
    EDITS.write_bytes(raw)
bad = differing(synced, merged)
print(time.strftime('%H:%M:%S'), 'after the C sync, components differing from the merged edits:', bad)
if bad:
    raise SystemExit(1)
print('C receipt synced:', ce_c.require_synced() is not None)
