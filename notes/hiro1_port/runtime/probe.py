"""Stage 22 freeze probe (2026-11-13): start native Hiro v CPU on stage 22, wait, pause and dump the CPU state.
    python probe.py [hold seconds]"""
import sys, time, json
sys.argv = [sys.argv[0], 'none'] + sys.argv[1:]
exec(open('hiro_rt.py', encoding='utf-8').read().replace("\n\nglobals()[MODE]()\n", "\n"))
start_debug_match(presses=0)
f0 = call('get_status')['internal_frame_number']; time.sleep(float(sys.argv[2]) if len(sys.argv) > 2 else 10)
f1 = call('get_status')['internal_frame_number']
print('frames', f0, f1, 'state', read(STATE), 'beat', read(0x8005F7C0, 2))
call('pause')
r = call('read_registers'); print({k: r[k] for k in ('pc', 'ra', 'sp', 'a0', 'a1', 'v0', 'v1') if k in r})
print(json.dumps(call('disassemble', address=r['pc'], count=12))[:1500])
