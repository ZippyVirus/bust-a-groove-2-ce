"""Strike (BAG1) port: one serialized canonical-Studio transaction (run under the Ghidra lock).

    python tools/multi_llm.py run --resource ghidra -- python notes/strike1_port/studio_import.py

1. tools/strike1_studio.py --apply   retire the reused rows' components, guarded byte edits
2. tools/ce_c.py sync                guarded C import (select_pool/stage/flow/grid changes)
3. tools/campaign_icons.py --apply   route 24 on the campaign map
4. BAG2CE_ExportEdits.java           export patches/ghidra/edits.json
--resume skips step 1, which stops at its first guard once applied. --volume runs only the song level byte, then exports.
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
HTTP = urllib.request.build_opener(urllib.request.ProxyHandler({}))


def request(endpoint, params=None):
    data = urllib.parse.urlencode(params).encode() if params else None
    with HTTP.open(urllib.request.Request('http://127.0.0.1:8080/' + endpoint, data=data), timeout=60) as r:
        result = json.load(r)
    if result.get('error'):
        raise RuntimeError(str(result['error']))
    return result.get('data', result)


def script(name, args=None):
    job = request('project_action', dict(project='BAG2CE_Studio', action='script',
                                         script_path=str(ROOT / 'ghidra/scripts' / name),
                                         arguments=json.dumps(args or [])))
    expected = job.get('id')
    while True:
        r = request('project_job')
        if expected and r.get('id') != expected:
            raise RuntimeError('the Ghidra job changed')
        if r.get('state') == 'complete':
            return r.get('log', '')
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
    if '--volume' in sys.argv:
        run('tools/strike1_studio.py', '--volume')
    else:
        if '--resume' not in sys.argv:
            run('tools/strike1_studio.py', '--apply')
        run('tools/ce_c.py', 'sync')
        run('tools/campaign_icons.py', '--apply')
    print(script('BAG2CE_ExportEdits.java')[-2000:])


if __name__ == '__main__':
    main()
