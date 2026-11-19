"""Completion of commands in balance-harness runs (NEW CE 2026-11-19, Mix rebalance check).

For each run folder: per side, the judged bars (judge tick frames) split into completed commands (ids 1-42,
50-80), misses (the miss chain 0x7C-0x81) and other results (attacks, defences), the Just share of completed
commands, the mean length of the commands judged, and the final scores. Comparing a Mix-mode run with a
Normal-mode run of the same scripted skill shows whether the longer Mix lists can still be danced.

    python notes/combat_rebalance_20261117/runtime/mix_report.py RUN [RUN ...] [--json out.json]
"""
import json
import sys
from pathlib import Path


def report(run):
    meta = json.loads((run / 'metadata.json').read_text())
    sides = [dict(done=0, miss=0, other=0, just=0) for _ in (0, 1)]
    last = None
    for line in (run / 'score_trace.jsonl').read_text().splitlines():
        r = json.loads(line)
        if not r.get('overlay_valid') or not r.get('judge_tick'):
            continue
        key = r['bar']
        if key == last:
            continue
        last = key
        for s in (0, 1):
            S = r['sides'][s]
            cmd = S['judged_command']
            if S['result_kind'] != 1:
                continue
            if 1 <= cmd <= 42 or 50 <= cmd <= 80:
                sides[s]['done'] += 1
                sides[s]['just'] += bool(S['just'])
            elif 0x7C <= cmd <= 0x81:
                sides[s]['miss'] += 1
            else:
                sides[s]['other'] += 1
    for s in sides:
        n = s['done'] + s['miss']
        s['completed_share'] = round(s['done'] / n, 3) if n else None
        s['just_share'] = round(s['just'] / s['done'], 3) if s['done'] else None
    return dict(run=run.name, mode=meta.get('mode'), stage=meta.get('stage_slot'), characters=meta.get('characters'),
                scenario=meta.get('scenario'), status=meta.get('status'), sides=sides)


def main(argv):
    out = None
    if '--json' in argv:
        i = argv.index('--json'); out = Path(argv[i + 1]); argv = argv[:i] + argv[i + 2:]
    reports = [report(Path(a)) for a in argv]
    for r in reports:
        print(json.dumps(r))
    if out:
        out.write_text(json.dumps(reports, indent=1) + '\n')


if __name__ == '__main__':
    main(sys.argv[1:])
