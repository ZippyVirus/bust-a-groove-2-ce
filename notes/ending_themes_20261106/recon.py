"""Recon: launch character C's ending on CUE (MCP URL), log music-list state transitions vs ending timer,
and screenshot around the first backstory request and the E03 request."""
import json, sys, time
from pathlib import Path
ROOT = Path('C:/workspace/ending-english-20261105')
sys.path.insert(0, str(ROOT / 'tools'))
from duckstation_http import NativeMCP
from relayout import linked

STATE, NEXT, MODE, CHAR, COSTUME, SIDE = (linked(a) for a in (0x8005E7B4, 0x80060CC0, 0x80060CC4, 0x8005FB90, 0x8005FB58, 0x8005FBB8))
TIMER, MSTATE, MLIST = 0x801C9EA0, 0x801C9D8C, 0x801C9D88
XA_TRACK, XA_ELAPSED = linked(0x8008A350), linked(0x8008A354)


def text(r): return ''.join(c.get('text', '') for c in r.get('content', []))


class Emu:
    def __init__(self, url): self.m = NativeMCP(url, timeout=60).__enter__()
    def call(self, name, **a):
        r = self.m.call(name, a)
        if r.get('isError'): raise RuntimeError(f'{name}: {text(r)}')
        t = text(r)
        try: return json.loads(t)
        except ValueError: return t
    def read(self, addr, size):
        return bytes.fromhex(self.call('read_memory', address=hex(addr), size=size)['data'])
    def word(self, a): return int.from_bytes(self.read(a, 4), 'little', signed=True)
    def put(self, a, v, n): self.call('write_memory', address=hex(a), data=v.to_bytes(n, 'little').hex())


def main():
    url, cue, out, c = sys.argv[1], sys.argv[2], Path(sys.argv[3]), int(sys.argv[4])
    shots = [int(x) for x in sys.argv[5:]]
    out.mkdir(parents=True, exist_ok=True)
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
    e.call('continue')
    while not (e.word(STATE) == 27 and 0 <= e.word(TIMER) < 400): time.sleep(0.05)
    log, last = [], None
    pending = sorted(shots)
    while True:
        b = e.read(MLIST, 8)
        lst = int.from_bytes(b[:4], 'little'); ms = int.from_bytes(b[4:], 'little')
        tm = e.word(TIMER); trk = e.word(XA_TRACK) & 0xFFFF; el = e.word(XA_ELAPSED)
        key = (ms, lst, trk)
        if key != last:
            log.append(dict(timer=tm, mstate=ms, list=hex(lst), xa_track=trk, elapsed=el)); print(log[-1], flush=True)
            last = key
        if pending and tm >= pending[0]:
            e.call('pause'); tm = e.word(TIMER)
            e.call('take_screenshot', path=str(out / f'{c:02d}_t{tm}.png')); pending.pop(0); e.call('continue')
        if e.word(STATE) != 27 or tm > 20000: break
        if lst and int.from_bytes(e.read(lst, 4), 'little', signed=True) == -1 and False: break
        if not pending and tm > (shots[-1] if shots else 0) + 600 and any(x['xa_track'] == 31 for x in log): break
    (out / f'recon_{c}.json').write_text(json.dumps(log, indent=1))


if __name__ == '__main__':
    main()
