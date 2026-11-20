"""Offline equivalent of `tools/timing_display.py --apply` for an isolated worktree (NEW CE tool, 2026-11-19 round 5).

Builds the same guarded plan (timing_display.make()), writes it into this checkout's patches/ghidra/edits.json
(widescreen.write_offline's run format) instead of the live Studio, then records the receipt and annotations exactly
as --apply does. The live Studio import stays a separate integration step.
"""
import json, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import timing_display as T
import widescreen

plan = T.make()
print({k: len(v) for k, v in plan.changes.items()})
widescreen.write_offline(plan)
T.RECEIPT.write_bytes((T.WORK / 'imported.next.json').read_bytes())
T.record_annotations(json.loads(T.RECEIPT.read_text()))
print('receipt', T.RECEIPT)
