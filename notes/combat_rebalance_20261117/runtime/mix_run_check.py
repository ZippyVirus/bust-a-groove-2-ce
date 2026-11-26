"""Check a harness run's Mix commands against tools/combat/mix_lists.json (NEW CE 2026-11-24, the long-command cut).

Reads the run's metadata.json (the command modes the game used: 1 = MIX) and events.jsonl: every 'intention' event of
the chosen side carries the command id and the input sequence the harness read from game RAM (harness.Game.command).
Each must equal the character's list for that id. Also counts the 6-input + final commands met and the ids changed by
the cut (against the previous lists, given as a git revision).

    python mix_run_check.py RUN_ID CHARACTER [--side 0] [--before REV]
"""
import json, subprocess, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
MASK = {'U': 0x1000, 'R': 0x2000, 'D': 0x4000, 'L': 0x8000, 'T': 0x10, 'O': 0x20, 'X': 0x40, 'S': 0x80}


def main(run, name, side, before):
    data = Path(json.loads((ROOT / 'notes/combat_rebalance_20261117/harness/environment.json').read_text())['data'])
    meta = json.loads((data / run / 'metadata.json').read_text())
    lists = json.loads((ROOT / 'tools/combat/mix_lists.json').read_text(encoding='utf-8'))['characters'][name]['lists']
    old = json.loads(subprocess.run(['git', 'show', f'{before}:tools/combat/mix_lists.json'], cwd=ROOT,
                                    capture_output=True, text=True, encoding='utf-8', check=True).stdout)
    old = old['characters'][name]['lists']
    want = {int(k): [MASK[x] for x in v.split()] for k, v in lists.items()}
    print('status', meta.get('status'), 'command modes', meta.get('command_modes') or meta.get('setup', {}).get('command_modes'))
    seen, bad, long_, changed = {}, [], 0, set()
    for line in (data / run / 'events.jsonl').read_text().splitlines():
        e = json.loads(line)
        if e.get('type') != 'intention' or e.get('side') != side or e.get('intended_kind') not in (None, 'dance'):
            continue
        cid, seq = e['cid'], e['sequence']
        seen[cid] = seen.get(cid, 0) + 1
        if want.get(cid) != seq:
            bad.append((cid, seq, want.get(cid)))
        long_ += len(seq) == 7
        if lists[str(cid)] != old[str(cid)]:
            changed.add(cid)
    print('commands offered', sum(seen.values()), 'distinct ids', len(seen), 'with 6 inputs + final', long_)
    print('ids changed by the cut met:', sorted(changed), [(c, old[str(c)], '->', lists[str(c)]) for c in sorted(changed)])
    print('mismatches with mix_lists.json:', len(bad), bad[:5])
    return 1 if bad or not seen else 0


if __name__ == '__main__':
    a = sys.argv[1:]
    get = lambda k, d: a[a.index(k) + 1] if k in a else d
    sys.exit(main(a[0], a[1], int(get('--side', 0)), get('--before', 'HEAD')))
