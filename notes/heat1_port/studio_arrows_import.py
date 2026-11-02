"""Import the staged arrow and remap fixes (notes/widescreen_20261101/MENU_ARROWS_20261102.md) into
canonical Studio, on top of Heat (BAG1) and the widescreen follow-up. One serialized transaction:

    python tools/multi_llm.py run --resource ghidra -- python notes/heat1_port/studio_arrows_import.py

Plan() reads patches/ghidra/edits.json, not live Studio, so every step exports before the next one
plans: without that, widescreen.py would read the stale chain head and skip DEBUG CPU LEVEL.
Stops at the first failure; every step guards the bytes it replaces.
"""
import json
import subprocess
import sys
import time
import urllib.parse
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EDITS = ROOT/'patches/ghidra/edits.json'
HTTP = urllib.request.build_opener(urllib.request.ProxyHandler({}))


def request(endpoint, params=None):
    data = urllib.parse.urlencode(params).encode() if params else None
    with HTTP.open(urllib.request.Request('http://127.0.0.1:8080/' + endpoint, data=data), timeout=60) as r:
        result = json.load(r)
    if result.get('error'):
        raise RuntimeError(str(result['error']))
    return result.get('data', result)


def export():
    job = request('project_action', dict(project='BAG2CE_Studio', action='script',
                                         script_path=str(ROOT/'ghidra/scripts/BAG2CE_ExportEdits.java'),
                                         arguments='[]'))
    expected = job.get('id')
    while True:
        r = request('project_job')
        if expected and r.get('id') != expected:
            raise RuntimeError('the Ghidra job changed')
        if r.get('state') == 'complete':
            print(r.get('log', '').strip()[-200:], flush=True)
            return
        if r.get('state') in ('failed', 'error', 'cancelled'):
            raise RuntimeError(r.get('log', str(r)))
        time.sleep(0.5)


def run(*cmd):
    print('>', ' '.join(cmd), flush=True)
    subprocess.run([sys.executable, *cmd], cwd=ROOT, check=True)


def main():
    state = request('project_job')
    if state.get('state') not in (None, 'complete', 'failed', 'error', 'cancelled', 'idle'):
        raise SystemExit(f'Studio busy: {state}')
    before = json.loads(EDITS.read_text(encoding='utf8'))
    export()
    if json.loads(EDITS.read_text(encoding='utf8')) != before:
        raise SystemExit('Live Studio differs from edits.json: reconcile before importing')
    print('live Studio equals edits.json', flush=True)
    run('tools/controller_remapping.py', '--apply')
    export()
    sys.path.insert(0, str(ROOT/'tools'))
    import controller_remapping
    controller_remapping.record_import()
    run('tools/options_menus/cpu_level.py', '--apply')
    export()
    run('tools/widescreen.py', 'menu', '--apply')
    export()
    run('tools/stage_arrows.py', '--apply')
    export()


if __name__ == '__main__':
    main()
