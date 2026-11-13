"""E2: capture a frame's ordering table at DrawOTagEnv (8001EB0C) from the paused state in slot 1 and report primitives.
usage: e2_ot.py <tag> [force]"""
import sys, json, struct
from e1_force import *
tag = sys.argv[1]; force = 'force' in sys.argv
call('load_state', slot=1)
if force:
    n = rt(read(0x8008A2C8)+1, 1)[0]; force_frame(n)
call('breakpoint', action='add', type='execute', address='0x8001EB0C'); call('continue'); wait_paused(20)
regs = regs_ = call('read_registers', group='gpr')
call('breakpoint', action='remove', type='execute', address='0x8001EB0C')
ram = SHOTS/f'{tag}.ram'
call('read_memory', address='0x80000000', size=0x200000, path=str(ram))
(SHOTS/f'{tag}.regs.json').write_text(json.dumps(regs))
call('continue')
print('saved', ram)
