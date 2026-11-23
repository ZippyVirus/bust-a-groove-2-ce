"""Exact model of a CPU defender's answer to an incoming attack (NEW CE 2026-11-23, user amendment: "high-level CPU
opponents successfully defend against too many attacks"), from decomp/game_flow/match_judge/match_judge.c cpu_judge
and combat.c Combat_Resolve:
  - it completes the command except with chance 1 / ((L + 50) * 8) (match_setup.c Cpu_StepInput; ignored here);
  - timing: Good with chance 71 / ((L >> 2) + 90), else Just (rand() % m < 71);
  - it answers an incoming attack with chance (L + add) / 200: add = 60 (retail, CLASSIC), cpu.answer_add (REVISED);
  - the answer is R2 (Dodge button) when L + 50 < rand() % 280, else R1 (Jammer button);
  - against a heavy, an R1 answer switches to R2 with chance L / 128 (cpu.defence_switch_level_div);
  - outcomes: no answer = hit; R2 Good = Block, R2 Just = Dodge; R1 Good = Counter (a heavy: hit), R1 Just = Reflect.
The model also prices each outcome for the attacker with combat_tuning.json (points to the attacker, both ways, plus
the knocked-down turns at `turn_points` each, the victim's average bar award).

    python notes/combat_rebalance_20261117/runtime/attack_model.py [--add 20] [--turn-points 330] [--json out.json]
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
T = json.loads((ROOT / 'tools/combat/combat_tuning.json').read_text(encoding='utf-8'))


def outcomes(L, heavy, add):
    ans = min(1.0, max(0.0, (L + add) / 200))
    good = min(1.0, 71 / ((L >> 2) + 90))
    r2 = max(0.0, min(1.0, (279 - (L + 50)) / 280))
    if heavy:
        r2 = r2 + (1 - r2) * min(1.0, L / T['cpu']['defence_switch_level_div'])
    o = dict(hit=1 - ans, block=ans * r2 * good, dodge=ans * r2 * (1 - good),
             counter=0.0, reflect=ans * (1 - r2) * (1 - good))
    if heavy:
        o['hit'] += ans * (1 - r2) * good           # a Good R1 loses to a heavy
    else:
        o['counter'] = ans * (1 - r2) * good
    return o


def value(o, prof, heavy, turn_points, D):
    """Expected point swing for the attacker (attacker gain + victim loss), knocked turns priced at turn_points."""
    tr, kd = prof['transfer'][heavy], prof['kd'][heavy]
    hit = 2 * tr + kd * turn_points
    block = 2 * (D['block_heavy_transfer'] if heavy else D.get('block_light_transfer', 0))
    counter = D['counter_defender_loss'] - D['counter_attacker_loss']
    return o['hit'] * hit + o['block'] * block + o['counter'] * counter


def main(argv):
    add = int(argv[argv.index('--add') + 1]) if '--add' in argv else T['cpu'].get('answer_add', 60)
    tp = int(argv[argv.index('--turn-points') + 1]) if '--turn-points' in argv else 330
    D = T['defence']
    rows = []
    print(f'CPU answer: (L + {add}) / 200 (retail 60)')
    print('level strength   hit  block dodge counter reflect')
    for L in (20, 40, 60, 80, 100, 127):
        for heavy in (0, 1):
            for a in (60, add):
                o = outcomes(L, heavy, a)
                rows.append(dict(level=L, heavy=heavy, add=a, **o))
                print(f'{L:5} {"heavy" if heavy else "light":6} {a:3}  ' +
                      '  '.join(f'{o[k]:5.2f}' for k in ('hit', 'block', 'dodge', 'counter', 'reflect')))
    print('\nExpected swing per circle vs CPU 100 (attacker gain + victim loss, knocked turns at', tp, 'points)')
    for p in T['profiles']:
        v = [value(outcomes(100, h, add), p, h, tp, D) / (1 + h) for h in (0, 1)]
        print(f'  {p["name"]:10} rate {p["rate"]:.2f} light/circle {v[0]:6.0f}  heavy/circle {v[1]:6.0f}'
              f'  heavy/light {v[1] / v[0]:.2f}  (+ solo theft, lamp, stronger status for the heavy)')
    if '--json' in argv:
        Path(argv[argv.index('--json') + 1]).write_text(json.dumps(rows, indent=1))


if __name__ == '__main__':
    main(sys.argv[1:])
