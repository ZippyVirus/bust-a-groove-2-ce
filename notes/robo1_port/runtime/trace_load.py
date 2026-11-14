"""Trace archive loads (8001F5E8 a0 = row, a1 = destination) during a Debug Stage Select scene load onto stage 25."""
import os, sys, time, json
sys.argv = ['robo_rt.py', 'none']; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import robo_rt as R
c = R.call
obj = int(os.environ.get('OBJ', '0')); presses = int(os.environ.get('PRESSES', '0'))
# start_debug_match without its final waits: do the selection, then trace
R.boot(speed=2); R.options()
for _ in range(4):
    R.tap('Down', .15)
R.tap('Cross', .8); R.drv.cpu_level(0, 80); R.drv.options_row(0)
R.tap('Cross', 1); R.wait(R.STATE, 13); time.sleep(1.5)
R.choose(obj)
for _ in range(presses):
    R.tap('R1', .5)
R.tap('Cross', .8); R.tap('Cross', .8); R.tap('Cross', .8); R.tap('Cross', 1.5)
for _ in range(20):
    if R.read(R.SELECT) == 3:
        break
    time.sleep(.3)
for _ in range(30):
    if R.read(0x80096F59, 1) == 25:
        break
    R.tap('Right', .35)
c('breakpoint', action='add', address='0x8001F5E8', type='execute')
R.tap('Cross', .3)
loads = []
end = time.monotonic() + 60
while time.monotonic() < end and len(loads) < 40:
    if c('get_status')['state'] == 'paused':
        r = c('read_registers')
        loads.append(dict(row=int(r['a0'], 16), dest=r['a1'], ra=r['ra']))
        c('continue')
    else:
        time.sleep(.05)
c('breakpoint', action='clear')
print(json.dumps(loads, indent=0))
time.sleep(8)
print('frame', c('get_status')['internal_frame_number'], 'heap ptr', hex(R.read(0x8008A2E0)))
