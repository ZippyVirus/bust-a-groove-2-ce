"""Mix-mode middle ground (NEW CE 2026-11-21, combat rebalance amendment s2).

User, 2026-11-21: the 2026-11-19 lists (every level at 85% of Robo-Z's and Pander's pace) were too hard and too
uniform; the 2026-11-20 recalibration (a gradual length curve that only grew levels below it) left several
characters almost at retail (Bi-O 0 of 73 commands changed, Chichi & Sally 0, Hiro 1, Heat 4, Tsutomu 5, Sushi
Boy 5). Find a deliberate curve between the two: L0 accessible, L1 moderate, L2 above Normal, L3 consistently
technical, L4 advanced, the Just routes hardest; not every command equally dense; Pander and Robo-Z untouched.

Method. Difficulty is measured, not counted: tools/combat/mix_difficulty.py's effort (inputs, direction changes,
d-pad <-> face switches, face-to-face changes, minus repeats). For each character and group, the target mean
effort lies between the two revisions:

    target = effort(2026-11-20) + W[group] * (effort(2026-11-19) - effort(2026-11-20))

W rises with the level (L0 0.15 ... L4 0.65, Just routes 0.75), so the early levels stay near the gentle curve and
the late levels and Just routes move most of the way toward 2026-11-19. Each command then takes one of its three
vetted versions: retail, 2026-11-20 or 2026-11-19. Both revisions were generated from the character's own input
habits and keep the retail command inside, so the result keeps the character's identity. Starting from
2026-11-20, commands switch to their 2026-11-19 version, the ones that add the most complexity per added input
first (transitions rather than length), until the level reaches its target; at most MAX_SWITCH of a level switches,
so every level keeps some of its gentler commands. Commands whose 2026-11-19 version is no harder are left alone.

Stage tempo (2026-11-21, user: a character's commands belong to the character, the tempo to the stage). The lists
are fixed per character (the game has no stage-specific lists) and are balanced at equal tempo, not at the home
stage's tempo: no level goes above CEIL_SHARE of the higher of Pander's and Robo-Z Gold's mean effort for that level;
a level above it takes back retail commands (never below its own retail effort). BPM is not an input here; the
home-tempo biases of the two source revisions are what the ceiling removes (notes/combat_rebalance_20261117/MIX_TEMPO.md).

Pander and Robo-Z Gold stay as retail (the reference). Burger Dog inherits Hamm; the 1st Groove versions vary their
counterpart's new lists (mix_rebalance.vary). The checks of mix_rebalance (final button kept, retail inside, no two
characters equal for an id) and each overlay's list region size apply unchanged.

    python tools/combat/mix_middle.py          # writes tools/combat/mix_lists.json
Inputs: notes/combat_rebalance_20261117/mix_lists_20261119_aggressive.json, mix_lists_20261120_recalibrated.json.
"""
import json
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/combat'))
import mix_difficulty as D    # noqa: E402
import mix_rebalance as M     # noqa: E402

NOTES = ROOT / 'notes/combat_rebalance_20261117'
NOV19 = NOTES / 'mix_lists_20261119_aggressive.json'
NOV20 = NOTES / 'mix_lists_20261120_recalibrated.json'
OUT = ROOT / 'tools/combat/mix_lists.json'
GROUPS = {'L0': range(1, 5), 'L1': range(5, 11), 'L2': range(11, 17), 'L3': range(17, 23), 'L4': range(23, 31),
          'J': range(31, 43), 'single': range(50, 53), 'pair': range(53, 65), 'chain': range(65, 81)}
W = {'L0': 0.15, 'L1': 0.3, 'L2': 0.45, 'L3': 0.6, 'L4': 0.65, 'J': 0.75, 'single': 0.35, 'pair': 0.45, 'chain': 0.5}
MAX_SWITCH = 0.75
CEIL_SHARE = 0.95            # 2026-11-21: of the higher of Pander's and Robo-Z Gold's effort, per level
# 2026-11-24 (user: "the amount of 6 button commands (not counting the 4th beat input) is too many", "can be reduced
# slightly (besides Pander and Robo-Z)"): the longest commands, 6 preliminary inputs + the final 4th-beat button
# (LONGEST = 7 list entries), are cut by LONG_CUT per character, never below the character's own retail count; see
# long_cut().
LONGEST = 7
LONG_CUT = 0.3


def effort(cmd):
    return D.metrics(cmd)['effort']


def mean_len(lists, ids):
    return round(sum(len(lists[str(i)].split()) for i in ids) / len(ids), 2)


def face_share(lists, ids):
    pre = [x for i in ids for x in lists[str(i)].split()[:-1]]
    return round(sum(x in 'OXTS' for x in pre) / len(pre), 2) if pre else 0


def inside(old, new):
    """The retail command `old` is inside `new` exactly: same final button, its preliminaries in order."""
    o, n = old.split(), new.split()
    if o[-1] != n[-1]:
        return False
    it = iter(n[:-1])
    return all(x in it for x in o[:-1])


def choose(name, lists19, lists20, retail, taken, cap):
    """{id: (version, list)} for one character, and a per-group report. A 2026-11-19 version is a candidate only when
    the retail command is inside it exactly (2026-11-19 could turn an original arrow into a button) and no other
    character has that list for the id (`taken`); a 2026-11-20 version another character already took is replaced
    by its 2026-11-19 version when that one is free.
    2026-11-21 (tempo): `cap` is the level's tempo-neutral ceiling (CEIL_SHARE of the higher of Pander's and Robo-Z
    Gold's mean effort for it). A level above it first takes back retail commands (largest effort drop first, never
    below the level's own retail effort), and a 2026-11-19 version is only taken while the level stays under it."""
    out, report = {}, {}
    ok19 = lambda i: (not retail or inside(retail[i], lists19[i])) and (lists19[i] not in taken[i] or
                                                                        (retail and lists19[i] == retail[i]))
    for g, ids in GROUPS.items():
        ids = [str(i) for i in ids if str(i) in lists20]
        e19 = sum(effort(lists19[i]) for i in ids) / len(ids)
        e20 = sum(effort(lists20[i]) for i in ids) / len(ids)
        target = e20 + W[g] * max(0.0, e19 - e20)
        pick = {i: ('2026-11-20', lists20[i]) for i in ids}
        total, switched = e20 * len(ids), 0
        for i in ids:                         # a clash with an earlier character: take the other vetted version
            if lists20[i] in taken[i] and not (retail and lists20[i] == retail[i]) and ok19(i):
                pick[i] = ('2026-11-19', lists19[i])
                total += effort(lists19[i]) - effort(lists20[i])
                switched += 1
        gain = lambda i: effort(lists19[i]) - effort(lists20[i])
        added = lambda i: max(1, len(lists19[i].split()) - len(lists20[i].split()))
        order = sorted((i for i in ids if gain(i) > 0 and ok19(i) and pick[i][0] == '2026-11-20'),
                       key=lambda i: (-gain(i) / added(i), M.seed(name, g, i) % 997, int(i)))
        ceiling = cap[g]
        if retail and total / len(ids) > ceiling:          # over the ceiling: retail commands back, largest drop first
            drop = sorted((i for i in ids if effort(retail[i]) < effort(pick[i][1])),
                          key=lambda i: (effort(retail[i]) - effort(pick[i][1]), int(i)))
            for i in drop:
                if total / len(ids) <= ceiling:
                    break
                total += effort(retail[i]) - effort(pick[i][1])
                pick[i] = ('retail', retail[i])
        target = min(target, max(ceiling, total / len(ids)))
        for i in order:
            if total / len(ids) >= target - 1e-9 or switched >= MAX_SWITCH * len(ids):
                break
            if (total + gain(i)) / len(ids) > ceiling:
                continue                          # 2026-11-21: never above the tempo-neutral ceiling
            if abs((total + gain(i)) / len(ids) - target) >= abs(total / len(ids) - target):
                continue                          # it would overshoot more than it helps (small levels)
            if g in ('L0', 'L1') and (total + gain(i)) / len(ids) > e20 + 0.5 * (e19 - e20):
                continue                          # the early levels never pass halfway toward 2026-11-19
            pick[i] = ('2026-11-19', lists19[i])
            total += gain(i)
            switched += 1
        out.update(pick)
        report[g] = dict(effort_nov20=round(e20, 2), effort_nov19=round(e19, 2), target=round(target, 2),
                         ceiling=round(ceiling, 2), retail=sum(v == 'retail' for v, _ in pick.values()),
                         effort_final=round(total / len(ids), 2), switched=switched, commands=len(ids))
    return out, report


def long_cut(picks, lists20, retail, taken):
    """2026-11-24: fewer of the longest commands (LONGEST list entries: 6 inputs + the final button). Of the character's
    LONGEST-entry picks, round(LONG_CUT * n) switch to a shorter vetted version of the same command (2026-11-20, else
    retail), never below the character's own retail count of them. The switches with the smallest effort drop go
    first, so each level's difficulty barely moves; a version another character already took for that id is not
    used (as in choose()). Changes `picks`; returns (before, after)."""
    longest = [i for i, (_, s) in picks.items() if len(s.split()) == LONGEST]
    floor = sum(len(s.split()) == LONGEST for s in retail.values()) if retail else 0
    goal = max(floor, len(longest) - round(LONG_CUT * len(longest)))
    options = []
    for i in longest:
        for version, s in (('2026-11-20', lists20.get(i)), ('retail', (retail or {}).get(i))):
            if s and len(s.split()) < LONGEST and (s not in taken[i] or (retail and s == retail[i])):
                options.append((effort(picks[i][1]) - effort(s), int(i), i, version, s))
                break
    n = len(longest)
    for _, _, i, version, s in sorted(options):
        if n <= goal:
            break
        picks[i] = (version, s)
        n -= 1
    return len(longest), n


def build():
    n19 = json.loads(NOV19.read_text(encoding='utf-8'))
    n20 = json.loads(NOV20.read_text(encoding='utf-8'))
    chars = M.load()
    out = {}
    taken = defaultdict(set)              # id -> lists of the characters already chosen (references first)
    # 2026-11-21: tempo-neutral ceiling per level (Mix lists are fixed per character and every stage can host any
    # character, so difficulty is compared at equal tempo, not at a home stage's tempo)
    refs = [n20['characters'][n]['lists'] for n in M.REFERENCE]
    caps = {g: CEIL_SHARE * max(sum(effort(L[str(i)]) for i in ids) / len(ids) for L in refs)
            for g, ids in GROUPS.items()}
    for name, c20 in n20['characters'].items():
        if c20['source'].startswith('reference'):
            for m, s in c20['lists'].items():
                taken[m].add(s)
    for name, c20 in n20['characters'].items():
        src = c20['source']
        if src.startswith(('reference', 'inherits', 'varies')):
            continue
        c19 = n19['characters'][name]
        retail = c20.get('old') if src == 'rebalanced' else None
        picks, report = choose(name, c19['lists'], c20['lists'], retail, taken, caps)
        longest = dict(zip(('before', 'after'), long_cut(picks, c20['lists'], retail, taken)))
        for g, r in report.items():               # the levels' final effort after the cut
            ids = [str(i) for i in GROUPS[g] if str(i) in picks]
            r['effort_final'] = round(sum(effort(picks[i][1]) for i in ids) / len(ids), 2)
            r['retail'] = sum(picks[i][0] == 'retail' for i in ids)
        lists = {m: picks[m][1] for m in sorted(picks, key=int)}
        for m, s in lists.items():
            taken[m].add(s)
        size = M.packed([s for s in chars[name]['normal'].values()] + [s for s in chars[name]['easy'].values()] +
                        [v.split() for v in lists.values()])
        if size > M.REGION[name]:
            raise SystemExit(f'mix_middle: {name} needs {size} bytes, its list region holds {M.REGION[name]}')
        entry = dict(c20)
        entry.update(source=src, lists=lists, packed_bytes=size, middle=report, longest=longest,
                     version={m: v for m, (v, _) in sorted(picks.items(), key=lambda kv: int(kv[0]))})
        retail = c20.get('old') or lists
        strip = {'L0': GROUPS['L0'], 'L1': GROUPS['L1'], 'L2': GROUPS['L2'], 'L3': GROUPS['L3'], 'L4': GROUPS['L4'],
                 'single': GROUPS['single'], 'pair': GROUPS['pair'], 'chain': GROUPS['chain']}
        entry['report'] = {g: dict(steps_before=mean_len(retail, ids), steps_after=mean_len(lists, ids),
                                   face_before=face_share(retail, ids), face_after=face_share(lists, ids))
                           for g, ids in strip.items()}         # the chart's per-level strip: retail -> final
        out[name] = entry
    for name, c20 in n20['characters'].items():
        if c20['source'].startswith('reference'):
            out[name] = c20
    for name, parent in M.INHERIT.items():
        out[name] = dict(source=f'inherits {parent}', bpm=n20['characters'][name]['bpm'], lists=out[parent]['lists'])
    used = defaultdict(set)
    for name, d in out.items():
        if not d['source'].startswith('inherits'):
            for m, s in d['lists'].items():
                used[int(m)].add(s)
    # 1st Groove versions vary their counterpart's lists (2026-11-21: no home-tempo cap any more; the counterpart's
    # lists are within the tempo-neutral ceiling, and a version's own song tempo does not decide its commands)
    for name, parent in M.VARIANT.items():
        out[name] = M.vary(name, parent, out[parent]['lists'], chars[name], used)
    order = list(n20['characters'])
    order += [n for n in out if n not in order]       # ports newer than the 2026-11-20 lists (M.LATE_PORTS)
    out = {n: out[n] for n in order if n in out}
    M.checks(chars, out)
    doc = dict(n20)
    doc.update(generator='tools/combat/mix_middle.py (2026-11-21 middle ground; the 2026-11-20 generator was '
                         'tools/combat/mix_rebalance.py)', middle_weights=W, max_switch=MAX_SWITCH,
               long_cut=dict(longest_entries=LONGEST, share=LONG_CUT, note='2026-11-24: fewer 6-input + final commands'),
               previous=str(NOV19.relative_to(ROOT)).replace('\\', '/'),
               recalibrated=str(NOV20.relative_to(ROOT)).replace('\\', '/'), characters=out)
    OUT.write_text(json.dumps(doc, indent=1) + '\n', encoding='utf-8')
    return doc


def main():
    doc = build()
    retail = {n: d.get('old') for n, d in doc['characters'].items()}
    for name, d in doc['characters'].items():
        if 'middle' not in d:
            print(f'{name:16s} {d["source"]}')
            continue
        old = retail[name] or {}
        changed = sum(d['lists'][m] != old.get(m) for m in d['lists']) if old else '-'
        cells = ' '.join(f'{g}:{r["effort_nov20"]}>{r["effort_final"]}({r["effort_nov19"]})' for g, r in d['middle'].items())
        print(f'{name:16s} changed {changed:>2} | {cells}')


if __name__ == '__main__':
    main()
