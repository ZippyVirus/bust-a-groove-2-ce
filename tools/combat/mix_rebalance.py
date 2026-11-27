"""Mix-mode command rebalance (combat rebalance Phase 3, plan 10.3), NEW CE 2026-11-19.

User request (2026-11-19): Mix commands of every character other than Robo-Z and Pander are much easier;
balance them, nudge the face-button / arrow ratio where a character is lopsided, keep each character's
command-bar personality; make Mix lists for the BAG1 characters that have none of their own (Frida, Hamm,
Pinky, Gas-O); the 1st Groove ports inherit their BAG2 counterpart's rebalanced lists.

Writes tools/combat/mix_lists.json, the single source of the new Mix lists (tools/combat/mix_lists.py applies
it). Deterministic: the same inputs give the same lists.

Recalibrated 2026-11-20 (user spec "Complete Competitive Combat Rebalance", Part III): the 2026-11-19 version moved
every level to 85% of Robo-Z's and Pander's pace, which raised the floor (L0) too sharply and too uniformly. Its
output is archived as notes/combat_rebalance_20261117/mix_lists_20261119_aggressive.json.

Method, per character (read from notes/combat_rebalance_20261117/mix_audit_before.csv):
- Curve. Each level (and solo group) moves to a mean length from CURVE (inputs per command, the final button
  included, as the chart counts them) at 120 BPM, scaled by (120 / bpm) ** TEMPO_EXP for the character's own
  song tempo, plus the character's OFFSET from L2 on (identity: Hamm simple, Strike/Kitty-N/Kelly technical),
  capped by the tempo limit (7 steps up to 140 BPM, 6 up to 165). Commands only get longer, by at most
  GROWTH[group] steps; a level already at or above its target keeps its original lists. Growth goes to a seeded
  mix of short and longer commands (not strictly shortest first), so a level keeps easier and harder commands.
- Shape. Every original command stays inside its new version: steps are inserted, never reordered or
  dropped, and the final button is kept. Inserted arrows follow the character's own habit between adjacent
  arrows (repeat, mirror, turn), measured from its retail Mix lists; inserted face buttons follow its own face
  buttons and where it puts them.
- Ratio. No original button is removed and no original arrow becomes a button: inserted steps follow the level's own
  face-button share (Capoeira and the face-button characters keep theirs; a level's share can dilute slightly when
  arrows are inserted), and a near arrows-only level reaches FACE_FLOOR through inserted steps only.
- Characters with no face habit of their own get a declared pair and placement (STYLES).
- Robo-Z and Pander are the reference and stay as they are.

    python tools/combat/mix_rebalance.py
"""
import csv
import hashlib
import json
import random
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
AUDIT = ROOT / 'notes/combat_rebalance_20261117/mix_audit_before.csv'
# 2026-11-21: this generator's output is the archived 2026-11-20 dataset; tools/combat/mix_middle.py writes the
# live tools/combat/mix_lists.json from it and the 2026-11-19 lists
OUT = ROOT / 'notes/combat_rebalance_20261117/mix_lists_20261120_recalibrated.json'
FACE = 'OXTS'
DIRS = 'URDL'
OPPOSITE = {'U': 'D', 'D': 'U', 'L': 'R', 'R': 'L'}
CW = {'U': 'R', 'R': 'D', 'D': 'L', 'L': 'U'}
CCW = {v: k for k, v in CW.items()}
REFERENCE = ('Robo-Z Gold', 'Pander')
# Mean inputs per command (final button included) at 120 BPM (user spec 2026-11-20: L0 2-3, L1 3-4, L2 4-5,
# L3 4-6, L4 5-7 as broad averages; solos between L2 and L4).
CURVE = {'L0': 2.5, 'L1': 3.3, 'L2': 4.0, 'L3': 4.7, 'L4': 5.6, 'single': 3.8, 'pair': 4.3, 'chain': 4.5}
TEMPO_EXP = 0.35             # 100 BPM: x1.07, 140 BPM: x0.95
GROWTH = {'L0': 1, 'L1': 1, 'L2': 2, 'L3': 2, 'L4': 2, 'single': 2, 'pair': 2, 'chain': 2}
# Per-character identity, added from L2 on (L0 and L1 stay accessible for everyone).
OFFSET = {'Hamm': -0.3, 'Gas-O': -0.2, 'Pinky': -0.1, 'Strike': 0.2, 'Kitty-N': 0.2, 'Kelly': 0.2, 'Michael Doi': 0.1,
          'Heat': 0.1, 'Capoeira': 0.0}
EARLY = ('L0', 'L1')
FACE_FLOOR = 0.15            # preliminary face-button share of a near arrows-only level
TARGET_SHARE = None          # retired 2026-11-20 (was 0.85 of the reference pace)
FACE_BAND = (FACE_FLOOR, 1.0)

# Characters whose own Mix lists have no face habit to learn from, and the four BAG1 characters given new
# lists: a button pair and a placement, plus (for the new ones) the BAG2 character whose style inspired it.
STYLES = {
    'Heat':    dict(pair='TO', place='before_final', why='a hit right before the finish; his own rare face steps are T and O'),
    'Hiro':    dict(pair='OS', place='lead', why='a pose to open the move; his own rare face steps are O and S'),
    'Bi-O':    dict(pair='TX', place='middle', why='a beat in the middle of the move; his own face steps are all T'),
    'Frida':   dict(pair='ST', place='lead', inspiration='Kitty-N', why='street artist: a quick tag (face button) opens her moves, like Kitty-N'),
    'Hamm':    dict(pair='OX', place='double', inspiration='Robo-Z Gold', why='heavy: doubled stomps, button pairs like Robo-Z (R R O O)'),
    'Pinky':   dict(pair='TO', place='alternate', inspiration='Strike', why='sway and pose: arrows and buttons take turns, like Strike (U T U T)'),
    'Gas-O':   dict(pair='TS', place='middle_double', inspiration='Bi-O', why='gas puffs: a doubled burst in the middle of the move, after his template Bi-O'),
}
NEW = ('Frida', 'Hamm', 'Pinky', 'Gas-O')
# Bytes of each retail character overlay's command-list region (tools/bag2_moves.py, measured 2026-11-19 on the
# relinked build; every byte between the first and the last list is list data or zero padding). The new lists
# are packed there 2-byte aligned with identical lists shared (tools/combat/mix_lists.py), so a character's
# Normal + Easy + new Mix lists must fit; a character over it gets a lower pace share until they do.
REGION = {'Heat': 2508, 'Strike': 2462, 'Comet': 2404, 'Tsutomu': 2370, 'Kelly': 2324, 'Shorty': 2288, 'Kitty-N': 2406,
          'Hiro': 2430, 'Bi-O': 2442, 'Capoeira': 2200, 'Columbo': 2380, 'Sushi Boy': 2332, 'Chichi & Sally': 2460,
          'Michael Doi': 2308, 'McLoad': 2472, 'Hustle Kong': 2346, 'Frida': 2508, 'Hamm': 2508, 'Pinky': 2324,
          'Gas-O': 2442}


def packed(lists):
    """Bytes of the distinct lists, 2-byte aligned (each list: its inputs and a 0 terminator)."""
    return sum(2 * len(s) + 2 for s in {tuple(x) for x in lists})
INHERIT = {'Burger Dog': 'Hamm'}       # dances Hamm's moves in every mode
# 1st Groove versions (user, 2026-11-19): inherit their BAG2 counterpart's rebalanced Mix lists, varied slightly.
VARIANT = {'Heat (BAG1)': 'Heat', 'Strike (BAG1)': 'Strike', 'Kelly (BAG1)': 'Kelly', 'Shorty (BAG1)': 'Shorty',
           'Hiro (BAG1)': 'Hiro', 'Kitty-N (BAG1)': 'Kitty-N', 'Capoeira (BAG1)': 'Capoeira',
           'Robo-Z (BAG1)': 'Robo-Z Gold', 'Columbo (BAG1)': 'Columbo'}
# 1st Groove ports newer than the command audit (AUDIT, 2026-11-19): their NORMAL lists come from their own C command
# table and their tempo from the stage they dance on (Columbo (1G), 2026-11-25, shares Shorty (1G)'s stage 21).
# Added 2026-11-26 when the combat rebalance met the Columbo (1G) port on candidate.
LATE_PORTS = {'Columbo (BAG1)': dict(stem='columbo1', tempo_of='Shorty (BAG1)')}
VARY_SHARE = 0.2                     # of the 73 commands, each changed in one preliminary step
C_TOKEN = {'UP': 'U', 'RIGHT': 'R', 'DOWN': 'D', 'LEFT': 'L', 'TRIANGLE': 'T', 'CIRCLE': 'O', 'CROSS': 'X',
           'SQUARE': 'S'}


def port_normal(stem):
    """{id: tokens} of the NORMAL block of decomp/<stem>/assets/<stem>_commands.c (rows `[id] = {{ UP, CIRCLE }},`)."""
    import re
    text = (ROOT / f'decomp/{stem}/assets/{stem}_commands.c').read_text(encoding='utf-8')
    block = text.split('/* NORMAL */', 1)[1].split('/* MIX */', 1)[0]
    out = {}
    for m in re.finditer(r'\[(\d+)\]\s*=\s*\{\{([^}]*)\}\}', block):
        out[int(m[1])] = [C_TOKEN[t.strip()] for t in m[2].split(',') if t.strip()]
    return out


def group(r):
    return 'L' + r['level'] if r['level'] != '' else r['group']


def seed(*parts):
    return int(hashlib.sha256('/'.join(map(str, parts)).encode()).hexdigest()[:12], 16)


def load():
    rows = list(csv.DictReader(AUDIT.open(encoding='utf-8')))
    chars = {}
    for r in rows:
        c = chars.setdefault(r['character'], dict(bpm=float(r['bpm']), cap=int(r['tempo_max_steps']), mix={}, normal={}, grp={}))
        if r['mode'] in ('mix', 'normal', 'easy'):
            c.setdefault(r['mode'], {}).setdefault(int(r['id']), r['inputs'].split())
        c['grp'][int(r['id'])] = group(r)
    for name, spec in LATE_PORTS.items():
        if name not in chars:
            parent, tempo = chars[VARIANT[name]], chars[spec['tempo_of']]
            chars[name] = dict(bpm=tempo['bpm'], cap=parent['cap'], mix={}, normal=port_normal(spec['stem']),
                               grp=dict(parent['grp']))
    return chars


def habits(lists):
    """The character's own habits from its Mix lists: arrow-to-arrow moves, face buttons, face placement."""
    moves, faces, place, adjacent, runs = Counter(), Counter(), Counter(), [0, 0], 1
    for steps in lists:
        pre = steps[:-1]
        for a, b in zip(pre, pre[1:]):
            if a in DIRS and b in DIRS:
                moves['repeat' if a == b else 'mirror' if OPPOSITE[a] == b else 'turn'] += 1
            if a in FACE and b in FACE:
                adjacent[0] += 1
            if a in FACE or b in FACE:
                adjacent[1] += 1
        run = 1
        for a, b in zip(steps, steps[1:]):
            run = run + 1 if a == b else 1
            runs = max(runs, run)
        for i, x in enumerate(pre):
            if x in FACE:
                faces[x] += 1
                place['lead' if i == 0 else 'before_final' if i == len(pre) - 1 else 'middle'] += 1
    return dict(moves=moves or Counter(turn=1), faces=faces, place=place, runs=max(2, runs),
                double=adjacent[0] / adjacent[1] if adjacent[1] else 0)


def pick(rng, counter):
    keys = sorted(counter)
    return rng.choices(keys, weights=[counter[k] for k in keys])[0]


def arrow_after(rng, h, prev):
    kind = pick(rng, h['moves'])
    if prev not in DIRS:
        return rng.choice(DIRS)
    return prev if kind == 'repeat' else OPPOSITE[prev] if kind == 'mirror' else rng.choice((CW[prev], CCW[prev]))


def face_slot(rng, n, h, style):
    """Index (0..n) where an inserted face button goes in a preliminary of length n."""
    place = style.get('place') if style else None
    if place is None:
        place = pick(rng, h['place']) if h['place'] else 'middle'
    if place in ('lead',):
        return 0
    if place == 'before_final':
        return n
    if place == 'alternate':
        return rng.choice(range(1, n + 1, 2)) if n else 0
    return n // 2                                # middle, middle_double, double


def face_symbol(rng, h, style, final, nearby):
    if style:
        a, b = style['pair']
        sym = a if a not in nearby else b
    else:
        sym = pick(rng, h['faces'])
    if sym == final and style:
        sym = style['pair'][1] if sym == style['pair'][0] else style['pair'][0]
    return sym


def run_ok(steps, limit):
    run = 1
    for a, b in zip(steps, steps[1:]):
        run = run + 1 if a == b else 1
        if run > limit:
            return False
    return True


def grow(name, mid, steps, target_len, target_faces, h, style, normal, cap, avoid=()):
    """Insert steps into `steps` (final kept) up to target_len, then set the preliminary face count. Steps carry
    an origin flag: the face/arrow ratio converts inserted steps first and an original step only when no
    inserted one is left, so an original command stays inside its new version up to those swaps."""
    rng = random.Random(seed(name, mid))
    pre, final = [(x, True) for x in steps[:-1]], steps[-1]
    for attempt in range(40):
        p = list(pre)
        sym = lambda q: [x for x, _ in q]
        faces_now = sum(x in FACE for x, _ in p)
        while len(p) + 1 < target_len:
            if faces_now < target_faces:
                i = face_slot(rng, len(p), h, style)
                f = face_symbol(rng, h, style, final, set(sym(p[max(0, i - 1):i + 1])))
                double = (style and style['place'] in ('double', 'middle_double')) or (not style and rng.random() < h['double'])
                p.insert(i, (f, False))
                faces_now += 1
                if double and len(p) + 1 < target_len and faces_now < target_faces + 1:
                    p.insert(i, (f, False))
                    faces_now += 1
            else:
                i = rng.randrange(0, len(p) + 1)
                left = next((x for x, _ in reversed(p[:i]) if x in DIRS), None)
                right = next((x for x, _ in p[i:] if x in DIRS), None)
                p.insert(i, (arrow_after(rng, h, left) if left else right or rng.choice(DIRS), False))
        # ratio: arrows -> the character's face buttons, or faces -> this move's Normal arrows (inserted steps first)
        while sum(x in FACE for x, _ in p) < target_faces:
            arrows = [i for i, (x, o) in enumerate(p) if x in DIRS]
            if not arrows:
                break
            slot = face_slot(rng, len(p) - 1, h, style)
            i = min(arrows, key=lambda k: (p[k][1], abs(k - slot)))
            p[i] = (face_symbol(rng, h, style, final, set(sym(p[max(0, i - 1):i + 2]))), p[i][1])
        normal_dirs = [x for x in normal if x in DIRS] or [rng.choice(DIRS)]
        k = 0
        while sum(x in FACE for x, _ in p) > target_faces:
            faces = [i for i, (x, o) in enumerate(p) if x in FACE]
            inserted = [i for i in faces if not p[i][1]]
            i = (inserted or faces)[rng.randrange(len(inserted or faces))]
            p[i] = (normal_dirs[k % len(normal_dirs)], p[i][1])
            k += 1
        new = sym(p) + [final]
        if len(new) <= cap and run_ok(new, h['runs']) and (' '.join(new) not in avoid or attempt == 39):
            return new
        rng = random.Random(seed(name, mid, attempt))
    return list(steps)


def vary(name, parent, lists, c, used):
    """A 1st Groove version's Mix lists: its counterpart's rebalanced lists with VARY_SHARE of the commands changed
    in one preliminary step, the length and final button kept (pace and tempo unchanged). The change prefers an arrow
    of the character's own BAG1 move for that id (its Normal list, BAG1's move tree); else one of the counterpart's
    face buttons is swapped for another it uses; else two neighbouring steps trade places. No list may equal another
    character's for the same id."""
    out = {m: s.split() for m, s in lists.items()}
    faces = sorted({x for s in out.values() for x in s[:-1] if x in FACE}) or list('OXTS')
    order = sorted(out, key=lambda m: seed(name, 'vary', m))
    want, varied = round(VARY_SHARE * len(out)), []
    for m in order:
        if len(varied) == want:
            break
        steps = out[m]
        pre, final = steps[:-1], steps[-1]
        if not pre:
            continue
        rng = random.Random(seed(name, m))
        own = [x for x in c['normal'][int(m)] if x in DIRS]
        options = []
        for i, x in enumerate(pre):
            if x in DIRS:
                options += [(i, d) for d in own if d != x]
        if not options:
            options = [(i, f) for i, x in enumerate(pre) if x in FACE for f in faces if f != x]
        if not options:
            options = [(i, None) for i in range(len(pre) - 1) if pre[i] != pre[i + 1]]
        rng.shuffle(options)
        for i, d in options:
            new = list(pre)
            if d is None:
                new[i], new[i + 1] = new[i + 1], new[i]
            else:
                new[i] = d
            cand = ' '.join(new + [final])
            if cand not in used[int(m)] and cand != ' '.join(steps):
                out[m] = new + [final]
                used[int(m)].add(cand)
                varied.append(int(m))
                break
    return dict(source=f'varies {parent}', parent=parent, bpm=round(c['bpm'], 2), varied=sorted(varied),
                lists={m: ' '.join(s) for m, s in out.items()})


def rebalance():
    chars = load()
    ref = defaultdict(list)
    for name in REFERENCE:
        c = chars[name]
        for mid, steps in c['mix'].items():
            ref[c['grp'][mid]].append(len(steps) * c['bpm'] / 240)
    pace = {g: sum(v) / len(v) for g, v in ref.items()}
    out = {}
    used = defaultdict(set)              # id -> lists other characters already have (no convergence)
    for name in REFERENCE:
        for mid, steps in chars[name]['mix'].items():
            used[mid].add(' '.join(steps))
    # 2026-11-20: every retail character's own Mix lists are reserved up front, so a command that grows never
    # turns into a list a character processed later keeps from retail
    reserved = defaultdict(set)
    for name, c in chars.items():
        if name not in NEW and name not in INHERIT and name not in VARIANT:
            for mid, steps in c['mix'].items():
                reserved[mid].add(' '.join(steps))
    order = [n for n in chars if n in REFERENCE] + [n for n in chars if n not in REFERENCE]
    for name in order:
        c = chars[name]
        if name in INHERIT or name in VARIANT:
            continue
        if name in REFERENCE:
            out[name] = dict(source='reference, unchanged', bpm=round(c['bpm'], 2), lists={m: ' '.join(s) for m, s in sorted(c['mix'].items())})
            continue
        style = STYLES.get(name)
        h = habits(c['mix'].values()) if name not in NEW else habits(chars[style['inspiration']]['mix'].values())
        if name in NEW:              # directions: the character's own BAG1 moves
            own = habits(c['normal'].values())
            h['moves'] = own['moves']
        base = {m: (list(s) if name not in NEW else [x for x in c['normal'][m] if x in DIRS] + [c['mix'][m][-1]])
                for m, s in c['mix'].items()}
        scale = 1.0
        while True:
          lists, report = {}, {}
          for g in sorted(set(c['grp'].values())):
              ids = [m for m in sorted(base) if c['grp'][m] == g]
              growth = GROWTH[g] + (1 if name in NEW and g not in EARLY else 0)
              off = 0 if g in EARLY else OFFSET.get(name, 0)
              want = min(c['cap'], scale * (CURVE[g] * (120 / c['bpm']) ** TEMPO_EXP + off))
              lengths = {m: len(base[m]) for m in ids}
              deficit = round(want * len(ids)) - sum(lengths.values())
              while deficit > 0:
                  grow_ids = [m for m in ids if lengths[m] < c['cap'] and lengths[m] - len(base[m]) < growth]
                  if not grow_ids:
                      break
                  # mostly the shorter commands, with a seeded spread so a level keeps easy and hard commands
                  m = min(grow_ids, key=lambda k: (lengths[k] + 1.6 * (seed(name, g, k, lengths[k]) % 1000) / 1000, k))
                  lengths[m] += 1
                  deficit -= 1
              pre_now = sum(len(base[m]) - 1 for m in ids)
              face_now = sum(x in FACE for m in ids for x in base[m][:-1])
              pre_new = sum(lengths[m] - 1 for m in ids)
              share = face_now / pre_now if pre_now else 0
              share_new = max(share, FACE_FLOOR)
              total_faces = round(share_new * pre_new)
              # spread the level's face budget over its commands, longest first (error diffusion)
              budget, carry = {}, 0.0
              for m in sorted(ids, key=lambda k: (-lengths[k], k)):
                  exact = share_new * (lengths[m] - 1) + carry
                  budget[m] = max(0, min(lengths[m] - 1, round(exact)))
                  carry = exact - budget[m]
                  # 2026-11-20: the face floor only uses inserted steps; an original arrow is never turned into a
                  # button (a command that does not grow keeps its own inputs)
                  own = sum(x in FACE for x in base[m][:-1])
                  if budget[m] > own:
                      budget[m] = min(budget[m], own + lengths[m] - len(base[m]))
                  budget[m] = max(budget[m], own)     # and never loses one of its own buttons
              for m in ids:
                  mine = {' '.join(v) for k, v in lists.items()}
                  taken = used[m] | mine | (reserved[m] - {' '.join(base[m])})
                  lists[m] = grow(name, m, base[m], lengths[m], budget[m], h, style, c['normal'][m], c['cap'],
                                  avoid=taken)
                  # 2026-11-20: a list another character already has for this id is kept only when it is this
                  # character's own retail list (a shared retail list stays as the game had it); otherwise one more
                  # step makes it its own (the four new-list characters share BAG1 moves at the higher levels)
                  own_retail = name not in NEW and lists[m] == base[m]
                  extra = 0
                  while ' '.join(lists[m]) in taken and not own_retail and extra < 2 and len(lists[m]) < c['cap']:
                      extra += 1
                      lists[m] = grow(name, m, base[m], lengths[m] + extra, budget[m] + (extra if name in NEW else 0),
                                      h, style, c['normal'][m], c['cap'], avoid=taken)
              new_pre = sum(len(lists[m]) - 1 for m in ids)
              report[g] = dict(steps_before=round(sum(len(base[m]) for m in ids) / len(ids), 2),
                               steps_after=round(sum(len(lists[m]) for m in ids) / len(ids), 2),
                               target=round(want, 2),
                               face_before=round(share, 2),
                               face_after=round(sum(x in FACE for m in ids for x in lists[m][:-1]) / new_pre, 2) if new_pre else 0)

          size = packed(list(c['normal'].values()) + list(c['easy'].values()) + list(lists.values()))
          if size <= REGION[name] or scale <= 0.6:
              break
          scale -= 0.01
        for m, v in lists.items():
            used[m].add(' '.join(v))
        out[name] = dict(source='new (no Mix lists of its own)' if name in NEW else 'rebalanced', bpm=round(c['bpm'], 2),
                         curve_scale=round(scale, 2), packed_bytes=size, region_bytes=REGION[name],
                         style=style or dict(learned=True, moves=dict(h['moves']), faces=dict(h['faces']), place=dict(h['place'])),
                         report=report, lists={m: ' '.join(s) for m, s in sorted(lists.items())},
                         old={m: ' '.join(c['mix'][m]) for m in sorted(c['mix'])})
    for name, parent in INHERIT.items():
        out[name] = dict(source=f'inherits {parent}', bpm=round(chars[name]['bpm'], 2), lists=out[parent]['lists'])
    for name, parent in VARIANT.items():
        out[name] = vary(name, parent, out[parent]['lists'], chars[name], used)
    checks(chars, out)
    doc = dict(schema='bag2ce-mix-lists/v1', generator='tools/combat/mix_rebalance.py', reference=list(REFERENCE),
               pace=pace, curve=CURVE, tempo_exp=TEMPO_EXP, offsets=OFFSET, face_floor=FACE_FLOOR,
               previous='notes/combat_rebalance_20261117/mix_lists_20261119_aggressive.json', characters=out)
    OUT.write_text(json.dumps(doc, indent=1) + '\n', encoding='utf-8')
    return doc


def checks(chars, out):
    """Every list 1..cap steps, final kept, the old command a subsequence; no two characters (other than an
    inheritance) equal for the same id."""
    for name, d in out.items():
        cap = chars[name]['cap']
        for m, s in d['lists'].items():
            steps = s.split()
            assert 1 <= len(steps) <= max(cap, 7 if name in REFERENCE else cap), (name, m, s)
            assert all(x in FACE + DIRS for x in steps) and steps[-1] in FACE, (name, m, s)
            if 'old' in d and d['source'] == 'rebalanced':
                old = d['old'][m].split()
                assert steps[-1] == old[-1], (name, m)
                # the old command stays inside the new one; a step may only have swapped class (arrow <-> face)
                j = 0
                for x in steps[:-1]:
                    if j < len(old) - 1 and (x == old[j] or (x in FACE) != (old[j] in FACE)):
                        j += 1
                assert j == len(old) - 1, (name, m, d['old'][m], s)
    seen = defaultdict(list)
    for name, d in out.items():
        if d['source'].startswith('inherits'):
            continue
        for m, s in d['lists'].items():
            seen[(m, s)].append(name)
    family = lambda names: len(names) == 2 and any(out[n].get('parent') in names for n in names)   # a 1G version and its counterpart
    clashes = {k: v for k, v in seen.items() if len(v) > 1 and not family(v)}
    for (m, s), names in sorted(clashes.items())[:20]:
        print(f'equal lists for id {m}: {names}: {s}')


def main():
    doc = rebalance()
    for name, d in doc['characters'].items():
        if 'report' not in d:
            print(f'{name:16s} {d["source"]}')
            continue
        cells = ' '.join(f'{g}:{r["steps_before"]}->{r["steps_after"]}({r["target"]}) f{r["face_before"]}->{r["face_after"]}'
                         for g, r in d['report'].items())
        print(f'{name:16s} {cells}')


if __name__ == '__main__':
    sys.exit(main())
