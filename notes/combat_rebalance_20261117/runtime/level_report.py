"""Phase 3 acceptance rows 1 and 2 (plan section 14) from balance-harness runs (NEW CE, 2026-11-19).

For each run folder given (harness data/<run id>, with score_trace.jsonl and metadata.json): per side, the
song fraction (beat / total beats) at which the command level first reached each value, and whether the level
ever fell during the match (the trace's `tier` is MatchSide.level, +0x1C). Rebalance rules: the level comes
from groove points and must never fall; row 2 wants a scripted Accurate side at level 4 between 40% and 55%.

    python notes/combat_rebalance_20261117/runtime/level_report.py <run folder> [...] [--json out.json]
"""
import json
import sys
from pathlib import Path


def report(run):
    meta = json.loads((run / 'metadata.json').read_text())
    first = [{}, {}]
    fell = [[], []]
    last = [None, None]
    rows = 0
    for line in (run / 'score_trace.jsonl').read_text().splitlines():
        r = json.loads(line)
        if not r.get('overlay_valid') or r.get('progress') is None:
            continue
        rows += 1
        for s in (0, 1):
            t = r['sides'][s]['tier']
            if last[s] is not None and t < last[s]:
                fell[s].append((r['frame'], last[s], t))
            last[s] = t
            first[s].setdefault(t, round(r['progress'], 3))
    return dict(run=run.name, scenario=meta.get('scenario'), stage=meta.get('stage_slot'),
                characters=meta.get('characters'), tactics=meta.get('tactics'), status=meta.get('status'),
                rows=rows, final_level=last, first_reached=[{str(k): v for k, v in sorted(f.items())} for f in first],
                level_fell=fell,
                accurate_level4=[first[s].get(4) for s in (0, 1) if meta.get('scenario', [None, None])[s] == 'accurate'])


def main(argv):
    out = None
    if '--json' in argv:
        i = argv.index('--json'); out = Path(argv[i + 1]); argv = argv[:i] + argv[i + 2:]
    reports = [report(Path(a)) for a in argv]
    for r in reports:
        print(json.dumps(r))
    checks = dict(
        level_never_falls=all(not f for r in reports for f in r['level_fell']),
        accurate_level4_40_to_55=[(r['stage'], a) for r in reports for a in r['accurate_level4']])
    checks['accurate_in_window'] = all(a is not None and .40 <= a <= .55 for _, a in checks['accurate_level4_40_to_55'])
    print(json.dumps(checks))
    if out:
        out.write_text(json.dumps(dict(runs=reports, checks=checks), indent=1) + '\n')


if __name__ == '__main__':
    main(sys.argv[1:])
