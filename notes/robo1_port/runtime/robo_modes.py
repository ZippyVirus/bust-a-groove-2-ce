"""NEW (2026-11-14) Robo-Z (1G) runtime modes, imported by robo_rt.py: his stage's 1P boss / VS rules and BAG2 Robo-Z
Gold's stage 11 in Debug Stage Select. Stage addresses are in the stage window (no relink)."""
import struct
import sys
import time

ROBO_STATE, ROBO_TINY = 0x801DB8C4, 0x801DB8DC      # tools/robo1_stage.py STATE / TINY
STAGE11_SIDE = 0x801EA08C                           # g_Stage11Side in BAG2 Robo-Z Gold's stage overlay (row 241)


def install(g):
    """Define the modes in robo_rt's namespace g (they use its helpers)."""
    read, rt, check, save, finish = g['read'], g['rt'], g['check'], g['save'], g['finish']
    RESULTS = g['RESULTS']

    def actors():
        out = []
        for i in range(4):
            p = read(0x80060E30 + 4 * i)
            if not p:
                out.append(None)
                continue
            b = rt(p, 8)
            out.append(dict(ptr=hex(p), id=b[4], side=b[5], cpu=b[7],
                            scale=struct.unpack('<3i', rt(p + 0x14E4, 12)), base=struct.unpack('<3i', rt(p + 0x1514, 12)),
                            anchor=struct.unpack('<3i', rt(p + 0x14B8, 12)), spawn=struct.unpack('<3i', rt(p + 0x1524, 12)),
                            clip=struct.unpack('<i', rt(p + 0x154C, 4))[0]))
        return out

    def robo_state():
        b = rt(ROBO_STATE, 12)
        return dict(boss=b[0], giant=hex(struct.unpack_from('<I', b, 4)[0]), giant_y=struct.unpack_from('<i', b, 8)[0],
                    tiny=list(rt(ROBO_TINY, 4)), actors=actors(), game_type=read(0x8005E6A4, 2),
                    active=read(0x8005FBB8, 1), route=rt(0x8002ED48, 2).hex(),
                    players=[read(0x8005FB90 + 4 * s, 4) for s in (0, 1)], roster=rt(0x8005F6B0, 4).hex())

    def check_tiny(name, boss):
        """boss: 0/1 the giant side, 2 none. Tiny dancers have scale y <= 20 (132/8), the giant >= 100."""
        st = robo_state()
        a = st['actors']
        sides = {0: a[0], 1: a[2]}
        ok = st['boss'] == boss and all(x is not None for x in sides.values())
        for side, x in sides.items():
            if x is not None:
                ok = ok and ((x['scale'][1] >= 100) == (side == boss)) and (x['scale'][1] >= 100 or x['scale'][1] <= 20)
        ok = ok and st['tiny'][:2] == [int(side != boss) for side in (0, 1)]
        check(name, ok, state=st)
        RESULTS.setdefault('samples', []).append(st)

    def robodebug():
        """Debug Stage Select: P1 Robo-Z (1G) v the CPU on his stage 25: the VS rule (no giant, both tiny)."""
        g['start_debug_match'](cpu=80, presses=2)
        g['roster_alive']('debug id 38 as P1')
        g['assert_bound'](0, 'debug')
        check('debug: his track 198', rt(0x80052684, 1)[0] == 198, track=rt(0x80052684, 1)[0])
        check('debug: his chart (first beat 818)', struct.unpack('<I', rt(0x8004F280, 4))[0] == 0x801DB1F8
              and read(0x8005FB5A, 2) == 818, chart=hex(struct.unpack('<I', rt(0x8004F280, 4))[0]),
              start=read(0x8005FB5A, 2))
        check_tiny('debug on his stage: VS rule, both tiny, no giant', 2)
        save('debug_match'); time.sleep(6); save('debug_match2')
        check_tiny('debug (later): still both tiny', 2)
        finish()

    def robovs():
        """2P VS: P1 BAG2 Robo-Z Gold v P2 Robo-Z (1G) on his stage 25: no giant."""
        tap, choose = g['tap'], g['choose']
        g['boot'](speed=2); g['two_player'](); time.sleep(1)
        choose(g['GASO_OBJ'], side=0)
        g['pick_roster'](side=1)
        tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
        for _ in range(20):
            if read(g['SELECT']) == 3:
                break
            time.sleep(.3)
        for _ in range(30):
            if read(0x80096F59, 1) == 25:
                break
            tap('Right', .35)
        check('vs: ring reaches his stage 25', read(0x80096F59, 1) == 25, previewed=read(0x80096F59, 1))
        save('vs_stage'); tap('Cross', .3)
        g['wait_state_not'](13)
        g['roster_alive']('vs id 38 as P2')
        g['assert_bound'](1, 'vs')
        check_tiny('vs on his stage: no giant, both tiny', 2)
        save('vs_match'); time.sleep(6); save('vs_match2')
        finish()

    def robocpu():
        """ONE PLAYER, P1 Heat, first rival Robo-Z (1G) (route written in RAM at select): his stage, the 1P boss
        rule (giant CPU at the origin, the human tiny on a rooftop)."""
        tap = g['tap']
        g['boot'](speed=2); g['one_player'](); time.sleep(1)
        g['choose'](0); save('cpu_select')
        node = read(0x8005FC7C, 1); route = read(0x8005FB50, 1, signed=True)
        g['write'](0x800526AC + (route if route >= 0 else 0) * 17 + node, bytes([38]))
        tap('Cross', .8); tap('Cross', 1.5)
        time.sleep(2); g['wait_state_not'](13)
        time.sleep(2); save('cpu_map')
        g['roster_alive']('campaign: id 38 as the CPU rival')
        g['assert_bound'](1, 'campaign cpu')
        check('campaign: his stage track 198', rt(0x80052684, 1)[0] == 198, track=rt(0x80052684, 1)[0])
        check_tiny('1P boss: CPU Robo-Z (1G) giant, the human tiny', 1)
        save('cpu_boss'); time.sleep(6); save('cpu_boss2')
        check_tiny('1P boss (later)', 1)
        finish()

    def golddebug():
        """Debug Stage Select on BAG2 Robo-Z Gold's stage 11: P1 Robo-Z Gold v a CPU dancer makes P1 the giant
        (g_Stage11Side 0), as 2P VS does; argument 'control': P1 Heat v CPU -> side 1."""
        control = len(sys.argv) > 2 and sys.argv[2] == 'control'
        g['start_debug_match'](cpu=80, presses=0, stage=11, obj=0 if control else g['GASO_OBJ'])
        g['roster_alive']('gold debug match', beats=8)     # read the side once the stage INIT has certainly run
        side = rt(STAGE11_SIDE, 1)[0]
        p = [g['player'](0), g['player'](1)]
        if control:
            check('gold debug control: P1 Heat, giant side 1', side == 1, side=side, p=p)
        else:
            check('gold debug: P1 Robo-Z Gold is the giant (side 0), as in VS', side == 0, side=side, p=p)
        RESULTS['actors'] = actors()
        save('gold_debug'); time.sleep(6); save('gold_debug2')
        finish()

    def charonly():
        """Bisect: P1 Robo-Z (1G) v the CPU on a native stage (argument: stage id, default 0 Heat's)."""
        stage = int(sys.argv[2]) if len(sys.argv) > 2 else 0
        g['start_debug_match'](cpu=80, presses=2, stage=stage)
        g['roster_alive'](f'id 38 on stage {stage}')
        save(f'charonly_{stage}')
        finish()

    def stageonly():
        """Bisect: P1 BAG2 Heat v the CPU on his stage 25."""
        g['start_debug_match'](cpu=80, presses=0, stage=25, obj=0)
        g['roster_alive']('Heat on stage 25')
        save('stageonly')
        finish()

    def goldretry():
        """Debug Stage Select, P1 Robo-Z Gold v CPU on stage 11, then Pause > RETRY (Match_ReplayReset re-runs the
        stage INIT, now under game type 1): the giant side must stay P1 (0), as in VS."""
        tap = g['tap']
        g['start_debug_match'](cpu=80, presses=0, stage=11, obj=g['GASO_OBJ'])
        g['roster_alive']('gold retry: first match', beats=8)
        first = rt(STAGE11_SIDE, 1)[0]
        check('gold retry: before Retry P1 is the giant', first == 0, side=first,
              game_type=read(0x8005E6A4, 2), route=rt(0x8002ED48, 2).hex())
        tap('Start', 1.2); save('goldretry_pause'); tap('Up', .4); tap('Cross', 2)
        g['roster_alive']('gold retry: after Retry', beats=8)
        after = rt(STAGE11_SIDE, 1)[0]
        check('gold retry: after Retry P1 is still the giant (VS rule)', after == 0, side=after,
              game_type=read(0x8005E6A4, 2), route=rt(0x8002ED48, 2).hex())
        save('goldretry_after'); finish()

    g.update(goldretry=goldretry, charonly=charonly, stageonly=stageonly, actors=actors, robo_state=robo_state, check_tiny=check_tiny, robodebug=robodebug, robovs=robovs,
             robocpu=robocpu, golddebug=golddebug)


def install_attack_r1(g):
    """NEW (2026-11-14): P1 Robo-Z (1G) human on his stage, R1 tapped through the bars until his attack entry
    (P1 HandlerC, robo1_overlay +0x4A48) runs; then frame-steps 160 frames logging his clip, the victim's clip and
    hit flag, screenshots every 8th frame."""
    read, rt, check, save, finish, call = g['read'], g['rt'], g['check'], g['save'], g['finish'], g['call']
    RESULTS = g['RESULTS']

    def attackr1():
        g['start_debug_match'](cpu=50, presses=2)
        start = time.monotonic()
        while not (read(g['STATE']) == 15 and 0 < read(0x8005F7C0, 2) < 0x8000):
            if time.monotonic() - start > 120:
                raise SystemExit('match did not start')
            time.sleep(.25)
        entry = 0x801CC510 + 0x4A48
        call('breakpoint', action='clear')
        call('breakpoint', action='add', type='execute', address=hex(entry))
        log, events = [], []
        end = time.monotonic() + 150
        while time.monotonic() < end and not events:
            if call('get_status')['state'] == 'paused':
                regs = call('read_registers')
                events.append(dict(a0=regs['a0'], a1=regs['a1'], a2=regs['a2']))
                break
            call('press_button', button='R1', slot=0, duration_frames=2)
            time.sleep(.12)
        call('breakpoint', action='clear')
        if events:
            a0, a1 = read(0x80060E30, 4), read(0x80060E38, 4)
            for i in range(160):
                call('frame_step'); call('wait_for_pause')
                side = g['raw'](0x8005FC18, 0x64)
                log.append(dict(f=i, clip=struct.unpack('<H', rt(a0 + 0x154C, 2))[0],
                                victim_clip=struct.unpack('<H', rt(a1 + 0x154C, 2))[0],
                                p1_attack=side[0x2C], p2_hit=side[0x32 + 0x2D]))
                if i % 8 == 0:
                    save(f'atk_{i:03d}')
            call('continue')
        RESULTS['frames'] = log
        check('attack: his attack routine ran (R1)', bool(events), events=events)
        check('attack: the victim was hit or dodged', bool(log), hit=any(x['p2_hit'] for x in log),
              victim_clips=sorted({x['victim_clip'] for x in log}), clips=sorted({x['clip'] for x in log}))
        finish()

    g.update(attackr1=attackr1)
