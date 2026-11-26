"""Attack and defence outcomes from balance-harness runs (NEW CE 2026-11-23, user amendment: "high-level CPU opponents
successfully defend against too many attacks"). Reads each run's score_trace.jsonl (one row per frame; `combat` is both
sides' CombatSide, 16 bytes each: meter u16 +0, flight +7 (1 light, 2 heavy in flight), kd_bars +9, status +10,
tint +15) and `sides` (MatchSide: attack, power, cpu_level, ...).

Needs an image built from 3c36fd5 or later: every defence (Block, Dodge, Counter, Reflect) sets the defender's
`tint` (bit 7 = Counter), which is how the defences are told apart here:
  - launch    the owner's flight byte rises from 0 (its value is the strength);
  - reflect   the defender's tint rises while the owner's flight stays up (the vanilla reflect sends it back);
  - counter   the defender's tint rises with bit 7;
  - block     the defender's tint rises, flight cleared, its answer is R2 (0xAA) Good; 'crack' when the launch was Just
              (image q and later: a crack or break);
  - dodge     the defender's tint rises, flight cleared, its answer is R2 Just;
  - hit       flight cleared and the target's kd_bars rises;
  - whiff     flight cleared with neither (a downed target, a big move, a guard break).
The target is the opponent while the attack's power is odd and its owner after a reflect (even power).

    python notes/combat_rebalance_20261117/runtime/attack_report.py <run folder> [...] [--json out.json]
"""
import json
import sys
from collections import Counter
from pathlib import Path


def rows_of(run):
    for line in (run / 'score_trace.jsonl').read_text().splitlines():
        r = json.loads(line)
        if r.get('overlay_valid') and r.get('combat'):
            yield r


def report(run):
    meta = json.loads((run / 'metadata.json').read_text())
    events, prev, frames, kd_frames = [], None, 0, [0, 0]
    for r in rows_of(run):
        frames += 1
        c = r['combat']
        for s in (0, 1):
            if c[16 * s + 9]:
                kd_frames[s] += 1
        if prev is None:
            prev = r
            continue
        p = prev['combat']
        for o in (0, 1):
            fl0, fl1 = p[16 * o + 7], c[16 * o + 7]
            power = prev['sides'][o]['power']
            target = o ^ 1 if power % 2 else o
            tint0, tint1 = p[16 * target + 15], c[16 * target + 15]
            met = lambda row, s: row['combat'][16 * s] | row['combat'][16 * s + 1] << 8
            T = r['sides'][target]
            base = dict(frame=r['frame'], progress=r.get('progress'), owner=o, target=target, strength=fl0 & 3,
                        just_launch=fl0 >> 2 & 1, answer=hex(T['judged_command']), answer_just=T['just'],
                        answer_kind=T['result_kind'],
                        cpu=[r['sides'][0]['cpu_level'], r['sides'][1]['cpu_level']],
                        score_delta=[r['scores'][s] - prev['scores'][s] for s in (0, 1)])
            if not fl0 and fl1:
                events.append(dict(base, kind='launch', strength=fl1 & 3, just_launch=fl1 >> 2 & 1))
                continue
            if not fl0:
                continue
            if tint1 and not tint0:
                # 2026-11-23: told apart by the defender's own judged answer (R2 0xAA / R1 0x6E) and its Just flag; the
                # attacker's meter cannot tell a Block's refund from the meter its own dancing earns on that frame
                ans, just = T['judged_command'], T['just']
                if fl1 & 3:
                    kind = 'reflect'
                elif tint1 & 0x80:
                    kind = 'counter'
                elif ans == 0xAA:
                    kind = 'dodge' if just else ('crack' if fl0 >> 2 & 1 else 'block')
                else:
                    kind = 'defence?'
                events.append(dict(base, kind=kind))
            elif not fl1:
                kd0, kd1 = p[16 * target + 9], c[16 * target + 9]
                st0, st1 = p[16 * target + 10], c[16 * target + 10]
                events.append(dict(base, kind='hit' if kd1 > kd0 else 'whiff', kd=kd1, status=st1 if st1 != st0 else 0))
        prev = r
    tally = Counter((e['kind'], e['strength']) for e in events)
    return dict(run=run.name, scenario=meta.get('scenario'), cpu_levels=meta.get('cpu_levels'),
                tactics=meta.get('tactics'), characters=meta.get('characters'), frames=frames,
                kd_frames=kd_frames, tally={f'{k}/{"heavy" if s == 2 else "light"}': n for (k, s), n in sorted(tally.items())},
                events=events)


def main():
    args = sys.argv[1:]
    out = args[args.index('--json') + 1] if '--json' in args else None
    runs = [Path(a) for a in args if a != '--json' and a != out]
    reps = [report(r) for r in runs]
    total = Counter()
    for rep in reps:
        print(rep['run'], rep['scenario'], 'cpu', rep['cpu_levels'], rep['tactics'], rep['characters'])
        print('   ', rep['tally'], 'kd frames', rep['kd_frames'], 'of', rep['frames'])
        total.update(rep['tally'])
    print('TOTAL', dict(sorted(total.items())))
    if out:
        Path(out).write_text(json.dumps(reps, indent=1))


if __name__ == '__main__':
    main()
