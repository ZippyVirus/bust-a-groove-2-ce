"""Runtime smoke check of the 2026-11-19 integration (c07bce7 + Hamm despawn a2f3439 + Robo-Z (1G) stage fixes 1daacd7).

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2491/mcp & set BAG2CE_CANDIDATE=<build> & python integrate_rt.py

My DuckStation (2491) with two controllers. Cases, each from a cold boot:
  one_player: Title > ONE PLAYER, default dancer, the campaign match starts (state 15) and its song plays.
  vs_hamm / vs_robo1: Title > VERSUS, both sides on their default cursors (controller 2 picks P2), stage id 14 (Hamm's)
    or 25 (Robo-Z (1G)'s) on the stage select, the match runs (state 19).
Screenshots in shots/ (int_*), results appended to integrate_rt.json.
"""
import json, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME))
import arcade_rt as A
from arcade_rt import read, tap, call, shot, boot

SHOTS = ME / 'shots'
STATE, GAME_TYPE, SCREEN, STAGE_ID = 0x8005E7B4, 0x8005E6A4, 0x80096CBC, 0x80096F59


def leave_select(seconds=60):
    end = time.monotonic() + seconds
    while time.monotonic() < end and read(STATE) == 13:
        time.sleep(.5)


def song(seconds=60):
    try:
        return A.song_started(seconds)
    except RuntimeError as e:
        return str(e)


def one_player():
    boot(speed=3)
    tap('Cross', 1.5)
    A.wait(STATE, 13, 20); time.sleep(1.5)
    out = dict(game_type=read(GAME_TYPE, 2))
    tap('Cross', .8); tap('Cross', 1.5)
    leave_select()
    out['song'] = song(90)
    time.sleep(4)
    out['state'] = read(STATE)
    shot('int_1p_match', SHOTS)
    out['pass'] = out['state'] == 15 and isinstance(out['song'], int)
    return out


def versus(stage, name):
    boot(speed=3)
    tap('Down', .4); tap('Cross', 1.5)
    A.wait(STATE, 13, 20); time.sleep(1.5)
    out = dict(game_type=read(GAME_TYPE, 2))
    tap('Cross', .8, 0); tap('Cross', .8, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
    for _ in range(20):
        if read(SCREEN) == 3:
            break
        time.sleep(.3)
    time.sleep(1)
    for _ in range(30):
        if read(STAGE_ID, 1) == stage:
            break
        tap('Right', .35)
    out['stage'] = read(STAGE_ID, 1)
    shot(f'int_{name}_stage', SHOTS)
    tap('Cross', .3)
    leave_select()
    out['song'] = song(90)
    time.sleep(6)
    out['state'] = read(STATE)
    shot(f'int_{name}_match', SHOTS)
    time.sleep(8)
    out['state_later'] = read(STATE)
    shot(f'int_{name}_match2', SHOTS)
    out['pass'] = out['stage'] == stage and out['state'] == 19 and out['state_later'] == 19 and isinstance(out['song'], int)
    return out


CASES = {'one_player': one_player, 'vs_hamm': lambda: versus(14, 'hamm'), 'vs_robo1': lambda: versus(25, 'robo1')}

if __name__ == '__main__':
    path = ME / 'integrate_rt.json'
    log = json.loads(path.read_text()) if path.exists() else []
    for name in sys.argv[1:] or list(CASES):
        try:
            r = CASES[name]()
        except Exception as e:      # noqa: BLE001 - record and go on to the next case
            r = dict(error=repr(e), pass_=False)
        r = dict(case=name, image=str(A.drv.CUE), **r)
        print(json.dumps(r))
        log.append(r)
        path.write_text(json.dumps(log, indent=1) + '\n', newline='\n')
