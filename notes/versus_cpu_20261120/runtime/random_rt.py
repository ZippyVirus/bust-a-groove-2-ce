"""Select-screen round 2026-11-21 (user requests: hints, tags, variant marks, RANDOM cell, grid wrap, RANDOM stage).
NEW CE driver for my own DuckStation (C:/workspace/ds_versus_cpu_20261120, MCP 2517, [Pad2] Type = None, private card),
cold boot, controller 1 only.

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2517/mcp & set BAG2CE_CANDIDATE=<build> & python random_rt.py [vs|1p]

vs: grid wrap (Up on Heat -> Pinky, Left on Heat -> Strike, Up on Strike -> RANDOM), the RANDOM portrait cycling (the
package's random_shown and the panel colour), Heat's variants 02 (ALT) / 03, RANDOM chosen for P1, the CPU's pick, the
stage select (TRACKS above the preview), the RANDOM stage's preview ids, Heat's track list (PLAY at the corner), the
stage decided: P1's rolled character and costume, the match running.
1p: RANDOM chosen in the ONE PLAYER select: the dancer rolled when decided, the campaign's first match loading.
Screenshots in shots/ (rnd_*), results appended to random_rt.json.
"""
import json, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
import drv
from drv import read, rt, tap, call, shot, boot, wait, cursor

SHOTS = ME / 'shots'
STATE, GAME_TYPE, PAUSE = 0x8005E7B4, 0x8005E6A4, 0x8005FC07     # Studio addresses (drv.read relinks)
CHAR, COSTUME = 0x8005FB90, 0x8005FB58
SCREEN, CURSORS, COLORS = 0x80096CBC, 0x80096EFC, 0x800A2E80      # overlay / Select Extension: runtime = Studio
PACKAGE = 0x800CB200


def select_state():
    return struct.unpack('<i', rt(SCREEN, 4))[0]


def vstate():
    return rt(struct.unpack('<I', rt(PACKAGE + 20, 4))[0], 0x18)


def until(pred, seconds=15):
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        if pred():
            return True
        time.sleep(.2)
    return False


def sample_random(seconds=3.0):
    shown, colours, n = [], set(), 0
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        shown.append(vstate()[0x15])
        colours.add(rt(COLORS + 23 * 4, 3).hex())
        time.sleep(.05)
    changes = sum(1 for a, b in zip(shown, shown[1:]) if a != b)
    return dict(dancers=sorted(set(shown)), changes=changes, seconds=seconds, colours=len(colours))


def to_select(item):
    boot(speed=3)
    for _ in range(item):
        tap('Down', .4)
    tap('Cross', 1.5)
    wait(STATE, 13, 20)
    time.sleep(1.5)
    call('set_speed', speed=1)


def vs():
    out = dict(case='random_vs', image=str(drv.CUE))
    to_select(1)
    out['game_type'] = read(GAME_TYPE, 2)
    out['unlocked'] = hex(struct.unpack('<I', rt(SCREEN + 0x10, 4))[0])
    out['start'] = cursor(0)
    shot('rnd_css_heat', SHOTS)
    tap('Up', .5); out['up_from_heat'] = cursor(0)              # wrap: Pinky (row 5)
    tap('Down', .5); out['down_back'] = cursor(0)
    tap('Left', .5); out['left_from_heat'] = cursor(0)          # wrap: Strike (col 3)
    tap('Up', .6); out['up_from_strike'] = cursor(0)            # wrap: RANDOM
    time.sleep(.5)
    out['random'] = sample_random()
    shot('rnd_css_random', SHOTS)
    tap('Down', .5); tap('Right', .5)                           # Strike, Heat
    out['heat'] = cursor(0)
    tap('R1', .6); out['heat_v2'] = vstate()[4]
    shot('rnd_css_heat_v2', SHOTS)
    tap('R1', .6); out['heat_v3'] = vstate()[4]
    shot('rnd_css_heat_v3', SHOTS)
    tap('Left', .5); tap('Up', .6)                              # Strike, RANDOM
    out['back_on_random'] = cursor(0)
    tap('Cross', .8); tap('Cross', 1.0)                         # P1: RANDOM, then its command mode
    out['p1_decided'] = dict(index=cursor(0), state=rt(CURSORS + 0x1E, 1)[0])
    tap('Cross', .8); tap('Cross', 1.0)                         # P2 (the CPU, steered by controller 1)
    until(lambda: select_state() == 3)
    time.sleep(1.5)
    out['stage_select'] = dict(p1=cursor(0), p2=cursor(1), cycling=sample_random(1.5))
    shot('rnd_stage', SHOTS)
    tap('Left', .6)                                             # the ring's last slot: RANDOM
    ids, end = [], time.monotonic() + 10
    while time.monotonic() < end:
        ids.append(rt(CURSORS + 0x40 + 0x1D, 1)[0])
        time.sleep(.05)
    out['random_stage'] = dict(slot=rt(CURSORS + 0x40 + 0x1A, 1)[0], ids=sorted(set(ids)),
                               changes=sum(1 for a, b in zip(ids, ids[1:]) if a != b))
    shot('rnd_stage_random', SHOTS)
    for _ in range(30):                                         # Heat's stage (ring slot 0)
        if rt(CURSORS + 0x40 + 0x1A, 1)[0] == 0:
            break
        tap('Right', .35)
    time.sleep(.6)
    shot('rnd_stage_heat', SHOTS)
    tap('Select', 1.2)
    shot('rnd_list', SHOTS)
    tap('Triangle', 1.2)
    tap('Cross', .1)                                            # decide the stage
    until(lambda: select_state() == 5, 10)
    out['exit'] = dict(p1=cursor(0), p2=cursor(1), char=[read(CHAR, 4), read(CHAR + 4, 4)],
                       costume=[read(COSTUME, 1), read(COSTUME + 1, 1)], vstate=vstate().hex())
    shot('rnd_exit', SHOTS)
    until(lambda: read(STATE) != 13, 60)
    t0 = time.monotonic()
    samples = []
    while time.monotonic() - t0 < 20:
        samples.append((round(time.monotonic() - t0, 1), read(STATE), read(PAUSE, 1)))
        time.sleep(1)
    out['match'] = dict(samples=samples, char=[read(CHAR, 4), read(CHAR + 4, 4)])
    shot('rnd_match', SHOTS)
    return out


def one_player():
    out = dict(case='random_1p', image=str(drv.CUE))
    to_select(0)
    out['game_type'] = read(GAME_TYPE, 2)
    out['unlocked'] = hex(struct.unpack('<I', rt(SCREEN + 0x10, 4))[0])
    tap('R1', .6)                                               # Heat 02 (alt costume): the marks in this layout
    shot('rnd_1p_heat_v2', SHOTS)
    tap('Left', .5); tap('Up', .6)                              # Strike, RANDOM (wrap)
    out['on_random'] = cursor(0)
    out['random'] = sample_random(2.0)
    shot('rnd_1p_random', SHOTS)
    tap('Cross', .8)
    shot('rnd_1p_command', SHOTS)
    tap('Cross', .3)                                            # decided: rolled here
    time.sleep(.3)
    out['decided'] = dict(index=cursor(0), state=rt(CURSORS + 0x1E, 1)[0], costume=rt(CURSORS + 0x1C, 1)[0],
                          vstate=vstate().hex())
    shot('rnd_1p_decided', SHOTS)
    until(lambda: read(STATE) != 13, 30)
    out['after_select'] = dict(state=read(STATE), char=[read(CHAR, 4), read(CHAR + 4, 4)],
                               costume=[read(COSTUME, 1), read(COSTUME + 1, 1)])
    t0 = time.monotonic()
    samples = []
    while time.monotonic() - t0 < 40:
        samples.append((round(time.monotonic() - t0, 1), read(STATE), read(PAUSE, 1)))
        time.sleep(2)
    out['match'] = dict(samples=samples, char=[read(CHAR, 4), read(CHAR + 4, 4)])
    shot('rnd_1p_match', SHOTS)
    return out


if __name__ == '__main__':
    SHOTS.mkdir(exist_ok=True)
    path = ME / 'random_rt.json'
    log = json.loads(path.read_text()) if path.exists() else []
    r = one_player() if sys.argv[1:] == ['1p'] else vs()
    print(json.dumps(r))
    log.append(r)
    path.write_text(json.dumps(log, indent=1) + '\n', newline='\n')
