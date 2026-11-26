"""Groove-bar rules with other word values, replayed from measured play (NEW CE 2026-11-21, amendment s4).

lottery_rules.py replays opening rules on the bar a run recorded; this rebuilds the bar itself from the run's own
streak words (each side's streak reaching 6 / 7 / 8 = COOL / CHILLIN' / FREEZE, the event lamp_meter.c reads) and
its heavy knocks (a frame where the recorded bar loses one lamp of an owner), with lamp_meter.c's rules: light in
order, a full bar repaints the opponent's oldest lamp, a knock turns the victim's newest lamp off. The streaks are play
and do not depend on the bar (the trace runs never open a draw), so any word values / opening rule can be replayed.
Check: with the built values (1, 2, 3) the rebuilt bar must equal the recorded one (owner counts, every frame).

    python notes/combat_rebalance_20261117/runtime/lottery_sim.py RUN_FOLDER [...] [--json out.json]
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import lottery_rules as L  # noqa: E402

# (values for COOL, CHILLIN', FREEZE; lamps to open; earliest q8; beats that must be left when the draw opens)
RULES = [((1, 2, 3), 9, 102, 0), ((1, 2, 3), 7, 102, 48), ((1, 2, 3), 4, 102, 48),
         ((2, 2, 3), 9, 102, 48), ((2, 2, 3), 8, 102, 48), ((2, 2, 3), 7, 102, 48), ((2, 2, 3), 6, 102, 48),
         ((2, 3, 3), 9, 102, 48), ((2, 3, 3), 8, 102, 48),
         ((2, 3, 4), 9, 102, 48), ((2, 3, 4), 6, 102, 48), ((2, 3, 4), 5, 102, 40),
         ((2, 3, 4), 5, 102, 48),       # chosen 2026-11-21 (combat_tuning.json groove; LOTTERY.md)
         ((2, 3, 4), 4, 102, 48), ((2, 3, 4), 5, 77, 48),
         ((2, 2, 2), 8, 102, 48), ((3, 3, 3), 9, 102, 48), ((3, 3, 3), 6, 102, 48)]

# 2026-11-23 amendment (target about 40-50% of representative matches)
RULES += [((1, 2, 3), 6, 102, 48), ((1, 2, 3), 5, 102, 48), ((1, 2, 2), 5, 102, 48), ((1, 2, 2), 6, 102, 48),
          ((1, 2, 3), 6, 128, 48), ((1, 2, 3), 5, 128, 48), ((2, 3, 4), 7, 102, 48), ((2, 3, 4), 8, 102, 48),
          ((2, 3, 3), 7, 102, 48), ((1, 2, 3), 6, 102, 64), ((2, 2, 3), 7, 128, 48), ((1, 3, 4), 7, 102, 48)]


class Bar:
    def __init__(s):
        s.own, s.age, s.next = [0] * 9, [0] * 9, 0

    def light(s, side, value):
        for _ in range(value):
            empty = [k for k in range(9) if not s.own[k]]
            theirs = sorted((s.age[k], k) for k in range(9) if s.own[k] and s.own[k] != side + 1)
            n = empty[0] if empty else theirs[0][1] if theirs else None
            if n is None:
                return
            s.next += 1
            s.own[n], s.age[n] = side + 1, s.next

    def knock(s, side):
        mine = [(s.age[k], k) for k in range(9) if s.own[k] == side + 1]
        if mine:
            s.own[max(mine)[1]] = 0

    def counts(s):
        return [s.own.count(1), s.own.count(2)]


def events(rs, lag=0):
    """Per row: words (side, column) and knocks (side), read from the run. A word reaches the bar `lag` frames after
    the streak changes (its letters fly to the lamp first: about 160-200 frames, constant within a run)."""
    out, last, prev = [[] for _ in rs], [0, 0], None
    for k, r in enumerate(rs):
        for s in (0, 1):
            st = r['sides'][s]['streak']
            if st != last[s] and 6 <= st <= 8 and k + lag < len(rs):
                out[k + lag].append(('word', s, st - 6))
            last[s] = st
        own = r['groove'][:9]
        cnt = [own.count(1), own.count(2)]
        if prev and sum(cnt) == sum(prev) - 1:
            out[k].append(('knock', 0 if cnt[0] < prev[0] else 1))
        prev = cnt
    return out


def lag_of(rs):
    """The run's letter-flight time: the median delay from a rebuilt bar change to the recorded one."""
    ev, bar, sim, rec = events(rs), Bar(), [], []
    for k, (r, e) in enumerate(zip(rs, ev)):
        for x in e:
            bar.light(x[1], (1, 2, 3)[x[2]]) if x[0] == 'word' else bar.knock(x[1])
        c, own = bar.counts(), r['groove'][:9]
        rc = [own.count(1), own.count(2)]
        if not sim or sim[-1][0] != c:
            sim.append((c, k))
        if not rec or rec[-1][0] != rc:
            rec.append((rc, k))
    g = sorted(b[1] - a[1] for a, b in zip(sim[1:], rec[1:]) if b[1] > a[1])
    return g[len(g) // 2] if g else 0


def replay(rs, ev, values, open_, earliest, left, check=False):
    bar, bad = Bar(), 0
    for k, (r, e) in enumerate(zip(rs, ev)):
        for x in e:
            if x[0] == 'word':
                bar.light(x[1], values[x[2]])
            else:
                bar.knock(x[1])
        cnt = bar.counts()
        if check:
            own = r['groove'][:9]
            bad += cnt != [own.count(1), own.count(2)]
            continue
        lit = sum(cnt)
        if lit < open_ or r['beat'] * 256 < earliest * r['total_beats']:
            continue
        if r['total_beats'] - r['beat'] < left:
            return None
        return L.draw(rs, k, cnt)
    return bad if check else None


def category(scenario):
    """player-player, player-cpu or cpu-cpu (no_input = the CPU plays that side)."""
    return 'cpu-cpu' if scenario == ['no_input', 'no_input'] else 'player-cpu' if 'no_input' in scenario else \
        'player-player'


def main(argv):
    out = None
    if '--json' in argv:
        i = argv.index('--json'); out = Path(argv[i + 1]); argv = argv[:i] + argv[i + 2:]
    runs = []
    for a in argv:
        run = Path(a)
        meta = json.loads((run / 'metadata.json').read_text())
        if not any('= 10' in w for w in meta.get('ram_writes', [])):
            continue
        rs = L.rows(run)
        if not rs or rs[-1]['progress'] <= 0.97:
            continue
        lag = lag_of(rs)
        ev = events(rs, lag)
        mismatch = replay(rs, ev, (1, 2, 3), 10, 0, 0, check=True)
        runs.append(dict(run=run.name, scenario=meta.get('scenario'), cpu=meta.get('cpu_levels'),
                         category=category(meta.get('scenario')), lag=lag, mismatch_frames=mismatch,
                         words=sum(1 for e in ev for x in e if x[0] == 'word'),
                         knocks=sum(1 for e in ev for x in e if x[0] == 'knock'),
                         rules={f'{v} open {o} from {q} left {lb}': replay(rs, ev, v, o, q, lb) for v, o, q, lb in RULES}))
    summary = {}
    for v, o, q, lb in RULES:
        name = f'{v} open {o} from {q} left {lb}'
        d = [r['rules'][name] for r in runs if r['rules'][name]]
        lw = [x['p_leader_wins'] for x in d if x['p_leader_wins'] is not None]
        by = {}
        for r in runs:
            c = by.setdefault(r['category'], [0, 0])
            c[0] += bool(r['rules'][name]); c[1] += 1
        summary[name] = dict(runs=len(runs), draws=len(d), rate=round(len(d) / max(1, len(runs)), 3),
                             payable=sum(1 for x in d if x['payable']), full_prize=sum(1 for x in d if x['full_prize']),
                             mean_progress=round(sum(x['progress'] for x in d) / len(d), 3) if d else None,
                             leader_win_chance=round(sum(lw) / len(lw), 3) if lw else None,
                             expected_lead_changes=round(sum(x['swing'] for x in d), 2),
                             by_category={k: f'{a}/{b}' for k, (a, b) in sorted(by.items())})
    for r in runs:
        print(r['run'], r['scenario'], r['cpu'], 'mismatch', r['mismatch_frames'], 'words', r['words'], 'knocks', r['knocks'])
    for k, s in summary.items():
        print(f'{k:36s} draws {s["draws"]}/{s["runs"]} full {s["full_prize"]} at {s["mean_progress"]} '
              f'leader {s["leader_win_chance"]} lead changes {s["expected_lead_changes"]} {s["by_category"]}')
    if out:
        out.write_text(json.dumps(dict(summary=summary, runs=runs), indent=1) + '\n')


if __name__ == '__main__':
    main(sys.argv[1:])
