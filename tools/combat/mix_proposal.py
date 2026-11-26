"""Mix command-list proposal (combat rebalance plan 10.3 step 3), NEW CE 2026-11-19. PROPOSAL ONLY.

Reads notes/combat_rebalance_20261117/mix_audit_before.csv (tools/bag2_moves.py --audit, before the rebalance) and writes
notes/combat_rebalance_20261117/mix_proposal.csv: for the characters whose Mix lists are arrows and one
final button, the same commands with face buttons placed in preliminary steps at levels 2 to 4. It changes no
game file; lists change only after the user approves (plan 17, step 25), through the Move Studio pipeline and
the port scripts.

Rules (plan 10.3 "raise the floor, keep the shape"):
- lengths are unchanged (no tempo or CPU timing change: the CPU covers 2 to 7 steps, the HUD row 7 icons);
- level 2 and 3: one preliminary step becomes a face button; level 4: two when there are 4 or more
  preliminary steps, else one; levels 0 and 1, solo commands and the final button are unchanged;
- each character uses its own button pair and its own placement, so no two characters' lists converge
  (checked against every character's Mix list for the same id); the pair alternates, starting with the
  member that differs from the final button.

    python tools/combat/mix_proposal.py
"""
import csv
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
NOTES = ROOT / 'notes/combat_rebalance_20261117'
FACE = set('OXTS')

# character: (button pair, placement, why). Pairs come from the character's own existing face steps where it has
# any (Heat T 3 / O 2, Hiro O 2 / S 1, Bi-O T 4, McLoad O 32 / X 21 in his solos); placements differ from the
# retail patterns (Strike alternates, Comet doubles, Kitty-N leads) and from each other.
PLAN = {
    'Heat':    (('T', 'O'), 'before_final', 'a hit right before the finish; his own rare face steps are T and O'),
    'Hiro':    (('O', 'S'), 'lead', 'a pose to open the move; his own rare face steps are O and S'),
    'Bi-O':    (('T', 'X'), 'middle', 'a beat in the middle; his own face steps are all T'),
    'McLoad':  (('O', 'X'), 'alternate', 'his solo lists already alternate O and X with arrows'),
    'Frida':   (('X', 'S'), 'before_final', 'Heat-family placement with the pair Heat does not use'),
    'Tsutomu': (('S', 'T'), 'lead', 'levels 3 and 4 only: his level 2 already has face steps'),
    'Kelly':   (('X', 'T'), 'middle', 'levels 3 and 4 only: her level 2 already has face steps'),
}
LEVELS = {'Tsutomu': ('3', '4'), 'Kelly': ('3', '4')}


def positions(n, k, placement):
    """Indices of the k preliminary steps (of n) that become face buttons."""
    if placement == 'before_final':
        return list(range(n - k, n))
    if placement == 'lead':
        return list(range(k))
    if placement == 'middle':
        start = (n - k) // 2
        return list(range(start, start + k))
    if placement == 'alternate':
        return [1, 3][:k] if n > 3 else [n - 1 - 2 * i for i in range(k)][::-1]
    raise ValueError(placement)


def propose(inputs, level, pair, placement):
    """Only arrow steps become face buttons (existing face steps stay where they are); the face step
    nearest the final differs from the final, and the pair alternates from there."""
    steps = inputs.split()
    prelim, final = steps[:-1], steps[-1]
    arrows = [i for i, x in enumerate(prelim) if x not in FACE]
    if not arrows:
        return inputs
    k = min(2 if level == '4' and len(prelim) >= 4 else 1, len(arrows))
    chosen = sorted(arrows[j] for j in positions(len(arrows), k, placement))
    face = pair[0] if pair[0] != final else pair[1]
    for i in reversed(chosen):
        prelim[i] = face
        face = pair[1] if face == pair[0] else pair[0]
    return ' '.join(prelim + [final])


def main():
    rows = list(csv.DictReader((NOTES / 'mix_audit_before.csv').open(encoding='utf-8')))
    mix = {}
    for r in rows:
        if r['mode'] == 'mix':
            mix.setdefault((r['character'], r['id']), r['inputs'])
    out, stats = [], {}
    for r in rows:
        name = r['character']
        if r['mode'] != 'mix' or name not in PLAN or r['level'] not in LEVELS.get(name, ('2', '3', '4')):
            continue
        pair, placement, _ = PLAN[name]
        new = propose(r['inputs'], r['level'], pair, placement)
        others = [c for (c, i), v in mix.items() if i == r['id'] and c != name and v == new]
        out.append(dict(character=name, id=r['id'], level=r['level'], steps=r['steps'], old=r['inputs'], new=new,
                        face_added=sum(a != b for a, b in zip(r['inputs'].split(), new.split())),
                        equals_other_character=' '.join(others)))
        s = stats.setdefault(name, [0, 0, 0])
        s[0] += 1
        s[1] += out[-1]['face_added']
        s[2] += len(others)
    with (NOTES / 'mix_proposal.csv').open('w', newline='', encoding='utf-8') as f:
        w = csv.DictWriter(f, fieldnames=list(out[0]))
        w.writeheader()
        w.writerows(out)
    for name, (n, added, clashes) in stats.items():
        print(f'{name:8s} {n:2d} commands, {added:2d} face steps added, {clashes} equal to another character')
    return 1 if any(s[2] for s in stats.values()) else 0


if __name__ == '__main__':
    sys.exit(main())
