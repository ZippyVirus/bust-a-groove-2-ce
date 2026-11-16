"""RAM/SPU snapshots through one ending (cold boot, fast-forward, no breakpoints).
python ending_mem.py URL CUE CHAR OUTDIR t1,t2,t3"""
import json, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
from ending_trace import Emu, STATE, NEXT, MODE, CHAR, COSTUME, SIDE, TIMER, XA_TRACK


def main():
    url, cue, c, out = sys.argv[1], sys.argv[2], int(sys.argv[3]), Path(sys.argv[4]).resolve()
    times = [int(x) for x in sys.argv[5].split(',')]
    out.mkdir(parents=True, exist_ok=True)
    e = Emu(url)
    if e.call('get_status').get('state') in ('running', 'paused'):
        e.call('shutdown_system', save_resume_state=False)
    e.call('boot_game', path=cue, fast_boot=True)
    while e.word(STATE) != 3: time.sleep(0.1)
    e.call('pause')
    e.put(CHAR, c, 4); e.put(COSTUME, 0, 1); e.put(SIDE, 0, 1); e.put(MODE, 3, 1); e.put(NEXT, 26, 4); e.put(STATE, 33, 4)
    e.call('continue'); e.call('set_speed', fast_forward=True)
    for t in times:
        while not (e.word(STATE) == 27 and e.word(TIMER) >= t): time.sleep(0.02)
        e.call('pause')
        e.call('dump_ram', path=str(out / f'ram_{t}.bin'))
        e.call('dump_spu_ram', path=str(out / f'spu_{t}.bin'))
        (out / f'spu_state_{t}.json').write_text(json.dumps(dict(basic=e.call('get_spu_state'), voices=e.call('get_spu_state', detail='voices'),
                                                                reverb=e.call('get_spu_state', detail='reverb')), indent=1))
        print('snap', t, e.word(TIMER), flush=True)
        e.call('continue')
    e.call('pause')


if __name__ == '__main__':
    main()
