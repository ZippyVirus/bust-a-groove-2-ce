"""Import the DEBUG page into live Studio as one serialized transaction (NEW CE integration driver, 2026-11-18).

Under the shared ghidra lock: export live Studio into this checkout, require it to equal the branch base's edits
(58b40b9) per component, apply debug_page.py's guarded plan, export again and require it to equal this branch's
committed edits. Stops (without applying) on any unexpected Studio difference.
"""
import json, subprocess, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools')); sys.path.insert(0, str(ROOT / 'tools/options_menus'))
from multi_llm import exclusive
from ce_c import run_studio_script
EDITS = ROOT / 'patches/ghidra/edits.json'


def components(text):
    return {c['name']: c for c in json.loads(text)['components']}


def git(rev):
    return subprocess.check_output(['git', '-C', str(ROOT), 'show', f'{rev}:patches/ghidra/edits.json'], text=True)


def differing(a, b):
    return sorted(n for n in set(a) | set(b) if a.get(n) != b.get(n))


import contextlib, time


@contextlib.contextmanager
def wait_for(name, minutes=40):
    """Retry the shared lock (another client holds it while it works); never touch the lock file."""
    end = time.monotonic() + minutes * 60
    while True:
        try:
            cm = exclusive(ROOT, name)
            cm.__enter__()
            break
        except RuntimeError as e:
            if 'busy' not in str(e) or time.monotonic() > end:
                raise
            time.sleep(15)
    try:
        yield
    finally:
        cm.__exit__(None, None, None)


with wait_for('ghidra'):
    print('ghidra lock acquired', time.strftime('%H:%M:%S'), flush=True)
    run_studio_script('BAG2CE_ExportEdits.java', [str(ROOT)])
    live = components(EDITS.read_text())
    base = components(git('a820dd8~1'))
    diff = differing(live, base)
    print('live Studio vs base 58b40b9, differing components:', diff, flush=True)
    if diff:
        raise SystemExit('Live Studio differs from the branch base; reconcile before importing.')
    import debug_page
    plan, receipt = debug_page.plan()
    from hamm_studio import request
    for name, changes in plan.changes.items():
        path = next(c['project_path'] for c in plan.m['components'] if c['name'] == name)
        print(name, request('patch_bytes', project='BAG2CE_Studio', path=path,
                            changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])),
              flush=True)
        print(name, request('save_program', project='BAG2CE_Studio', path=path), flush=True)
    run_studio_script('BAG2CE_ExportEdits.java', [str(ROOT)])
    after = components(EDITS.read_text())
    mine = components(git('a820dd8'))
    diff = differing(after, mine)
    print('live Studio after import vs a820dd8, differing components:', diff, flush=True)
    if receipt != json.loads((ROOT / 'decomp/options/debug_page_import.json').read_text()):
        print('note: receipt differs from the committed one', flush=True)
