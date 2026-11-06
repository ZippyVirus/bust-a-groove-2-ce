"""Character capacity: one serialized canonical-Studio transaction (run under the Ghidra lock).

    python tools/multi_llm.py run --resource ghidra -- python notes/character_capacity/studio_import.py [--resume]

1. Route immediates 800187B4/800187D0: routes 19..127 give host stage 0, so a new port needs no edit here again.
2. tools/ce_c.py sync: select_pool.c (pool entry table), select_grid.c (stage mask), select_flow.c (debug marker).
3. tools/campaign_icons.py --apply: the map's fallback calls Roster_MapIcon.
4. BAG2CE_ExportEdits.java.
--resume skips step 1, which stops at its own guard once applied. Every step guards the bytes it replaces.
"""
import json
import struct
import subprocess
import sys
import time
import urllib.parse
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'tools'))
HTTP = urllib.request.build_opener(urllib.request.ProxyHandler({}))
MAIN = 'Main Executable'
REMAP_BOUNDS = (0x800187B4, 0x800187D0)
ROUTES = 127 - 19 + 1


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


def route_bounds():
    import hamm_studio as hs
    p = hs.Plan()
    for a in REMAP_BOUNDS:
        word = struct.unpack('<I', p.get(MAIN, a, 4))[0]
        if word != 0x2C210006:
            raise SystemExit(f'{a:08X} holds {word:08X}, expected sltiu at, at, 6')
        p.imm(MAIN, a, ROUTES, 'Routes 19..127 give host stage 0: added characters, BAG1 versions and roster ids')
    for name, changes in p.changes.items():
        component = next(c for c in p.m['components'] if c['name'] == name)
        print(name, hs.request('patch_bytes', project='BAG2CE_Studio', path=component['project_path'],
                               changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))
        for attempt in range(10):
            try:
                print(hs.request('save_program', project='BAG2CE_Studio', path=component['project_path']))
                break
            except RuntimeError as error:
                if 'PROGRAM_BUSY' not in str(error) or attempt == 9:
                    raise
                time.sleep(1)


def main():
    state = request('project_job')
    if state.get('state') not in (None, 'complete', 'failed', 'error', 'cancelled', 'idle'):
        raise SystemExit(f'Studio busy: {state}')
    if '--resume' not in sys.argv:
        route_bounds()
        print(script('BAG2CE_ExportEdits.java')[-400:])
    run('tools/ce_c.py', 'sync')
    print(script('BAG2CE_ExportEdits.java')[-400:])
    run('tools/campaign_icons.py', '--apply')
    print(script('BAG2CE_ExportEdits.java')[-2000:])


if __name__ == '__main__':
    main()
