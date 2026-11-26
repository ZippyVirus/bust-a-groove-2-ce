"""Groove bar screenshots and CPU behaviour (NEW CE 2026-11-19): a cold-booted VS match, both sides CPU at level 80
(set through Options > DEBUG by the harness), REBALANCE rules, at normal speed. Polls about 10 times a second and
pauses for a screenshot of: lamps of both colours, a full bar before the draw (when it fills before the earliest
point), the roulette running, the winner's lamp, the bar shrinking away, the score panel during the double bars. Also logs what the CPUs do
with the new combat rules: launches (light or heavy, CE_Combat flight), hits taken (MatchSide hit flag), Blocks (the
blue guard timer), lamps knocked off (a lamp going dark before the draw), and the draw. Writes
groove_shots_<tag>.json and shots/groove_<tag>_*.png.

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

SYM = json.loads((ROOT / 'decomp/timing_display/imported.json').read_text())['symbols']
G, COMBAT = SYM['G'], SYM['CE_Combat']
MS = 0x8005FC18


def main():
    stage = int(sys.argv[1]) if len(sys.argv) > 1 else 0
    p1 = int(sys.argv[2]) if len(sys.argv) > 2 else 0
    p2 = int(sys.argv[3]) if len(sys.argv) > 3 else 7
    tag = sys.argv[4] if len(sys.argv) > 4 else f'st{stage}'
    (HERE / 'shots').mkdir(exist_ok=True)
    taken, log = {}, []
    cpu = dict(light=[0, 0], heavy=[0, 0], hits_taken=[0, 0], blocks=[0, 0], knocked=[0, 0])
    prev = None
    with H.Game() as g:
        g.prepare(p1, p2, stage, 0, cpu=[80, 80])
        g.call('continue')
        t0 = time.monotonic()
        while time.monotonic() - t0 < 300:
            flow = g.val(0x8005E7B4)
            if flow != 19:                          # the match scene (state 19) owns the Game Flow overlay
                if time.monotonic() - t0 > 60:
                    break
                prev = None
                time.sleep(.1)
                continue
            gr = g.raw(G, 24)
            own = list(gr[:9])
            lm = g.raw(0x8009EF68, 5)               # matched, finale, finale_state, steps, steps to take
            bonus = list(g.raw(0x8005FBDC, 2))
            cb = g.raw(COMBAT, 32)
            sides = [g.raw(MS + 0x32 * s, 0x32) for s in (0, 1)]
            cur = dict(flight=[cb[16 * s + 7] for s in (0, 1)], hit=[sides[s][0x2D] for s in (0, 1)],
                       tint=[cb[16 * s + 15] for s in (0, 1)], own=own, matched=lm[0])
            if prev:
                for s in (0, 1):
                    if cur['flight'][s] and not prev['flight'][s]:
                        cpu['heavy' if cur['flight'][s] == 2 else 'light'][s] += 1
                    if cur['hit'][s] and not prev['hit'][s]:
                        cpu['hits_taken'][s] += 1
                    if cur['tint'][s] and not prev['tint'][s]:
                        cpu['blocks'][s] += 1
                if not cur['matched']:
                    for n in range(9):
                        if prev['own'][n] in (1, 2) and not own[n]:
                            cpu['knocked'][prev['own'][n] - 1] += 1
            prev = cur
            lit = sum(1 for o in own if o)
            rec = dict(t=round(time.monotonic() - t0, 1), beat=g.val(0x8005F7C0, 2), total=g.val(0x8005FCA2, 2),
                       own=own, draw=list(lm), lottery=g.val(0x8005FBC5, 1, True), bonus=bonus,
                       flight=cur['flight'], meter=[cb[16 * s] | cb[16 * s + 1] << 8 for s in (0, 1)],
                       profile=[cb[16 * s + 6] for s in (0, 1)])
            if not log or (log[-1]['own'], log[-1]['draw'], log[-1]['bonus'], log[-1]['flight']) != \
                    (own, rec['draw'], bonus, rec['flight']):
                log.append(rec)
            for name, cond in (('both_colours', lit >= 2 and {1, 2} <= set(own) and not lm[0]),
                               ('full', lit == 9 and not lm[0]),
                               ('roulette', lm[2] == 2 and lm[3] != lm[4] and lm[3] != 0xFF),
                               ('winner', lm[2] == 2 and lm[4] and lm[3] == lm[4]),
                               ('shrink', lm[2] == 3),
                               ('double_bars', any(bonus))):
                if cond and name not in taken:
                    g.call('pause')
                    path = HERE / 'shots' / f'groove_{tag}_{name}.png'
                    g.call('take_screenshot', path=str(path))
                    taken[name] = rec
                    print('shot', name, rec, flush=True)
                    g.call('continue')
            time.sleep(.1)                          # to the song end: the CPU log covers the whole match
        g.call('pause')
    (HERE / f'groove_shots_{tag}.json').write_text(json.dumps(dict(stage=stage, characters=[p1, p2], taken=taken,
                                                                    cpu=cpu, log=log), indent=1) + '\n')
    print('taken', sorted(taken))
    print('cpu', json.dumps(cpu))


if __name__ == '__main__':
    main()
