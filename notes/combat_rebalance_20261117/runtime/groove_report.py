"""Groove bar acceptance (NEW CE 2026-11-19) from balance-harness runs (harness data/<run id>: score_trace.jsonl,
metadata.json). The harness snapshot carries `groove` (lamp_meter.c G: owners[9], ages[9], next, newest, pop),
`matched`, `finale_state`, `pulse` (steps taken, steps to take), `sentinel` (g_LampMatchPlayers), `ownership`
(g_LampMatchLatched) and `bonus` (g_BonusBars).

Per run: the song fraction at which the bar first held 3 / 6 / 9 lamps; when the draw opened, and whether that was
at or after earliest_q8 / 256 of the chart's beats on a full bar, or deadline_q8 / 256 on a bar of deadline_lamps
or more (the code's own test: beat * 256 >= q8 * total); each
side's lamps when it opened; the roulette's landing lamp and that it belongs to the winner; who got the 8 double
bars and that only the winner did, when the song still had a shared section with 8+ beats left after the win
(the native hype voice, and so the stage's payout, needs one: Match_UpdateFrame E); lamps knocked out (a lit lamp
going dark before the draw, which only Groove_Knock does).

    python notes/combat_rebalance_20261117/runtime/groove_report.py <run folder> [...] [--json out.json]
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
GROOVE = json.loads((ROOT / 'tools/combat/combat_tuning.json').read_text())['groove']
EARLIEST, DEADLINE, FEW = GROOVE['earliest_q8'], GROOVE['deadline_q8'], GROOVE['deadline_lamps']


def report(run):
    meta = json.loads((run / 'metadata.json').read_text())
    filled, opened, won, paid, knocks, prev, last, payable = {}, None, None, None, [], None, None, False
    for line in (run / 'score_trace.jsonl').read_text().splitlines():
        r = json.loads(line)
        if not r.get('overlay_valid') or r.get('groove') is None or not r.get('total_beats'):
            continue
        own = r['groove'][:9]
        lit = sum(1 for o in own if o)
        for k in (3, 6, 9):
            if lit >= k:
                filled.setdefault(k, round(r['progress'], 3))
        if prev and not r['matched']:
            for n in range(9):
                if prev[n] and not own[n]:
                    knocks.append(dict(lamp=n, owner=prev[n], progress=round(r['progress'], 3)))
        if r['matched'] and opened is None:
            q = EARLIEST if lit == 9 else DEADLINE if lit >= FEW else 256
            opened = dict(progress=round(r['progress'], 3), beat=r['beat'], total=r['total_beats'], lamps=lit,
                          early=r['beat'] * 256 < q * r['total_beats'], own=own,
                          share=[own.count(1), own.count(2)])
        if won is None and r['sentinel'] in (1, 2):
            landing = r['pulse'][1] % 9
            won = dict(winner=r['sentinel'], latched=r['ownership'], landing=landing, own=own,
                       owner_of_landing=own[landing], progress=round(r['progress'], 3))
        if won and r['section'] == 3 and r['section_beats_left'] >= 8:
            payable = True
        if paid is None and any(r['bonus']):
            paid = dict(bonus=r['bonus'], progress=round(r['progress'], 3), sentinel=r['sentinel'])
        prev, last = own, r
    checks = dict(
        draw_not_early=opened is None or not opened['early'],
        landing_is_winners=won is None or won['owner_of_landing'] == won['winner'] == won['latched'],
        only_winner_paid=paid is None or (won is not None and
                                          [s + 1 for s in (0, 1) if paid['bonus'][s]] == [won['winner']]),
        paid_after_win=won is None or paid is not None or not payable)
    return dict(run=run.name, scenario=meta.get('scenario'), stage=meta.get('stage_slot'),
                characters=meta.get('characters'), mode=meta.get('mode'), status=meta.get('status'),
                filled=filled, opened=opened, won=won, paid=paid, payable_after_win=payable, knocks=knocks,
                final=last and dict(progress=round(last['progress'], 3), scores=last['scores'], own=last['groove'][:9]),
                checks=checks, ok=all(checks.values()))


def main(argv):
    out = None
    if '--json' in argv:
        i = argv.index('--json'); out = Path(argv[i + 1]); argv = argv[:i] + argv[i + 2:]
    reports = [report(Path(a)) for a in argv]
    for r in reports:
        print(json.dumps(r))
    draws = [r for r in reports if r['won']]
    summary = dict(runs=len(reports), draws=len(draws), all_ok=all(r['ok'] for r in reports),
                   opened_at=[r['opened']['progress'] for r in reports if r['opened']],
                   winner_vs_share=[(r['won']['winner'], r['opened']['share']) for r in draws if r['opened']],
                   knocks=sum(len(r['knocks']) for r in reports))
    print(json.dumps(summary))
    if out:
        out.write_text(json.dumps(dict(summary=summary, runs=reports), indent=1) + '\n')


if __name__ == '__main__':
    main(sys.argv[1:])
