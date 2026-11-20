"""Combat rebalance Phase 0 runtime checks: Match_UpdateFrame D6 as compiled C (match_judge.c).

Cold boots of the isolated test image on the task-owned DuckStation (COMBAT_MCP_URL, default port 2433),
real pad input through native MCP, no save states, private memory card. Driver: notes/gaso_port/runtime/drv.py
(Studio addresses are translated with relayout.linked() against the image's executable).

    python phase0.py demo | debug [stage] | vs | practice | onep

Each mode polls the battle state every 0.2 s and records, per judged bar, both sides' score, stock, attack
state/power, hit flags, sit-out, streak and judged command. Pass criteria: the mode reaches its end
(song end, Start, timeout), bars are judged on both sides, nothing crashes or hangs.
Results: <mode>_<tag>_results.json beside this file, screenshots in ./shots.
"""
import json, os, struct, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('COMBAT_MCP_URL', 'http://127.0.0.1:2433/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests/combat-rebalance'))
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
from css import *            # noqa: F401,F403  boot, tap, read, raw, rt, choose, shot, one_player, two_player ...
import drv
HERE = Path(__file__).resolve().parent      # css/drv export their own HERE through the star import

MODE = sys.argv[1]
TAG = os.environ.get('COMBAT_TAG', 'phase0')
SHOTS = HERE / 'shots'; SHOTS.mkdir(exist_ok=True)
RESULTS = {'mode': MODE, 'image': str(drv.CUE), 'endpoint': drv.URL, 'checks': [], 'bars': []}
FLOW, STATE_A = 0x8005E7BC, 0x8005E7B4
MS, SCORE, DANCE = 0x8005FC18, 0x8005FBE8, 0x8005FB98
# NEW CE 2026-11-19: the groove bar's state (lamp_meter.c G, in the Game Flow overlay, not relinked)
GROOVE = json.loads((ROOT / 'decomp/timing_display/imported.json').read_text())['symbols'].get('G')


def check(name, ok, **info):
    RESULTS['checks'].append(dict(name=name, ok=bool(ok), **info))
    print(('PASS ' if ok else 'FAIL ') + name, info if info else '', flush=True)


def save(name):
    p = shot(f'{TAG}_{MODE}_{name}', SHOTS)
    RESULTS.setdefault('shots', []).append(p.name)


def finish():
    (HERE / f'{MODE}_{TAG}_results.json').write_text(json.dumps(RESULTS, indent=1) + '\n')
    bad = [c['name'] for c in RESULTS['checks'] if not c['ok']]
    print('FAILED:' if bad else 'ALL PASS', bad, flush=True)


def side(s):
    b = raw(MS + s * 0x32, 0x32)
    h = lambda o: struct.unpack_from('<h', b, o)[0]
    return dict(cmd=h(2), streak=h(0x16), last=h(0x18), stock=b[0x1B], level=h(0x1C), sitout=h(0x20),
                recover=h(0x22), power=h(0x26), big=b[0x28], miss=b[0x29], kind=b[0x2A], perfect=b[0x2B],
                state=b[0x2C], hit_a=b[0x2D], hit_b=b[0x2E], attacker=b[0x2F], cpu=b[0x30])


def snapshot():
    sc = struct.unpack('<2i', raw(SCORE, 8))
    dance = struct.unpack('<2i', raw(DANCE, 8))
    return dict(t=round(time.monotonic(), 2), state=read(STATE_A), flow=read(FLOW, 4, True), beat=read(0x8005F7C0, 2),
                score=list(sc), dance=list(dance), turn=read(0x8005FB4A, 1), left=read(0x8005FB48, 2, True),
                s=[side(0), side(1)], game_type=read(0x8005E6A4, 2),
                lamps=list(raw(GROOVE, 9)) if GROOVE else None, draw=list(raw(0x8009EF68, 5)),
                lottery=[read(0x8005FBC5, 1, True), read(0x8005FBF4, 1)], bonus=list(raw(0x8005FBDC, 2)))


def watch(seconds, until=None, press=None):
    """Poll until `until(snap)` or timeout; one record per change of the judged-bar counters."""
    t0 = time.monotonic(); last = None; snap = None; n = 0
    while time.monotonic() - t0 < seconds:
        snap = snapshot()
        key = (tuple(snap['dance']), tuple(snap['lamps'] or ()), tuple(snap['draw'][:3]), tuple(snap['lottery']))
        if key != last:
            RESULTS['bars'].append(snap); last = key
        if press:
            press(snap, n)
        if until and until(snap):
            return snap, True
        n += 1
        time.sleep(.2)
    return snap, False


def summarise(label):
    bars = RESULTS['bars']
    judged = [b for b in bars if b['flow'] in (2, 3)]
    stocks = {(b['s'][0]['stock'], b['s'][1]['stock']) for b in bars}
    launches = sum(1 for a, b in zip(bars, bars[1:]) for k in (0, 1)
                   if b['s'][k]['stock'] < a['s'][k]['stock'])
    hits = sum(1 for b in bars for k in (0, 1) if b['s'][k]['hit_a'])
    reflects = sum(1 for b in bars for k in (0, 1) if b['s'][k]['state'] == 2)
    first = lambda f: next(({k: b[k] for k in ('beat', 'lamps', 'draw', 'lottery', 'bonus')} for b in bars if f(b)),
                           None)
    s = dict(records=len(bars), judged=len(judged), stocks=sorted(stocks), launches=launches, hit_bars=hits,
             reflect_bars=reflects, groove=dict(full=first(lambda b: b['lamps'] and all(b['lamps'])),
                                                opened=first(lambda b: b['draw'][0]),
                                                won=first(lambda b: b['lottery'][0] in (1, 2, 3)),
                                                paid=first(lambda b: any(b['bonus']))),
             final=bars[-1] if bars else None)
    RESULTS[label] = s
    print(label, {k: v for k, v in s.items() if k != 'final'}, flush=True)
    return s


def judged_both(a, b):
    return all(b['dance'][k] > a['dance'][k] for k in (0, 1))


def demo():
    """Title idle -> attract demo (state 11, both sides CPU) -> Start -> title or opening movie."""
    boot(speed=2)
    snap, ok = watch(70, until=lambda s: s['state'] == 11)
    check('attract demo starts from the title idle timer', ok, state=snap['state'])
    first, ok = watch(40, until=lambda s: s['flow'] == 3 and sum(s['dance']) > 0)
    check('demo reaches dancing', ok, flow=first['flow'], dance=first['dance'])
    time.sleep(30)
    later = snapshot(); save('dancing')
    check('demo judges bars on both sides (both CPU)', judged_both(first, later) and later['game_type'] == 0,
          before=first['dance'], after=later['dance'], game_type=later['game_type'])
    check('scores advance in the demo', sum(later['score']) > sum(first['score']), score=later['score'])
    tap('Start', 1.5)
    snap, ok = watch(30, until=lambda s: s['state'] != 11)
    check('Start leaves the demo', ok, state=snap['state'])
    time.sleep(3); save('after_start')
    summarise('summary')
    finish()


def debug():
    """Options > DEBUG > STAGE SELECT, P1 CPU 80 (project test rule) and P2 CPU, ordinary stage; to song end."""
    slot = int(sys.argv[2]) if len(sys.argv) > 2 else 0
    boot(speed=2)
    drv.debug_stage(slot, obj=None, p1_cpu=80)
    snap, ok = watch(60, until=lambda s: s['flow'] == 3)
    check('debug match starts dancing', ok, flow=snap['flow'])
    first = snapshot(); save('start')
    snap, ok = watch(330, until=lambda s: s['flow'] >= 4)
    save('end')
    check('debug match reaches the song end (FlowStep >= 4)', ok, flow=snap['flow'], score=snap['score'])
    check('both sides judged through the song', judged_both(first, snap), dance=snap['dance'])
    s = summarise('summary')
    check('both CPU sides spent attack stock', s['launches'] >= 1, launches=s['launches'], stocks=s['stocks'])
    time.sleep(12); save('result')
    # The Debug Stage Select route ends at the Options menu (state 21), its designed return, after the
    # result poses and, with a high enough score, Fever Time (which can take over a minute).
    seen = []
    end = time.monotonic() + 150
    while time.monotonic() < end and read(STATE_A) != 21:
        k = (read(STATE_A), read(FLOW, 4, True))
        if not seen or seen[-1] != k:
            seen.append(k)
        time.sleep(1)
    save('after_exit')
    check('debug route returns to Options after the song', read(STATE_A) == 21, state=read(STATE_A), path=seen)
    finish()


def vs():
    """2P VS, Heat vs Comet, ordinary stage; both sides press R1 (Jammer) at the end of some bars."""
    boot(speed=2); two_player(); time.sleep(1)
    choose(0, side=0); choose(2, side=1)
    tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
    for _ in range(20):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    time.sleep(1); tap('Cross', .3)
    snap, ok = watch(70, until=lambda s: s['flow'] == 3)
    check('VS match starts dancing', ok, flow=snap['flow'])
    first = snapshot()

    def press(s, n):
        if n % 9 == 0:
            drv.tap('R1', 0, n % 2)
    snap, ok = watch(300, until=lambda s: s['flow'] >= 4, press=press)
    save('end')
    check('VS match reaches the song end', ok, flow=snap['flow'], score=snap['score'])
    check('both human sides judged', judged_both(first, snap), dance=snap['dance'])
    summarise('summary')
    finish()


def practice():
    boot(speed=2)
    drv.practice(0, 0)
    snap, ok = watch(70, until=lambda s: s['flow'] == 3)
    check('Practice starts dancing', ok, flow=snap['flow'])
    first = snapshot()

    def press(s, n):
        if n % 7 == 0:
            drv.tap('R1', 0, 0)
    snap, _ = watch(45, press=press)
    save('practice')
    inm = [x for x in RESULTS['bars'] if x['flow'] in (2, 3)]          # after Match_ResetState
    st = [x['s'][0]['stock'] for x in inm] + [x['s'][1]['stock'] for x in inm]
    check('Practice judges the active side', snap['dance'][0] > first['dance'][0], dance=snap['dance'])
    check('Practice never spends stock', len(set(st)) <= 1, stocks=sorted(set(st)))
    summarise('summary')
    finish()


def onep():
    """ONE PLAYER as Heat (no input from P1), first campaign match to its song end."""
    boot(speed=2); one_player(); time.sleep(1)
    choose(0); tap('Cross', 1.0); tap('Cross', 1.5)
    snap, ok = watch(90, until=lambda s: s['flow'] == 3 and s['state'] != 13)
    check('1P match starts dancing', ok, flow=snap['flow'], state=snap['state'])
    first = snapshot()
    snap, ok = watch(330, until=lambda s: s['flow'] >= 4)
    save('end')
    check('1P match reaches the song end', ok, flow=snap['flow'], score=snap['score'])
    check('both sides judged (P1 human, P2 CPU)', judged_both(first, snap), dance=snap['dance'])
    summarise('summary')
    # 2026-11-18 (match_flow.c): with no P1 input the CPU wins; the match end, CONTINUE countdown and retry.
    snap, ok = watch(90, until=lambda s: s['flow'] == 8)
    time.sleep(3); save('continue')
    check('1P loss reaches the CONTINUE countdown (match step 8)', ok, flow=snap['flow'],
          winner=read(0x8005FB89, 1), count=read(0x8005FC0C, 1, True))
    if ok:
        tap('Start', 1.0)
        snap, ok = watch(120, until=lambda s: s['flow'] == 3 and read(0x8005E7B8, 4) == 1)
        check('Start on CONTINUE replays the match', ok, flow=snap['flow'], phase=read(0x8005E7B8, 4))
    finish()


def fever():
    """Debug Stage Select as `debug`, but P1's score is raised in RAM 20 s before the song ends so the match
    end takes the Fever Time path (MatchEnd_DecideWinner -> WaitIdleAndBranch -> native FeverTime_Begin ->
    FeverTime_Update), then back to Options. A test lever only: the rules and the image are unchanged."""
    boot(speed=2)
    drv.debug_stage(0, obj=None, p1_cpu=80)
    snap, ok = watch(60, until=lambda s: s['flow'] == 3)
    check('debug match starts dancing', ok, flow=snap['flow'])
    snap, ok = watch(330, until=lambda s: s['flow'] == 3 and s['beat'] > read(0x8005F7D8, 2) - 40)
    drv.write(SCORE, struct.pack('<i', 90000))
    snap, ok = watch(120, until=lambda s: s['flow'] >= 6)
    check('the match end enters Fever Time (match step 6)', ok, flow=snap['flow'],
          fever=read(0x8005FBB0, 1), winner=read(0x8005FB89, 1), score=snap['score'])
    snap, ok = watch(90, until=lambda s: s['flow'] == 7)
    time.sleep(4); save('fever')
    check('Fever Time plays (match step 7)', ok, flow=snap['flow'])
    end = time.monotonic() + 150
    while time.monotonic() < end and read(STATE_A) != 21:
        time.sleep(1)
    save('after_fever')
    check('Fever Time ends and the route returns to Options', read(STATE_A) == 21, state=read(STATE_A))
    finish()


COMBAT = json.loads((ROOT / 'decomp/timing_display/imported.json').read_text())['symbols']['CE_Combat']
RULES = 0x800527FE            # literal address (not relinked): DEBUG COMBAT RULES, 1 = CLASSIC


def meters():
    b = drv.rt(COMBAT, 32)
    return [struct.unpack_from('<H', b, 16 * s)[0] for s in (0, 1)]


def meter_run(classic):
    """Phase 1: Debug Stage Select, P1 CPU 80 vs CPU, at normal speed. Logs both meters every 0.1 s, takes
    burst screenshots at the first gains (orbs, liquid, aura), checks the start, the cap and the stock."""
    boot(speed=1)
    drv.call('write_memory', address=hex(RULES), data='01' if classic else '00')
    drv.debug_stage(0, obj=None, p1_cpu=80)
    snap, ok = watch(90, until=lambda s: s['flow'] == 3)
    check('match starts dancing', ok, flow=snap['flow'])
    m0, st0 = meters(), [snap['s'][0]['stock'], snap['s'][1]['stock']]
    want = (51200, 2) if classic else (25600, 1)
    check('start: meter and stock', all(m == want[0] for m in m0) and st0 == [want[1]] * 2, meter=m0, stock=st0)
    log, bursts, t0 = [], 0, time.monotonic()
    last = m0
    while time.monotonic() - t0 < 200 and read(FLOW, 4, True) == 3:
        m = meters()
        st = [side(0)['stock'], side(1)['stock']]
        log.append(dict(t=round(time.monotonic() - t0, 2), meter=m, stock=st))
        if m != last and any(a > b for a, b in zip(m, last)) and bursts < 4 and not classic:
            for k in range(4):                    # the orbs fly for about half a second
                save(f'gain{bursts}_{k}')
                time.sleep(.12)
            bursts += 1
        last = m
        time.sleep(.1)
    RESULTS['meter_log'] = log
    allm = [v for e in log for v in e['meter']]
    check('meter never above two circles', max(allm) <= 51200, max=max(allm))
    # meter and stock come from two reads: an award between them shows the next sample's value (allowed)
    ok = lambda i, s: log[i]['stock'][s] in [min(2, log[j]['meter'][s] // 25600) for j in (i, i + 1) if j < len(log)]
    check('stock always equals meter / circle', all(ok(i, s) for i in range(len(log)) for s in (0, 1)))
    if classic:
        check('Classic: no meter gain', all(e['meter'][s] in (0, 25600, 51200) and e['meter'][s] <= m0[s]
                                            for e in log for s in (0, 1)))
    else:
        check('Rebalance: meter gains', any(e['meter'][s] not in (0, 25600, 51200) for e in log for s in (0, 1)))
        check('Rebalance: reaches two circles', any(51200 in e['meter'] for e in log))
    spends = sum(1 for a, b in zip(log, log[1:]) for s in (0, 1) if b['meter'][s] < a['meter'][s])
    check('launches spend meter', spends >= 1, spends=spends)
    save('end')
    finish()


def menu():
    """Options > DEBUG: the COMBAT RULES row, toggled to CLASSIC and back."""
    boot(speed=2)
    drv.options()
    for _ in range(4):
        tap('Down', .15)
    tap('Cross', .8)
    check('DEBUG page open', read(0x8009E58C, 1) == 3, page=read(0x8009E58C, 1))
    drv.options_row(4)
    save('debug_rules_rebalance')
    check('default REBALANCE', drv.rt(RULES, 1)[0] == 0, byte=drv.rt(RULES, 1)[0])
    tap('Right', .5)
    save('debug_rules_classic')
    check('Right: CLASSIC', drv.rt(RULES, 1)[0] == 1, byte=drv.rt(RULES, 1)[0])
    tap('Left', .5)
    check('Left again: REBALANCE', drv.rt(RULES, 1)[0] == 0, byte=drv.rt(RULES, 1)[0])
    drv.options_row(2)
    tap('Right', .5)
    check('P1 CPU LEVEL still steps', drv.rt(0x800527FC, 1)[0] == 0, level=drv.rt(0x800527FC, 1)[0])
    finish()


def pause():
    """1P match: Start opens the pause menu (Pause_CheckOpen), Down/Up move the cursor, X on RETRY restarts the
    match (Pause_UpdateMenu, Menu_Confirm); then Start on pad 2 shows the challenger banner (GameFlow_Update)."""
    boot(speed=2); one_player(); time.sleep(1)
    choose(0); tap('Cross', 1.0); tap('Cross', 1.5)
    snap, ok = watch(90, until=lambda s: s['flow'] == 3 and s['state'] != 13)
    check('1P match starts dancing', ok, flow=snap['flow'], state=snap['state'])
    time.sleep(8)
    tap('Start', 1.0)
    check('Start opens the pause menu', read(0x8005FC07, 1) == 1, paused=read(0x8005FC07, 1))
    save('pause_menu')
    tap('Down', .6)
    check('Down selects QUIT', read(0x8005FC08, 1) == 1, choice=read(0x8005FC08, 1))
    tap('Up', .6)
    check('Up selects RETRY', read(0x8005FC08, 1) == 0, choice=read(0x8005FC08, 1))
    save('pause_retry')
    tap('Cross', 2.0)
    snap, ok = watch(120, until=lambda s: s['flow'] == 3 and read(0x8005FC07, 1) == 0 and sum(s['dance']) > 0)
    check('RETRY restarts the match', ok, flow=snap['flow'], retry=read(0x8005FC92, 1))
    time.sleep(6)
    state = read(STATE_A)
    drv.tap('Start', 0, 1)
    time.sleep(.3); save('challenger')                   # the banner lasts about 0.8 s at 2x speed
    check('Start on pad 2 starts the challenger banner', read(0x8005FB71, 1) > 0, flag=read(0x8005FB71, 1))
    end = time.monotonic() + 30
    while time.monotonic() < end and read(STATE_A) == state:
        time.sleep(.3)
    time.sleep(3); save('after_challenger')
    check('the challenger leaves the 1P match for VS', read(STATE_A) != state, state=read(STATE_A))
    finish()


def practice_full():
    """PRACTICE to the song end: the result screen (PracticeResult_DrawAndInput), then QUIT."""
    boot(speed=2)
    drv.practice(0, 0)
    snap, ok = watch(70, until=lambda s: s['flow'] == 3)
    check('Practice starts dancing', ok, flow=snap['flow'])
    save('practice_hud')

    def press(s, n):
        if n % 7 == 0:
            drv.tap('R1', 0, 0)
    snap, ok = watch(330, until=lambda s: read(0x8005E7B8) == 2, press=press)
    check('Practice reaches the result screen (flow phase 2)', ok, phase=read(0x8005E7B8))
    time.sleep(3); save('practice_result')
    tap('Right', .6)
    check('Right selects QUIT', read(0x8005FC08, 1) == 1, choice=read(0x8005FC08, 1))
    tap('Cross', 2)
    end = time.monotonic() + 30
    while time.monotonic() < end and read(STATE_A) == snap['state']:
        time.sleep(.3)
    time.sleep(2); save('after_quit')
    check('QUIT leaves Practice', read(STATE_A) != snap['state'], state=read(STATE_A))
    summarise('summary')
    finish()


def stagger():
    """Phase 2 step 17 (plan 9.2): which miss clip, 0x7C..0x81, is the one-foot stagger. Debug Stage Select
    at normal speed; right after a bar is judged (g_BarJudged 0 -> 1), both dancers get the clip as D6 plays
    a miss (SideAnim.next_clip with a one-bar clip_param, mode 1) and eight frames are saved 0.18 s apart.
    Twice per clip. (A first try through MatchSide.force_clip, mode 5, did not show the miss chain.)

        python phase0.py stagger [ring slot] [P1 object]"""
    slot = int(sys.argv[2]) if len(sys.argv) > 2 else 0
    obj = int(sys.argv[3]) if len(sys.argv) > 3 else None
    boot(speed=1)
    drv.debug_stage(slot, obj=obj, p1_cpu=80)
    snap, ok = watch(90, until=lambda s: s['flow'] == 3 and min(s['dance']) >= 2)
    check('match dancing', ok, flow=snap['flow'])
    chars = [drv.read(drv.read(0x80060E30 + 8 * k) + 4, 1) for k in (0, 1)]
    RESULTS['characters'] = chars
    for rep in (0, 1):
        for clip in range(0x7C, 0x82):
            for _ in range(400):
                if read(0x8005FC01, 1) == 0:
                    break
                time.sleep(.01)
            for _ in range(400):
                if read(0x8005FC01, 1) == 1:
                    break
                time.sleep(.005)
            bar = read(0x8005FC04, 2, True)              # g_BarFrames: the game's own one-bar clip length
            for k in (0, 1):                             # as D6 plays a miss: next_clip + clip_param (mode 1)
                drv.write(0x8005E2E8 + 0x24 * k + 0x18, struct.pack('<hHI', clip, 0xFFFF, bar & 0xFFFFFFFF))
            for f in range(8):
                time.sleep(.18)
                save(f'c{clip:02X}_r{rep}_f{f}')
    check('captured', True, characters=chars)
    finish()


def misses():
    """Phase 2 step 17, controlled capture: P1 is human and idle (no input, so no judged clip of its own);
    right after each bar is judged, P1 gets the next miss clip of the chain 0x7C..0x81 exactly as D6 plays
    one (SideAnim.next_clip, one-bar clip_param, mode 1), and eight frames of P1 are saved 0.18 s apart.
    Two passes over the chain. (Pressing only Square produced no judged bars in this route.)

        python phase0.py misses [ring slot] [P1 object]"""
    slot = int(sys.argv[2]) if len(sys.argv) > 2 else 0
    obj = int(sys.argv[3]) if len(sys.argv) > 3 else None
    boot(speed=1)
    drv.debug_stage(slot, obj=obj)
    snap, ok = watch(90, until=lambda s: s['flow'] == 3)
    check('match dancing', ok, flow=snap['flow'])
    RESULTS['character'] = drv.read(drv.read(0x80060E30) + 4, 1)
    for n in range(12):
        clip = 0x7C + n % 6
        for _ in range(600):
            if read(0x8005FC01, 1) == 0:
                break
            time.sleep(.01)
        for _ in range(600):
            if read(0x8005FC01, 1) == 1:
                break
            time.sleep(.005)
        bar = read(0x8005FC04, 2, True)
        drv.write(0x8005E2E8 + 0x18, struct.pack('<hHI', clip, 0xFFFF, bar & 0xFFFFFFFF))
        for f in range(8):
            time.sleep(.18)
            save(f'n{n:02d}_c{clip:02X}_f{f}')
    check('captured', True, character=RESULTS['character'])
    finish()

def matrix():
    """Phase 2 (T07, T08, T10 live): the defence matrix of plan 7.2 on a CPU-vs-CPU Debug match under
    Rebalance. After each judged shared bar with nothing in flight, one side gets an attack in flight
    (attack_state 1, power 1, CE flight light or heavy, alternating sides and strengths), so it resolves on
    the other side at the next judgement; the CPU defender's own Dodge/Jammer choice and timing roll decide
    the cell. Each resolution is classified from the state it leaves; Blocks and hits are photographed."""
    slot = int(sys.argv[2]) if len(sys.argv) > 2 else 0
    obj = int(sys.argv[3]) if len(sys.argv) > 3 else None
    boot(speed=1)
    drv.call('write_memory', address=hex(RULES), data='00')
    drv.debug_stage(slot, obj=obj, p1_cpu=80)
    snap, ok = watch(90, until=lambda s: s['flow'] == 3)
    check('match dancing', ok, flow=snap['flow'])
    RESULTS['characters'] = [drv.read(drv.read(0x80060E30 + 8 * k) + 4, 1) for k in (0, 1)]
    RESULTS['profiles'] = None
    def cb(k, o, n=1):                      # CE_Combat[k] field (overlay data: no relink translation)
        return struct.unpack_from('<H' if n == 2 else '<B', drv.rt(COMBAT + 16 * k + o, n))[0]

    def judged():
        for _ in range(800):
            if read(0x8005FC01, 1) == 0:
                break
            time.sleep(.01)
        for _ in range(800):
            if read(0x8005FC01, 1) == 1:
                return True
            time.sleep(.005)
        return False

    seen, n, stalled = [], 0, False
    while len(seen) < 24 and read(FLOW, 4, True) == 3:
        if not judged():
            stalled = read(FLOW, 4, True) == 3       # judgements stopped while the song still plays
            break
        turn, left = read(0x8005FB4A, 1), read(0x8005FB48, 2, True)
        sd = [side(0), side(1)]
        if turn != 3 or left < 8 or any(x['state'] for x in sd) or any(cb(k, 9) for k in (0, 1)):
            continue
        kd_pre = 0
        a = n % 2; b = a ^ 1; heavy = (n // 2) % 2; n += 1
        if heavy and GROOVE and os.environ.get('GROOVE_SEED_LAMPS') and not read(0x8009EF68, 1):
            # (NEW CE 2026-11-19) forced attacks leave no streak words, so no lamps: give both sides three lamps
            # (oldest first P1, P2, ...) so that the heavy's knock has something to take
            drv.call('write_memory', address=hex(GROOVE),
                     data=bytes([1, 2, 1, 2, 1, 2, 0, 0, 0, 1, 2, 3, 4, 5, 6, 0, 0, 0, 6, 5, 16]).hex())
        pre = dict(score=list(struct.unpack('<2i', raw(SCORE, 8))), meter=[cb(k, 0, 2) for k in (0, 1)],
                   lamps=list(raw(GROOVE, 18)) if GROOVE else None, draw=read(0x8009EF68, 1))
        bar = read(0x8005FC04, 2, True)
        drv.write(MS + 0x32 * a + 0x1E, struct.pack('<h', 2 * bar))
        drv.write(MS + 0x32 * a + 0x26, struct.pack('<h', 1))
        drv.write(MS + 0x32 * a + 0x2C, bytes([1]))
        drv.write(COMBAT + 16 * a + 7, bytes([2 if heavy else 1]))
        resolved = False
        if heavy and n <= 8:                      # the defender's hints while the heavy flies (warm DODGE, no PARRY)
            seen0 = False
            for f in range(6):
                time.sleep(.3)
                j = read(0x8005FC01, 1)
                seen0 |= j == 0
                if seen0 and j == 1:              # the judgement came: classify now, do not wait a bar
                    resolved = True
                    break
                save(f'heavycue_{n:02d}_f{f}')
        if not resolved and not judged():
            stalled = read(FLOW, 4, True) == 3
            break
        post = [side(0), side(1)]
        tint, kd = cb(b, 15), cb(b, 9)
        cmd = read(0x8005E2E8 + 0x24 * b + 0x16, 2)
        score = list(struct.unpack('<2i', raw(SCORE, 8)))
        meter = [cb(k, 0, 2) for k in (0, 1)]
        if post[a]['state'] == 2:
            out = 'reflect'
        elif post[b]['hit_a']:
            out = 'hit'
        elif tint:
            out = 'block'
        elif cmd == 0x6E and not post[b]['perfect'] and not heavy:
            out = 'counter'                  # (points: the attacker's own award can hide its loss)
        elif cmd == 0xAA and post[b]['perfect']:
            out = 'dodge'                    # (meter: no visible gain when already full)
        elif post[b]['big'] or kd_pre:
            out = 'whiff'
        else:
            out = 'other'
        if RESULTS['profiles'] is None:
            RESULTS['profiles'] = [cb(k, 6) for k in (0, 1)]
        rec = dict(attacker=a, heavy=heavy, out=out, status=[cb(b, 10), cb(b, 11), cb(b, 12), cb(b, 4, 2)], defender_cmd=hex(read(0x8005E2E8 + 0x24 * b + 0x16, 2)),
                   perfect=post[b]['perfect'], kd=kd, tint=tint, hit_b=post[b]['hit_b'], sitout=post[b]['sitout'],
                   score=[pre['score'], score], meter=[pre['meter'], meter],
                   lamps=[pre['lamps'], list(raw(GROOVE, 18)) if GROOVE else None], draw_open=pre['draw'])
        seen.append(rec)
        print(rec, flush=True)
        if out == 'hit' and rec['status'][0] == 3 and not any(r.get('gravity_shot') for r in seen[:-1]):
            for _ in range(400):                  # Gravity shows once the victim is back up (kd 0)
                if not cb(b, 9) or read(FLOW, 4, True) != 3:
                    break
                time.sleep(.02)
            time.sleep(.3)
            rec['gravity_shot'] = True
            for f in range(3):
                save(f'gravity_l{rec["status"][1]}_{len(seen):02d}_f{f}')
                time.sleep(.4)
        if out in ('block', 'hit') and sum(1 for r in seen if r['out'] == out and r['heavy'] == heavy) <= 2:
            for f in range(5):
                time.sleep(.15)
                save(f'{out}_{"heavy" if heavy else "light"}_{len(seen):02d}_f{f}')
    RESULTS['resolutions'] = seen
    beat = read(0x8005F7C0, 2); time.sleep(1.5)
    check('the game keeps running (no hang or crash)', not stalled and (read(FLOW, 4, True) != 3 or read(0x8005F7C0, 2) != beat),
          beat=beat, flow=read(FLOW, 4, True))
    outs = {r['out'] for r in seen}
    check('several cells reached', len(outs) >= 4, outcomes=sorted(outs), count=len(seen))
    # NEW CE 2026-11-19 (groove bar): a landed heavy turns the victim's newest lamp off (Groove_Knock). Cases: heavy
    # hits on a victim that owned lamps, before the draw. Words landing in the same bar can relight the lamp, so the
    # check asks for at least one clean case and reports all of them.
    knocks = []
    for r in seen:
        if r['out'] == 'hit' and r['heavy'] and r['lamps'][0] and not r['draw_open']:
            v = (r['attacker'] ^ 1) + 1
            before, after = r['lamps']
            mine = [k for k in range(9) if before[k] == v]
            if mine:
                newest = max(mine, key=lambda k: before[9 + k])
                knocks.append(dict(victim=v, lamp=newest, before=before[:9], after=after[:9], dark=after[newest] != v))
    RESULTS['groove_knocks'] = knocks
    check("a heavy hit turns off its victim's newest lamp", not knocks or any(k['dark'] for k in knocks),
          cases=len(knocks), dark=sum(k['dark'] for k in knocks))
    check('no unclassified resolution', 'other' not in outs)
    check('Block tints the defender blue (guard timer set)', all(r['tint'] > 0 for r in seen if r['out'] == 'block'))
    check('a light Jammer that is not Just is a Counter, a heavy one is a hit',
          all((r['out'] == 'counter') == (not r['heavy']) for r in seen
              if r['defender_cmd'] == '0x6e' and not r['perfect'] and r['out'] in ('counter', 'hit')))
    # read after the same judgement's end-of-bar countdown: kd = turns of the attacker's profile row
    rows = json.loads((ROOT / 'tools/combat/combat_tuning.json').read_text())['profiles']
    check('knockdown turns follow the profile row of the attacker',
          all(r['kd'] == rows[RESULTS['profiles'][r['attacker']]]['kd'][r['heavy']] == r['sitout']
              for r in seen if r['out'] == 'hit'))
    check('only heavy hits arm the steal',
          all(r['hit_b'] == rows[RESULTS['profiles'][r['attacker']]]['steal'][r['heavy']] for r in seen if r['out'] == 'hit'))
    finish()


{'matrix': matrix, 'misses': misses, 'stagger': stagger, 'demo': demo, 'debug': debug, 'vs': vs, 'practice': practice, 'onep': onep, 'practice_full': practice_full,
 'pause': pause, 'fever': fever, 'meter': lambda: meter_run(False), 'classic': lambda: meter_run(True),
 'menu': menu}[MODE]()
