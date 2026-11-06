"""Guarded C import into the canonical BAG2CE_Studio for this task's worktree.

Same request as tools/ce_c.py run_studio, but the script runs from the registered script directory
(the primary checkout's ghidra/scripts, content-identical to this checkout's: checked below) with this
worktree as its root argument, so the plan, receipt and export are this worktree's.
Run under the Studio lock:
    python tools/multi_llm.py run --resource ghidra -- python notes/select_1p_c_20261104/tools/studio_sync.py sync
"""
import hashlib, json, sys, time, urllib.parse, urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
REGISTERED = Path(r'C:/Bust a Groove 2 CE/ghidra/scripts')


def norm(p):
    return hashlib.sha256(p.read_bytes().replace(b'\r\n', b'\n')).hexdigest()


def main(action):
    for name in ('BAG2CE_CompileC.java', 'BAG2CE.java'):
        if norm(REGISTERED / name) != norm(ROOT / 'ghidra/scripts' / name):
            raise SystemExit(f'{name}: registered copy differs from this checkout; refusing')
    http = urllib.request.build_opener(urllib.request.ProxyHandler({}))

    def request(endpoint, params=None):
        data = urllib.parse.urlencode(params).encode() if params else None
        with http.open(urllib.request.Request('http://127.0.0.1:8080/' + endpoint, data=data), timeout=30) as r:
            result = json.load(r)
        if result.get('error'):
            raise RuntimeError(str(result['error']))
        return result.get('data', result)

    job = request('project_action', dict(project='BAG2CE_Studio', action='script',
                  script_path=str(REGISTERED / 'BAG2CE_CompileC.java'), arguments=json.dumps([str(ROOT), action])))
    expected = job.get('id')
    while True:
        result = request('project_job')
        if expected and result.get('id') != expected:
            raise RuntimeError('The Ghidra job changed while compiling C')
        if result.get('state') == 'complete':
            print(result.get('log', 'complete'))
            return
        if result.get('state') in ('failed', 'error', 'cancelled'):
            raise SystemExit(json.dumps(result, indent=1)[:4000])
        time.sleep(0.5)


if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else 'sync')
