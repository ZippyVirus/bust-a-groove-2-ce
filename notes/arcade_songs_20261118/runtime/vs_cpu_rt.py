"""VERSUS with one controller (2026-11-19, user). NEW CE driver: my DuckStation (2491) with controller 2 unplugged
(settings.ini [Pad2] Type = None; backup settings.ini.pad2-backup), cold boot, real input on controller 1 only.

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2491/mcp & set BAG2CE_CANDIDATE=<build> & python vs_cpu_rt.py

Checks: Title > VS opens the select in game type 2; P2's cursor is the CPU (VERSUS_CPU 1, grey); controller 1 picks
P1, then steers P2 (Right moves P2's cursor, Cross picks); P2's choice locks the CPU (VERSUS_CPU 2) and sets the P2 CPU
LEVEL override to 50; the stage select's preview sits at y 37 (as SOUNDTRACK's); Cross starts the match; in the match
the override is 50 (P2 not human). Screenshots: vs1_css, vs1_p2_steer, vs1_stage, vs1_match. Appends to vs_cpu_rt.json.
"""
import json, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME))
import arcade_rt as A
from arcade_rt import read, tap, call, shot, boot, wait

SHOTS = ME / 'shots'
STATE, GAME_TYPE, SCREEN, CURSORS = 0x8005E7B4, 0x8005E6A4, 0x80096CBC, 0x80096EFC
VS_CPU, OVERRIDE = 0x8001F7DE, 0x800527FC


def snap():
    c = A.drv.rt(CURSORS, 0x40)
    return dict(state=read(STATE), select=struct.unpack('<i', A.drv.rt(SCREEN, 4))[0],
                vs_cpu=list(A.drv.rt(VS_CPU, 2)), override=list(A.drv.rt(OVERRIDE, 2)),
                p1=dict(index=c[0x1A], state=c[0x1E]), p2=dict(index=c[0x3A], state=c[0x3E]),
                pad_status=A.drv.rt(0x800606FC + 0x14A0, 4).hex())


def main():
    out = dict(case='vs_one_pad', image=str(A.drv.CUE))
    boot(speed=3)
    tap('Down', .4); tap('Cross', 1.5)                    # Title > VS
    try:
        wait(STATE, 13, 20)
    except RuntimeError as e:
        out['vs_refused'] = str(e)
        shot('vs1_title', SHOTS)
        return out
    time.sleep(1.5)
    call('set_speed', speed=1)
    out['game_type'] = read(GAME_TYPE, 2)
    out['entry'] = snap()
    shot('vs1_css', SHOTS)
    tap('Cross', .8); tap('Cross', 1.0)                   # P1: dancer, difficulty
    out['p1_decided'] = snap()
    tap('Right', .5); tap('Right', .5)                    # controller 1 now steers P2
    out['p2_steered'] = snap()
    shot('vs1_p2_steer', SHOTS)
    tap('Cross', .8); tap('Cross', 1.0)                   # P2: dancer, difficulty
    for _ in range(20):
        if struct.unpack('<i', A.drv.rt(SCREEN, 4))[0] == 3:
            break
        time.sleep(.3)
    time.sleep(1.5)
    out['stage_select'] = snap()
    out['panel'] = struct.unpack('<6h', A.drv.rt(0x80096F5C + 24, 12))
    shot('vs1_stage', SHOTS)
    tap('Cross', .5)
    end = time.monotonic() + 60
    while time.monotonic() < end and read(STATE) == 13:
        time.sleep(.5)
    time.sleep(8)
    out['match'] = dict(state=read(STATE), override=list(A.drv.rt(OVERRIDE, 2)), vs_cpu=list(A.drv.rt(VS_CPU, 2)))
    shot('vs1_match', SHOTS)
    return out


if __name__ == '__main__':
    path = ME / 'vs_cpu_rt.json'
    log = json.loads(path.read_text()) if path.exists() else []
    r = main()
    print(json.dumps(r))
    log.append(r)
    path.write_text(json.dumps(log, indent=1) + '\n', newline='\n')
