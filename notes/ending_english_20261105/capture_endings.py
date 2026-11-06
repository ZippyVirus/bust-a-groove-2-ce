"""Runtime capture of every English ending subtitle box (task-owned DuckStation MCP endpoint).

Usage: python notes/ending_english_20261105/capture_endings.py URL CUE OUTDIR [char ...]
Boots CUE cold, then for each character launches the ending from the title by writing the values the
DEBUG ending viewer writes (g_PlayerCharacter 8005FB90, costume 8005FB58 = 0, side 8005FBB8 = 0,
next overlay mode 80060CC4 = 3, next state 80060CC0 = 26, state 8005E7B4 = 33), runs it in fast-forward,
pauses ~30 frames after every subtitle box start (ending timer 801C9EA0) and saves a screenshot. It also
reads back the slot-5 bank-load schedule effects: the descriptor list 801C9E68 at each capture.
"""
import json
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
from duckstation_http import NativeMCP  # noqa: E402
from relayout import linked  # noqa: E402

# Studio (pre-relink) addresses of exe globals, translated to the CE runtime layout; overlay BSS does not move.
STATE, NEXT, MODE, CHAR, COSTUME, SIDE = (linked(a) for a in (0x8005E7B4, 0x80060CC0, 0x80060CC4, 0x8005FB90,
                                                               0x8005FB58, 0x8005FBB8))
TIMER = 0x801C9EA0
TITLE = 3   # CE title state (runtime: 0 boot, 1, 33, 2 load, 3 title, 4 attract)


def text(result):
    return ''.join(c.get('text', '') for c in result.get('content', []))


class Emu:
    def __init__(self, url):
        self.m = NativeMCP(url, timeout=60).__enter__()

    def call(self, name, **args):
        r = self.m.call(name, args)
        if r.get('isError'):
            raise RuntimeError(f'{name}: {text(r)}')
        t = text(r)
        try:
            return json.loads(t)
        except ValueError:
            return t

    def word(self, addr):
        d = self.call('read_memory', address=hex(addr), size=4)['data']
        return int.from_bytes(bytes.fromhex(d), 'little', signed=True)

    def put(self, addr, value, size):
        self.call('write_memory', address=hex(addr), data=value.to_bytes(size, 'little').hex())


def wait(emu, cond, limit=600):
    t0 = time.time()
    while time.time() - t0 < limit:
        if cond():
            return True
        time.sleep(0.05)
    raise TimeoutError


def main():
    url, cue, out = sys.argv[1], sys.argv[2], Path(sys.argv[3])
    chars = [int(c) for c in sys.argv[4:]] or [0, 1, 2, 3, 4, 5, 7, 8, 9, 10]
    out.mkdir(parents=True, exist_ok=True)
    layout = json.loads((ROOT / 'BAG2_build/generated/ending_subtitles/layout.json').read_text())
    emu = Emu(url)
    st = emu.call('get_status')
    if isinstance(st, dict) and st.get('state') in ('running', 'paused'):
        emu.call('shutdown_system', save_resume_state=False)
    log = json.loads((out / 'captures.json').read_text()) if (out / 'captures.json').exists() else []
    for c in chars:
        # Cold boot per character: after an ending CE runs the credits into the attract loop.
        if emu.call('get_status').get('state') in ('running', 'paused'):
            emu.call('shutdown_system', save_resume_state=False)
        emu.call('boot_game', path=cue, fast_boot=True)
        emu.call('set_speed', fast_forward=False)
        wait(emu, lambda: emu.word(STATE) == TITLE, 120)
        emu.call('pause')
        emu.put(CHAR, c, 4)
        emu.put(COSTUME, 0, 1)
        emu.put(SIDE, 0, 1)
        emu.put(MODE, 3, 1)
        emu.put(NEXT, 26, 4)
        emu.put(STATE, 33, 4)
        emu.call('continue')
        emu.call('set_speed', fast_forward=True)
        wait(emu, lambda: emu.word(STATE) == 27 and 0 <= emu.word(TIMER) < 400, 120)
        starts = [0] + [b['start'] for b in layout[str(c)]['boxes']]
        for i, t in enumerate(sorted(set(starts))):
            target = t + 30
            if emu.word(TIMER) < target - 200:
                emu.call('set_speed', fast_forward=True)
                wait(emu, lambda: emu.word(TIMER) >= target - 200, 900)
            emu.call('set_speed', fast_forward=False)
            wait(emu, lambda: emu.word(TIMER) >= target - 2, 900)
            emu.call('pause')
            now = emu.word(TIMER)
            shot = out / f'{c:02d}_{i:02d}_t{now}.png'
            emu.call('take_screenshot', path=str(shot))
            log.append(dict(char=c, box=i, start=t, timer=now, descs=hex(emu.word(0x801C9E68) & 0xFFFFFFFF),
                            shot=shot.name))
            emu.call('continue')
        print(c, 'captured', len(starts), flush=True)
        emu.call('set_speed', fast_forward=False)
        (out / 'captures.json').write_text(json.dumps(log, indent=1))
    emu.call('set_speed', fast_forward=False)


if __name__ == '__main__':
    main()
