"""Frida freeze, second probe (NEW CE 2026-11-22). The freeze of 2026-11-22 17:51 (seed 2208) was an address error at
8002AA90: Actor_RequestClip got SideAnim[1].next_clip = 0x26E0 (no clip; ids past 299 map to -1) and the clip routine
read the table entry before Frida's clip table. This runs the harness with a write watchpoint on a side's next_clip
(SideAnim + 0x18) and, at every write, records the writer (pc) and the value; a value that is not a clip request
(-1..0x1FF) stops the run with the registers and the stack.

    python notes/combat_rebalance_20261117/runtime/clip_watch.py --char2 18 --cpu2 100 --seed 2208 [--side 1]
"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / 'harness'))
import harness as H

SIDE = int(sys.argv[sys.argv.index('--side') + 1]) if '--side' in sys.argv else 1
if '--side' in sys.argv:
    i = sys.argv.index('--side')
    del sys.argv[i:i + 2]
FIELD = H.R.linked(0x8005E2E8 + 0x24 * SIDE + 0x18, H.EXE)    # the relinked address (BSS moved by +0x14A0)
OUT = HERE / 'clip_watch.json'
writers = {}


class Hit(Exception):
    pass


def bp_hits(g):
    return {(b['address'], b['type']): b['hit_count'] for b in g.call('breakpoint', action='list')}


def step(self):
    r = self.call('frame_step')
    end = time.monotonic() + 30
    before = getattr(self, '_hits', 0)
    while True:
        w = self.call('wait_for_pause')
        if w['status'] == 'paused':
            hits = sum(bp_hits(self).values())
            if hits == before:
                break
            # a watchpoint stop: step the writing instruction, read the value, go on with the frame
            self._hits = before = hits
            pc = int(str(w.get('pc')), 16)
            self.call('step_into')
            v = int.from_bytes(self.raw(FIELD, 2, False), 'little', signed=True)
            writers.setdefault(hex(pc), {}).setdefault(str(v), 0)
            writers[hex(pc)][str(v)] += 1
            if not -1 <= v <= 0x1FF:
                regs = self.call('read_registers', group='gpr')
                sp = int(regs['sp'], 16)
                stack = [hex(int.from_bytes(self.raw(sp + 4 * k, 4, False), 'little')) for k in range(96)]
                OUT.write_text(json.dumps(dict(pc=hex(pc), value=v, regs=regs, stack=stack, writers=writers,
                                               beat=self.val(0x8005F7C0, 2)), indent=1))
                print('BAD WRITE', hex(pc), v, flush=True)
                raise Hit()
            self.call('frame_step')                 # finish this frame (from mid-frame it stops at its end)
            end = time.monotonic() + 30
            continue
        if time.monotonic() > end:
            raise RuntimeError('frame_step pause timeout')
        time.sleep(.001)
    return r.get('frame_number')


H.Game.step = step
orig_prepare = H.Game.prepare


def prepare(self, *a, **k):
    orig_prepare(self, *a, **k)
    self.call('breakpoint', action='clear')
    self.call('breakpoint', action='add', type='write', address=hex(FIELD))
    self._hits = 0


H.Game.prepare = prepare
if __name__ == '__main__':
    sys.argv = [sys.argv[0], 'run', '--p1', 'perfect', '--experiment', 'frida-clip-watch'] + sys.argv[1:]
    try:
        H.main()
    finally:
        (HERE / 'clip_watch_writers.json').write_text(json.dumps(writers, indent=1))
