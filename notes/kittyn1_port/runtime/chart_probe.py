"""Kitty-N (BAG1) JP chart probe (2026-11-13): with SOUNDTRACK KITTY-N (1G) = JP, break on her stage init (801DB2C0) and
on Chart_Load (8009999C) and log the order of hits with the chart slot 8004F280 and g_AddedStageTrack 80052684.
python chart_probe.py"""
import struct, sys, time
sys.argv = [sys.argv[0], 'jpsong']
exec(open('kitty_rt.py', encoding='utf-8').read().replace("\nif MODE in globals():", "\nif False:"))
INIT, CHART_LOAD = 0x801DB2C0, 0x8009999C
boot(speed=2)
set_kitty_jp()
for _ in range(4):
    if read(0x8009E58C, 1) == 0:
        break
    tap('Triangle', 1.2)
drv.options_row(4); tap('Cross', .8)
drv.cpu_level(0, 80); drv.options_row(0)
tap('Cross', 1); wait(STATE, 13); time.sleep(1.5)
pick_roster(side=0)
tap('Cross', .8); tap('Cross', .8); tap('Cross', .8); tap('Cross', 1.5)
for _ in range(20):
    if read(SELECT) == 3:
        break
    time.sleep(.3)
for _ in range(25):
    if read(0x80096F59, 1) == ROSTER_STAGE:
        break
    tap('Right', .35)
call('breakpoint', action='clear')
for a in (INIT, CHART_LOAD):
    call('breakpoint', action='add', type='execute', address=hex(a))
tap('Cross', .3)
hits = []
end = time.monotonic() + 90
while time.monotonic() < end and len(hits) < 6:
    st = call('get_status')
    if st.get('state') != 'paused':
        time.sleep(.1)
        continue
    r = call('read_registers')
    pc = int(str(r['pc']), 16) if isinstance(r['pc'], str) else r['pc']
    hit = dict(pc=hex(pc), ra=str(r.get('ra')), a0=str(r.get('a0')), chart=hex(struct.unpack('<I', rt(0x8004F280, 4))[0]),
               track=rt(0x80052684, 1)[0], frame=st.get('internal_frame_number'))
    print(hit, flush=True); hits.append(hit)
    call('continue'); time.sleep(.2)
call('breakpoint', action='clear'); call('continue')
print('hits', hits)
