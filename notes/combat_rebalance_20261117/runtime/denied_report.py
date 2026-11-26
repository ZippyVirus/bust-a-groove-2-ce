"""Command opportunities a hit actually denies (NEW CE 2026-11-23, user: "'Down' means full command opportunities
denied, not the raw recovery counter or animation length"). From balance-harness runs: every landed hit (attack_report.py
events, kind 'hit') is matched with the harness's per-bar 'offered' events for the victim (events.jsonl: one per side
per bar, reason 'sitout_or_busy_or_no_command' when the side gets no usable command). Counted after the hit's frame:
consecutive bars whose offer is unusable, up to the first usable one. The knockdown setting `kd_bars` at the hit
(CombatSide +9 = kd + 1) is reported next to it.

    python notes/combat_rebalance_20261117/runtime/denied_report.py <run folder> [...]
"""
import json
import sys
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import attack_report as A  # noqa: E402


def denied(run):
    offers = defaultdict(list)
    for line in (run / 'events.jsonl').read_text().splitlines():
        e = json.loads(line)
        if e.get('type') == 'offered':
            offers[e['side']].append((e['frame'], e['reason'] is None))
    rep = A.report(run)
    out = []
    for e in rep['events']:
        if e['kind'] != 'hit':
            continue
        after = [ok for f, ok in offers[e['target']] if f > e['frame']]
        n = 0
        for ok in after:
            if ok:
                break
            n += 1
        out.append(dict(frame=e['frame'], target=e['target'], strength=e['strength'], kd_bars=e.get('kd'), denied=n,
                        complete=len(after) > n))
    return out


def main(argv):
    tally = Counter()
    for a in argv:
        for d in denied(Path(a)):
            print(Path(a).name, d)
            if d['complete']:
                tally[(d['kd_bars'], d['denied'])] += 1
    print('(kd_bars at the hit = kd + 1, offers denied): count ->', dict(sorted(tally.items())))


if __name__ == '__main__':
    main(sys.argv[1:])
