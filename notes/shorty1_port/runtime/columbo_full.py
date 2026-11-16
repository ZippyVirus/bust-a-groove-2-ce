"""Columbo released early, then the whole match (2026-11-10: with the release on, an aliased clip request on him froze
the game at 8002AB14 until his node map applied the clip aliases). Debug match, P1 Shorty (1G) 03 CPU 100 v CPU Comet on
stage 21, demo control. At beat 12 her next clip request is turned into logical 42 (physical 46, hand code 1500) as
force46.py does; then about 10 samples a second to the end of the match and through Fever: both actors' clips, his
active byte, the frame counter. Read-only on the card."""
import sys, time, struct, json
sys.argv = [sys.argv[0], 'noop']
import shorty_rt as T
from shorty_rt import *            # noqa
ALIASED = {1, 4, 8, 12, 16, 50, 60, 61, 62, 66, 70, 71, 73, 97}
T.start_debug_match(cpu=100)
write(0x8005E6A4, bytes(2))
end = time.monotonic() + 90
while time.monotonic() < end and not wait_beat(12, 5):
    pass
write(0x8005FBE8, struct.pack('<i', 30000))           # a win with Fever
a = read(0x80060E30, 4); c = read(0x80060E34, 4)
call('breakpoint', action='clear')
call('breakpoint', action='add', type='execute', address='0x80027B10')
done = False; t = time.monotonic()
while time.monotonic() - t < 60 and not done:
    if call('get_status')['state'] != 'paused':
        time.sleep(.05); continue
    r = call('read_registers')
    if struct.unpack('<I', rt(int(r['a0'], 16), 4))[0] == a and int(r['a1'], 16) != 0 and 2 <= int(r['a2'], 16) < 0x2B:
        call('write_register', name='a2', value=42)
        done = True
        call('breakpoint', action='clear')
    call('continue')
call('breakpoint', action='clear'); call('continue')
T.check('release forced (clip 46 requested)', done)
log = []; t0 = time.time(); his = set(); hers = set(); frozen = False; last_frame = None; still = 0
while time.time() - t0 < 200:
    st = read(STATE)
    frame = call('get_status')['internal_frame_number']
    still = still + 1 if frame == last_frame else 0
    last_frame = frame
    if still > 25:
        frozen = True; break
    hc = struct.unpack('<H', rt(a + 0x154C, 2))[0]; cc = struct.unpack('<H', rt(c + 0x154C, 2))[0]
    active = rt(c, 1)[0]
    if st in (15, 19):
        hers.add(hc)
        if active:
            his.add(cc)
    log.append((round(time.time() - t0, 1), st, hc, cc, active, read(0x8005F7C0, 2), read(0x8005FBB0, 1)))
    if len(log) % 100 == 1:
        print(log[-1], flush=True); T.save(f'columbo_full_{len(log) // 100:02d}')
    if st not in (15, 19, 33) and len(log) > 300:
        break
    time.sleep(.08)
cop0 = call('get_cop0_state') if frozen else {}
T.RESULTS['log'] = log
T.check('Columbo was active during the match', any(r[4] for r in log), rows=sum(1 for r in log if r[4]))
T.check('the game never stopped making frames', not frozen, epc=cop0.get('EPC'), cause=cop0.get('cause', {}).get('Excode_name'))
T.check('he was given aliased clips (the slots that used to be empty in his table)', bool(his & ALIASED),
        his_aliased=sorted(his & ALIASED), her_aliased=sorted(hers & ALIASED), his_clips=len(his))
T.check('the match ended and Fever ran with him active', any(r[6] for r in log) and log[-1][1] not in (15, 19),
        last=log[-1], fever_rows=sum(1 for r in log if r[6] and r[4]))
T.RESULTS['mode'] = T.MODE = 'columbo_full'
T.finish()
