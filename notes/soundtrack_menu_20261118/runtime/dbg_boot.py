"""Boot the test image with breakpoints on the new resident entries; report the first hits."""
import json, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
from drv import *          # noqa: F401,F403
import drv


def paused(seconds=60):
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        if call('get_status').get('state') == 'paused':
            return True
        time.sleep(.1)
    return False


if call('get_status').get('state') != 'shutdown':
    call('shutdown_system', save_resume_state=False)
call('boot_game', path=str(drv.CUE.resolve()), fast_boot=True)
call('breakpoint', action='clear')
for a in sys.argv[2:]:
    print(call('breakpoint', action='add', type='execute', address=a))
for i in range(int(sys.argv[1])):
    if not paused():
        print('no hit; state', hex(read(0x8005E7B4)), call('get_cpu_execution_state'))
        break
    regs = call('read_registers')
    print({k: regs[k] for k in ('pc', 'ra', 'sp', 'a0', 'a1', 'v0', 'v1', 's0', 's1')}, 'state', hex(read(0x8005E7B4)))
    call('continue')
