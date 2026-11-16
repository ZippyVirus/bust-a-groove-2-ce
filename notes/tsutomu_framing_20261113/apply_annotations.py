"""Apply decomp/tsutomu/annotations.json to canonical Studio (names, comments, labels; no bytes). Run under the lock:

    python tools/multi_llm.py run --resource ghidra -- python notes/tsutomu_framing_20261113/apply_annotations.py
"""
import json, sys, time, urllib.request
from pathlib import Path
WT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(WT / 'tools'))
from hamm_studio import request

OUT = Path(__file__).resolve().parent
PROGRAMS = ('/CE Workspace/Characters/Tsutomu/Tsutomu - Costume 1 - P1',
            '/CE Workspace/Characters/Tsutomu/Tsutomu - Costume 1 - P2')


def job():
    with urllib.request.build_opener(urllib.request.ProxyHandler({})).open('http://127.0.0.1:8080/project_job',
                                                                           timeout=40) as r:
        result = json.load(r)
        return result.get('data', result)


def script(name, args=()):
    r = request('project_action', project='BAG2CE_Studio', action='script',
                script_path=str(Path('C:/Bust a Groove 2 CE/ghidra/scripts') / name), arguments=json.dumps(list(args)))
    print(name, r, flush=True)
    end = time.monotonic() + 180
    while True:
        state = job()
        if state.get('state') in ('complete', 'completed', 'failed', 'cancelled', 'error'):
            print(state, flush=True)
            if state['state'] not in ('complete', 'completed'):
                raise RuntimeError(state)
            return state
        if time.monotonic() > end:
            raise RuntimeError(('Studio script timeout', state))
        time.sleep(.25)


def save(path):
    for attempt in range(24):
        try:
            return request('save_program', project='BAG2CE_Studio', path=path)
        except RuntimeError as e:
            if 'PROGRAM_BUSY' not in str(e) or attempt == 23:
                raise
            time.sleep(.5)


for p in reversed(PROGRAMS):        # open both in the GUI: edits to a program not open there are not saved
    request('select_program', project='BAG2CE_Studio', path=p)
script('BAG2CE_ApplyAnnotations.java', [str(WT / 'decomp/tsutomu/annotations.json'), 'studio',
                                        str(OUT / 'ghidra_annotations.txt')])
for p in PROGRAMS:
    print(save(p), flush=True)
