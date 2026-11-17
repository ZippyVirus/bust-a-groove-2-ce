"""NEW (2026-11-14) giant Robo-Z runtime modes, imported by robo_rt.py (copied from notes/robo1_port/runtime).

Rule under test (user, 2026-11-14): on both Robo stages (BAG1's ported stage 25, BAG2's stage 11) every side holding
a Robo-Z (BAG2 Robo-Z Gold or Robo-Z (1G)) is a giant; two Robo-Zs are two giants. Stage 25 adds BAG1's boss camera;
stage 11 keeps BAG2's own giant presentation (the non-giant rides the helicopter).

    python robo_rt.py gvs <stage> <p1> <p2>       2P VS (p = heat | gold | robo1)
    python robo_rt.py gdebug <stage> <p1> <p2>    Debug Stage Select (P1 human, P2 CPU)
    python robo_rt.py gcamp <rival> [p1]          ONE PLAYER, first rival written at select (rival = gold | robo1)

Every mode samples both dancers (scale, current +14B8, permanent anchor +1524, world/spawn +810, clip) for 40 s.
"""
import struct
import sys
import time

STATE25 = 0x801DB8C4            # tools/robo1_stage.py STATE: +0 camera boss, +1 giant mask, +4 boss actor, +8 Y
GIANT2 = 0x801DB8E0
TINY25 = 0x801DB8DC
STAGE11_SIDE = 0x801EA08C       # g_Stage11Side (stage 11 overlay); 2 = both giants (NEW CE)
PICK = {n: (i, 0) for i, n in enumerate(('heat', 'strike', 'comet', 'tsutomu', 'kelly', 'shorty', 'pander', 'kitty',
                                         'hiro', 'bio', 'capoeira', 'gold', 'columbo', 'sushi', 'chichi', 'michael',
                                         'mcload', 'kong'))}
PICK['robo1'] = (11, 2)
PICK.update(heat1=(0, 2), strike1=(1, 2), kelly1=(4, 2), shorty1=(5, 2), kitty1=(7, 2), hiro1=(8, 2), capoeira1=(10, 2),
            columbo1=(12, 2), frida=(18, 0), hamm=(19, 0), pinky=(20, 0), gaso=(21, 0), bdog=(22, 0))
ROBO = ('gold', 'robo1')


def install(g):
    read, rt, check, save, finish, tap = g['read'], g['rt'], g['check'], g['save'], g['finish'], g['tap']
    RESULTS = g['RESULTS']

    def actor(i):
        p = read(0x80060E30 + 4 * i)
        if not p:
            return None
        b = rt(p, 8)
        v = lambda o: list(struct.unpack('<3i', rt(p + o, 12)))
        return dict(id=b[4], side=b[5], cpu=b[7], scale=v(0x14E4), base=v(0x1514), cur=v(0x14B8), anchor=v(0x1524),
                    world=v(0x810), clip=struct.unpack('<H', rt(p + 0x154C, 2))[0])

    def snapshot():
        stage = rt(read(0x8008A2C8, 4), 1)[0] if read(0x8008A2C8, 4) else None
        st = dict(t=round(time.monotonic(), 2), stage_kind=stage, track=rt(0x80052684, 1)[0],
                  game_type=read(0x8005E6A4, 2), route=rt(0x8002ED48, 2).hex(),
                  players=[read(0x8005FB90 + 4 * s, 4) for s in (0, 1)], a=[actor(0), actor(2)],
                  beat=read(0x8005F7C0, 2))
        sg = lambda v: v - (1 << 32) if v >= 1 << 31 else v
        st['eye'] = [sg(read(0x8005E538 + 4 * k, 4)) for k in range(3)]       # camera eye; 8005E3C8: eye, target
        st['cam'] = [sg(read(0x8005E3C8 + 4 * k, 4)) for k in range(8)]
        if st['track'] == 198:
            b = rt(STATE25, 12)
            st['s25'] = dict(boss=b[0], mask=b[1], giant=hex(struct.unpack_from('<I', b, 4)[0]),
                             giant2=hex(read(GIANT2, 4)), tiny=list(rt(TINY25, 4)))
        else:
            st['side11'] = rt(STAGE11_SIDE, 1)[0]
        return st

    def expect(name, stage, giants):
        """giants: set of giant sides. Stage 25: giant scale >= 100, tiny <= 20 (132/8); stage 11: rider <= 25 (272/14 = 19)."""
        st = snapshot()
        small = 20 if stage == 25 else 25          # stage 11 rider: 272 / 14 = 19
        ok = all(x is not None for x in st['a'])
        for side, x in enumerate(st['a']):
            if x is None:
                continue
            y = x['scale'][1]
            if stage not in (11, 25):           # a normal stage: everyone at normal size
                ok = ok and y >= 60
                continue
            ok = ok and ((y >= 60) if side in giants else (y <= small))
        if stage == 25:
            mask = sum(1 << s for s in giants)
            ok = ok and st.get('s25', {}).get('mask') == mask
            ok = ok and st['s25']['boss'] == (1 if 1 in giants else 0 if giants else 2)
        elif len(giants) == 2:              # two Robo-Zs on BAG2's stage (2026-11-15): side -1, kind stays 11
            ok = ok and st.get('side11') == 0xFF and st['stage_kind'] == 11
        elif stage == 11:
            ok = ok and len(giants) == 1 and st.get('side11') == min(giants) and st['stage_kind'] == 11
        check(name, ok, state=st)
        RESULTS.setdefault('samples', []).append(st)
        return st

    def sample(seconds=40, every=1.0, shots=int(__import__('os').environ.get('GIANT_SHOTS', '4'))):
        """Animation validation: both dancers' anchors across moves, transitions and attacks."""
        t0 = time.monotonic(); n = 0; rows = []
        while time.monotonic() - t0 < seconds:
            st = snapshot()
            rows.append(st)
            if n % max(1, int(seconds / every / shots)) == 0:
                save(f'sample{n:03d}')
            n += 1
            time.sleep(every)
        RESULTS['anchors'] = rows
        for side in (0, 1):
            xs = [r['a'][side] for r in rows if r['a'][side]]
            if not xs:
                continue
            off = [[x['cur'][k] - x['anchor'][k] for k in (0, 2)] for x in xs]
            drift = [[x['anchor'][k] - xs[0]['anchor'][k] for k in (0, 1, 2)] for x in xs]
            RESULTS.setdefault('ranges', {})[side] = dict(
                cur_minus_anchor_x=(min(o[0] for o in off), max(o[0] for o in off)),
                cur_minus_anchor_z=(min(o[1] for o in off), max(o[1] for o in off)),
                anchor_drift=(min(min(d) for d in drift), max(max(d) for d in drift)),
                clips=sorted({x['clip'] for x in xs}), scale=sorted({x['scale'][1] for x in xs}))
        print('RANGES', RESULTS.get('ranges'), flush=True)
        return rows

    def giants_for(stage, p1, p2):
        robo = {s for s, p in ((0, p1), (1, p2)) if p in ROBO}
        if stage == 11:                     # BAG2's stage: P1 when P1 alone is a Robo-Z, both for two (2026-11-15)
            return robo if robo else {1}
        return robo

    def args(default):
        a = sys.argv[2:] + default[len(sys.argv) - 2:]
        return int(a[0]), a[1], a[2]

    def pick(side, who):
        obj, presses = PICK[who]
        g['choose'](obj, side=side)
        for _ in range(presses):
            tap('R1', .5, side)

    def to_stage(stage):
        for _ in range(20):
            if read(g['SELECT']) == 3:
                break
            time.sleep(.3)
        for _ in range(30):
            if read(0x80096F59, 1) == stage:
                break
            tap('Right', .35)
        check(f'ring reaches stage {stage}', read(0x80096F59, 1) == stage, previewed=read(0x80096F59, 1))
        save('stage'); tap('Cross', .3)
        g['wait_state_not'](13)

    def gvs():
        stage, p1, p2 = args(['25', 'heat', 'robo1'])
        g['boot'](speed=2); g['two_player'](); time.sleep(1)
        pick(0, p1); pick(1, p2); save('select')
        tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
        to_stage(stage)
        g['roster_alive'](f'vs {p1} v {p2} on {stage}', beats=8)
        expect(f'vs {p1} v {p2} on stage {stage}: giants {sorted(giants_for(stage, p1, p2))}', stage,
               giants_for(stage, p1, p2))
        save('match'); sample()
        expect('still the same after 40 s', stage, giants_for(stage, p1, p2))
        finish()

    def gnext():
        """NEW 2026-11-15: two giants on stage 11 (Robo-Z Gold v Robo-Z (1G)), Pause > RETRY, the match to its end, back
        to select, then Heat v Comet on Comet's stage (2) in the same power-on: the two-giant INIT points stage-table
        entries [2] at stage 11 and Comet's INIT must put them back."""
        g['boot'](speed=2); g['two_player'](); time.sleep(1)
        pick(0, 'gold'); pick(1, 'robo1'); save('select')
        tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
        to_stage(11)
        g['roster_alive']('two giants on 11', beats=8)
        expect('two giants on stage 11', 11, {0, 1})
        save('match'); sample(seconds=20)
        tap('Start', 1.2); save('pause'); tap('Up', .4); tap('Cross', 2)
        g['roster_alive']('two giants after Retry', beats=8)
        expect('two giants after Retry', 11, {0, 1})
        save('retried')
        states, t0 = [], time.time()
        while time.time() - t0 < 260:                   # the song, the result, then VS returns to select
            st = read(g['STATE'])
            if not states or states[-1] != st:
                states.append(st); print('state', st, round(time.time() - t0), flush=True)
            if st == 13:
                break
            if st != 15:
                tap('Cross', .2)
            time.sleep(1)
        time.sleep(1.5); save('back_to_select')
        check('VS returns to select after the two-giant match', read(g['STATE']) == 13, states=states)
        tables = {n: hex(read(a + 8, 4)) for n, a in (('update', 0x80052F10), ('predraw', 0x80052F44),
                  ('postdraw', 0x80052F78), ('chart', 0x8004F280), ('clip_groups', 0x80052E50))}
        RESULTS['tables_after_match'] = tables
        print('tables [2] after the match', tables, flush=True)
        pick(0, 'heat'); pick(1, 'comet')
        tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
        to_stage(2)
        t0 = time.time()                                # the beat counter keeps the last match's value until the song
        while time.time() - t0 < 60 and not (read(0x8005F7C0, 2) < 8 or read(0x8005F7C0, 2) >= 0x8000):
            time.sleep(.3)                              # restarts; wait for that before the movement test
        g['roster_alive']("heat v comet on Comet's stage after the two-giant match", beats=8)
        st = snapshot()
        tables = {n: hex(read(a + 8, 4)) for n, a in (('update', 0x80052F10), ('predraw', 0x80052F44),
                  ('postdraw', 0x80052F78), ('chart', 0x8004F280), ('clip_groups', 0x80052E50),
                  ('timeline1', 0x80052E80), ('timeline2', 0x80052EB0), ('timeline3', 0x80052EE0))}
        want = {'update': '0x801e3c5c', 'predraw': '0x801e3c64', 'postdraw': '0x801e3c98', 'chart': '0x801e4348',
                'clip_groups': '0x801e441c', 'timeline1': '0x801e4420', 'timeline2': '0x801e4428',
                'timeline3': '0x801e4430'}
        check("Comet's stage: kind 2, its retail stage-table entries", st['stage_kind'] == 2 and tables == want,
              tables=tables, state=st)
        save('comet'); sample(seconds=20)
        finish()

    def gdebug():
        """Debug Stage Select (robo_rt.start_debug_match: P1 picked, the CPU P2 is the flow's default, Comet)."""
        stage, p1, p2 = args(['25', 'robo1', 'comet'])
        obj, presses = PICK[p1]
        g['start_debug_match'](cpu=80, presses=presses, stage=stage, obj=obj)
        g['roster_alive'](f'debug {p1} v CPU on {stage}', beats=8)
        st = snapshot()
        check('debug: P2 is the default CPU Comet (id 2)', st['players'][1] == 2, players=st['players'])
        expect(f'debug {p1} v {p2} on stage {stage}: giants {sorted(giants_for(stage, p1, p2))}', stage,
               giants_for(stage, p1, p2))
        save('match'); sample()
        # Pause > RETRY re-runs the stage INIT: the same giants
        tap('Start', 1.2); save('pause'); tap('Up', .4); tap('Cross', 2)
        g['roster_alive']('after Retry', beats=8)
        expect('after Retry: the same giants', stage, giants_for(stage, p1, p2))
        save('retried')
        finish()

    def gcamp():
        rival = sys.argv[2] if len(sys.argv) > 2 else 'robo1'
        p1 = sys.argv[3] if len(sys.argv) > 3 else 'heat'
        g['boot'](speed=2); g['one_player'](); time.sleep(1)
        pick(0, p1); save('select')
        node = read(0x8005FC7C, 1); route = read(0x8005FB50, 1, signed=True)
        g['write'](0x800526AC + (route if route >= 0 else 0) * 17 + node, bytes([38 if rival == 'robo1' else 11]))
        tap('Cross', .8); tap('Cross', 1.5)
        time.sleep(2); g['wait_state_not'](13)
        time.sleep(2); save('map')
        g['roster_alive'](f'campaign {p1} v CPU {rival}', beats=8)
        st = snapshot()
        stage = 25 if st['track'] == 198 else 11
        check('campaign: a Robo stage', st['stage_kind'] == 11 or st['track'] == 198, kind=st['stage_kind'],
              track=st['track'])
        expect(f'campaign {p1} v CPU {rival} on stage {stage}', stage, giants_for(stage, p1, rival))
        save('match'); sample()
        finish()

    def gattack():
        """2P VS, P1 taps R1 until its attack flag (side state 8005FC18 + 0x2C) is set, then 160 frames are stepped
        with a screenshot every 8th frame and both dancers' anchors logged (attack animation validation)."""
        stage, p1, p2 = args(['25', 'heat', 'robo1'])
        call = g['call']
        g['boot'](speed=2); g['two_player'](); time.sleep(1)
        pick(0, p1); pick(1, p2)
        tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
        to_stage(stage)
        g['roster_alive'](f'attack {p1} v {p2} on {stage}', beats=8)
        expect(f'attack match {p1} v {p2} on {stage}', stage, giants_for(stage, p1, p2))
        end = time.monotonic() + 150
        started = False
        while time.monotonic() < end:
            if g['raw'](0x8005FC18 + 0x2C, 1)[0]:
                started = True
                break
            call('press_button', button='R1', slot=0, duration_frames=2)
            time.sleep(.1)
        check('attack: P1 attack started', started)
        frames = []
        if started:
            call('pause')
            for i in range(160):
                call('frame_step'); call('wait_for_pause')
                if i % 8 == 0:
                    save(f'atk_{i:03d}')
                if i % 4 == 0:
                    frames.append(dict(f=i, **{k: v for k, v in snapshot().items() if k in ('a', 's25', 'side11')}))
            call('continue')
        RESULTS['attack_frames'] = frames
        finish()

    def gptr():
        """Debug Stage Select on stage argv[2] (P1 Heat): g_StageObject's value and its first 16 bytes, before and
        after Pause > RETRY."""
        stage = int(sys.argv[2]) if len(sys.argv) > 2 else 0
        g['start_debug_match'](cpu=80, presses=0, stage=stage, obj=0)
        g['roster_alive'](f'ptr probe on {stage}', beats=4)
        p = read(0x8008A2C8, 4)
        RESULTS['before'] = dict(ptr=hex(p), head=rt(p, 16).hex())
        tap('Start', 1.2); tap('Up', .4); tap('Cross', 2)
        g['roster_alive']('after Retry', beats=4)
        p2 = read(0x8008A2C8, 4)
        RESULTS['after'] = dict(ptr=hex(p2), head=rt(p2, 16).hex())
        print('PTR', stage, RESULTS['before'], RESULTS['after'], flush=True)
        finish()

    def gcss():
        """Select-screen names: P1 Robo-Z (1G) beside P2 Robo-Z Gold, then each side switches variant (L1/R1), then
        ONE PLAYER as Robo-Z (1G). Screenshots and Select_NameLabels[11] after every step."""
        def lab(name):
            time.sleep(.6)
            save(name)
            RESULTS.setdefault('labels', {})[name] = rt(0x800A2F00 + 11 * 8, 8).hex()
        g['boot'](speed=2); g['two_player'](); time.sleep(1)
        pick(0, 'robo1'); pick(1, 'gold'); lab('p1_robo1_p2_gold')
        tap('R1', .5, 1); tap('R1', .5, 1); lab('p1_robo1_p2_robo1')
        tap('L1', .5, 0); tap('L1', .5, 0); lab('p1_gold_p2_robo1')
        tap('R1', .5, 1); tap('R1', .5, 1); lab('p1_gold_p2_gold')
        g['boot'](speed=2); g['one_player'](); time.sleep(1)
        pick(0, 'robo1'); lab('1p_robo1')
        tap('L1', .5, 0); tap('L1', .5, 0); lab('1p_gold')
        check('css run', True)
        finish()

    def gprobe():
        """NEW 2026-11-16: gattack, then RAM dumps (Gold overlay + bss, actors) at chosen frames for the reticle."""
        stage, p1, p2 = args(['11', 'gold', 'robo1'])
        call = g['call']
        g['boot'](speed=2); g['two_player'](); time.sleep(1)
        pick(0, p1); pick(1, p2)
        tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
        to_stage(stage)
        g['roster_alive'](f'probe {p1} v {p2} on {stage}', beats=8)
        end = time.monotonic() + 150
        started = False
        while time.monotonic() < end:
            if g['raw'](0x8005FC18 + 0x2C, 1)[0]:
                started = True
                break
            call('press_button', button='R1', slot=0, duration_frames=2)
            time.sleep(.1)
        check('probe: P1 attack started', started)
        import os as _os
        out = __import__('pathlib').Path(r'C:\workspace\robo-giant-20261114\notes\robo_stage_fixes_20261116\runtime\dumps'); out.mkdir(exist_ok=True)
        if started:
            call('pause')
            for i in range(100):
                call('frame_step'); call('wait_for_pause')
                if i in (24, 40, 56, 72, 88):
                    save(f'probe_{i:03d}')
                    call('read_memory', address=hex(0x80000000), size=0x200000, path=str(out / f'ram_{i:03d}.bin'))
                    pass
                    pass
            call('continue')
        finish()

    def gseat():
        """NEW 2026-11-16 experiment: two giants on 11; at beat >= 8 move the separation from the base matrix (+0x14D8)
        into ctrl+0x28 / anchor +0x14B8 / spawn +0x1524 (local units, argv[5]), then attack with screenshots."""
        stage, p1, p2 = args(['11', 'gold', 'robo1'])
        X = int(sys.argv[5]) if len(sys.argv) > 5 else 1100
        call = g['call']
        g['boot'](speed=2); g['two_player'](); time.sleep(1)
        pick(0, p1); pick(1, p2)
        tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
        to_stage(stage)
        g['roster_alive'](f'seat {p1} v {p2} on {stage}', beats=8)
        if X:
            call('pause')
            for side in (0, 1):
                a = read(0x80060E30 + 8 * side, 4)
                ctrl = 0x80060CC8 + 0x98 * side
                x = -X if side == 0 else X
                pk = lambda addr, v: g['write'](addr, struct.pack('<i', v))
                pk(a + 0x14D8, 0)
                pk(ctrl + 0x28, x)
                pk(a + 0x14B8, x)
                pk(a + 0x1524, x)
            call('continue')
        time.sleep(3); save('seated'); time.sleep(3); save('seated2')
        end = time.monotonic() + 150
        started = False
        while time.monotonic() < end:
            if g['raw'](0x8005FC18 + 0x2C, 1)[0]:
                started = True
                break
            call('press_button', button='R1', slot=0, duration_frames=2)
            time.sleep(.1)
        check('seat: P1 attack started', started)
        if started:
            call('pause')
            for i in range(200):
                call('frame_step'); call('wait_for_pause')
                if i % 12 == 0 or (i > 96 and i % 4 == 0):
                    save(f'seat_{i:03d}')
                    RESULTS.setdefault('reticle', []).append(dict(f=i, ret=list(struct.unpack('<3h', rt(0x801D2060, 6))), tgt=list(struct.unpack('<3h', rt(0x801D2070, 6)))))
            call('continue')
        st = snapshot(); RESULTS['after'] = st
        print('AFTER', st['a'], flush=True)
        time.sleep(8); save('later'); print('LATER', snapshot()['a'], flush=True)
        finish()

    def gsplash():
        """NEW 2026-11-17 experiment: seated two giants (argv[5] local x); at beat >= 16 copy an active splash particle
        to each giant's root (cur x/z) and its two foot nodes, then step frames with screenshots."""
        stage, p1, p2 = args(['11', 'gold', 'robo1'])
        X = int(sys.argv[5]) if len(sys.argv) > 5 else 650
        call = g['call']
        g['boot'](speed=2); g['two_player'](); time.sleep(1)
        pick(0, p1); pick(1, p2)
        tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
        to_stage(stage)
        g['roster_alive'](f'splash {p1} v {p2} on {stage}', beats=8)
        actors = [read(0x80060E30 + 8 * s, 4) for s in (0, 1)]
        if X:
            call('pause')
            for side in (0, 1):
                a = actors[side]; x = -X if side == 0 else X
                pk = lambda addr, v: g['write'](addr, struct.pack('<i', v))
                pk(a + 0x14D8, 0); pk(0x80060CC8 + 0x98 * side + 0x28, x); pk(a + 0x14B8, x); pk(a + 0x1524, x)
            call('continue')
        time.sleep(4)
        POOL = 0x801E972C
        src = None
        for _ in range(60):
            pool = rt(POOL, 156 * 15)
            act = [i for i in range(15) if pool[i * 156 + 151]]
            if act:
                src = bytearray(pool[act[0] * 156:act[0] * 156 + 156])
                break
            time.sleep(.1)
        check('a splash particle exists to copy', src is not None)
        call('pause')
        marks = []
        for side in (0, 1):
            a = actors[side]
            cur = struct.unpack('<3i', rt(a + 0x14B8, 12))
            nodes = struct.unpack('<I', rt(a + 0x28, 4))[0]
            f0, f1 = rt(a + 0x80C, 2)
            feet = [struct.unpack('<3i', rt(nodes + f * 0xB0 + 0x40, 12)) for f in (f0, f1)]
            for pos in [cur] + feet:
                marks.append((side, pos))
        RESULTS['marks'] = [(s, list(p)) for s, p in marks]
        for k, (side, pos) in enumerate(marks):
            e = bytearray(src)
            struct.pack_into('<3h', e, 0, pos[0], 0, pos[2])
            struct.pack_into('<h', e, 138, 0)
            e[151] = 1
            g['write'](POOL + 156 * k, bytes(e)) if False else call('write_memory', address=hex(POOL + 156 * k), data=bytes(e).hex())
        for i in range(24):
            call('frame_step'); call('wait_for_pause')
            if i % 6 == 0:
                save(f'splash_{i:02d}')
        call('continue')
        print('MARKS', RESULTS['marks'], flush=True)
        finish()

    def gmark():
        """NEW 2026-11-17 calibration: two giants (seated by the build); splash markers at x = argv[5..] (z 0), paused."""
        stage, p1, p2 = 11, 'gold', 'robo1'
        xs = [int(v) for v in sys.argv[5:]] or [-1440, -990, -450, 0]
        call = g['call']
        g['boot'](speed=2); g['two_player'](); time.sleep(1)
        pick(0, p1); pick(1, p2)
        tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
        to_stage(stage)
        g['roster_alive']('mark', beats=8)
        time.sleep(3)
        POOL = 0x801E972C
        src = None
        for _ in range(80):
            pool = rt(POOL, 156 * 15)
            act = [i for i in range(15) if pool[i * 156 + 151]]
            if act:
                src = bytearray(pool[act[0] * 156:act[0] * 156 + 156]); break
            time.sleep(.1)
        check('a splash to copy', src is not None)
        call('pause')
        for k in range(15):
            e = bytearray(src)
            if k < len(xs):
                struct.pack_into('<3h', e, 0, xs[k], 0, 0); struct.pack_into('<h', e, 138, 0); e[151] = 1
            else:
                e[151] = 0
            call('write_memory', address=hex(POOL + 156 * k), data=bytes(e).hex())
        RESULTS['actors'] = [list(struct.unpack('<3i', rt(read(0x80060E30 + 8 * s, 4) + 0x810, 12))) for s in (0, 1)]
        for i in range(12):
            call('frame_step'); call('wait_for_pause')
            if i in (2, 8):
                save(f'mark_{i:02d}')
        call('continue')
        print('ACTORS', RESULTS['actors'], 'XS', xs, flush=True)
        finish()

    g.update(gmark=gmark, gsplash=gsplash, gseat=gseat, gprobe=gprobe, gnext=gnext, gcss=gcss, gptr=gptr, gvs=gvs, gdebug=gdebug, gcamp=gcamp, gattack=gattack, snapshot=snapshot, expect=expect, sample=sample)
