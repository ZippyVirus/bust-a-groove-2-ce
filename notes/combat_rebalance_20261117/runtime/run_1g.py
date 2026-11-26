"""1st Groove versions at runtime (NEW CE 2026-11-22, amendment s9): the match harness with a select-screen variant.
A character number of 100 + base picks the base character's cell and presses R1 twice on that side (the FIRST GROOVE
variant, as notes/robo1_stage_fixes_20261119/runtime/giant_modes.py PICK), e.g. 107 = Kitty-N (1G). Afterwards
`status_summary RUN_ID` lists every status P1 received (family, level, count, owner module) from the trace.

    python notes/combat_rebalance_20261117/runtime/run_1g.py --char2 107 --cpu2 100 --seed 2401
    python notes/combat_rebalance_20261117/runtime/run_1g.py summary RUN_ID
"""
import json, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / 'harness'))
import harness as H

orig_choose = H.Game.choose


def choose(self, want, side=0):
    orig_choose(self, want % 100, side)
    if want >= 100:
        for _ in range(2):
            self.tap('R1', slot=side, wait=.5)


H.Game.choose = choose
NAMES = {1: 'siphon', 2: 'curse', 3: 'gravity', 4: 'drain', 5: 'copy', 6: 'trap', 7: 'transform', 8: 'interfere'}


def summary(run):
    trace = Path(H.ENV['data']) / run / 'score_trace.jsonl'
    seen, prev, misses = [], None, 0
    for line in trace.open(encoding='utf-8'):
        r = json.loads(line)
        c = r.get('combat')
        if not c:
            continue
        cur = (c[10], c[11], c[8])
        if cur[0] in NAMES and r['beat'] > 0 and cur != prev and (not seen or seen[-1]['status'] != NAMES[cur[0]] or seen[-1]['level'] != cur[1]):
            seen.append(dict(beat=r['beat'], status=NAMES[cur[0]], level=cur[1], count=c[12], fx=c[8]))
        prev = cur
    meta = json.loads((trace.parent / 'metadata.json').read_text())
    out = dict(run=run, characters=meta.get('characters'), statuses=seen)
    print(json.dumps(out, indent=1))
    (HERE / f'run_1g_{run}.json').write_text(json.dumps(out, indent=1))


if __name__ == '__main__':
    if sys.argv[1:2] == ['summary']:
        summary(sys.argv[2])
    else:
        sys.argv = [sys.argv[0], 'run', '--p1', 'perfect', '--experiment', 'p4-1g'] + sys.argv[1:]
        H.main()
