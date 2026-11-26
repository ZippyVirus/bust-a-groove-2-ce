"""Mix rebalance runtime probe (NEW CE 2026-11-19): cold boot, VS in Mix mode with two characters, and compare
every Mix list the game's own tables point at in RAM (both sides, ids 1-42 and 50-80) with
tools/combat/mix_lists.json.

    set BATTLE_BALANCE_HOME=<folder with environment.json for this image>
    python notes/combat_rebalance_20261117/runtime/mix_probe.py P1_ID P2_ID STAGE NAME1 NAME2 [TAG]
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE.parent / 'harness'))
import harness as H          # noqa: E402

LETTER = {0x1000: 'U', 0x2000: 'R', 0x4000: 'D', 0x8000: 'L', 0x10: 'T', 0x20: 'O', 0x40: 'X', 0x80: 'S'}
IDS = list(range(1, 43)) + list(range(50, 81))


def main():
    p1, p2, stage = map(int, sys.argv[1:4])
    names = sys.argv[4:6]
    tag = sys.argv[6] if len(sys.argv) > 6 else 'mix'
    want = json.loads((ROOT / 'tools/combat/mix_lists.json').read_text(encoding='utf-8'))['characters']
    result = dict(characters=names, stage=stage, checks=[])
    with H.Game() as g:
        g.prepare(p1, p2, stage, mode=1)          # ends paused, Cross pressed on the stage
        for frame in range(6000):                 # step to the match's play phase (state 19, flow phase 1)
            g.step()
            if frame % 20 == 0 and g.val(0x8005E7B4) == 19 and g.val(0x8005E7B8) == 1:
                break
        result['frames_to_play'] = frame
        modes = [g.val(0x8005FBBC + s, 1) for s in (0, 1)]
        result['command_modes'] = modes
        for side, name in enumerate(names):
            got = {str(i): ' '.join(LETTER[m] for m in g.command(side, i)) for i in IDS}
            bad = [i for i in got if got[i] != want[name]['lists'][i]]
            matches = sorted(n for n, d in want.items() if d['lists'] == got)   # who these 73 lists belong to
            result['checks'].append(dict(side=side + 1, character=name, ids=len(got), differ=bad[:10], ok=not bad,
                                         lists_match=matches,
                                         samples={i: dict(ram=got[i], want=want[name]['lists'][i]) for i in bad[:4]},
                                         table=hex(next(t.new for t in H.N.TABLES if t.name == 'CommandTableShort')
                                                   + (g.val(0x8008A318 + side, 1) & 31) * 32 + 8 + side * 4),
                                         packed_byte=g.val(0x8008A318 + side, 1)))
    result['ok'] = all(c['ok'] for c in result['checks']) and modes == [1, 1]
    (HERE / f'mixprobe_{tag}_results.json').write_text(json.dumps(result, indent=1) + '\n')
    print(json.dumps(result))


if __name__ == '__main__':
    main()
