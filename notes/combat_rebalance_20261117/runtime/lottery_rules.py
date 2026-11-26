"""Groove-bar draw rules evaluated on measured bar histories (NEW CE 2026-11-21, combat rebalance amendment s4).

Input: balance-harness runs (harness/harness.py run ... --open-lamps 10) in which the draw never opens, so the trace
holds the bar's whole history; until a rule opens its draw, the bar evolves exactly as in that run (the opening rule
reads the bar and never changes it), so any rule can be replayed exactly up to its opening. Also CLASSIC runs
(--classic): the retail lottery as the game ran it (g_LampMatchPlayers set = a lottery).

A rule: lit lamps needed (open), the earliest song fraction (earliest_q8 / 256), optionally a late shortcut (deadline
lamps from deadline_q8 / 256) and a latest fraction. Per rule and run: whether a draw opens, when, each side's lamps;
each side's chance to win = its share of the lit lamps (the roulette); whether a shared section with 8+ beats was
still left afterwards (the native hype voice and so the 8 double bars need one: groove_report.py's payable); the
leader before the draw, and the expected chance that the 8 double bars (the winner's own scoring in its next 8 bars,
counted again) change the leader at the end.

    python notes/combat_rebalance_20261117/runtime/lottery_rules.py RUN_FOLDER [...] [--json out.json]
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
RULES = [dict(name='full bar from 40% (current, no shortcut)', open=9, earliest=102),
         dict(name='full bar from 40%, or 3+ lamps from 65% (2026-11-19)', open=9, earliest=102, deadline=(166, 3)),
         dict(name='8+ lamps from 40%', open=8, earliest=102),
         dict(name='7+ lamps from 40%', open=7, earliest=102),
         dict(name='6+ lamps from 40%', open=6, earliest=102),
         dict(name='7+ lamps from 40%, until 85%', open=7, earliest=102, latest=218),
         dict(name='8+ lamps from 35%', open=8, earliest=90),
         # a cutoff by beats left, so a draw only opens while the whole 8-bar prize can still follow
         dict(name='7+ lamps from 40%, 48+ beats left', open=7, earliest=102, left=48),
         dict(name='6+ lamps from 40%, 48+ beats left', open=6, earliest=102, left=48),
         dict(name='6+ lamps from 40%, 56+ beats left', open=6, earliest=102, left=56),
         dict(name='6+ lamps from 35%, 48+ beats left', open=6, earliest=90, left=48)]
ROULETTE_FRAMES = 150          # roulette and finale before the native chain can pay (about 2.5 s at 60 fps)


def rows(run):
    out = []
    for line in (run / 'score_trace.jsonl').read_text().splitlines():
        r = json.loads(line)
        if r.get('overlay_valid') and r.get('groove') is not None and r.get('total_beats'):
            out.append(r)
    return out


def leader(scores):
    return 0 if scores[0] > scores[1] else 1 if scores[1] > scores[0] else None


def replay(rs, rule):
    for k, r in enumerate(rs):
        own, pop = r['groove'][:9], r['groove'][20]
        lit = sum(1 for o in own if o)
        q = None
        if lit >= rule['open']:
            q = rule['earliest']
        elif rule.get('deadline') and lit >= rule['deadline'][1]:
            q = rule['deadline'][0]
        if q is None or pop < 16 or r['beat'] * 256 < q * r['total_beats']:
            continue
        if rule.get('latest') and r['beat'] * 256 >= rule['latest'] * r['total_beats']:
            return None
        if rule.get('left') and r['total_beats'] - r['beat'] < rule['left']:
            return None
        return draw(rs, k, [own.count(1), own.count(2)])
    return None


def draw(rs, k, share):
    """A draw opening at row k on a bar of `share` lamps (P1, P2): when the native chain can pay, whether the whole
    prize fits, each side's chance, and the expected chance that the 8 double bars change the final leader."""
    r, lit = rs[k], sum(share)
    pay = None                     # first frame of a shared section with 8+ beats left, after the roulette
    for j in range(k + ROULETTE_FRAMES, len(rs)):
        if rs[j]['section'] == 3 and rs[j]['section_beats_left'] >= 8:
            pay = j
            break
    final = rs[-1]['scores']
    swing = 0.0                    # chance the 8 double bars change the final leader
    if pay is not None:
        end = min(len(rs) - 1, pay + 8 * 4 * 30)   # about 8 bars (30 frames a beat at 120 BPM)
        earned = [rs[end]['scores'][s] - rs[pay]['scores'][s] for s in (0, 1)]
        for side in (0, 1):
            p = share[side] / lit
            with_bonus = list(final)
            with_bonus[side] += max(0, earned[side])
            if leader(with_bonus) != leader(final):
                swing += p
    # the whole prize: 8 bars (32 beats) of song left once the native chain pays
    full = pay is not None and rs[pay]['total_beats'] - rs[pay]['beat'] >= 32
    return dict(progress=round(r['progress'], 3), lamps=lit, share=share, payable=pay is not None, full_prize=full,
                beats_left_at_pay=rs[pay]['total_beats'] - rs[pay]['beat'] if pay is not None else None,
                leader_before=leader(r['scores']), lead_before=r['scores'][0] - r['scores'][1],
                p_win=[round(share[0] / lit, 3), round(share[1] / lit, 3)], swing=round(swing, 3),
                p_leader_wins=round(share[leader(r['scores'])] / lit, 3) if leader(r['scores']) is not None else None)


def classic(rs):
    """The retail lottery: the match (g_LampMatchPlayers 1/2/3), and whether its double bars were paid at all (a
    match after the song's last shared section, or after the song, never pays)."""
    for r in rs:
        if r.get('sentinel') in (1, 2, 3):
            paid = [x for x in rs if max(x.get('bonus') or [0]) > 0]
            return dict(progress=round(r['progress'], 3), winner=r['sentinel'], paid=bool(paid),
                        paid_progress=round(paid[0]['progress'], 3) if paid else None)
    return None


def main(argv):
    out = None
    if '--json' in argv:
        i = argv.index('--json'); out = Path(argv[i + 1]); argv = argv[:i] + argv[i + 2:]
    runs = []
    for a in argv:
        run = Path(a)
        meta = json.loads((run / 'metadata.json').read_text())
        rs = rows(run)
        if not rs:
            continue
        kind = 'classic' if any('CLASSIC' in w for w in meta.get('ram_writes', [])) else \
            'trace' if any('= 10' in w for w in meta.get('ram_writes', [])) else 'live'
        rec = dict(run=run.name, kind=kind, scenario=meta.get('scenario'), cpu=meta.get('cpu_levels'),
                   characters=meta.get('characters'), stage=meta.get('stage_slot'),
                   complete=rs[-1]['progress'] > 0.97, final=rs[-1]['scores'])
        if kind == 'classic':
            rec['classic'] = classic(rs)
        elif kind == 'trace':
            rec['rules'] = {rule['name']: replay(rs, rule) for rule in RULES}
            rec['max_lamps'] = max(sum(1 for o in r['groove'][:9] if o) for r in rs)
        runs.append(rec)
    summary = {}
    cl = [r for r in runs if r['kind'] == 'classic' and r['complete']]
    if cl:
        summary['vanilla lottery (CLASSIC)'] = dict(runs=len(cl), draws=sum(1 for r in cl if r['classic']),
                                                    rate=round(sum(1 for r in cl if r['classic']) / len(cl), 3),
                                                    paid=sum(1 for r in cl if r['classic'] and r['classic']['paid']))
    tr = [r for r in runs if r['kind'] == 'trace' and r['complete']]
    for rule in RULES:
        got = [r['rules'][rule['name']] for r in tr]
        draws = [d for d in got if d]
        if not tr:
            break
        summary[rule['name']] = dict(
            runs=len(tr), draws=len(draws), rate=round(len(draws) / len(tr), 3),
            payable=sum(1 for d in draws if d['payable']),
            full_prize=sum(1 for d in draws if d['full_prize']),
            mean_progress=round(sum(d['progress'] for d in draws) / len(draws), 3) if draws else None,
            leader_win_chance=round(sum(d['p_leader_wins'] for d in draws if d['p_leader_wins'] is not None) /
                                    max(1, sum(1 for d in draws if d['p_leader_wins'] is not None)), 3),
            expected_lead_changes=round(sum(d['swing'] for d in draws), 2))
    for r in runs:
        print(json.dumps(r))
    print(json.dumps(summary, indent=1))
    if out:
        out.write_text(json.dumps(dict(summary=summary, runs=runs), indent=1) + '\n')


if __name__ == '__main__':
    main(sys.argv[1:])
