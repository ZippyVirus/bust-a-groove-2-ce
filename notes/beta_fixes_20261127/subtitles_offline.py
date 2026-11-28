"""Stage the regenerated ending-subtitle Studio plan into this checkout's patches/ghidra/edits.json (offline, test
builds only). The canonical Studio gets the same bytes with
    python tools/multi_llm.py run --resource ghidra -- python tools/apply_ending_studio_edits.py \
        --from notes/beta_fixes_20261127/studio_edits_before.json
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import hamm_studio as hs                                    # noqa: E402
import widescreen                                           # noqa: E402

plan = json.loads((ROOT / 'tools/assets/ending_subtitles/studio_edits.json').read_text())
p = hs.Plan()
for e in plan:
    a, new = int(e['address'], 16), bytes.fromhex(e['new'])
    p.put(e['component'], a, new, 'English ending subtitles (beta fix 2026-11-27, Heat boxes)', False)
print({k: len(v) for k, v in p.changes.items()})
if p.changes:
    widescreen.write_offline(p)
    print('wrote patches/ghidra/edits.json (offline)')
