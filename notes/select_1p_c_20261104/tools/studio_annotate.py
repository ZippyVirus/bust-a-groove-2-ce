"""Apply decomp/character_select/annotations.json (with its main-executable include) to canonical Studio
(analysis only: names, prototypes, comments). Run under: tools/multi_llm.py run --resource ghidra -- python ..."""
import json, time, urllib.parse, urllib.request
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
SCRIPT = r'C:/Bust a Groove 2 CE/ghidra/scripts/BAG2CE_ApplyAnnotations.java'
http = urllib.request.build_opener(urllib.request.ProxyHandler({}))
def request(endpoint, params=None):
    data = urllib.parse.urlencode(params).encode() if params else None
    with http.open(urllib.request.Request('http://127.0.0.1:8080/' + endpoint, data=data), timeout=30) as r:
        return json.load(r).get('data')
job = request('project_action', dict(project='BAG2CE_Studio', action='script', script_path=SCRIPT,
              arguments=json.dumps([str(ROOT / 'decomp/character_select/annotations.json'), 'studio'])))
while True:
    r = request('project_job')
    if r.get('state') in ('complete', 'failed', 'error', 'cancelled'):
        print(r.get('state'), (r.get('log') or r.get('error') or '')[-3000:]); break
    time.sleep(0.5)
