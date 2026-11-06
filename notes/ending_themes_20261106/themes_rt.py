"""Runtime check of the ending backstory themes on own DuckStation.
python themes_rt.py URL CUE OUTDIR CHAR SOUNDTRACK_BITS [stop_after_timer]
Launches the ending (ending-viewer values), logs every music-list request with the track Xa_Play got,
when the track stopped (length timer) vs the next request, and CD-ROM state samples."""
import json, sys, time
from pathlib import Path
sys.path.insert(0, 'C:/workspace/ending-english-20261105/tools')
from duckstation_http import NativeMCP
from relayout import linked

STATE, NEXT, MODE, CHAR, COSTUME, SIDE = (linked(a) for a in (0x8005E7B4, 0x80060CC0, 0x80060CC4, 0x8005FB90, 0x8005FB58, 0x8005FBB8))
SOUNDTRACK = linked(0x8004F687)
TIMER, MLIST = 0x801C9EA0, 0x801C9D88
XA_TRACK = linked(0x8008A350)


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
    url, cue, out, c, bits = sys.argv[1], sys.argv[2], Path(sys.argv[3]), int(sys.argv[4]), int(sys.argv[5], 0)
    stop = int(sys.argv[6]) if len(sys.argv) > 6 else 9000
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
    old = e.read(SOUNDTRACK, 1)[0]
    e.put(SOUNDTRACK, (old & ~0x0F) | bits, 1)
    e.put(CHAR, c, 4); e.put(COSTUME, 0, 1); e.put(SIDE, 0, 1); e.put(MODE, 3, 1); e.put(NEXT, 26, 4); e.put(STATE, 33, 4)
    e.call('continue')
    e.call('set_speed', fast_forward=True)
    while not (e.word(STATE) == 27 and 0 <= e.word(TIMER) < 400): time.sleep(0.05)
    log, last = [], None
    cd_samples = 0
    while True:
        b = e.read(MLIST, 8)
        lst = int.from_bytes(b[:4], 'little')
        tm = e.word(TIMER); trk = e.word(XA_TRACK) & 0xFFFF
        st = e.word(STATE)
        entry = e.read(lst, 8) if lst else b''
        key = (trk,)
        if key != last:
            rec = dict(timer=tm, xa_track=trk, next_entry=list(int.from_bytes(entry[i:i + 4], 'little', signed=True) for i in (0, 4)))
            if trk != 0xFFFF and cd_samples < 40:
                try:
                    rec['cdrom'] = e.call('get_cdrom_state')
                except Exception as ex:
                    rec['cdrom'] = str(ex)
                cd_samples += 1
            log.append(rec); print({k: v for k, v in rec.items() if k != 'cdrom'}, flush=True)
            last = key
        if st != 27 or tm > stop: break
        time.sleep(0.02)
    e.call('set_speed', fast_forward=False)
    (out / f'themes_{c}_{bits}.json').write_text(json.dumps(log, indent=1))


if __name__ == '__main__':
    main()
