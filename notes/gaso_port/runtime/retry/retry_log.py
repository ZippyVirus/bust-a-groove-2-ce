"""Frame-by-frame camera log of a ported stage's opening, first playthrough vs pause > RETRY.

    python retry_log.py SLOT [debug|campaign] [--early TICKS] [--tag NAME]

SLOT is the Debug Stage Select ring slot (12 Frida, 13 Hamm, 14 Pinky, 15 Gas-O). The first
opening is logged from the first FridaCamera_Update call (execute breakpoint) to 40 frames after
the first beat; the Retry opening from the frame the RETRY press is sent. With --early TICKS a
second match is started and paused once the camera's intro ticks reach TICKS (before the first
beat: fly-in < 300, Ready/Go hold 330) instead of a few seconds into the dance. The intro keeps
running under the pause menu. Each row: song clock, first beat clock, flow step, game state, eye,
target, intro ticks (EXTRA+0xF0), EXTRA+0xFC (ff36e10's SONG_STARTED), g_MatchTimer, EXTRA+0xF8
(the fix's last timer) and the pause-menu flag 8005FC07.
Writes runs/<tag>.json; compare with compare.py.

Uses DUCKSTATION_MCP_URL (set it to http://127.0.0.1:2348/mcp) and the main checkout's drv.py.
"""
import json, os, sys, time
from pathlib import Path
MAIN = Path(os.environ.get('BAG2CE_MAIN', 'C:/Bust a Groove 2 CE'))
sys.path.insert(0, str(MAIN/'notes/gaso_port/runtime'))
from drv import *          # noqa: F401,F403 (boot, debug_stage, call, read, rt, tap, shot)

OUT = Path(__file__).resolve().parent/'runs'
OUT.mkdir(exist_ok=True)
# ring slot: name, FridaCamera_Update, BAG1 camera state, EXTRA (runtime addresses, from the
# candidate's camera ELFs: generated/{pinky,gaso}/stage/camera, bag1_stage_presentation/hamm_camera,
# Frida from tools/ce_c_functions.py and camera.c's defaults)
STAGES = {12: ('frida', 0x801DF000, 0x801DDFA4, 0x801DE8DC),
          13: ('hamm', 0x801DDFD0, 0x801DEA84, 0x801DF3BC),
          14: ('pinky', 0x801E7580, 0x801E68FC, 0x801E7234),
          15: ('gaso', 0x801E94F0, 0x801E8874, 0x801E91AC)}
RIVAL = {12: 18, 13: 19, 14: 20, 15: 21}     # select object whose campaign rival node uses the stage
BASE = 0x8005E4A8                  # one relinked block covers every camera global below


def pose(extra):
    b = raw(BASE, 0x8005E7C0 - BASE)
    g = lambda a, n=4: int.from_bytes(b[a - BASE:a - BASE + n], 'little', signed=True)
    tail = raw(0x8005FB40, 0xD0)
    h = lambda a, n=4: int.from_bytes(tail[a - 0x8005FB40:a - 0x8005FB40 + n], 'little', signed=True)
    x = rt(extra + 0xF0, 0x10)
    t = raw(0x8006EE78, 0x18)       # g_MatchTimer .. g_FrameStep
    return dict(mtimer=int.from_bytes(t[:4], 'little', signed=True), menu=h(0x8005FC07, 1),
                last_timer=int.from_bytes(x[8:12], 'little', signed=True),
                clock=read(0x8008A354, 4, True), first=h(0x8005FB5A, 2), beat=h(0x8005FBDA, 2),
                flow=g(0x8005E7BC), state=g(0x8005E7B4), type=g(0x8005E6A4, 2),
                eye=[g(0x8005E538 + 4 * k) for k in range(3)], target=[g(BASE + 4 * k) for k in range(3)],
                ticks=int.from_bytes(x[:4], 'little', signed=True), started=x[0xC])


def log(extra, until_after_first=40, limit=900):
    """Frame-step (emulator paused) until `until_after_first` frames past the first beat."""
    rows, after, reset = [], None, False
    for _ in range(limit):
        r = pose(extra); rows.append(r)
        reset = reset or 0 < r['first'] > r['clock']    # Retry: the old clock lingers first
        if reset and r['clock'] >= r['first']:
            after = (after or 0) + 1
            if after >= until_after_first:
                break
        call('frame_step')
    return rows


def until_clock(lo, hi=1 << 30, seconds=120):
    end = time.monotonic() + seconds
    while True:
        c = read(0x8008A354, 4, True)
        if lo <= c < hi and read(0x8005FB5A, 2, True) > 0:
            return c
        if time.monotonic() > end:
            raise RuntimeError(('clock', c))
        time.sleep(.03)


def wait_paused(seconds=90):
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        if call('get_status').get('state') == 'paused':
            return True
        time.sleep(.1)
    return False


def main():
    args = sys.argv[1:]
    early = tag = None
    if '--early' in args:
        i = args.index('--early'); early = int(args[i + 1]); del args[i:i + 2]
    if '--tag' in args:
        i = args.index('--tag'); tag = args[i + 1]; del args[i:i + 2]
    slot = int(args[0]); mode = args[1] if len(args) > 1 else 'debug'
    name, update, _state, extra = STAGES[slot]
    tag = tag or f'{name}_{mode}' + (f'_early{early}' if early is not None else '')
    out = dict(slot=slot, stage=name, mode=mode, early=early, update=hex(update), extra=hex(extra))
    def start():
        if mode == 'debug':
            boot(); debug_stage(slot, 21, p1_cpu=80)
        else:                       # ordinary ONE PLAYER, the stage's dancer as the only pool rival
            import campaign_setup
            out['campaign'] = campaign_setup.setup(RIVAL[slot])
    start()
    call('breakpoint', action='add', type='execute', address=hex(update))
    for _ in range(20):             # the address may hold another overlay before the stage loads
        out['update_hit'] = wait_paused(120)
        if state() == 15:
            break
        call('continue')
    call('breakpoint', action='clear')
    shot(f'{tag}_first', OUT)
    out['code'] = rt(update, 16).hex()
    out['first_rows'] = log(extra)
    call('continue')
    if early is not None:
        # pause before the first beat, on a fresh match: the song clock is not valid while the
        # stage loads, so wait on the camera's own intro ticks (one per frame, 330 = home shot)
        start()
        call('breakpoint', action='add', type='execute', address=hex(update))
        wait_paused(); call('breakpoint', action='clear'); call('continue')
        while pose(extra)['ticks'] < early:
            time.sleep(.02)
    else:
        time.sleep(4)
    tap('Start', 1.2)
    shot(f'{tag}_pause', OUT)
    out['paused_rows'] = [pose(extra)]
    call('press_button', button='Cross', slot=0, duration_frames=3)
    call('pause')
    out['retry_rows'] = log(extra)
    call('continue')
    time.sleep(.5)
    (OUT/f'{tag}.json').write_text(json.dumps(out, indent=0))
    fr, rr = out['first_rows'], out['retry_rows']
    print(tag, 'update hit', out['update_hit'], 'first rows', len(fr), 'retry rows', len(rr))
    print('first[0]', fr[0]); print('retry[0]', rr[0])


if __name__ == '__main__':
    main()
