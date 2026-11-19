"""Runtime bisect of the test image's boot crash: at the boot card load (80023D44) restore the named regions to the
candidate's bytes, then see whether the title (state 7) is reached.   bisect.py REGION..."""
import sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
from drv import *          # noqa: F401,F403
import drv
W = ME.parents[2]
CAND = (W / 'BAG2_build/candidate/files/SLUS_011.59').read_bytes()
REGIONS = {'stub': (0x8002ECF0, 0x8002ED48), 'hookonly': (0x8002ECF0, 0x8002ED20), 'sceneent': (0x8002ED20, 0x8002ED34), 'mergeent': (0x8002ED34, 0x8002ED44), 'api': (0x8002ED44, 0x8002ED48), 'route': (0x8002EF8C, 0x8002EFD0), 'libapi': (0x8004BEB4, 0x8004BF9C),
           'old_save': (0x8004F650, 0x8004F6D4), 'pack': (0x80023A64, 0x80023A68), 'merge1': (0x8002436C, 0x80024370),
           'merge2': (0x80025040, 0x80025044), 'scene': (0x80033324, 0x80033328), 'roster': (0x8005FE90, 0x80060360),
           'unpack': (0x80023D44, 0x80023D78)}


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
call('breakpoint', action='add', type='execute', address='0x80023D44')
assert paused(), 'no card load'
call('breakpoint', action='clear')
for name in sys.argv[1:]:
    lo, hi = REGIONS[name]
    call('write_memory', address=hex(lo), data=CAND[0x800 + lo - 0x80010000:0x800 + hi - 0x80010000].hex())
    print('restored', name)
call('continue')
call('set_speed', speed=3)
for i in range(90):
    s = read(0x8005E7B4)
    if s == 7:
        print('TITLE reached')
        break
    if i % 3 == 0:
        tap('Start', .2)
    time.sleep(.5)
else:
    print('no title; state', s, call('get_cpu_execution_state')['pc'])
