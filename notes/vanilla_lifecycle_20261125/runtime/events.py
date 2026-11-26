"""Breakpoint event logger for the retail lifecycle trace (2026-11-25).

arm(points) sets execute breakpoints; pump(until, inputs) continues the emulator, and at every hit records the PC,
the registers that point names and the memory reads its probe asks for, then continues. Inputs (button taps) are
sent between hits while the game runs. Everything goes to one JSON-lines log so a run can be replayed and diffed.
"""
import json, sys, time
from pathlib import Path
sys.path.insert(0, 'C:/workspace/vanilla-render-20261125/notes/vanilla_stage_render_20261125/runtime')
from vdrv import *

LOG = None


def open_log(path):
    global LOG
    LOG = open(path, 'a', encoding='utf-8')


def emit(kind, **kw):
    kw.update(kind=kind, t=round(time.time(), 3))
    try:
        kw['frame'] = call('get_status')['frame_number']
    except Exception:
        pass
    LOG.write(json.dumps(kw) + '\n'); LOG.flush()
    print(json.dumps(kw)[:400], flush=True)
    return kw


def regs():
    return {k: int(v, 16) for k, v in call('read_registers', group='gpr').items()}


def paused():
    return call('wait_for_pause').get('status') == 'paused'


class Point:
    def __init__(self, pc, name, probe=None, once=False, dump=False, max_hits=50):
        self.pc, self.name, self.probe, self.once, self.dump, self.max_hits = pc, name, probe, once, dump, max_hits
        self.hits = 0


ARMED = {}


def arm(points):
    for p in points:
        call('breakpoint', action='add', type='execute', address=hex(p.pc))
        ARMED[p.pc] = p


def disarm(pcs=None):
    for pc in list(ARMED if pcs is None else pcs):
        try:
            call('breakpoint', action='remove', type='execute', address=hex(pc))
        except Exception:
            pass
        ARMED.pop(pc, None)


def watch_write(addr):
    call('breakpoint', action='add', type='write', address=hex(addr))


def handle_hit(dump_dir=None):
    r = regs()
    pc = r.get('pc')
    p = ARMED.get(pc)
    if p is None:
        emit('hit_unknown', pc=f'{pc:08X}' if pc is not None else None)
        return None
    p.hits += 1
    rec = dict(pc=f'{pc:08X}', name=p.name, hit=p.hits,
               regs={k: f'{r[k]:08X}' for k in ('a0', 'a1', 'a2', 'a3', 'v0', 'v1', 's0', 's1', 's2', 's3', 'sp', 'ra') if k in r},
               state=rd(0x8005E7B4), phase=rd(0x8005E7B8), step=rd(0x8005E7BC))
    if p.probe:
        try:
            rec['probe'] = p.probe(r)
        except Exception as e:
            rec['probe_error'] = repr(e)
    if p.dump and dump_dir:
        path = Path(dump_dir) / f'{p.name}_{p.hits}.ram'
        call('dump_ram', path=str(path))
        rec['ram'] = str(path)
    emit('hit', **rec)
    if p.once or p.hits >= p.max_hits:
        disarm([pc])
    return p


def pump(until, seconds=120, inputs=(), dump_dir=None, poll=.05):
    """Run until until() is true (checked while running) or timeout; taps from `inputs` [(delay_s, button, slot)]
    are sent at their times. Breakpoint hits are handled and the game continued."""
    t0 = time.monotonic()
    queue = sorted(inputs)
    call('continue')
    while time.monotonic() - t0 < seconds:
        if paused():
            handle_hit(dump_dir)
            if until():
                return True
            call('continue')
            continue
        now = time.monotonic() - t0
        while queue and queue[0][0] <= now:
            _, b, slot = queue.pop(0)
            tap(b, .05, slot)
        if until():
            return True
        time.sleep(poll)
    return False
