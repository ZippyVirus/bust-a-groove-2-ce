"""E2 proof: at DrawOTagEnv (before the GPU DMA) edit one oversized wall quad's vertices, then look at the frame that displays it.
usage: e2_patch.py <poly addr> <idx:x:y> ..."""
import struct, sys
from e1_force import *
call('load_state', slot=1)
call('breakpoint', action='add', type='execute', address='0x8001EB0C'); call('continue'); wait_paused(20)
a = int(sys.argv[1], 16)
w = struct.unpack('<13I', rt(a, 52))
for k in (2, 5, 8, 11): print('v', struct.unpack('<hh', struct.pack('<I', w[k])))
for arg in sys.argv[2:]:
    k, x, y = (int(t) for t in arg.split(':'))
    call('write_memory', address=hex(a+4*(2+3*k)), data=struct.pack('<hh', x, y).hex())
call('breakpoint', action='remove', type='execute', address='0x8001EB0C')
for n in range(3):
    call('frame_step'); time.sleep(.3); call('take_screenshot', path=str(SHOTS/f'e2_patched_{n}.png'))
call('load_state', slot=1)
