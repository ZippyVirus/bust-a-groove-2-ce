"""Hiro (1G) stage TV rectangle check on the merged candidate (NEW CE driver, 2026-11-25), as asked by the session
that made 4062b4b (notes/hiro_tv_20261125/HANDOFF.md): VERSUS, P1 Hiro (1G) v CPU Hiro (1G) on Hiro (1G)'s stage
(stage 22). Reads the 10 bytes at 801E4690 (stage window, no relink) from stage load for 45 s and screenshots the intro.
Expect halfwords 801E4692/94/96/98 = 0, 0, 0x100, 0xF0 through the intro, later v 0x47 / h 0x61 (u 0 or 0x100).

    python hiro_tv_check.py
"""
import json, os, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2481/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', 'C:/Bust a Groove 2 CE/BAG2_build/candidate')
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
import drv
from drv import read, rt, tap, call, shot, boot, wait

STATE, SCREEN, CURSORS = 0x8005E7B4, 0x80096CBC, 0x80096EFC
HIRO, STAGE = 8, 22
OUT = dict(image=str(drv.CUE), samples=[])


def select_state():
    return struct.unpack('<i', rt(SCREEN, 4))[0]


def main():
    boot(speed=3)
    tap('Down', .4); tap('Cross', 1.5)                         # Title > VERSUS
    wait(STATE, 13, 20); time.sleep(1.5)
    drv.choose(HIRO); tap('R1', .5); tap('R1', .5)           # P1 Hiro (1G) (variant 03)
    tap('Cross', 1.0); tap('Cross', 1.5); time.sleep(1.0)
    orig = drv.tap
    drv.tap = lambda b, w=.5, slot=0: orig(b, w, 0)          # controller 1 steers the CPU's cursor
    try:
        drv.choose(HIRO, side=1)
    finally:
        drv.tap = orig
    tap('R1', .5); tap('R1', .5)
    OUT['cpu_cursor'] = rt(CURSORS + 0x20 + 0x1A, 1)[0]
    tap('Cross', 1.0); tap('Cross', 1.0); tap('Cross', 2.5)
    end = time.monotonic() + 10
    while select_state() != 3 and time.monotonic() < end:
        time.sleep(.2)
    for _ in range(30):
        if read(0x80096F59, 1) == STAGE:
            break
        tap('Right', .4)
    OUT['previewed'] = read(0x80096F59, 1)
    shot('hiro_tv_stage_pick', ME / 'shots')
    call('set_speed', speed=1)
    tap('Cross', .3)
    t0 = time.monotonic(); shots = (13, 14.5, 16, 17.5, 19, 21, 30)
    while time.monotonic() - t0 < 60:
        t = time.monotonic() - t0
        b = drv.raw(0x801E4690, 10)
        OUT['samples'].append((round(t, 1), read(STATE), b.hex()))
        if shots and t >= shots[0]:
            shot(f"hiro_tv_{shots[0]:04.1f}s", ME / "shots"); shots = shots[1:]
        time.sleep(.5)
    OUT['players'] = [read(0x8005FB90 + 4 * s, 4) for s in (0, 1)]
    (ME / 'hiro_tv_check.json').write_text(json.dumps(OUT, indent=1) + '\n')
    seen = {}
    for t, st, h in OUT['samples']:
        seen.setdefault(h, (t, st))
    print('previewed', OUT['previewed'], 'players', OUT['players'], 'cpu cursor', OUT['cpu_cursor'])
    for h, (t, st) in seen.items():
        print('first', t, 's state', st, h)


if __name__ == '__main__':
    main()
