"""Comeback (rubber band) check from balance-harness runs (NEW CE 2026-11-19): every meter gain in the trace must equal
combat.c Combat_GainQ8 exactly for one of the award bases (Good 12 / Just 18, doubled for a two-bar move, plus the
streak bonus 4 / 6 / 8), using the scores, the chart's scoring beats N, the side's profile rate and the section
(solo halves it). The deficit that gives the full bonus is comeback.deficit (10,000) x N / 256; the bonus grows
linearly to 1 + slope_q8 / 256 (1.40x). The report gives, per run, how many gains matched, and the gains made while
trailing with the multiplier the model needed: proof that the rubber band is live in the running game. Gains in a
frame where an attack resolves (either side's flight byte changes) are attack and defence rewards (Block +25 to the
sender, Dodge, Counter; plan 7.2), which the comeback does not scale; they are counted apart.

    python notes/combat_rebalance_20261117/runtime/comeback_report.py <run folder> [...] [--json out.json]
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
T = json.loads((ROOT / 'tools/combat/combat_tuning.json').read_text())
CB = T['comeback']
RATES = [round(p['rate'] * 128) for p in T['profiles']]
BASES = sorted({b * k + s for b in (T['gain']['good'], T['gain']['just']) for k in (1, T['gain']['two_bar_factor'])
                for s in (0, *T['gain']['streak_bonus'].values())})


def gain_q8(base, me, them, n, rate, solo):
    deficit, full, f = them - me, CB['deficit'] * n // 256, 0
    if deficit > 0 and full > 0:
        f = min(256, deficit * 256 // full)
    g = base * 256
    g = g * rate >> 7
    g = g * (256 + (CB['slope_q8'] * f >> 8)) >> 8
    if solo:
        g = g * T['gain']['solo_q8'] >> 8
    return g, f


def report(run):
    rows = [json.loads(l) for l in (run / 'score_trace.jsonl').read_text().splitlines()]
    rows = [r for r in rows if r.get('overlay_valid') and r.get('combat')]
    gains, matched, trailing, rewards = 0, 0, [], 0
    for a, b in zip(rows, rows[1:]):
        for s in (0, 1):
            ma = a['combat'][16 * s] | a['combat'][16 * s + 1] << 8
            mb = b['combat'][16 * s] | b['combat'][16 * s + 1] << 8
            if mb <= ma or mb >= T['meter']['capacity'] * 256:
                continue
            if any(a['combat'][16 * k + 7] != b['combat'][16 * k + 7] for k in (0, 1)):
                rewards += 1
                continue
            gains += 1
            rate = RATES[b['combat'][16 * s + 6]] if b['combat'][16 * s + 6] < len(RATES) else 128
            hit = None
            for r in (a, b):                       # the award may read the scores before or after they move
                for base in BASES:
                    g, f = gain_q8(base, r['scores'][s], r['scores'][s ^ 1], b['scoring_beats'], rate,
                                   b['section'] != 3)
                    if g == mb - ma:
                        hit = (base, f, r['scores'][s ^ 1] - r['scores'][s])
                        break
                if hit:
                    break
            if hit:
                matched += 1
                if hit[1] > 0:
                    trailing.append(dict(side=s + 1, base=hit[0], deficit=hit[2], f_q8=hit[1],
                                         multiplier=round(1 + CB['slope_q8'] * hit[1] / 256 / 256, 3),
                                         progress=round(b['progress'], 3)))
    meta = json.loads((run / 'metadata.json').read_text())
    n = rows[-1]['scoring_beats'] if rows else None
    return dict(run=run.name, scenario=meta.get('scenario'), stage=meta.get('stage_slot'), scoring_beats=n,
                full_bonus_deficit=n and CB['deficit'] * n // 256, gains=gains, matched=matched, attack_rewards=rewards,
                trailing_gains=len(trailing), max_multiplier=max((t['multiplier'] for t in trailing), default=1.0),
                samples=trailing[:: max(1, len(trailing) // 8)][:8], ok=gains > 0 and matched == gains)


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
