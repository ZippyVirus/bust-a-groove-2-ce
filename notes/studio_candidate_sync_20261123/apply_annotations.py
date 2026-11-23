"""Apply candidate's changed decomp annotations to canonical Studio (analysis only), one locked transaction.

    python tools/multi_llm.py run --resource ghidra -- python notes/studio_candidate_sync_20261123/apply_annotations.py

Opens every target program in the CodeBrowser first (an unopened program loses the script's unsaved
analysis when the script releases it), applies endings, options, game_flow and then timing_display
(game_flow renames CE_C_ timing functions to native names; the timing map restores them), saves, then
exports to the side root and requires the bytes to still equal the candidate reference.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import import_candidate as ic  # noqa: E402

CAND = Path('C:/workspace/candidate-build-20261112')
PROGRAMS = ['/CE Workspace/Main Executable', '/CE Workspace/Stage Play',
            '/CE Workspace/Title and Options', '/CE Workspace/Game Flow']
FILES = ['endings', 'options', 'game_flow', 'timing_display']


def main():
    state = ic.request('project_job')
    if state.get('state') not in (None, 'complete', 'failed', 'error', 'cancelled', 'idle'):
        raise SystemExit(f'Studio busy: {state}')
    for path in PROGRAMS:
        print('open', path, ic.request('select_program', dict(project='BAG2CE_Studio', path=path)), flush=True)
    for name in FILES:
        report = HERE / f'annotations_{name}.txt'
        src = CAND / 'decomp' / name / 'annotations.json'
        log = ic.script('BAG2CE_ApplyAnnotations.java', [str(src), 'studio', str(report)])
        print(name, log.strip().splitlines()[-1] if log.strip() else '', flush=True)
    for path in PROGRAMS:
        print('save', path, ic.request('save_program', dict(project='BAG2CE_Studio', path=path)), flush=True)
    after = ic.export_side()
    ref = json.loads(ic.REFERENCE.read_text())
    ai, ri = ic.images(after), ic.images(ref)
    bad = [n for n in ri if ai[n] != ri[n]]
    print('components differing from the reference after annotations:', bad)
    print('restore', ic.request('select_program', dict(project='BAG2CE_Studio', path='/CE Workspace/Stages/Shorty')))
    if bad:
        raise SystemExit(1)


if __name__ == '__main__':
    main()
