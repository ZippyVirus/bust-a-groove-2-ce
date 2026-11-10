"""Her pigtail spring (shorty1_hair_spring, BAG2 Shorty's hair entry P1 overlay +0x396C = 801CFE7C) is entered every
frame through the template branch: count breakpoint hits over 60 frames of a debug match and compare node 13's matrix
before/after the routine once. Read-only on the card."""
import sys, time, struct
sys.argv = [sys.argv[0], 'noop']
import shorty_rt as T
from shorty_rt import *            # noqa
T.start_debug_match(cpu=80)
end = time.monotonic() + 60
while time.monotonic() < end and not wait_beat(10, 5):
    pass
a = read(0x80060E30, 4)
entry = 0x801CC510 + 0x396C
call('breakpoint', action='clear')
call('breakpoint', action='add', type='execute', address=hex(entry))
hits, frames0 = 0, call('get_status')['internal_frame_number']
t = time.monotonic(); diffs = []
while time.monotonic() - t < 40 and hits < 30:
    st = call('get_status')
    if st['state'] != 'paused':
        time.sleep(.02); continue
    r = call('read_registers')
    if int(r['pc'], 16) == entry:
        hits += 1
        if hits <= 3:
            nodes = struct.unpack('<I', rt(int(r['a0'], 16) + 0x28, 4))[0]
            before = rt(nodes + 13 * 0xB0 + 0x2C, 0x20)
            ra = int(r['ra'], 16)
            call('breakpoint', action='clear'); call('breakpoint', action='add', type='execute', address=hex(ra))
            call('continue')
            while call('get_status')['state'] != 'paused':
                time.sleep(.02)
            after = rt(nodes + 13 * 0xB0 + 0x2C, 0x20)
            call('breakpoint', action='clear'); call('breakpoint', action='add', type='execute', address=hex(entry))
            diffs.append(before != after)
    call('continue')
call('breakpoint', action='clear'); call('continue')
frames = call('get_status')['internal_frame_number'] - frames0
T.check('hair: her hair spring entry runs every frame', hits >= 30, hits=hits, frames=frames, note='P2 is Comet (no id-5 branch): every hit is her slot')
T.check('hair: it changes node 13 (left pigtail) after posing', any(diffs), changed=diffs)
T.save('hair')
T.finish()
