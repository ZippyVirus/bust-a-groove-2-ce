"""How often can a transformation act? (NEW CE 2026-11-22, P4 group B.) For every character, mode and side of a built
image (tools/bag2_moves.py), the share of normal one-bar moves (1..42 without the two-bar moves) that have at least one
replacement under each kind and strength, with the combat_fx_module.c rules: swap = same length; paint = same length,
same final button, 1 (light) or 1..2 (heavy) different earlier steps. A move without one is offered unchanged and not
counted, so a low share means the status waits longer for a command it can change. This measured the FIRST paint rule
(2026-11-22): Mix 0..30%, Normal 29..71%, so paint became "the nearest command of the same length" (any move that swap
can change, paint can change too).

    python notes/combat_rebalance_20261117/runtime/xform_coverage.py [image folder]
"""
import json, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
import bag2_moves as B

TWO_BAR = {4, 10, 16, 22, 30, 36, 40, 42}


def fits(a, b, kind, level):
    if len(a) != len(b):
        return False
    if kind == 'swap':
        return True
    d = sum(x != y for x, y in zip(a[1:], b[1:]))
    return a[0] == b[0] and 1 <= d <= level


def main(folder):
    d = B.extract(Path(folder))
    out = {}
    for c in d['characters']:
        for mode, moves in c['modes'].items():
            seqs = {}
            for m in moves:
                v = next((v for v in m['variants'] if v['costume'] == 0 and v['side'] == 1), None)
                if v and 1 <= m['id'] <= 42 and m['id'] not in TWO_BAR:
                    seqs[m['id']] = list(reversed(v['inputs']))      # final button first, as the tables
            row = {}
            for kind, level in (('swap', 1), ('paint', 1), ('paint', 2)):
                ok = [i for i in seqs if any(k != i and fits(seqs[i], seqs[k], kind, level) for k in seqs)]
                row[f'{kind}{level}'] = round(len(ok) / max(1, len(seqs)), 2)
            out[f"{c['name']} {mode}"] = row
    for k, v in out.items():
        print(f'{k:28} {v}')
    (Path(__file__).with_name('xform_coverage.json')).write_text(json.dumps(out, indent=1))


if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else ROOT / 'BAG2_build/tests/combat-rebalance-e/files')
