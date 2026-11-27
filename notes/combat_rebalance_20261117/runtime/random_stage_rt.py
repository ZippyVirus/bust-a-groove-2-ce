"""VERSUS RANDOM character + RANDOM stage: no stage spoiler (NEW CE 2026-11-26; the 2026-11-25 select fixes, 4af4d1cc:
"random character + random stage: hide the stage preview while the stage is random and redraw the random character's
portrait once the stage is chosen"). Own DuckStation with [Pad2] None (the CPU joins as P2), cold boot of
BAG2CE_CANDIDATE, controller 1 only. P1 walks to the RANDOM cell from wherever the saved cursor opens (the card keeps
the last VERSUS cells: notes/versus_cpu_20261120 vs_persist_rt.py), decides it; the CPU decides; in the stage select
the cursor goes to the RANDOM stage (the ring's last slot: Left from slot 0); screenshot; Cross; screenshots every
0.15 s through the exit fade into the match load.

    set DUCKSTATION_MCP_URL=... & set BAG2CE_CANDIDATE=<build> & python random_stage_rt.py
Writes random_stage_rt.json and random_stage_*.png beside this file.
"""
import json, struct, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[2] / 'notes/gaso_port/runtime'))
import drv
from drv import read, rt, tap, call, shot, boot, wait, cursor
from PIL import Image

STATE, SCREEN, CURSORS = 0x8005E7B4, 0x80096CBC, 0x80096EFC
out = dict(image=str(drv.CUE), events=[])


def say(*a):
    print(time.strftime('%H:%M:%S'), *a, flush=True)
    out['events'].append(' '.join(map(str, a)))


def select_state():
    return struct.unpack('<i', rt(SCREEN, 4))[0]


def until(pred, seconds=15):
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        if pred():
            return True
        time.sleep(.1)
    return False


try:
    boot(speed=3)
    tap('Down', .4); tap('Cross', 1.5)
    wait(STATE, 13, 20)
    time.sleep(1.5)
    call('set_speed', speed=1)
    say('VERSUS select, P1 opens on cell', cursor(0))
    drv.choose(23)                                        # RANDOM_OBJECT (bottom right; drv.GRID)
    out['shots'] = []
    for i in range(3):                                    # the cycling RANDOM panel while choosing
        out['shots'].append(Path(shot(f'random_stage_choose_{i}', HERE)).name)
        time.sleep(.3)
    say('P1 on', cursor(0))
    tap('Cross', .8); tap('Cross', 1.0)
    out['p1_after_decide'] = cursor(0)
    for _ in range(4):                                    # the CPU's pick, mode and CPU LEVEL boxes
        if select_state() == 3:
            break
        tap('Cross', 1.0)
    if not until(lambda: select_state() == 3, 10):
        raise SystemExit('stage select not reached')
    time.sleep(1.2)
    for _ in range(40):                                   # stage ring slot 0, then Left = RANDOM
        if rt(CURSORS + 0x40 + 0x1A, 1)[0] == 0:
            break
        tap('Right', .3)
    tap('Left', .6)
    time.sleep(.8)
    out['random_stage_slot'] = rt(CURSORS + 0x40 + 0x1A, 1)[0]
    p = shot('random_stage_0_select', HERE)
    out['p1_at_stage_select'] = cursor(0)
    say('RANDOM stage slot', out['random_stage_slot'], 'shot', Path(p).name)
    tap('Cross', 0.05)
    frames = []
    t0 = time.monotonic()
    while time.monotonic() - t0 < 4.0:
        q = shot(f'random_stage_exit_{len(frames):02d}', HERE)
        frames.append((round(time.monotonic() - t0, 2), read(STATE), q))
        time.sleep(.15)
    out['exit'] = [(t, s, Path(q).name) for t, s, q in frames]
    ims = [Image.open(q).convert('RGB').resize((426, 438)) for _, _, q in frames[:12]]
    sheet = Image.new('RGB', (426 * 6, 438 * 2))
    for i, im in enumerate(ims):
        sheet.paste(im, ((i % 6) * 426, (i // 6) * 438))
    sheet.save(HERE / 'random_stage_exit.png')
    for _, _, q in frames:
        Path(q).unlink(missing_ok=True)
    until(lambda: read(STATE) == 19, 40)
    out['match'] = dict(state=read(STATE), char=[read(0x8005FB90 + i, 1) for i in (0, 1)])
    say('match', out['match'])
    out['verdict'] = 'ran: see random_stage_0_select.png (preview hidden?) and random_stage_exit.png'
finally:
    (HERE / 'random_stage_rt.json').write_text(json.dumps(out, indent=1))
    say('done', out.get('verdict'))
