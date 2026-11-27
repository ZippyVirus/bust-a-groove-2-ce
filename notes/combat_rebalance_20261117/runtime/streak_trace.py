"""Why do CE streaks pass 8? (NEW CE 2026-11-27, user: "why do streaks go higher? what commands appear on higher
streaks than 8?"). Cold boot of the harness disc, VERSUS Heat v Kitty-N, both CPU 100 (or as given), the whole song.
Polled every 50 ms; a row is kept whenever a side's offered command, last result, streak or level, the section turn,
the solo-section count, the stolen-turn flag or the groove-draw state changes. Writes streak_trace.json beside this
file; prints every run of streak > 8 with the commands that built it.

    python streak_trace.py [P1 P2] [--cpu 100]
"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
drv = T.drv
MS = 0x8005FC18
args = [a for a in sys.argv[1:] if not a.startswith('--')][:2]
p1, p2 = (int(args[0]), int(args[1])) if len(args) > 1 else (0, 7)
cpu = int(sys.argv[sys.argv.index('--cpu') + 1]) if '--cpu' in sys.argv else 100


def side(s):
    b = MS + s * 0x32
    return dict(cmd=drv.read(b + 0x02, 2), last=drv.read(b + 0x18, 2, True), streak=drv.read(b + 0x16, 2, True),
                level=drv.read(b + 0x1C, 2), sitout=drv.read(b + 0x28, 2, True))


def state():
    return dict(turn=drv.read(0x8005FB4A, 1), solo=drv.read(0x8005FBA0, 1), stolen=drv.read(0x801CC4DA, 1),
                draw=drv.read(0x8005FBC5, 1), p1=side(0), p2=side(1))


rows, out = [], dict(disc=T.ENV['disc'], p1=p1, p2=p2, cpu=cpu)
try:
    T.harness_match(p1, p2, [cpu, cpu])
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    last, t0 = None, time.monotonic()
    while time.monotonic() - t0 < 330:
        if drv.read(0x8005E7B4) != 19:
            break
        s = state()
        if s != last:
            s['beat'] = drv.read(0x8005F7C0, 2)
            s['left'] = drv.read(0x8005FB48, 2, True)
            rows.append(s)
            last = {k: v for k, v in s.items() if k not in ('beat', 'left')}
        time.sleep(0.05)
    out['rows'] = rows
    runs = []
    for k in ('p1', 'p2'):
        cur = []
        for r in rows:
            st = r[k]['streak']
            if st > 8:
                cur.append(r)
            elif cur:
                runs.append((k, cur)); cur = []
        if cur:
            runs.append((k, cur))
    out['runs'] = [dict(side=k, beats=[r['beat'] for r in c], streak=[r[k]['streak'] for r in c],
                        cmd=[r[k]['cmd'] for r in c], last=[r[k]['last'] for r in c], level=[r[k]['level'] for r in c],
                        turn=[r['turn'] for r in c]) for k, c in runs]
    out['max_streak'] = {k: max(r[k]['streak'] for r in rows) for k in ('p1', 'p2')}
    print('max streak', out['max_streak'], 'runs past 8:', len(runs), flush=True)
    for r in out['runs']:
        print(r['side'], 'beats', r['beats'][0], '..', r['beats'][-1], 'streak', r['streak'], 'cmd', r['cmd'],
              'level', r['level'], 'turn', r['turn'], flush=True)
finally:
    (HERE / 'streak_trace.json').write_text(json.dumps(out, indent=1))
