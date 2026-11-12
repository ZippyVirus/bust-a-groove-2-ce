"""BAG1 dance commands for any ported BAG1 character, in BAG2's command-list form.

Source: BAG1 USA SCUS_942.63 (notes/FRIDA_MOVES.md section 1, extraction notes/frida_port_research/commands/):
- both-dance tree, shared by every BAG1 character: moves table 80056708 (rows = steps, columns = difficulty;
  after a move the next row offers the same column or one harder, the harder gated by the groove gauge);
- the character's own solo chains: table 80056D10[BAG1 id] -> 12 entries {type, score, command}, chains
  A/B/C of 4 steps, result id (5 + chain) * 10 + step.
A BAG1 command is {count, codes first input first, 0xFF}; codes 10 U, 20 R, 40 D, 80 L, 1 Tri, 2 O, 4 X, 8 Sq.

BAG2 form (notes/CPU_AND_COMMAND_SELECTION.md): ids 1-42 for both-dancer sections, chained by
Cmd_BothTurnPairTable (Game Flow 8009EC98: column 0 after a Just, column 1 otherwise), ids 50-80 for solo
sections; per command mode cfg 0 NORMAL, 1 MIX, 2 EASY.
- NORMAL 1-42: BAG1's tree laid on BAG2's chain, BAG2 (tier t, position p) = BAG1 (row p, column t): the
  no-Just path keeps the column (BAG1's easier successor), a Just moves one column harder (user decision
  2026-10-28, "top row = no Just, bottom row = Just"). Rows have columns 0..min(row, 6), so the first
  steps of the high tiers clamp to the hardest move of that row.
- NORMAL 50-80: the character's solo chains by Frida's slot plan (singles = first steps, pairs = consecutive
  steps, fours = whole chains, 77-80 = four BAG1 finishers).
- MIX: her directions + the template's MIX final button for that id. EASY: her directions, or the
  template's EASY list where the BAG1 command is a lone button.
- 1st Groove variants (a BAG1 version of a BAG2 character, counterpart_ports()) keep their BAG2
  counterpart's MIX lists unchanged (user request 2026-11-11): modes(counterpart=True) leaves MIX empty
  and repack() keeps every list it is not given, so the template overlay's own lists stay, per side.
"""
import json
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BAG1_EXE = ROOT/'extracted/BAG1_USA/SCUS_942.63'
COMMANDS = ROOT/'notes/frida_port_research/commands'
BAG1_IDS = {'Frida': 2, 'Hamm': 3, 'Pinky': 6}
CODES = {0x10: 0x1000, 0x20: 0x2000, 0x40: 0x4000, 0x80: 0x8000, 1: 0x10, 2: 0x20, 4: 0x40, 8: 0x80}
ASCII = {'U': 0x1000, 'R': 0x2000, 'D': 0x4000, 'L': 0x8000, 'Tri': 0x10, 'O': 0x20, 'X': 0x40, 'Sq': 0x80}
DIRECTIONS = 0xF000

# Cmd_BothTurnPairTable (Game Flow 8009EC98, [id][2] bytes); tier start ids: 8004ED8C.
BOTH_TURN_PAIRS = bytes.fromhex(
    '0000 0202 0703 0404 0000 0606 0d07 0808 0f09 0a0a 0000 0c0c 130d 0e0e 150f 1010'
    '0000 1212 1913 1414 1b15 1616 0000 1818 1f19 1a1a 211b 1c1c 231d 1e1e 0000 2020'
    '2521 2222 2723 2424 0000 2626 2927 2828 0000 2a2a 0000')
TIER_STARTS = (1, 5, 11, 17, 23)
# ids 50-80: ('solo', result id) or ('shared', BAG1 tree move id); Frida's established plan
SOLO_PLAN = {50: ('solo', 50), 51: ('solo', 60), 52: ('solo', 70),
             53: ('solo', 52), 54: ('solo', 53), 55: ('solo', 50), 56: ('solo', 51), 57: ('solo', 62),
             58: ('solo', 63), 59: ('solo', 60), 60: ('solo', 61), 61: ('solo', 72), 62: ('solo', 73),
             63: ('solo', 70), 64: ('solo', 71),
             65: ('solo', 50), 66: ('solo', 51), 67: ('solo', 52), 68: ('solo', 53), 69: ('solo', 60),
             70: ('solo', 61), 71: ('solo', 62), 72: ('solo', 63), 73: ('solo', 70), 74: ('solo', 71),
             75: ('solo', 72), 76: ('solo', 73),
             77: ('shared', 35), 78: ('shared', 33), 79: ('shared', 32), 80: ('shared', 34)}


def _exe():
    return BAG1_EXE.read_bytes()[0x800:]


def _command(exe, p):
    o = p - 0x80010000
    n = exe[o]
    codes = exe[o + 1:o + 1 + n]
    assert exe[o + 1 + n] == 0xFF, hex(p)
    return [CODES[c] for c in codes]


def solo_chains(bag1_id):
    """{result id: masks in input order} for the character's 12 solo moves."""
    exe = _exe()
    t = struct.unpack_from('<I', exe, 0x80056D10 + 4 * bag1_id - 0x80010000)[0]
    out = {}
    for k in range(12):
        ptr = struct.unpack_from('<I', exe, t + 8 * k + 4 - 0x80010000)[0]
        g, j = divmod(k, 4)
        out[(5 + g) * 10 + j] = _command(exe, ptr)
    return out


def shared_tree():
    """{BAG1 move id: (row, column, masks)}: the 35-move both-dance tree (rows/columns from the
    recorded extraction, commands re-read from the executable)."""
    exe = _exe()
    tree = json.loads((COMMANDS/'frida_bag1_commands.json').read_text(encoding='utf-8'))
    moves = tree['normal_sections_shared_by_all_characters']['moves_table_80056708']
    out = {}
    for k, m in moves.items():
        ptr = struct.unpack_from('<I', exe, 0x80056708 + 8 * (int(k) - 1) + 4 - 0x80010000)[0]
        masks = _command(exe, ptr)
        assert masks == [ASCII[x] for x in m['ascii'].split()], k
        out[int(k)] = (m['step_row'], m['difficulty_col'], masks)
    return out


def command_grid():
    """{BAG2 id: (tier, position)} for ids 1-42, verified against BOTH_TURN_PAIRS."""
    pos = {first: (t, 0) for t, first in enumerate(TIER_STARTS)}
    for cid in range(1, 43):
        if cid not in pos:
            continue
        t, p = pos[cid]
        just, plain = BOTH_TURN_PAIRS[2 * cid], BOTH_TURN_PAIRS[2 * cid + 1]
        if plain:
            assert pos.setdefault(plain, (t, p + 1)) == (t, p + 1), (cid, plain)
        if just and just != plain:
            assert pos.setdefault(just, (t + 1, p + 1)) == (t + 1, p + 1), (cid, just)
    assert sorted(pos) == list(range(1, 43))
    return pos


def normal(bag1_id):
    """NORMAL-mode lists {BAG2 id: masks in input order} for ids 1-42 and 50-80."""
    cell = {(r, c): m for r, c, m in shared_tree().values()}
    tree = shared_tree()
    out = {cid: cell[(p, min(t, p, 6))] for cid, (t, p) in command_grid().items()}
    solo = solo_chains(bag1_id)
    for cid, (kind, n) in SOLO_PLAN.items():
        out[cid] = solo[n] if kind == 'solo' else tree[n][2]
    return out


def modes(bag1_id, template, counterpart=False):
    """{cfg: {id: masks}} for NORMAL/MIX/EASY. template = {cfg: {id: masks}} of the BAG2 character
    whose MIX final buttons and EASY fallbacks are used (the port's template).
    counterpart: the port is a 1st Groove variant of its template (counterpart_ports()); MIX stays
    empty so the packed overlay keeps the BAG2 character's own MIX lists (repack keeps unlisted ids)."""
    base = normal(bag1_id)
    out = {0: dict(base), 1: {}, 2: {}}
    for cid, masks in base.items():
        dirs = [m for m in masks if m & DIRECTIONS]
        if not counterpart:
            out[1][cid] = dirs + [template[1][cid][-1]]
        out[2][cid] = dirs or list(template[2][cid])
    return out


def counterpart_ports():
    """Names of the finished ports that are 1st Groove variants of a BAG2 character: a select family
    (tools/select_variants.json) offering a bag2 variant and a bag1 variant of identity 'port'.
    These inherit the BAG2 character's MIX lists (modes(counterpart=True))."""
    reg = json.loads((ROOT/'tools/select_variants.json').read_text(encoding='utf-8'))
    out = set()
    for fam in reg['families']:
        games = {v.get('game') for v in fam['variants']}
        if 'bag2' not in games:
            continue
        for v in fam['variants']:
            if v.get('game') == 'bag1' and v.get('identity') == 'port':
                out.update(r[5:] for r in v.get('requires', ()) if r.startswith('port:'))
    return sorted(out)


# ---------------------------------------------------------------- lists inside a character overlay

CMD_TABLES = (0x8004EDCC, 0x8004F00C)   # retail exe: [char][cfg][side] -> overlay table (ids 0-42 / 50-80)
BAG2_EXE = ROOT/'extracted/USA/SLUS_011.59'


def _tables(char_id, side):
    """{(cfg, first id, count): overlay address of that table} for cfg 0-2 (retail pointers)."""
    exe = BAG2_EXE.read_bytes()
    out = {}
    for cfg in range(3):
        for tbl, first, n in ((CMD_TABLES[0], 0, 43), (CMD_TABLES[1], 50, 31)):
            out[(cfg, first, n)] = struct.unpack_from('<I', exe, tbl - 0x80010000 + 0x800 + char_id * 32 + cfg * 8 + side * 4)[0]
    return out


def _read_list(body, o):
    m = []
    while struct.unpack_from('<H', body, o + 2 * len(m))[0]:
        m.append(struct.unpack_from('<H', body, o + 2 * len(m))[0])
    return m


def read_lists(body, base, char_id, side):
    """{cfg: {id: masks in input order}} of an overlay copy (body = overlay bytes loaded at base)."""
    out = {0: {}, 1: {}, 2: {}}
    for (cfg, first, n), t in _tables(char_id, side).items():
        for i in range(n):
            p = struct.unpack_from('<I', body, t - base + 4 * i)[0]
            if base <= p < base + len(body):
                out[cfg][first + i] = _read_list(body, p - base)[::-1]
    return out


def repack(body, base, char_id, side, cmds):
    """Rewrite the lists in place: the region the template's lists occupy (only lists and zero
    alignment padding, checked) is cleared and refilled, identical lists shared, 4-aligned; table
    entries without a new list (id 0) keep their old list. Returns (new body, allowed ranges)."""
    body = bytearray(body)
    tables = _tables(char_id, side)
    slots, sizes = {}, {}
    for (cfg, first, n), t in tables.items():
        for i in range(n):
            at = t - base + 4 * i
            p = struct.unpack_from('<I', body, at)[0]
            if base <= p < base + len(body):
                o = p - base
                slots[at] = (cfg, first + i, o)
                sizes[o] = 2 * len(_read_list(body, o)) + 2
    lo, hi = min(sizes), max(o + s for o, s in sizes.items())
    covered = bytearray(hi - lo)
    for o, s in sizes.items():
        covered[o - lo:o - lo + s] = b'\1' * s
    assert all(body[lo + i] == 0 for i in range(hi - lo) if not covered[i]), 'list region holds other data'
    old = {at: bytes(body[o:o + sizes[o]]) for at, (_, _, o) in slots.items()}
    body[lo:hi] = bytes(hi - lo)
    placed, pool = {}, lo
    for at, (cfg, cid, o) in sorted(slots.items(), key=lambda x: (x[1][0], x[1][1])):
        masks = cmds.get(cfg, {}).get(cid)
        enc = old[at] if masks is None else b''.join(struct.pack('<H', m) for m in masks[::-1]) + bytes(2)
        if enc not in placed:
            assert pool + len(enc) <= hi, 'new lists do not fit the template region'
            body[pool:pool + len(enc)] = enc
            placed[enc] = pool
            pool = (pool + len(enc) + 3) & ~3
        struct.pack_into('<I', body, at, base + placed[enc])
    allowed = [(lo, hi)] + [(t - base, t - base + 4 * n) for (_, _, n), t in tables.items()]
    return bytes(body), allowed
