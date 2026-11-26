"""Lottery measurement batch (NEW CE 2026-11-21, combat rebalance amendment s4).

Every scenario twice: a REVISED trace run with the draw disabled (--open-lamps 10; lottery_rules.py replays any
opening rule on its bar history) and a CLASSIC run (the retail lottery, the vanilla baseline). Scenarios mix scripted
skill profiles (harness PROFILES: expert, accurate, good, beginner) and CPU pairs, across characters and stages
(different songs, lengths and tempos). Cold boot per run (the harness boots the disc).

    python notes/combat_rebalance_20261117/runtime/lottery_batch.py [--set 2] [--repeat N] [--only trace|classic] [--pick 0,8]
Run folders: the harness data folder; their ids are appended to runtime/lottery_runs.txt.
"""
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
HARNESS = HERE.parent / 'harness' / 'harness.py'
LIST = HERE / 'lottery_runs.txt'
# (p1 profile, p2 profile, cpu1, cpu2, char1, char2, stage)
SCENARIOS = [('expert', 'expert', -1, -1, 0, 7, 0), ('accurate', 'accurate', -1, -1, 2, 5, 2),
             ('accurate', 'good', -1, -1, 8, 12, 8), ('good', 'good', -1, -1, 4, 9, 4),
             ('good', 'beginner', -1, -1, 1, 3, 1), ('beginner', 'beginner', -1, -1, 10, 13, 10),
             ('accurate', 'beginner', -1, -1, 6, 11, 6),
             ('no_input', 'no_input', 40, 40, 14, 15, 14), ('no_input', 'no_input', 80, 80, 16, 17, 16),
             ('no_input', 'no_input', 100, 100, 5, 2, 5)]


# Set 2: a scripted player against the CPU (the 1P campaign's case) at three CPU levels, other characters and stages
SET2 = [('accurate', 'no_input', -1, 40, 3, 9, 3), ('accurate', 'no_input', -1, 80, 7, 1, 7),
        ('accurate', 'no_input', -1, 100, 9, 4, 9), ('good', 'no_input', -1, 40, 11, 0, 11),
        ('good', 'no_input', -1, 80, 12, 6, 12), ('good', 'no_input', -1, 100, 13, 8, 13),
        ('beginner', 'no_input', -1, 40, 15, 10, 15), ('beginner', 'no_input', -1, 80, 2, 14, 2),
        ('expert', 'no_input', -1, 80, 5, 16, 16), ('good', 'good', -1, -1, 17, 12, 0)]


def main(argv):
    global SCENARIOS
    if '--set' in argv and argv[argv.index('--set') + 1] == '2':
        SCENARIOS = SET2
    repeat = int(argv[argv.index('--repeat') + 1]) if '--repeat' in argv else 1
    only = argv[argv.index('--only') + 1] if '--only' in argv else None
    # --pick 0,8: only these scenario indices (to rerun failed runs)
    pick = {int(x) for x in argv[argv.index('--pick') + 1].split(',')} if '--pick' in argv else None
    for k in range(repeat):
        for n, (p1, p2, c1, c2, ch1, ch2, stage) in enumerate(SCENARIOS):
            if pick is not None and n not in pick:
                continue
            for kind in ('trace', 'classic'):
                if only and kind != only:
                    continue
                args = [sys.executable, str(HARNESS), 'run', '--p1', p1, '--p2', p2, '--cpu1', str(c1), '--cpu2', str(c2),
                        '--char1', str(ch1), '--char2', str(ch2), '--stage', str(stage), '--seed', str(1000 + 37 * n + k),
                        '--experiment', f'lottery-{kind}']
                args += ['--open-lamps', '10'] if kind == 'trace' else ['--classic']
                r = subprocess.run(args, capture_output=True, text=True)
                run = next((l.split()[1] for l in r.stdout.splitlines() if l.startswith('RUN ')), None)
                print(kind, p1, p2, c1, c2, ch1, ch2, stage, '->', run, 'exit', r.returncode, flush=True)
                if r.returncode:
                    print(r.stderr[-1500:], flush=True)
                if run and not r.returncode:
                    with LIST.open('a') as f:
                        f.write(f'{kind} {run}\n')


if __name__ == '__main__':
    main(sys.argv[1:])
