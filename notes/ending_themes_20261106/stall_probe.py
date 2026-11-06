"""Where does a ported character's ending stall? python stall_probe.py URL CUE CHAR [COSTUME]
Launches the ending directly, waits, then samples PC/RA and the scene-load step variables."""
import json, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
from themes_rt import Emu, STATE, CHAR, COSTUME, SIDE, MODE, NEXT, TIMER
from relayout import linked


def main():
    url, cue, c = sys.argv[1], sys.argv[2], int(sys.argv[3])
    costume = int(sys.argv[4]) if len(sys.argv) > 4 else 0
    e = Emu(url)
    if e.call('get_status').get('state') in ('running', 'paused'):
        e.call('shutdown_system', save_resume_state=False)
    e.call('boot_game', path=cue, fast_boot=True)
    while e.word(STATE) != 3:
        time.sleep(0.1)
    e.call('pause')
    e.put(CHAR, c, 4); e.put(COSTUME, costume, 1); e.put(SIDE, 0, 1); e.put(MODE, 3, 1); e.put(NEXT, 26, 4); e.put(STATE, 33, 4)
    e.call('continue')
    time.sleep(12)
    out = []
    for k in range(12):
        e.call('pause')
        r = e.call('read_registers')
        out.append(dict(state=e.word(STATE), timer=e.word(TIMER), packed=e.read(linked(0x8008A318), 2).hex(),
                        regs={x: r.get(x) for x in ('pc', 'ra', 'a0', 'a1', 'v0', 's0')} if isinstance(r, dict) else str(r)[:300]))
        print(out[-1], flush=True)
        e.call('continue')
        time.sleep(0.4)


if __name__ == '__main__':
    main()
