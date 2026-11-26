"""Attack/defence measurement batch (NEW CE 2026-11-23, user amendment: CPUs defend too well; light attacks need a
full turn of knockdown). Runs balance-harness matches from a cold boot each and appends their run ids, with a label,
to runtime/attack_runs.txt; runtime/attack_report.py reads them.

Scenarios: CPU pairs (each CPU attacks and defends by itself) at levels 40/80/100, and scripted players that attack
(harness tactic 'random': a launch with 20% chance per shared bar while a circle is up; 'mixed' also answers incoming
attacks with Block, Dodge or Reverse at random) against the CPU at each level.

    python notes/combat_rebalance_20261117/runtime/attack_batch.py --label baseline [--pick 0,3]
"""
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
HARNESS = HERE.parent / 'harness' / 'harness.py'
LIST = HERE / 'attack_runs.txt'
# (p1 profile, p2 profile, cpu1, cpu2, char1, char2, stage, tactic1, tactic2)
SCENARIOS = [('no_input', 'no_input', 100, 100, 5, 2, 5, 'none', 'none'),
             ('no_input', 'no_input', 80, 80, 3, 12, 3, 'none', 'none'),
             ('no_input', 'no_input', 40, 40, 21, 9, 9, 'none', 'none'),   # was Burger Dog 32: harness.choose has no variant cycling
             ('accurate', 'no_input', -1, 100, 0, 7, 0, 'random', 'none'),
             ('accurate', 'no_input', -1, 100, 8, 4, 8, 'mixed', 'none'),
             ('accurate', 'no_input', -1, 80, 6, 10, 6, 'random', 'none'),
             ('expert', 'no_input', -1, 100, 1, 11, 1, 'random', 'none'),
             ('good', 'no_input', -1, 40, 13, 21, 13, 'random', 'none')]


def main():
    a = sys.argv[1:]
    label = a[a.index('--label') + 1] if '--label' in a else 'run'
    pick = [int(x) for x in a[a.index('--pick') + 1].split(',')] if '--pick' in a else range(len(SCENARIOS))
    for i in pick:
        p1, p2, c1, c2, ch1, ch2, st, t1, t2 = SCENARIOS[i]
        cmd = [sys.executable, str(HARNESS), 'run', '--p1', p1, '--p2', p2, '--cpu1', str(c1), '--cpu2', str(c2),
               '--char1', str(ch1), '--char2', str(ch2), '--stage', str(st), '--tactic1', t1, '--tactic2', t2,
               '--seed', str(500 + i), '--experiment', f'attack-{label}']
        if '--open-lamps' in a:                        # 10: the draw never opens, so the bar's history is complete
            cmd += ['--open-lamps', a[a.index('--open-lamps') + 1]]
        for attempt in range(2):
            out = subprocess.run(cmd, capture_output=True, text=True, encoding='utf-8', errors='replace')
            end = [l for l in out.stdout.splitlines() if l.startswith('END ')]
            if end and ' completed' in end[0]:
                break                                  # an 'invalid' run (boot timeout, assertion) is retried once
            print('retry', i, out.stderr[-400:], flush=True)
        line = f'{label} {i} {end[0].split()[1] if end else "FAILED"} {" ".join(map(str, SCENARIOS[i]))}'
        print(line, flush=True)
        with LIST.open('a', encoding='utf-8') as f:
            f.write(line + '\n')


if __name__ == '__main__':
    main()
