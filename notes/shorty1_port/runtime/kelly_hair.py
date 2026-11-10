"""Kelly (1G) on this image: her pose with the hair spring (kelly1_pose, BAG2 Kelly's id-4 pose entry P1 overlay +0x3AEC
= 801CFFFC) is entered through the template branch. Debug match, P1 Kelly (1G) 03 (CPU 80) v the CPU on her stage 20:
breakpoint hits over ~30 frames, the hair chain's world matrices against the plain composition (parent x local) for
nodes 14..17, then a burst of screenshots. Read-only on the card."""
import sys, time, struct
sys.argv = [sys.argv[0], 'noop']
import shorty_rt as T
from shorty_rt import *            # noqa
T.ROSTER_STAGE = 20
T.start_debug_match(cpu=80, obj=4, stage=20)
end = time.monotonic() + 60
while time.monotonic() < end and not wait_beat(10, 5):
    pass
a = read(0x80060E30, 4)
T.check('Kelly (1G): slot 25 dances', T.player(0)[0] == 25 and rt(a + 4, 1)[0] == 25, p=T.player(0), actor_id=rt(a + 4, 1)[0])
entry = 0x801CC510 + 0x3AEC
call('breakpoint', action='clear')
call('breakpoint', action='add', type='execute', address=hex(entry))
hits, frames0 = 0, call('get_status')['internal_frame_number']
t = time.monotonic(); args = None
while time.monotonic() - t < 40 and hits < 30:
    st = call('get_status')
    if st['state'] != 'paused':
        time.sleep(.02); continue
    r = call('read_registers')
    if int(r['pc'], 16) == entry:
        hits += 1
        args = (r['a0'], r['a1'], r['a3'])
    call('continue')
call('breakpoint', action='clear'); call('continue')
frames = call('get_status')['internal_frame_number'] - frames0
T.check('hair: kelly1_pose entered every frame', hits >= 30, hits=hits, frames=frames, args=args,
        want=(hex(struct.unpack('<I', rt(a + 0x28, 4))[0]), hex(a + 0x14A4), hex(a + 0x7AC)))
# the hair chain: node n's world y axis against its parent's (a rigid chain would keep the clip's fixed angles)
nodes = struct.unpack('<I', rt(a + 0x28, 4))[0]
samples = []
for k in range(12):
    row = []
    for n in (13, 14, 15, 16, 17):
        m = struct.unpack('<9h', rt(nodes + n * 0xB0 + 0x2C, 18))
        row.append((m[1], m[4], m[7]))             # y axis (column 1)
    samples.append(row); time.sleep(.25)
length = lambda v: (v[0] ** 2 + v[1] ** 2 + v[2] ** 2) ** .5
base = sum(length(s[0]) for s in samples) / len(samples)      # node 13: the composite's scale (her size), about 133
spread = [max(s[i][c] for s in samples) - min(s[i][c] for s in samples) for i in range(5) for c in range(3)]
print('axis length of node 13', round(base, 1), 'y-axis spread per node (13..17) x/y/z', spread, flush=True)
T.check('hair: segments 14..17 swing (their y axes move by more than 15% of their length over 3 s)',
        all(max(spread[3 * i:3 * i + 3]) > .15 * base for i in range(1, 5)), spread=spread, base=round(base, 1))
unit = [length(s[i]) / base for s in samples for i in range(1, 5)]
T.check('hair: segment axes keep the length of the other nodes (+- 3%)', all(.97 < u < 1.03 for u in unit),
        lo=round(min(unit), 3), hi=round(max(unit), 3))
call('set_speed', speed=1)
for k in range(8):
    T.save(f'kelly_hair_{k:02d}'); time.sleep(.4)
call('set_speed', speed=2)
T.finish()
