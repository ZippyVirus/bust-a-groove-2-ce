"""Hiro (1G) stage 22 freeze probe (2026-11-13), Kelly's stub_probe recipe: native Hiro v CPU on stage 22; when the
stage DRAW wrapper (801DB6B8) is first entered, stub the given stage routines (jr ra; nop; v0 kept) and watch frames.
    python stub_probe.py <hex address[,hex..] | none> [seconds]"""
import sys, time
ARGS = sys.argv[1:]
sys.argv = [sys.argv[0], 'none']
exec(open('hiro_rt.py', encoding='utf-8').read().replace("\n\nglobals()[MODE]()\n", "\n"))
WRAP = 0x801DB6B8
src = open('hiro_rt.py', encoding='utf-8').read()
body = src[src.index('def start_debug_match'):src.index('def rosterfull')]
body = body.replace("    tap('Cross', .3)\n    wait_state_not(13)\n",
                    "    call('breakpoint', action='clear')\n    call('breakpoint', action='add', type='execute', address=hex(WRAP))\n"
                    "    tap('Cross', .3)\n")
exec(body)
start_debug_match(presses=0)
for _ in range(300):
    if call('get_status').get('state') == 'paused':
        break
    time.sleep(.2)
print('paused at draw wrapper', call('read_registers')['pc'])
targets = [] if ARGS[0] == 'none' else [int(x, 16) for x in ARGS[0].split(',')]
for a in targets:
    call('write_memory', address=hex(a), data='0800e00300000000')
if 'spill' in ARGS:                       # RAM-only preview of hiro1_stage.SPILLED_LO: 0x6D48(t8) -> 0x2E10(t8)
    for a in (0x801E2B18, 0x801E2C78, 0x801E2CF4, 0x801E2D08, 0x801E2F18, 0x801E2F28):
        call('write_memory', address=hex(a), data='102e')
call('breakpoint', action='clear'); call('continue')
f0 = call('get_status')['internal_frame_number']; time.sleep(float(ARGS[1]) if len(ARGS) > 1 and ARGS[1] != 'spill' else 12)
st = call('get_status'); r = call('read_registers')
print('stub', ARGS[0], 'frames advanced', st['internal_frame_number'] - f0, 'beat', read(0x8005F7C0, 2), 'pc', r['pc'])
shot('probe_' + ARGS[0].replace(',', '_'), SHOTS)
