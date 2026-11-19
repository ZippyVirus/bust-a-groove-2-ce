"""Break on the XA hook after the boot card load and single-step through the pick, printing each instruction."""
import sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
from drv import *          # noqa: F401,F403
import drv


def paused(seconds=90):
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
call('breakpoint', action='add', type='execute', address='0x8002ECF0')
call('set_speed', speed=3)
for hit in range(int(sys.argv[1]) if len(sys.argv) > 1 else 1):
    assert paused(), 'no hook call'
    r = call('read_registers')
    print('HIT', hit, {k: r[k] for k in ('pc', 'ra', 'sp', 'a0', 'a1', 's0', 's1')}, 'state', read(0x8005E7B4))
    if hit + 1 < (int(sys.argv[1]) if len(sys.argv) > 1 else 1):
        call('continue')
call('breakpoint', action='clear')
for i in range(int(sys.argv[2]) if len(sys.argv) > 2 else 150):
    r = call('read_registers')
    pc = int(r['pc'], 16)
    ins = call('disassemble', address=hex(pc), count=1)[0]['instruction']
    print(f"{pc:08X} {ins:32} v0={r['v0']} v1={r['v1']} a0={r['a0']} a1={r['a1']} a2={r['a2']} a3={r['a3']} t0={r['t0']} t1={r['t1']} sp={r['sp']} ra={r['ra']}")
    if pc == 0x80035770:
        break
    call('step_into')
