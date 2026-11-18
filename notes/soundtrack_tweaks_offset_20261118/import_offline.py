"""Re-import the paged TWEAKS > SOUNDTRACK C with the expanded-layout Tweaks offset (NEW CE driver, 2026-11-18).

Runs the guarded soundtrack_pages.options_edits plan (region = receipt allocation, chain heads = receipt's
predecessors, page-2 labels/bits already cleared) on this checkout's Studio edits and writes the result into
patches/ghidra/edits.json (offline, no live Studio) plus the receipt decomp/options/soundtrack_ports_import.json.
For live Studio, run the same plan with --apply under the ghidra lock (see HANDOFF.md).

    python notes/soundtrack_tweaks_offset_20261118/import_offline.py [--apply]
"""
import json, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools')); sys.path.insert(0, str(ROOT / 'tools/options_menus'))
import hamm_studio as hs
import soundtrack_pages

p = hs.Plan()
receipt = soundtrack_pages.options_edits(p)
print(json.dumps({k: [(c['address'], len(c['new']) // 2, c['reason']) for c in v] for k, v in p.changes.items()}, indent=1))
soundtrack_pages.write_receipt(receipt)
if '--apply' in sys.argv:
    from multi_llm import exclusive
    with exclusive(ROOT, 'ghidra'):
        for name, changes in p.changes.items():
            path = next(c['project_path'] for c in p.m['components'] if c['name'] == name)
            print(name, hs.request('patch_bytes', project='BAG2CE_Studio', path=path,
                                   changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))
            print(hs.request('save_program', project='BAG2CE_Studio', path=path))
else:
    import widescreen
    widescreen.write_offline(p)
    print('wrote patches/ghidra/edits.json (offline)')
