"""Force her clip 46 (BAG1 44, hand code 1500: Columbo jumps off) once in a debug match: break on Actor_RequestClip
(80027B10) for her actor, set a1 = 46, then sample the companion and take screenshots. Read-only on the card."""
import sys, time, struct
sys.argv = [sys.argv[0], 'noop']
import shorty_rt as T
LOGICAL = 42                     # 80052B84[42] = physical clip 46 (BAG1 44)
from shorty_rt import *            # noqa
T.start_debug_match(cpu=100)
write(0x8005E6A4, bytes(2))
end = time.monotonic() + 60
while time.monotonic() < end and not wait_beat(12, 5):
    pass
a = read(0x80060E30, 4); c = read(0x80060E34, 4)
print('her actor', hex(a), 'companion', hex(c), flush=True)
def comp_state():
    return dict(word=hex(read(c + 4, 4)), b0=rt(c, 8).hex(), x=read(c + 0x14B8, 4, True), y=read(c + 0x14BC, 4, True),
                z=read(c + 0x14C0, 4, True), clip=struct.unpack('<H', rt(c + 0x154C, 2))[0])
print('before', comp_state(), flush=True)
T.save('force_00_before')
call('breakpoint', action='clear')
call('breakpoint', action='add', type='execute', address='0x80027B10')
done = False; t = time.monotonic()
while time.monotonic() - t < 60 and not done:
    st = call('get_status')
    if st['state'] not in ('paused',):
        if len(globals().get('hits', [])) == 0 and time.monotonic() - t > 3 and not globals().get('said'):
            globals()['said'] = 1; print('status', st, flush=True)
        time.sleep(.05); continue
    r = call('read_registers')
    hits = globals().setdefault('hits', [])
    if len(hits) < 6:
        hits.append((r.get('pc'), r['a0'], rt(int(r['a0'], 16), 4).hex(), r['a1'], r['a2'])); print('hit', hits[-1], flush=True)
    if struct.unpack('<I', rt(int(r['a0'], 16), 4))[0] == a and int(r['a1'], 16) != 0 and 2 <= int(r['a2'], 16) < 0x2B:
        print('request mode', r['a1'], 'logical', r['a2'], '->', LOGICAL, flush=True)
        call('write_register', name='a2', value=LOGICAL)
        done = True
        call('breakpoint', action='clear')
    call('continue')
call('breakpoint', action='clear')
call('pause') if call('get_status')['state'] != 'paused' else None
for k in range(1, 97):
    call('frame_step'); call('wait_for_pause')
    if k % 4 == 0 or k < 4:
        print(k, 'her clip', struct.unpack('<H', rt(a + 0x154C, 2))[0], comp_state(), flush=True)
        T.save(f'step_{k:02d}')
call('continue')
