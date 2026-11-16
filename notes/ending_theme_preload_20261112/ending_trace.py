"""Trace disc/XA activity through one ending on a COLD-booted candidate image (own DuckStation).
python ending_trace.py URL CUE CHAR OUT.json [stop_timer]
Breakpoints: Cd_ReadFile 8001F6C0, EndingBank_Load 80091F50, Xa_StopNow 800358C8, Xa_Play 80035760,
80092B70 (music state 1->2: the stream has moved, i.e. XA audio is flowing). Each hit logs (ending timer, frame, pc, ra, a0-a2, XA track, state); then continues."""
import json, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools'))
from duckstation_http import NativeMCP
from relayout import linked

STATE, NEXT, MODE, CHAR, COSTUME, SIDE = (linked(a) for a in (0x8005E7B4, 0x80060CC0, 0x80060CC4, 0x8005FB90, 0x8005FB58, 0x8005FBB8))
TIMER, XA_TRACK = 0x801C9EA0, linked(0x8008A350)
BPS = {0x8001F6C0: 'Cd_ReadFile', 0x80091F50: 'EndingBank_Load', 0x800358C8: 'Xa_StopNow', 0x80035760: 'Xa_Play', 0x80092B70: 'XaStreamMoved'}


def text(r): return ''.join(c.get('text', '') for c in r.get('content', []))


class Emu:
    def __init__(self, url): self.m = NativeMCP(url, timeout=60).__enter__()
    def call(self, name, **a):
        r = self.m.call(name, a)
        if r.get('isError'): raise RuntimeError(f'{name}: {text(r)}')
        t = text(r)
        try: return json.loads(t)
        except ValueError: return t
    def read(self, a, n): return bytes.fromhex(self.call('read_memory', address=hex(a), size=n)['data'])
    def word(self, a): return int.from_bytes(self.read(a, 4), 'little', signed=True)
    def put(self, a, v, n): self.call('write_memory', address=hex(a), data=v.to_bytes(n, 'little').hex())


def main():
    url, cue, c, out = sys.argv[1], sys.argv[2], int(sys.argv[3]), sys.argv[4]
    stop = int(sys.argv[5]) if len(sys.argv) > 5 else 7400
    e = Emu(url)
    if e.call('get_status').get('state') in ('running', 'paused'):
        e.call('shutdown_system', save_resume_state=False)
    e.call('boot_game', path=cue, fast_boot=True)
    t0 = time.time()
    while e.word(STATE) != 3:
        if time.time() - t0 > 120: raise TimeoutError
        time.sleep(0.1)
    e.call('pause')
    e.put(CHAR, c, 4); e.put(COSTUME, 0, 1); e.put(SIDE, 0, 1); e.put(MODE, 3, 1); e.put(NEXT, 26, 4); e.put(STATE, 33, 4)
    for a in BPS: e.call('breakpoint', action='add', type='execute', address=hex(a))
    e.call('continue')
    log = []
    t0 = time.time()
    while True:
        s = e.call('wait_for_pause')
        if (s.get('status') if isinstance(s, dict) else '') != 'paused':
            time.sleep(0.02)
            if time.time() - t0 > 600: break
            continue
        r = e.call('read_registers', group='gpr')
        g = r.get('gpr', r) if isinstance(r, dict) else {}
        pc = g.get('pc') if 'pc' in g else r.get('pc')
        if isinstance(pc, str): pc = int(pc, 16)
        def reg(n):
            v = g.get(n, r.get(n)); return int(v, 16) if isinstance(v, str) else v
        ent = dict(timer=e.word(TIMER), state=e.word(STATE), pc=hex(pc or 0), name=BPS.get(pc, '?'), ra=hex(reg('ra') or 0),
                   a0=hex(reg('a0') or 0), a1=hex(reg('a1') or 0), a2=hex(reg('a2') or 0), xa=e.word(XA_TRACK) & 0xFFFF,
                   wall=round(time.time() - t0, 2), frame=e.call('get_status').get('frame_number'))
        log.append(ent); print(ent, flush=True)
        if (ent['state'] == 27 and ent['timer'] > stop) or ent['state'] in (2, 3, 4) and len(log) > 5: break
        e.call('continue')
    Path(out).write_text(json.dumps(log, indent=1))


if __name__ == '__main__':
    main()
