"""RANDOM cell GIF (NEW CE driver, 2026-11-22, user: "Export a gif of the random character, with its character cycle").
Cold boot, ONE PLAYER, the cursor on RANDOM (Left, Up: the wrap from Strike), then the emulator paused and stepped one
frame at a time with a screenshot each: frames in shots/random_gif/NNN.png. My own DuckStation (MCP 2517, [Pad2] None).

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2517/mcp & set BAG2CE_CANDIDATE=<build> & python random_gif_rt.py [frames]
"""
import sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
import drv
from drv import tap, call, boot, wait, cursor

STATE = 0x8005E7B4
OUT = ME / 'shots/random_gif'

if __name__ == '__main__':
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 240
    OUT.mkdir(parents=True, exist_ok=True)
    for f in OUT.glob('*.png'):
        f.unlink()
    boot(speed=3)
    tap('Cross', 1.5)
    wait(STATE, 13, 30)
    time.sleep(1.5)
    call('set_speed', speed=1)
    tap('Left', .5); tap('Up', .8)
    print('cursor', cursor(0))
    time.sleep(1.0)
    call('pause')
    for i in range(n):
        call('frame_step')
        call('take_screenshot', path=str(OUT / f'{i:03d}.png'))
    print('frames', n)
