import json
exec(open('notes/options_cpu_level/harness.py').read())
name = sys.argv[1]; p1 = None if sys.argv[2] == 'off' else int(sys.argv[2]); p2 = None if sys.argv[3] == 'off' else int(sys.argv[3])
char = int(sys.argv[4]) if len(sys.argv) > 4 else 20
want_track = int(os.environ.get('TRACK', '-1'))
FLAG = 0x8008a348 + 0x14a0
def start():
    boot(); levels = set_levels(p1, p2)
    tap('Cross', 1); wait(0x8005e7b4, 13); time.sleep(1.5)
    assert read(0x8005e6a4, 2) == 1, ('not ONE PLAYER', read(0x8005e6a4, 2))
    print('route', read(0x8005fb50, 1), flush=True)
    choose(char); tap('Cross', .6); tap('Cross', .6); tap('Cross', .6)
    end = time.monotonic() + 120
    while time.monotonic() < end:
        s = sample()
        if s['state'] in (15, 19, 23) and s['phase'] == 1 and s['track'] >= 0: return levels, s
        time.sleep(.3)
    raise RuntimeError('no match')
for attempt in range(30):
    levels, s = start(); print('match', s['track'], s, flush=True)
    if want_track < 0 or s['track'] == want_track: break
call('breakpoint', action='add', type='write', address=hex(FLAG))
call('set_speed', speed=3)
forced = False; events = []; samples = []; shots = set(); end = time.monotonic() + 900; last = None
while time.monotonic() < end:
    s = sample(); s['flag'] = read(0x8008a348, 2); s['fever'] = read(0x8005fbb0, 1); samples.append(s)
    st = call('wait_for_pause')
    if st.get('status') == 'paused':
        regs = call('read_registers', group='gpr')
        ev = dict(pc=st.get('pc'), ra=regs.get('ra'), s0=regs.get('s0'), s3=regs.get('s3'), flag=s['flag'], step=s['step'], sub=s['sub'], clock=s['clock'], track=s['track'])
        events.append(ev); print('write', ev, flush=True); call('continue')
    if os.environ.get('FORCE') and s['step'] == 4 and s['winner'] == 0:
        call('write_memory', address=hex(0x8005fbe8 + 0x14a0), data=(31150).to_bytes(4,'little').hex()+(20270).to_bytes(4,'little').hex(), format='hex')
        print('FORCED scores 31150/20270', s['sub'], flush=True) if not forced else None; forced = True
    key = (s['step'], s['sub'])
    if s['step'] >= 4 and key not in shots: shots.add(key); shot(f'{name}_step{s["step"]}_{s["sub"]}'); print('step', key, {k: s[k] for k in ('track','clock','flag','fever','winner','scores')}, flush=True)
    if s['step'] == 5 and s['track'] >= 0 and s['clock'] > 12000: print('STUCK', s, flush=True); break
    if last is not None and last['step'] >= 4 and s['step'] < 4: print('NEXT MATCH', s, flush=True); break
    if s['state'] not in (15, 19, 23): print('LEFT', s, flush=True); break
    last = s; time.sleep(.25)
call('breakpoint', action='clear'); call('set_speed', speed=1)
shot(name + '_final')
(HERE/(name + '.json')).write_text(json.dumps(dict(levels=levels, char=char, events=events, samples=samples[::4] + samples[-20:]), indent=1))
print('final', samples[-1], flush=True)
