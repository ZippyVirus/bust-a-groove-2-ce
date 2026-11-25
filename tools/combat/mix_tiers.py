"""Dynamic Mix tiers: the data (NEW CE 2026-11-25; not yet wired into the build).

User, 2026-11-25: "dynamic mix inputs ... 3 levels of mix mode inputs can be used. level 1 would be the original mix
mode inputs. level 2 would be the current mix mode inputs, and level 3 would have even more inputs, including the way
harder mix mode inputs initially proposed ... perhaps the entire command bar inputs can become more dynamic to allow
for way more flexible data loading"; "pander and robo-z's can be given slightly harder command lists for their level
2 and 3 mix mode commands". Decisions the same day: a player's tier follows its command level and its score lead
(plan: C:/Users/NinSe/.claude/plans/swift-pondering-matsumoto.md section 4); the decoder lives in the overlays.

Tiers per character and command id (lists as mix_lists.json writes them: input order, final button last):
  T1  the original Mix list: mix_lists.json `old` (retail for the BAG2 characters; Frida / Hamm / Pinky / Gas-O's earlier
      Mix lists); a 1st Groove version takes its counterpart's, Burger Dog Hamm's; Pander and Robo-Z their own (retail).
  T2  the current list (mix_lists.json `lists`). Pander and Robo-Z (both versions): T1 with one more step on a third of
      the commands that have room (user: slightly harder), the step from the character's own habits.
  T3  per command the harder (mix_difficulty effort) of T2 and the 2026-11-19 aggressive list, within the tempo cap
      (MAX_INPUTS entries); Pander and Robo-Z: T2 with one more step on another third.
  Every tier keeps the command's final button.

Encoding (format B, decoded in the overlay at run time): per character a byte stream of changed lists. A list header
byte is the command id (0..80) with bit 7 set for the T3 section; then op bytes [last:1][replace:1][pos:3][button:3]:
replace 0 inserts `button` before position `pos` of the list being edited (input order, 0 = first), replace 1 sets
position `pos` to `button`; button 7 with replace 1 deletes. T2 ops apply to T1, T3 ops to T2. 0xFF ends the stream.
Buttons: 0..3 arrows U R D L, 4..7 faces T O X S (7 as an insert, never as a replace: a delete).

    python tools/combat/mix_tiers.py            # check every character, print sizes; writes nothing
    python tools/combat/mix_tiers.py --write    # also writes tools/combat/mix_tiers.json
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/combat'))
import mix_difficulty as D    # noqa: E402
import mix_rebalance as M     # noqa: E402

LISTS = ROOT / 'tools/combat/mix_lists.json'
AGGRESSIVE = ROOT / 'notes/combat_rebalance_20261117/mix_lists_20261119_aggressive.json'
OUT = ROOT / 'tools/combat/mix_tiers.json'
BUTTONS = 'URDLTOXS'
MAX_INPUTS = 7                       # the tempo cap of the rebalance (mix_rebalance: 7 steps up to 140 BPM)
REFERENCE = ('Pander', 'Robo-Z Gold', 'Robo-Z (BAG1)')
GROUPS_HARDER = range(11, 81)        # L2 and above, the Just routes and the solos: where Pander / Robo-Z grow


def effort(cmd):
    return D.metrics(cmd)['effort']


def grow_one(name, cmd, k):
    """cmd with one more step: an arrow after the step before the final button, from the character's habit (a seeded
    repeat / mirror / turn of the previous arrow), inserted before the final button. Deterministic per (name, k)."""
    s = cmd.split()
    prev = next((x for x in reversed(s[:-1]) if x in 'URDL'), 'U')
    turn = M.seed(name, 'tier', k) % 3
    nxt = prev if turn == 0 else M.OPPOSITE[prev] if turn == 1 else M.CW[prev]
    return ' '.join(s[:-1] + [nxt] + s[-1:])


def tiers():
    doc = json.loads(LISTS.read_text(encoding='utf-8'))['characters']
    agg = json.loads(AGGRESSIVE.read_text(encoding='utf-8'))['characters']
    out = {}
    for name, c in doc.items():
        src = c['source']
        if src.startswith('inherits'):
            base = doc[src.split(' ', 1)[1]]
            t1 = base.get('old') or base['lists']
        elif src.startswith('varies'):
            parent = doc[src.split(' ', 1)[1]]
            t1 = parent.get('old') or parent['lists']
        else:
            t1 = c.get('old') or c['lists']
        if name in REFERENCE:
            t2, t3 = dict(t1), {}
            ids = [i for i in t1 if int(i) in GROUPS_HARDER and len(t1[i].split()) < MAX_INPUTS]
            for k, i in enumerate(ids):
                if k % 3 == 0:
                    t2[i] = grow_one(name, t1[i], int(i))
            for k, i in enumerate(ids):
                t3[i] = grow_one(name, t2[i], 100 + int(i)) if k % 3 != 2 and len(t2[i].split()) < MAX_INPUTS else t2[i]
            for i in t1:
                t3.setdefault(i, t2[i])
        else:
            t2 = c['lists']
            a = agg.get(name, {}).get('lists', {})
            t3 = {i: a[i] if i in a and len(a[i].split()) <= MAX_INPUTS and effort(a[i]) > effort(t2[i])
                  and a[i].split()[-1] == t2[i].split()[-1] else t2[i] for i in t2}
        out[name] = {'T1': t1, 'T2': t2, 'T3': t3}
    return out


def edit_ops(a, b):
    """Ops turning list a into list b (same final button): a minimal edit script over the preliminaries."""
    x, y = a.split(), b.split()
    if x[-1] != y[-1]:
        raise ValueError(f'final button changes: {a} -> {b}')
    x, y = x[:-1], y[:-1]
    n, m = len(x), len(y)
    cost = [[0] * (m + 1) for _ in range(n + 1)]
    for i in range(n + 1):
        for j in range(m + 1):
            if i == 0 or j == 0:
                cost[i][j] = i + j
            else:
                cost[i][j] = min(cost[i - 1][j] + 1, cost[i][j - 1] + 1, cost[i - 1][j - 1] + (x[i - 1] != y[j - 1]))
    ops, i, j = [], n, m
    while i or j:
        if i and j and x[i - 1] == y[j - 1] and cost[i][j] == cost[i - 1][j - 1]:
            i, j = i - 1, j - 1
        elif i and j and cost[i][j] == cost[i - 1][j - 1] + 1:
            ops.append(('set', i - 1, y[j - 1])); i, j = i - 1, j - 1
        elif j and cost[i][j] == cost[i][j - 1] + 1:
            ops.append(('ins', i, y[j - 1])); j -= 1
        else:
            ops.append(('del', i - 1, None)); i -= 1
    return ops            # from the end backwards: applying them in this order keeps earlier positions valid


def apply_ops(a, ops):
    s = a.split()
    body = s[:-1]
    for kind, pos, b in ops:
        if kind == 'ins':
            body.insert(pos, b)
        elif kind == 'set':
            body[pos] = b
        else:
            del body[pos]
    return ' '.join(body + s[-1:])


def encode(t):
    """Format B bytes for one character."""
    out = bytearray()
    for section, (src, dst) in ((0, ('T1', 'T2')), (0x80, ('T2', 'T3'))):
        for i in sorted(t[dst], key=int):
            if t[dst][i] == t[src][i]:
                continue
            ops = []
            for kind, pos, b in edit_ops(t[src][i], t[dst][i]):
                if kind == 'set' and b == 'S':       # code 7 with replace is the delete: S by delete + insert
                    ops += [('del', pos, None), ('ins', pos, 'S')]
                else:
                    ops.append((kind, pos, b))
            if not ops:
                continue
            if any(p > 7 for _, p, _ in ops):
                raise ValueError(f'position over 7 in {i}')
            out.append(section | int(i))
            for k, (kind, pos, b) in enumerate(ops):
                last = k == len(ops) - 1
                code = 7 if kind == 'del' else BUTTONS.index(b)
                out.append(last << 7 | (kind != 'ins') << 6 | pos << 3 | code)
    out.append(0xFF)
    return bytes(out)


def decode(t1, blob):
    """The inverse of encode (the C decoder's model)."""
    t2, t3 = dict(t1), None
    k = 0
    while blob[k] != 0xFF:
        head = blob[k]; k += 1
        cid, section = str(head & 0x7F), head >> 7
        if section and t3 is None:
            t3 = dict(t2)
        tgt = t3 if section else t2
        body = tgt[cid].split()
        fin, body = body[-1], body[:-1]
        while True:
            op = blob[k]; k += 1
            pos, code, rep = op >> 3 & 7, op & 7, op >> 6 & 1
            if not rep:
                body.insert(pos, BUTTONS[code])
            elif code == 7:
                del body[pos]
            else:
                body[pos] = BUTTONS[code]
            if op >> 7:
                break
        tgt[cid] = ' '.join(body + [fin])
    return t2, t3 if t3 is not None else dict(t2)


def main():
    t = tiers()
    total = 0
    for name, d in t.items():
        blob = encode(d)
        t2, t3 = decode(d['T1'], blob)
        ok = t2 == d['T2'] and t3 == d['T3']
        longest = [sum(len(v.split()) == MAX_INPUTS for v in d[k].values()) for k in ('T1', 'T2', 'T3')]
        eff = [round(sum(effort(v) for v in d[k].values()) / len(d[k]), 2) for k in ('T1', 'T2', 'T3')]
        print(f'{name:16s} {len(blob):4d} bytes  decode {"ok" if ok else "MISMATCH"}  effort {eff}  7-input {longest}')
        total += len(blob)
        if not ok:
            raise SystemExit(f'mix_tiers: {name} does not round-trip')
    print('all characters', total, 'bytes')
    if '--write' in sys.argv:
        OUT.write_text(json.dumps({'generator': 'tools/combat/mix_tiers.py', 'characters': t}, indent=1) + '\n',
                       encoding='utf-8', newline='\n')
        print('wrote', OUT)


if __name__ == '__main__':
    main()
