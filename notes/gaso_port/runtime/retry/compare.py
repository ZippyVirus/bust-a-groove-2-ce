"""Compare a retry_log.py result: the Retry opening against the first opening at equal song clocks.

    python compare.py runs/<tag>.json [--rows N] [--ref runs/<stock>.json]

--ref takes the first opening from another run on the same stage (emulate_fix.py --early logs none).

Prints the first rows of both logs, the frame where the camera's intro state was restarted
(ticks back to 0 after SONG_STARTED), and per-clock pose differences (eye/target max |delta|).
"""
import json, sys
from pathlib import Path


def main():
    path = Path(sys.argv[1]); n = int(sys.argv[sys.argv.index('--rows') + 1]) if '--rows' in sys.argv else 12
    d = json.loads(path.read_text())
    first, retry = d['first_rows'], d['retry_rows']
    if '--ref' in sys.argv:         # first opening of another run on the same stage (stock build)
        first = json.loads(Path(sys.argv[sys.argv.index('--ref') + 1]).read_text())['first_rows']
    fmt = lambda i, r: (f"{i:4d} clk {r['clock']:5d} first {r['first']:4d} beat {r['beat']:3d} flow {r['flow']:2d} "
                        f"st {r['state']:2d} ticks {r['ticks']:4d} sng {r['started']} "
                        f"timer {r.get('mtimer', '-')} last {r.get('last_timer', '-')} menu {r.get('menu', '-')} "
                        f"eye {r['eye']} tgt {r['target']}")
    print('paused:', fmt(0, d['paused_rows'][0]))
    print('-- first opening'); [print(fmt(i, r)) for i, r in enumerate(first[:n])]
    print('-- retry opening'); [print(fmt(i, r)) for i, r in enumerate(retry[:n])]
    restart = next((i for i, r in enumerate(retry) if r['started'] == 0), None)
    print('retry: first row with SONG_STARTED 0:', restart, retry[restart] if restart is not None else '')
    by_clock = {}
    for r in first:
        by_clock.setdefault(r['clock'], r)
    diffs, seen = [], set()
    for i, r in enumerate(retry):
        f = by_clock.get(r['clock'])
        if f is None or r['clock'] in seen or not (0 < r['first'] > r['clock']):
            continue
        seen.add(r['clock'])
        diffs.append((r['clock'], max(abs(a - b) for a, b in zip(r['eye'] + r['target'], f['eye'] + f['target']))))
    bad = [c for c, m in diffs if m > 2]
    print(f'clocks compared before the first beat: {len(diffs)}, pose differs (>2) at {len(bad)}',
          f'(clocks {bad[:6]}..{bad[-3:]})' if bad else '')
    home = sum(1 for r in retry if 0 < r['first'] > r['clock'] and r['eye'] == [0, 752, 4000])
    home1 = sum(1 for r in first if 0 < r['first'] > r['clock'] and r['eye'] == [0, 752, 4000])
    print(f'frames before the first beat on the home shot: first {home1}, retry {home}')
    clocks = [r['clock'] for r in retry if 0 < r['first'] > r['clock']]
    print('retry clocks before first beat: min', min(clocks) if clocks else None,
          'first opening min', min(r['clock'] for r in first))


if __name__ == '__main__':
    main()
