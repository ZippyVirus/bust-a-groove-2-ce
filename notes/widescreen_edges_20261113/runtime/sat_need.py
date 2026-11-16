"""Which saturated-origin objects does the picture need? On the fix image, for each object the fix newly admits (FLAG sat bits),
hide it alone and count changed pixels. usage: sat_need.py <stage> <tag> <samples> <gap s>   (image: fix)"""
import sys, json, struct
from e1_force import *
from PIL import Image
import numpy as np
stage, tag, samples, gap = int(sys.argv[1]), sys.argv[2], int(sys.argv[3]), float(sys.argv[4])
s32 = lambda v: v - (1 << 32) if v & 0x80000000 else v
def pic(hide, n):
    call('load_state', slot=1)
    call('breakpoint', action='add', type='execute', address=hex(BP)); call('continue'); wait_paused()
    sp = int(regs()['sp'], 16)
    if hide is not None:
        cur = bytearray(rt(sp+0x10, n)); cur[hide] = 0; call('write_memory', address=hex(sp+0x10), data=bytes(cur).hex())
    call('breakpoint', action='remove', type='execute', address=hex(BP))
    for _ in range(5): call('frame_step'); time.sleep(.2)
    call('take_screenshot', path=str(SHOTS/'need.png')); return np.asarray(Image.open(SHOTS/'need.png').convert('RGB')).astype(int)
start(stage); call('set_speed', speed=2); call('continue')
while not read(0x8005FC06, 1): time.sleep(.3)
call('set_speed', speed=1)
out = []
for k in range(samples):
    time.sleep(gap); call('pause')
    n = rt(read(0x8008A2C8)+1, 1)[0]; call('save_state', slot=1)
    sats = []
    call('breakpoint', action='add', type='execute', address='0x8002F300')
    for _ in range(n):
        call('continue'); wait_paused(); r = regs(); g = call('read_registers', group='gte'); sp = int(r['sp'], 16)
        fl = struct.unpack('<I', rt(sp+0x84, 4))[0]; otz = int(r['v1'], 16)
        if fl & 0x6000 and 0x60 <= otz < 0x1060 and not fl & 0x20000:
            sz = int(g['SZ3'], 16); h = int(g['H'], 16); ir1, ir2 = s32(int(g['IR1'], 16)), s32(int(g['IR2'], 16))
            sats.append(dict(obj=int(r['s2'], 16), otz=otz, sx=(int(g['OFX'], 16) >> 16) + int(ir1*h/sz), sy=(int(g['OFY'], 16) >> 16) + int(ir2*h/sz), r=int(r['s1'], 16)//otz))
    call('breakpoint', action='remove', type='execute', address='0x8002F300')
    base = pic(None, n)
    for o in sats:
        d = abs(pic(o['obj'], n)-base).sum(2) > 30
        o.update(sample=k, step=rt(0x801E4AA4, 1)[0] if stage == 5 else -1, px=int(d[88:576].sum()), edge=int(d[88:576, :105].sum()+d[88:576, 770:].sum())); out.append(o)
    print(k, [(o['obj'], o['sx'], o['px']) for o in sats], flush=True)
    call('load_state', slot=1); call('continue')
json.dump(out, open(MY/f'need_{tag}.json', 'w'), indent=1)
