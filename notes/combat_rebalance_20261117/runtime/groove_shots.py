"""Groove bar screenshots (NEW CE 2026-11-19): a cold-booted VS match, both sides CPU at level 80 (set through
Options > DEBUG by the harness), REBALANCE rules. Polls the bar at about 10 Hz while the game runs at normal
speed and pauses for a screenshot of: a bar with lamps of both colours, a full bar before the draw (when it
fills before the earliest point), the roulette running, the winner's lamp, and the score panel during the
double bars. Writes groove_shots_<tag>.json (what was on the bar at each shot) and shots/groove_<tag>_*.png.

    set BATTLE_BALANCE_HOME=<folder with environment.json for this image>
    python notes/combat_rebalance_20261117/runtime/groove_shots.py [STAGE] [P1] [P2] [TAG]
"""
import json
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE.parent / 'harness'))
import harness as H          # noqa: E402

G = json.loads((ROOT / 'decomp/timing_display/imported.json').read_text())['symbols']['G']


def main():
    stage = int(sys.argv[1]) if len(sys.argv) > 1 else 0
    p1 = int(sys.argv[2]) if len(sys.argv) > 2 else 0
    p2 = int(sys.argv[3]) if len(sys.argv) > 3 else 7
    tag = sys.argv[4] if len(sys.argv) > 4 else f'st{stage}'
    (HERE / 'shots').mkdir(exist_ok=True)
    taken, log = {}, []
    with H.Game() as g:
        g.prepare(p1, p2, stage, 0, cpu=[80, 80])
        g.call('continue')
        t0 = time.monotonic()
        while time.monotonic() - t0 < 300:
            flow = g.val(0x8005E7B4)
            if flow != 19 and time.monotonic() - t0 > 60:
                break
            own = list(g.raw(G, 9))
            lm = g.raw(0x8009EF68, 5)               # matched, finale, finale_state, steps, steps to take
            bonus = list(g.raw(0x8005FBDC, 2))
            lit = sum(1 for o in own if o)
            rec = dict(t=round(time.monotonic() - t0, 1), beat=g.val(0x8005F7C0, 2), total=g.val(0x8005FCA2, 2),
                       own=own, draw=list(lm), lottery=g.val(0x8005FBC5, 1, True), bonus=bonus)
            if not log or (log[-1]['own'], log[-1]['draw'], log[-1]['bonus']) != (own, rec['draw'], bonus):
                log.append(rec)
            for name, cond in (('both_colours', lit >= 2 and {1, 2} <= set(own) and not lm[0]),
                               ('full', lit == 9 and not lm[0]),
                               ('roulette', lm[2] == 2 and 3 <= lm[3] < lm[4]),
                               ('winner', lm[2] == 2 and lm[4] and lm[3] == lm[4]),
                               ('double_bars', any(bonus))):
                if cond and name not in taken:
                    g.call('pause')
                    path = HERE / 'shots' / f'groove_{tag}_{name}.png'
                    g.call('take_screenshot', path=str(path))
                    taken[name] = rec
                    print('shot', name, rec, flush=True)
                    g.call('continue')
            if 'double_bars' in taken and time.monotonic() - t0 > taken['double_bars']['t'] + 2:
                break
            time.sleep(.1)
        g.call('pause')
    (HERE / f'groove_shots_{tag}.json').write_text(json.dumps(dict(stage=stage, characters=[p1, p2], taken=taken,
                                                                    log=log), indent=1) + '\n')
    print('taken', sorted(taken))


if __name__ == '__main__':
    main()
