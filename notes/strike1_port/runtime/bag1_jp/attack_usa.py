"""BAG1 USA (clips identical to JP; overlay another compile of the same source): Strike's attack frame by frame, then
the stage's hype levels. Cold boot, 2P, Strike vs Heat on Strike's stage, P2 idle. Triangle on the downbeat (Gas-O's
bag1_jar_watch timing). The hype bytes at the end are RAM writes, stated: they only choose what the stage draws."""
import sys, time
from b1jp import *
import b1
b1.CUE = HERE.parents[3] / 'roms/Bust A Groove (USA)/Bust A Groove (USA).cue'
boot()
time.sleep(72)
tap('Start', 3); tap('Start', 3); tap('Down', .5); tap('Cross', 9)
tap('Right', .5); tap('Right', .5); tap('Left', .5, slot=1)
tap('Cross', .8); tap('Cross', 2, slot=1)
tap('Down', .5); tap('Down', .5)
tap('Cross', 2)
time.sleep(25)
ENTRY = 0x801DB920
BEAT, BEAT_TIME, NOW = 0x80068440, 0x80068458, 0x80097A68
call('breakpoint', action='clear')
call('breakpoint', action='add', type='execute', address=hex(ENTRY))
hit = False
end = time.monotonic() + 90
while time.monotonic() < end and not hit:
    if call('get_status')['state'] == 'paused':
        hit = True
        break
    beat = read(BEAT, 2)
    if beat % 4 != 3:
        time.sleep(.05)
        continue
    due = read(BEAT_TIME + 2 * beat, 2)
    if due - read(NOW) > 40:
        time.sleep(.05)
        continue
    call('pause')
    while read(NOW) < due - 3 and read(BEAT, 2) == beat:
        call('frame_step')
    call('press_button', button='Triangle', slot=0, duration_frames=6)
    for _ in range(12):
        call('frame_step')
        if int(call('read_registers')['pc'], 16) == ENTRY:
            hit = True
            break
    call('release_button', button='Triangle', slot=0)
    if not hit:
        call('continue'); time.sleep(.3)
print('hit', hit, 'beat', read(BEAT, 2), flush=True)
call('breakpoint', action='clear')
if hit:
    for i in range(48):
        call('frame_step')
        call('wait_for_pause')
        if i % 2 == 0:
            shot(f'att_{i:03d}')
call('continue')
time.sleep(1)
for h in (0, 1, 2):
    for k in range(40):
        call('write_memory', address=hex(0x80068714), data=f'{h:02x}')
        time.sleep(.05)
    shot(f'hype_{h}')
    time.sleep(.2)
print('hype byte', read(0x80068714, 1), flush=True)
