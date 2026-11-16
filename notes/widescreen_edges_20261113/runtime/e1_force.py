"""E1: same-frame A/B. Pause in the stage-5 flag phase, save state, capture a normal frame, reload, force every stage object
visible (write 1s over the stack visibility array at 8002F418) and capture again."""
import sys, json
from e0_boot import *
BP = 0x8002F418
def regs(): return call('read_registers')
def wait_paused(t=10):
    end = time.monotonic()+t
    while call('get_status')['state'] != 'paused':
        assert time.monotonic() < end; time.sleep(.01)
def force_frame(n):
    call('breakpoint', action='add', type='execute', address=hex(BP)); call('continue'); wait_paused()
    sp = int(regs()['sp'], 16)
    assert int(regs()['pc'], 16) == BP
    call('write_memory', address=hex(sp+0x10), data=('01'*n))
    call('breakpoint', action='remove', type='execute', address=hex(BP))
def ab(tag, steps=2):
    n = rt(int.from_bytes(rt(read(0x8008A2C8)+0, 0) if False else b'\0', 'little') or read(0x8008A2C8), 2)[1]
    call('save_state', slot=1)
    for k in range(steps): call('frame_step'); time.sleep(.05)
    call('take_screenshot', path=str(SHOTS/f'{tag}_normal.png'))
    call('load_state', slot=1)
    force_frame(n)
    for k in range(steps): call('frame_step'); time.sleep(.05)
    call('take_screenshot', path=str(SHOTS/f'{tag}_forced.png'))
    call('load_state', slot=1)
if __name__ == '__main__':
    start(5)
    call('set_speed', speed=2); call('continue')
    while not read(0x8005FC06, 1): time.sleep(.3)
    call('set_speed', speed=1)
    done = 0
    while done < int(sys.argv[1]):
        time.sleep(1.0); call('pause')
        if rt(0x801E67D8, 1)[0] == 1:
            print('ab', done, 'step', rt(0x801E4AA4,1)[0], flush=True); ab(f'e1_{done:02d}'); done += 1
        call('continue')
