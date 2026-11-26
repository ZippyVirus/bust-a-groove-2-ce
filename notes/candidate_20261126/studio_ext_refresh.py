"""Refresh the canonical Studio's Game Flow Extension program after its C changed (2026-11-26, the SHOW STEALER!
merge 03e68f9a): under the ghidra lock, BAG2CE_RefreshComponent.java removes the stale program (source-owned only),
BAG2CE_Setup.java imports the current baseline from the workspace manifest, BAG2CE_ApplyAnnotations.java names it
(linked), save; then export and require every component to equal this checkout's edits.json. Ghidra runs only
registered scripts: BAG2CE_RefreshComponent.java was copied unchanged into the primary checkout's ghidra/scripts.
"""
import json, sys, time, urllib.error
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import studio_sync as S

ext = next(c for c in S.MANIFEST['components'] if c['name'] == S.EXT)
merged = json.loads(S.EDITS.read_text())
with S.ghidra_lock():
    S.say(S.script('BAG2CE_RefreshComponent.java', [str(S.ROOT), S.EXT])[-300:].strip())
    S.say(S.script('BAG2CE_Setup.java', [str(S.ROOT)])[-300:].strip())
    S.request('select_program', dict(project=S.PROJECT, path=ext['project_path']))
    report = HERE / 'extension_annotations.txt'
    report.unlink(missing_ok=True)
    S.say(S.script('BAG2CE_ApplyAnnotations.java', [str(S.ROOT / 'decomp/game_flow/extension/annotations.json'),
                                                     'linked', str(report)])[-300:].strip())
    for attempt in range(20):
        try:
            S.request('save_program', dict(project=S.PROJECT, path=ext['project_path']))
            break
        except urllib.error.HTTPError as e:
            if e.code != 409 or attempt == 19:
                raise
            time.sleep(1.5)
    live = S.export_side()
    bad = S.differing(live, merged)
    S.say('components differing from the merged edits:', bad)
    S.request('select_program', dict(project=S.PROJECT, path='/CE Workspace/Character Select'))
    if bad:
        raise SystemExit(1)
S.say('done')
