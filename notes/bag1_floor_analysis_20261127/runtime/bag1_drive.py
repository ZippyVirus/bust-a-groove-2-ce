"""Drive retail Bust a Groove (USA) in the combat session's DuckStation (MCP 2433, private card) for the floor study
(NEW CE 2026-11-27, user: "how did bust a groove 1 handle drawing floors and the environment? can you check and test
that"). Small command-line steps so the menus can be followed from screenshots:

    python bag1_drive.py boot                      # cold boot BAG1 USA
    python bag1_drive.py tap BUTTON [N] [WAIT]     # press a button N times
    python bag1_drive.py shot NAME                 # screenshot to shots/NAME.png
    python bag1_drive.py speed N                   # emulation speed (1 = real time)
"""
import os, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2433/mcp')
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv  # noqa: E402

CUE = Path(r'C:\Bust a Groove 2 CE\roms\Bust A Groove (USA)\Bust A Groove (USA).cue')
SHOTS = HERE / 'shots'
SHOTS.mkdir(exist_ok=True)
cmd, args = sys.argv[1], sys.argv[2:]
if cmd == 'boot':
    if drv.call('get_status').get('state') != 'shutdown':
        drv.call('shutdown_system', save_resume_state=False)
    print(drv.call('boot_game', path=str(CUE), fast_boot=True))
    drv.call('breakpoint', action='clear')
elif cmd == 'tap':
    n = int(args[1]) if len(args) > 1 else 1
    wait = float(args[2]) if len(args) > 2 else 0.6
    for _ in range(n):
        drv.tap(args[0], wait)
elif cmd == 'shot':
    print(drv.shot(args[0], SHOTS))
elif cmd == 'speed':
    print(drv.call('set_speed', speed=float(args[0])))
