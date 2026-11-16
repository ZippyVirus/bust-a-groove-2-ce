"""True projected positions of stage objects whose origin saturates the GTE (bits 13/14 of FLAG), from the GTE's own IR1/IR2:
sx = OFX/65536 + IR1*H/SZ3, sy = OFY/65536 + IR2*H/SZ3. usage: sat_survey.py <stage> <tag> <samples> <gap s>"""
import sys, json, struct
from e1_force import *
stage, tag, samples, gap = int(sys.argv[1]), sys.argv[2], int(sys.argv[3]), float(sys.argv[4])
s32 = lambda v: v - (1 << 32) if v & 0x80000000 else v
start(stage); call('set_speed', speed=2); call('continue')
while not read(0x8005FC06, 1): time.sleep(.3)
call('set_speed', speed=1)
out = []
for k in range(samples):
    time.sleep(gap); call('pause')
    n = rt(read(0x8008A2C8)+1, 1)[0]; kind = rt(read(0x8008A2C8), 1)[0]
    call('save_state', slot=1)
    call('breakpoint', action='add', type='execute', address='0x8002F300')
    for _ in range(n):
        call('continue'); wait_paused()
        r = regs(); g = call('read_registers', group='gte'); sp = int(r['sp'], 16)
        fl = struct.unpack('<I', rt(sp+0x84, 4))[0]; otz = int(r['v1'], 16)
        if fl & 0x6000 and 0x60 <= otz < 0x1060 and not fl & 0x20000:
            sz = int(g['SZ3'], 16); h = int(g['H'], 16)
            ir1, ir2 = s32(int(g['IR1'], 16)), s32(int(g['IR2'], 16))
            sx = (int(g['OFX'], 16) >> 16) + int(ir1*h/sz); sy = (int(g['OFY'], 16) >> 16) + int(ir2*h/sz)
            out.append(dict(sample=k, obj=int(r['s2'], 16), step=rt(0x801E4AA4, 1)[0] if stage == 5 else -1, otz=otz, sx=sx, sy=sy, r=int(r['s1'], 16)//otz, flag=hex(fl)))
    call('breakpoint', action='remove', type='execute', address='0x8002F300'); call('load_state', slot=1); call('continue')
    print(k, sum(1 for o in out if o['sample'] == k), flush=True)
json.dump(out, open(MY/f'sat_{tag}.json', 'w'), indent=1)
