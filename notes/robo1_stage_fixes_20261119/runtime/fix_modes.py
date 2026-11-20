"""NEW (2026-11-19) runtime modes for the Robo-Z (1G) stage fixes (notes/robo1_stage_fixes_20261119/HANDOFF.md).

    python robo_rt.py gcampretry [rival] [p1]     ONE PLAYER, first rival written at select, Pause > RETRY
    python robo_rt.py gdebugretry <p1> <p2cpu>    Debug Stage Select on stage 25, Pause > RETRY
    python robo_rt.py gland [rival] [p1]          ONE PLAYER on stage 25: SPU voices / shake around the giant's rise
    python robo_rt.py gsmall                      Debug Stage Select Heat v CPU on stage 25 (two tiny dancers): camera
"""
import sys
import time


def install(g):
    read, check, save, finish, tap = g['read'], g['check'], g['save'], g['finish'], g['tap']
    RESULTS = g['RESULTS']

    def retry_from_pause(label):
        tap('Start', 1.2); save(f'{label}_pause'); tap('Up', .4); tap('Cross', 2)

    def camp_start(rival, p1):
        g['boot'](speed=2); g['one_player'](); time.sleep(1)
        PICK = g['giant_PICK']
        obj, presses = PICK[p1]
        g['choose'](obj, side=0)
        for _ in range(presses):
            tap('R1', .5, 0)
        node = read(0x8005FC7C, 1); route = read(0x8005FB50, 1, signed=True)
        g['write'](0x800526AC + (route if route >= 0 else 0) * 17 + node, bytes([38 if rival == 'robo1' else 11]))
        tap('Cross', .8); tap('Cross', 1.5)
        time.sleep(2); g['wait_state_not'](13)
        time.sleep(2)

    def gcampretry():
        rival = sys.argv[2] if len(sys.argv) > 2 else 'robo1'
        p1 = sys.argv[3] if len(sys.argv) > 3 else 'heat'
        camp_start(rival, p1)
        g['roster_alive'](f'campaign {p1} v CPU {rival}', beats=8)
        st = g['snapshot']()
        stage = 25 if st['track'] == 198 else 11
        giants = g['giants_for'](stage, p1, rival)
        g['expect'](f'campaign {p1} v CPU {rival} on stage {stage}', stage, giants)
        save('before_retry')
        for n in range(2):
            retry_from_pause(f'r{n}')
            for k in range(12):
                RESULTS.setdefault('after_retry', []).append(dict(n=n, k=k, **g['snapshot']()))
                time.sleep(.25)
            g['roster_alive'](f'after Retry {n + 1}', beats=8)
            g['expect'](f'after Retry {n + 1}: the same giants', stage, giants)
            save(f'retried{n}')
        finish()

    def gdebugretry():
        p1 = sys.argv[2] if len(sys.argv) > 2 else 'heat'
        p2 = sys.argv[3] if len(sys.argv) > 3 else 'comet'
        obj, presses = g['giant_PICK'][p1]
        g['start_debug_match'](cpu=80, presses=presses, stage=25, obj=obj)
        g['roster_alive'](f'debug {p1} v CPU on 25', beats=8)
        st = g['snapshot']()
        RESULTS['before'] = st
        save('before_retry')
        retry_from_pause('r0')
        g['roster_alive']('after Retry', beats=8)
        RESULTS['after'] = g['snapshot']()
        save('retried')
        check('debug retry ran', True, players=[RESULTS['before']['players'], RESULTS['after']['players']])
        finish()

    def gwho():
        """Campaign v CPU Robo-Z (1G): write watchpoint on g_PlayerCharacter[1] (8005FB94) and the actor id bytes
        across Pause > RETRY; each hit logs pc, ra and the stored value."""
        import json
        call, rt = g['call'], g['rt']
        camp_start('robo1', 'heat')
        g['roster_alive']('campaign heat v CPU robo1', beats=8)
        call('breakpoint', action='add', type='write', address='0x8005FB94')
        tap('Start', 1.2); tap('Up', .4); tap('Cross', .1)
        hits = []
        end = time.monotonic() + 25
        while time.monotonic() < end and len(hits) < 30:
            if call('get_status').get('state') == 'paused':
                r = call('read_registers')
                pc = int(r['pc'], 16)
                h = dict(pc=r['pc'], ra=r['ra'], v0=r['v0'], v1=r['v1'], a0=r['a0'], s0=r.get('s0'), s1=r.get('s1'),
                         insn=rt(pc, 4).hex(), now=read(0x8005FB94, 4), dis=call('disassemble', address=hex(pc - 0x20), count=16))
                hits.append(h); print(json.dumps({k: v for k, v in h.items() if k != 'dis'}), flush=True)
                call('continue')
            time.sleep(.05)
        call('breakpoint', action='clear')
        if call('get_status').get('state') == 'paused':
            call('continue')
        RESULTS['hits'] = hits
        check('who ran', True, n=len(hits))
        finish()

    def gland():
        """VS on stage argv[2] (p1 argv[3], p2 argv[4]): from the scene start, every ~30 ms the camera-shake counter
        (8005E4C8), both dancers' current Y, the XA clock and the sound ids in the 14 voice slots (raw 8006EEE8, both
        candidate addresses logged), until 30 s."""
        import struct
        stage, p1, p2 = int(sys.argv[2]), sys.argv[3], sys.argv[4]
        call, raw = g['call'], g['raw']
        g['boot'](speed=2); g['two_player'](); time.sleep(1)
        PICK = g['giant_PICK']
        for side, who in ((0, p1), (1, p2)):
            obj, presses = PICK[who]
            g['choose'](obj, side=side)
            for _ in range(presses):
                tap('R1', .5, side)
        tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
        for _ in range(20):
            if read(g['SELECT']) == 3:
                break
            time.sleep(.3)
        for _ in range(30):
            if read(0x80096F59, 1) == stage:
                break
            tap('Right', .35)
        tap('Cross', .3)
        call('set_speed', speed=1)
        while not read(0x80060E30, 4) or not read(0x80060E38, 4):
            time.sleep(.05)
        rows, t0, shots = [], time.monotonic(), 0
        while time.monotonic() - t0 < 30:
            a0, a2 = read(0x80060E30, 4), read(0x80060E38, 4)
            ys = [struct.unpack('<i', raw(a + 0x14BC, 4))[0] if a else None for a in (a0, a2)]
            v = raw(0x8006EEE8, 112)
            ids = sorted({struct.unpack_from('<H', v, 8 * k + 6)[0] for k in range(14)} - {0, 0xFFFF})
            rows.append(dict(t=round(time.monotonic() - t0, 3), xa=read(0x8008A354, 4, signed=True),
                             shake=read(0x8005E4C8, 4, signed=True), y=ys, ids=ids, v=v.hex()))
            if rows[-1]['shake'] and shots < 4:
                save(f'shake{shots}'); shots += 1
            time.sleep(.03)
        RESULTS['rows'] = rows
        sh = [r for r in rows if r['shake']]
        check('landing probe ran', True, shake_rows=len(sh), first_shake=sh[0]['t'] if sh else None)
        prev = set()
        for r in rows:
            new = set(r['ids']) - prev
            if new:
                print('t', r['t'], 'xa', r['xa'], 'new ids', [hex(x) for x in sorted(new)], 'shake', r['shake'], 'y', r['y'], flush=True)
            prev = set(r['ids'])
        finish()

    def gskip():
        """User report 2026-11-19 (relayed): 1P campaign, STAGE SKIP from Robo-Z (1G)'s stage (node 15, route D) into the
        final Pander match (node 16): the song plays, black screen, no pause menu. Route D written at select, node 15,
        rival 38 (argv[2] = robo1 | gold | heat to vary the skipped match); g_StageSkipEnabled forced in the match;
        L2 + Start; then state samples and screenshots through the Pander load."""
        rival = sys.argv[2] if len(sys.argv) > 2 else 'robo1'
        call, raw, write = g['call'], g['raw'], g['write']
        rid = {'robo1': 38, 'gold': 11, 'heat': 0}[rival]
        g['boot'](speed=2); g['one_player'](); time.sleep(1)
        g['choose'](0, side=0)                                     # Heat
        write(0x8005FB50, bytes([3]))                              # route D
        write(0x8005FC7C, bytes([15]))                             # node 15 (Robo-Z), Pander next
        write(0x800526AC + 3 * 17 + 15, bytes([rid]))
        tap('Cross', .8); tap('Cross', 1.5)
        time.sleep(2); g['wait_state_not'](13)
        g['roster_alive'](f'campaign heat v CPU {rival} at node 15', beats=6)
        st = g['snapshot'](); RESULTS['before'] = st
        save('node15')
        write(0x801CC4D4, bytes([1]))                              # g_StageSkipEnabled (rt address: game flow BSS)
        call('press_button', button='L2', slot=0, duration_frames=40)
        time.sleep(.2); tap('Start', .3)
        call('release_button', button='L2', slot=0)
        rows = []
        for k in range(45):
            time.sleep(1)
            r = dict(k=k, state=read(0x8005E7B4), phase=read(0x8005E7B8), step=read(0x8005E7BC), node=read(0x8005FC7C, 1),
                     players=[read(0x8005FB90 + 4 * s, 4) for s in (0, 1)], packed=list(raw(0x8008A318, 2)),
                     track=read(0x80052684, 1), xa=read(0x8008A354, 4, signed=True), stage_ptr=hex(read(0x8008A2C8, 4)),
                     pc=call('read_registers').get('pc'), started=read(0x8005FC06, 1))
            rows.append(r); print(r, flush=True)
            if k % 5 == 4:
                save(f'after{k:02d}')
        RESULTS['rows'] = rows
        check('skip ran to node 16', rows[-1]['node'] == 16, last=rows[-1])
        tap('Start', 1.5); save('pause_try')
        RESULTS['pause'] = dict(paused=read(0x8005FC07, 1))
        check('pause menu opens on the Pander match', read(0x8005FC07, 1) != 0, paused=read(0x8005FC07, 1))
        finish()

    def gshake():
        """VS Heat v Robo-Z (1G) on stage 25: pause while the giant descends, then 40 single frames: XA clock, giant Y,
        g_CameraShake, the rendered eye/target (8005E538 / 8005E4A8) and the BAG1 director's target, screenshots."""
        import struct
        call, raw = g['call'], g['raw']
        g['boot'](speed=2); g['two_player'](); time.sleep(1)
        PICK = g['giant_PICK']
        for side, who in ((0, 'heat'), (1, 'robo1')):
            obj, presses = PICK[who]
            g['choose'](obj, side=side)
            for _ in range(presses):
                tap('R1', .5, side)
        tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
        for _ in range(20):
            if read(g['SELECT']) == 3:
                break
            time.sleep(.3)
        for _ in range(30):
            if read(0x80096F59, 1) == 25:
                break
            tap('Right', .35)
        tap('Cross', .3)
        call('set_speed', speed=1)
        while not read(0x80060E38, 4):
            time.sleep(.05)
        a2 = read(0x80060E38, 4)
        y = lambda: struct.unpack('<i', g['rt'](a2 + 0x14BC, 4))[0]
        while not (0 < y() < 900):
            time.sleep(.01)
        call('pause')
        rows = []
        for i in range(40):
            call('frame_step'); call('wait_for_pause')
            eye = list(struct.unpack('<3i', raw(0x8005E538, 12))); tgt = list(struct.unpack('<3i', raw(0x8005E4A8, 12)))
            rows.append(dict(f=i, xa=read(0x8008A354, 4, signed=True), y=y(), shake=read(0x8005E4C8, 4, signed=True),
                             eye=eye, target=tgt))
            print(rows[-1], flush=True)
            if i % 4 == 0:
                save(f'f{i:02d}')
        call('continue')
        RESULTS['rows'] = rows
        sh = [r for r in rows if r['shake'] > 0]
        check('shake counted down after the landing', bool(sh) and rows[0]['y'] > 0, n=len(sh))
        finish()

    g.update(gshake=gshake, gskip=gskip, gland=gland, gwho=gwho, gcampretry=gcampretry, gdebugretry=gdebugretry, retry_from_pause=retry_from_pause, camp_start=camp_start)
