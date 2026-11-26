"""The reviewed Mix rebalance change, for the "BAG2 X is untouched" guards (NEW CE 2026-11-19).

The Mix rebalance (tools/combat/mix_rebalance.py, user request 2026-11-19) rewrites the retail characters'
command-list regions and per-mode pointer tables (tools/combat/mix_lists.py). The port guards compare a BAG2
character's overlays with retail; like stage11_view.unview for the rider-view patches, unlist() puts the
retail bytes back over exactly that change, and only when the overlay's lists are exactly the reviewed ones:
every Normal and Easy list as retail, every Mix list as tools/combat/mix_lists.json. Anything else (another
byte, a wrong list, a list moved outside the region) is left in place, so the guard still fails.
"""
import json
import struct
from pathlib import Path

import bag1_commands as b

ROOT = Path(__file__).resolve().parents[1]
NAMES = ['Heat', 'Strike', 'Comet', 'Tsutomu', 'Kelly', 'Shorty', 'Pander', 'Kitty-N', 'Hiro', 'Bi-O', 'Capoeira',
         'Robo-Z Gold', 'Columbo', 'Sushi Boy', 'Chichi & Sally', 'Michael Doi', 'McLoad', 'Hustle Kong']
MASK = {'U': 0x1000, 'R': 0x2000, 'D': 0x4000, 'L': 0x8000, 'T': 0x10, 'O': 0x20, 'X': 0x40, 'S': 0x80}
_MIX = {}


def mix(char_id):
    """{id: masks} of the reviewed Mix lists of retail character `char_id`."""
    if not _MIX:
        doc = json.loads((ROOT / 'tools/combat/mix_lists.json').read_text(encoding='utf-8'))['characters']
        for i, name in enumerate(NAMES):
            _MIX[i] = {int(k): [MASK[x] for x in v.split()] for k, v in doc[name]['lists'].items()}
    return _MIX[char_id]


def _lists(body, base, char_id, side):
    out, at = {}, {}
    for (cfg, first, n), t in b._tables(char_id, side).items():
        for i in range(n):
            p = struct.unpack_from('<I', body, t - base + 4 * i)[0]
            if base <= p < base + len(body) - 1:
                masks = b._read_list(body, p - base)
                out[(cfg, first + i)] = masks[::-1]
                at[p - base] = 2 * len(masks) + 2
    return out, at


def unlist(mine, retail, char_id, base):
    """mine with its command lists and pointer tables put back to retail's bytes, if and only if its lists are
    the reviewed ones. mine and retail are one overlay copy (a DBI_ child with its 12-byte header, or the bare
    code) loaded at `base` (801CC510 P1, 801D3B64 P2)."""
    if len(mine) != len(retail):
        return mine
    head = 12 if mine[:4] == b'DBI_' else 0
    side = 0 if base == 0x801CC510 else 1
    body, rbody = mine[head:], retail[head:]
    try:
        have, _ = _lists(body, base, char_id, side)
        want, at = _lists(rbody, base, char_id, side)
    except (struct.error, IndexError):
        return mine
    reviewed = mix(char_id)
    for (cfg, cid) in want:
        if cfg == 1 and cid in reviewed:
            want[(cfg, cid)] = reviewed[cid]
    if have != want or not at:
        return mine
    lo, hi = min(at), max(o + n for o, n in at.items())
    out = bytearray(mine)
    out[head + lo:head + hi] = retail[head + lo:head + hi]
    for (_, _, n), t in b._tables(char_id, side).items():
        out[head + t - base:head + t - base + 4 * n] = retail[head + t - base:head + t - base + 4 * n]
    return bytes(out)
