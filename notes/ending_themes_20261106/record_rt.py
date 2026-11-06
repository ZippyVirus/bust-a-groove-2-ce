"""Record emulator audio/video over ending-timer windows (own DuckStation MCP).
python record_rt.py URL CUE OUTDIR CHAR BITS start:end[,start:end...]"""
import sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
from themes_rt import Emu, STATE, CHAR, COSTUME, SIDE, MODE, NEXT, SOUNDTRACK, TIMER


def main():
    url, cue, out, c, bits = sys.argv[1], sys.argv[2], Path(sys.argv[3]), int(sys.argv[4]), int(sys.argv[5], 0)
    wins = [tuple(int(x) for x in w.split(':')) for w in sys.argv[6].split(',')]
    out.mkdir(parents=True, exist_ok=True)
    e = Emu(url)
    if e.call('get_status').get('state') in ('running', 'paused'):
        e.call('shutdown_system', save_resume_state=False)
    e.call('boot_game', path=cue, fast_boot=True)
    while e.word(STATE) != 3:
        time.sleep(0.1)
    e.call('pause')
    old = e.read(SOUNDTRACK, 1)[0]
    e.put(SOUNDTRACK, (old & ~0x0F) | bits, 1)
    e.put(CHAR, c, 4); e.put(COSTUME, 0, 1); e.put(SIDE, 0, 1); e.put(MODE, 3, 1); e.put(NEXT, 26, 4); e.put(STATE, 33, 4)
    e.call('continue')
    while not (e.word(STATE) == 27 and 0 <= e.word(TIMER) < 400):
        time.sleep(0.05)
    for a, b in wins:
        e.call('set_speed', fast_forward=True)
        while e.word(TIMER) < a - 240:
            time.sleep(0.05)
        e.call('set_speed', fast_forward=False)
        while e.word(TIMER) < a:
            time.sleep(0.01)
        path = out / f'c{c}_b{bits}_{a}_{b}.mp4'
        print(e.call('capture', action='start', path=str(path)), flush=True)
        t0 = e.word(TIMER)
        while e.word(TIMER) < b:
            time.sleep(0.02)
        print(e.call('capture', action='stop'), 'timer', t0, '->', e.word(TIMER), flush=True)


if __name__ == '__main__':
    main()
