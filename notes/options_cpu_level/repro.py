import json
exec(open('notes/options_cpu_level/harness.py').read())
name = sys.argv[1]; p1 = None if sys.argv[2] == 'off' else int(sys.argv[2]); p2 = None if sys.argv[3] == 'off' else int(sys.argv[3])
char = int(sys.argv[4]) if len(sys.argv) > 4 else 20
want_route = int(os.environ.get('ROUTE', '-1'))
for attempt in range(12):
    boot()
    levels = set_levels(p1, p2)
    tap('Cross', 1); wait(0x8005e7b4, 13); time.sleep(1.5)
    assert read(0x8005e6a4, 2) == 1, ('not ONE PLAYER', read(0x8005e6a4, 2))
    route = read(0x8005fb50, 1); print('route', route, flush=True)
    if want_route < 0 or route == want_route: break
choose(char); tap('Cross', .6); tap('Cross', .6); tap('Cross', .6)
FLAG = 0x8008a348 + 0x14a0
events = []; samples = []
end = time.monotonic() + 600; armed = False; shots = set()
call('set_speed', speed=3)
while time.monotonic() < end:
    s = sample(); s['flag'] = int.from_bytes(bytes.fromhex(call('read_memory', address=hex(0x8008a348), size=2)['data']), 'little')
    s['fever'] = read(0x8005fbb0, 1); samples.append(s)
    if not armed and s['state'] in (15, 19, 23) and s['phase'] == 1:
        call('breakpoint', action='add', type='write', address=hex(FLAG)); armed = True
        print('armed', s, flush=True)
    st = call('wait_for_pause')
    if st.get('status') == 'paused':
        regs = call('read_registers', group='gpr')
        ev = dict(pc=st.get('pc'), ra=regs.get('ra'), a0=regs.get('a0'), a1=regs.get('a1'), s3=regs.get('s3'),
                  flag=s['flag'], step=s['step'], clock=s['clock'], track=s['track'])
        events.append(ev); print('write', ev, flush=True)
        call('continue')
    key = (s['step'], s['sub'])
    if s['step'] in (4, 5, 6, 7) and key not in shots:
        shots.add(key); shot(f'{name}_step{s["step"]}_{s["sub"]}')
    if s['state'] not in (15, 19, 23) and armed: print('left match', s, flush=True); break
    if s['step'] == 5 and s['track'] >= 0 and s['clock'] > 12000: print('stuck step 5', s, flush=True); break
    if s['step'] == 9 or (s['state'] == 15 and s['phase'] != 1 and armed): print('match done', s, flush=True)
    if os.environ.get('ONE') and armed and s['step'] == 0 and len(samples) > 50 and samples[-2]['step'] != 0: print('next match', s, flush=True); break
    time.sleep(.25)
call('breakpoint', action='clear'); call('set_speed', speed=1)
shot(name + '_final')
(HERE/(name + '.json')).write_text(json.dumps(dict(levels=levels, char=char, events=events, samples=samples[::4] + samples[-20:]), indent=1))
print('final', samples[-1], flush=True)
