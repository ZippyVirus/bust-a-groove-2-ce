"""DEBUG > ENDING VIEWER for one dancer (NEW CE 2026-11-26; user 2026-11-25: "Panders ending crashes partway through,
check to make sure Robo Z's does not do the same"). Harness disc (environment.json), own emulator, cold boot:
Title > OPTIONS > DEBUG > ENDING VIEWER (menu steps as notes/combat_ending_check_20261125/tools/ending_probe.py),
the 1P select, the dancer by select object, then the ending until the game is back at the title (PASS), the
internal frame counter stalls for 3 s (HANG: COP0 + registers), or the time limit. Screenshots every 30 s.
    python ending_check.py OBJECT [--minutes 8]        (Pander 6, Robo-Z Gold 11)
Writes ending_<OBJECT>.json and ending_<OBJECT>_*.png beside this file."""
import json, os, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = Path(r'C:\Bust a Groove 2 CE')
ENV = dict(endpoint='http://127.0.0.1:2741/mcp', disc=os.environ['BAG2CE_CANDIDATE'] + '/BAG2CE_USA.cue')
os.environ['DUCKSTATION_MCP_URL'] = ENV['endpoint']
SHOTS = float(sys.argv[sys.argv.index('--every') + 1]) if '--every' in sys.argv else 30
TAG = sys.argv[sys.argv.index('--tag') + 1] if '--tag' in sys.argv else ''
HERE = HERE / 'endings'; HERE.mkdir(exist_ok=True)
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv  # noqa: E402

OBJ = int(sys.argv[1])
MINUTES = float(sys.argv[sys.argv.index('--minutes') + 1]) if '--minutes' in sys.argv else 8
OPT_ROW = 0x80191AD5                       # Title/Options overlay: current menu row (ending_probe.py)
out = dict(object=OBJ, disc=ENV['disc'], events=[])


def say(*a):
    print(time.strftime('%H:%M:%S'), *a, flush=True)
    out['events'].append(' '.join(str(x) for x in a))


def st():
    return drv.read(0x8005E7B4)


def wait_state(want, limit):
    end = time.monotonic() + limit
    while time.monotonic() < end:
        if st() in want:
            return
        time.sleep(.3)
    raise SystemExit(f'state {st()} not in {want}')


try:
    say('cold boot', ENV['disc'])
    drv.boot(speed=3)
    drv.tap('Up'); drv.tap('Cross', 1.5); wait_state({21}, 20)              # OPTIONS
    for _ in range(12):
        if drv.rt(OPT_ROW, 1)[0] == 4:
            break
        drv.tap('Down', .6)
    drv.tap('Cross', 1.5)                                                   # DEBUG
    drv.tap('Down', .6)
    drv.tap('Cross', 2); wait_state({13}, 30)                               # ENDING VIEWER: the 1P select
    time.sleep(2)
    drv.choose(OBJ)
    for k in (sys.argv[sys.argv.index('--keys') + 1].split(',') if '--keys' in sys.argv else []):
        drv.tap(k, .6)
    say('select cursor', drv.cursor(0))
    drv.shot(f'ending_{OBJ}_select', HERE)
    drv.tap('Cross', 1.2); drv.tap('Cross', 1.2)
    t0, last_int, stalled, left, shot_at, states = time.monotonic(), None, None, False, 0, []
    while time.monotonic() - t0 < MINUTES * 60:
        s = st()
        if not states or states[-1] != s:
            states.append(s); say('state', s)
        if s != 7 and s != 13:
            left = True
        if left and s == 7:
            out['verdict'] = 'PASS: back at the title'
            break
        i = drv.call('get_status').get('internal_frame_number')
        if i == last_int:
            stalled = stalled or time.monotonic()
            if time.monotonic() - stalled > 3:
                out['cop0'] = drv.call('get_cop0_state')
                out['regs'] = drv.call('read_registers', group='gpr')
                out['verdict'] = 'HANG'
                break
        else:
            stalled = None
        last_int = i
        if time.monotonic() - shot_at > SHOTS:
            shot_at = time.monotonic(); drv.shot(f'ending{TAG}_{OBJ}_{int(shot_at - t0):03d}', HERE)
        time.sleep(1)
    out.setdefault('verdict', 'TIMEOUT (still in the ending, no stall)')
    out['seconds'] = round(time.monotonic() - t0, 1)
    out['states'] = states
finally:
    (HERE / f'ending{TAG}_{OBJ}.json').write_text(json.dumps(out, indent=1))
    say('verdict', out.get('verdict'))
