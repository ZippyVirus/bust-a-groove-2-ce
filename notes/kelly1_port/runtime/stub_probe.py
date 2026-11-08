"""Kelly (BAG1) stage 20 hang probe (2026-11-07): stub one stage routine (jr ra; nop) when DRAW is first entered,
then see whether frames still advance. python stub_probe.py <hex address | none>"""
import os, sys, time
sys.argv = [sys.argv[0], 'bisect_stage'] + sys.argv[1:]
TARGET = sys.argv[2]
exec(open('kelly_rt.py', encoding='utf-8').read().replace("\n\nglobals()[MODE]()\n", "\n"))
DRAW = 0x801E2220
start_debug_match(presses=0) if False else None
boot(speed=2); options()
for _ in range(4):
    tap('Down', .15)
tap('Cross', .8); drv.options_row(0); tap('Cross', 1); wait(STATE, 13); time.sleep(1.5)
pick_roster(side=0, presses=0)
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
call('breakpoint', action='add', type='execute', address=hex(DRAW))
tap('Cross', .3)
for _ in range(200):
    st = call('get_status')
    if st.get('state') == 'paused':
        break
    time.sleep(.2)
regs = call('read_registers')
print('paused at draw', st.get('state'), regs['pc'], 'a0', regs['a0'], 'stage object', hex(read(0x8008A2C8)))
if TARGET != 'none':
    a = int(TARGET, 16)
    call('write_memory', address=hex(a), data='0800e0030000000000')[:0] if False else None
    call('write_memory', address=hex(a), data='0800e00300000000')
call('breakpoint', action='clear'); call('continue')
f0 = call('get_status')['internal_frame_number']; time.sleep(8)
f1 = call('get_status')['internal_frame_number']
print('stub', TARGET, 'frames advanced', f1 - f0, 'beat', read(0x8005F7C0, 2))
shot(f'probe_{TARGET}', SHOTS)
