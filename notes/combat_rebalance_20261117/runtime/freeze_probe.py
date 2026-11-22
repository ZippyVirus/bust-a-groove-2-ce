"""Frida CPU freeze probe (NEW CE 2026-11-22). Runs the harness with an execute breakpoint on the `break` at 8002AB14
(the clip-transition routine 8002AA5C divides by a clip's frame count of 0) and, when it is hit, records the
registers, the animation player (s0/s1), its actor, the clip index and the stack, then stops.

    python notes/combat_rebalance_20261117/runtime/freeze_probe.py --char2 18 --cpu2 100 --seed 2204
"""
import json, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / 'harness'))
import harness as H

BREAK = 0x8002AB14
OUT = HERE / 'freeze_probe.json'


class Hit(Exception):
    pass


def dump(g):
    regs = g.call('read_registers', group='gpr')
    r = {k: int(v, 16) for k, v in regs.items() if isinstance(v, str) and v.startswith('0x')}
    s1 = r['s1']
    player = g.raw(s1, 0x40, False)
    actor = int.from_bytes(player[:4], 'little')
    idx = g.val(actor + 0x154C, 4, False) if False else int.from_bytes(g.raw(actor + 0x154C, 4, False), 'little')
    t82c = int.from_bytes(g.raw(actor + 0x82C, 4, False), 'little')
    t828 = int.from_bytes(g.raw(actor + 0x828, 4, False), 'little')
    clips = [int.from_bytes(g.raw(t82c + 4 * i, 4, False), 'little') for i in range(0, 96)]
    frames = {}
    for i, c in enumerate(clips):
        if 0x80000000 <= c < 0x80200000:
            frames[i] = int.from_bytes(g.raw(c, 4, False), 'little')
    sp = r['sp']
    stack = [int.from_bytes(g.raw(sp + 4 * i, 4, False), 'little') for i in range(64)]
    d = dict(regs={k: hex(v) for k, v in r.items()}, player_s1=hex(s1), player=player.hex(), actor=hex(actor),
             clip_index=idx, clip_table=hex(t82c), table_828=hex(t828),
             clips={i: hex(c) for i, c in enumerate(clips)}, clip_heads={i: hex(v) for i, v in frames.items()},
             stack=[hex(x) for x in stack], actor_head=g.raw(actor, 0x40, False).hex(),
             beat=g.val(0x80052840, 4), sides=g.snapshot(None).get('sides'))
    OUT.write_text(json.dumps(d, indent=1))
    print('HIT', json.dumps({k: d[k] for k in ('player_s1', 'actor', 'clip_index', 'clip_table')}), flush=True)


orig = H.Game.step


def step(self):
    r = self.call('frame_step')
    import time
    end = time.monotonic() + 5
    while True:
        w = self.call('wait_for_pause')
        if w['status'] == 'paused':
            break
        if time.monotonic() > end:
            raise RuntimeError('frame_step pause timeout')
        time.sleep(.001)
    pc = w.get('pc')
    if pc is not None and int(str(pc), 16 if isinstance(pc, str) else 10) == BREAK:
        dump(self)
        raise Hit()
    return r.get('frame_number')


H.Game.step = step
orig_prepare = H.Game.prepare


def prepare(self, *a, **k):
    orig_prepare(self, *a, **k)
    self.call('breakpoint', action='clear')
    self.call('breakpoint', action='add', type='execute', address=hex(BREAK))


H.Game.prepare = prepare
if __name__ == '__main__':
    sys.argv = [sys.argv[0], 'run', '--p1', 'perfect', '--experiment', 'frida-freeze'] + sys.argv[1:]
    H.main()
