"""Clip tables of both dancers in RAM (NEW CE 2026-11-22, Frida freeze). The clip-transition routine 8002AA5C reads
the clip header table at actor + 0x82C, indexed by the requested clip (actor + 0x154C), and divides by the header's
frame count (u16 at +2): a request for an entry whose count is 0 executes `break` at 8002AB14 and the game stops.
This lists every entry of both actors' tables and flags zero counts and pointers outside RAM.

    python notes/combat_rebalance_20261117/runtime/clip_tables.py [--entries 128] [--prepare P1 P2 [--mode M]]
--prepare cold-boots and loads a VERSUS match through the harness (P2 a CPU at 100) and scans once it dances; without
it, run while a match is loaded. Reads only.
"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / 'harness'))
import harness as H

ACTORS = 0x80060E30
argv = sys.argv
n = int(argv[argv.index('--entries') + 1]) if '--entries' in argv else 128


def scan(g, tag=''):
    out = {}
    for side in (0, 1):
        actor = g.val(ACTORS + 8 * side)
        ch = g.raw(actor + 4, 1, False)[0]
        table = int.from_bytes(g.raw(actor + 0x82C, 4, False), 'little')
        raw = g.raw(table, 4 * n, False)
        ptrs = [int.from_bytes(raw[i:i + 4], 'little') for i in range(0, len(raw), 4)]
        rows, zero, bad = [], [], []
        for i, p in enumerate(ptrs):
            if not 0x80000000 <= p < 0x80200000:
                bad.append(i)
                rows.append((i, hex(p), None))
                continue
            frames = int.from_bytes(g.raw(p + 2, 2, False), 'little')
            rows.append((i, hex(p), frames))
            if frames == 0:
                zero.append(i)
        out[side] = dict(actor=hex(actor), character=ch, table=hex(table), zero=zero, outside=bad, rows=rows,
                         current=int.from_bytes(g.raw(actor + 0x154C, 4, False), 'little'))
        print(f'{tag}side {side} character {ch} actor {actor:#x} table {table:#x}: zero-frame {zero}, '
              f'outside RAM {bad[:12]}{"..." if len(bad) > 12 else ""}', flush=True)
    return out


with H.Game() as g:
    if '--prepare' in argv:
        i = argv.index('--prepare')
        p1, p2 = int(argv[i + 1]), int(argv[i + 2])
        mode = int(argv[argv.index('--mode') + 1]) if '--mode' in argv else 0
        g.prepare(p1, p2, 0, mode, (None, 100))
        g.call('continue')
        g.call('set_speed', speed=2)
        time.sleep(40)
    res = scan(g)
(HERE / 'clip_tables.json').write_text(json.dumps(res, indent=1))
