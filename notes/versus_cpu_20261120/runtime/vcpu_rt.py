"""VERSUS against the CPU, user report 2026-11-20. NEW CE driver: my own DuckStation (C:/workspace/ds_versus_cpu_20261120,
MCP 2517, settings.ini [Pad2] Type = None, private card), cold boot, real input on controller 1 only.

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2517/mcp & set BAG2CE_CANDIDATE=<build> & python vcpu_rt.py

Checks: Title > VS opens the select with P2 as the CPU; P1 picks, controller 1 picks P2 (lock 2, override 50); on the
stage select Triangle sends the CPU's cursor (not P1's) back to the grid and unlocks it (override back to 0xFF);
controller 1 then moves P2's cursor and picks again; on Heat's stage Select opens the tracks and Triangle only closes
the list; Cross starts the match, which runs without the pause (g_PauseActive 0, no CONTROLLER REMOVED).
Screenshots in shots/ (vcpu_*), results appended to vcpu_rt.json.
"""
import json, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
import drv
from drv import read, rt, tap, call, shot, boot, wait

SHOTS = ME / 'shots'
STATE, GAME_TYPE, PAUSE = 0x8005E7B4, 0x8005E6A4, 0x8005FC07     # Studio addresses (drv.read relinks)
SCREEN, CURSORS, RING = 0x80096CBC, 0x80096EFC, 0x80096F56      # overlay: runtime = Studio
VS_CPU, OVERRIDE = 0x8001F7DE, 0x800527FC


def select_state():
    return struct.unpack('<i', rt(SCREEN, 4))[0]


def snap():
    c = rt(CURSORS, 0x40)
    return dict(state=read(STATE), select=select_state(), vs_cpu=list(rt(VS_CPU, 2)), override=list(rt(OVERRIDE, 2)),
                p1=dict(index=c[0x1A], state=c[0x1E]), p2=dict(index=c[0x3A], state=c[0x3E]))


def until(pred, seconds=15):
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        if pred():
            return True
        time.sleep(.2)
    return False


def pick_p2():
    tap('Cross', .8); tap('Cross', 1.0)                  # P2 (the CPU, steered by controller 1): dancer, difficulty
    until(lambda: select_state() == 3)
    time.sleep(1.5)


def main():
    out = dict(case='vs_cpu_fixes', image=str(drv.CUE))
    SHOTS.mkdir(exist_ok=True)
    boot(speed=3)
    tap('Down', .4); tap('Cross', 1.5)                    # Title > VS
    wait(STATE, 13, 20)
    time.sleep(1.5)
    call('set_speed', speed=1)
    out['game_type'] = read(GAME_TYPE, 2)
    out['entry'] = snap()
    shot('vcpu_css', SHOTS)
    tap('Cross', .8); tap('Cross', 1.0)                   # P1: dancer, difficulty
    out['p1_decided'] = snap()
    tap('Right', .5)
    pick_p2()
    out['stage_select'] = snap()
    shot('vcpu_stage', SHOTS)

    tap('Triangle', .3)                                   # back: the CPU's choice again, P1 stays decided
    until(lambda: select_state() == 1)
    time.sleep(1.0)
    out['backed_out'] = snap()
    shot('vcpu_back', SHOTS)
    before = out['backed_out']['p2']['index']
    tap('Right', .5); tap('Right', .5)                    # controller 1 moves the CPU's cursor
    out['p2_moved'] = snap()
    out['p2_moved']['moved'] = out['p2_moved']['p2']['index'] != before
    pick_p2()
    out['stage_again'] = snap()

    for _ in range(40):                                   # Heat's stage (ring slot 0): three tracks
        if rt(RING, 1)[0] == 0:
            break
        tap('Right', .35)
    out['ring'] = rt(RING, 1)[0]
    time.sleep(.6)
    shot('vcpu_stage_heat', SHOTS)
    tap('Select', 1.2)
    shot('vcpu_list', SHOTS)
    tap('Triangle', 1.2)                                  # closes the list only
    out['list_closed'] = snap()
    shot('vcpu_list_closed', SHOTS)

    tap('Cross', .5)                                      # decide the stage: the match
    until(lambda: read(STATE) != 13, 60)
    t0 = time.monotonic()
    samples = []
    while time.monotonic() - t0 < 25:
        samples.append((round(time.monotonic() - t0, 1), read(STATE), read(PAUSE, 1)))
        time.sleep(1)
    out['match'] = dict(samples=samples, override=list(rt(OVERRIDE, 2)), vs_cpu=list(rt(VS_CPU, 2)),
                        pad_status=rt(0x800606FC + 0x14A0, 4).hex())
    shot('vcpu_match', SHOTS)
    return out


if __name__ == '__main__':
    path = ME / 'vcpu_rt.json'
    log = json.loads(path.read_text()) if path.exists() else []
    r = main()
    print(json.dumps(r))
    log.append(r)
    path.write_text(json.dumps(log, indent=1) + '\n', newline='\n')
