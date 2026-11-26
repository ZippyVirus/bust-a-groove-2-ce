"""BAG1 port voices and Hamm's Fever SFX (2026-11-24). NEW CE test driver.

Task-owned DuckStation (C:/workspace/ds_p2voices_20261124, MCP 2471, private card copy), cold boots, real pad input.
Sound calls are traced with execute breakpoints in Sfx_PlayInSlot (Main 8002D050): the entry (a0 slot, a1 id before
the Frida remap), the found branch 8002D1AC (s4 = id that matched a loaded SFX table entry) and the not-found
return 8002D1F8. Every hit is logged with the frame number, then the game continues.

    set BAG2CE_CANDIDATE=<image folder> & python voices_rt.py <mode> [args]

Modes:
    debug P1OBJ P1R1 P2OBJ P2R1 STAGE [force|both]
        One-controller VERSUS (DEBUG > STAGE SELECT no longer exists): DEBUG P1 CPU LEVEL 80, Title > VS, P1 select
        object P1OBJ (+P1R1 R1 presses for variants), the CPU P2 steered to P2OBJ (+P2R1), CPU LEVEL 90, stage id STAGE.
        force: P2's score kept 3000 above P1's and above the Fever threshold (P2 wins, Fever mode 1); both: both above
        the threshold within 500 (Fever mode 2, both dance). Traces the intro (name calls) at speed 1, runs the match
        at speed 3, traces the result and Fever at speed 1 with g_SfxTable dumps, SPU voice samples and a capture.
    onep OBJ R1
        Ordinary 1P campaign with P1 CPU 80: Title > ONE PLAYER, object OBJ, the first match loads and runs.
Results: <mode>_<tag>.json and screenshots in ./shots.
"""
import json, os, struct, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2471/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', 'C:/workspace/p2voices_base')
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv
from drv import read, rt, raw, write, tap, call, boot, wait, options, options_row, cpu_level, GRID

SHOTS = HERE / 'shots'; SHOTS.mkdir(exist_ok=True)
CAPTURES = Path(os.environ.get('VOICES_CAPTURES', 'C:/workspace/ds_p2voices_20261124/captures')); CAPTURES.mkdir(exist_ok=True)
STATE, GAMETYPE = 0x8005E7B4, 0x8005E6A4
SCORE, BEATS, FEVER, WINNER, SUBSTEP = 0x8005FBE8, 0x8005F7D8, 0x8005FBB0, 0x8005FB89, 0x8005E7C0
PACKED = 0x8008A318
SFX_ENTRY, SFX_FOUND, SFX_MISS = 0x8002D050, 0x8002D1AC, 0x8002D1F8     # code addresses: not relinked


def log(*a):
    print(*a, flush=True)


def cursor(side):
    return read(0x80096F16 + side * 32, 1)


def steer(index, side):
    """Walk side's cursor to select object `index` with controller 1 (Debug Stage Select steers the rival from pad 1)."""
    from collections import deque
    pos = {v: (r, c) for r, row in enumerate(GRID) for c, v in enumerate(row)}
    unlocked = read(0x80096CCC)
    for _ in range(30):
        cur = cursor(side)
        if cur == index:
            time.sleep(.4)
            return
        q, seen, path = deque([(cur, [])]), {cur}, None
        while q:
            v, route = q.popleft()
            if v == index:
                path = route; break
            r, c = pos[v]
            for key, dr, dc in (('Up', -1, 0), ('Down', 1, 0), ('Left', 0, -1), ('Right', 0, 1)):
                nr, nc = r + dr, c + dc
                while 0 <= nr < 6 and 0 <= nc < 4:
                    t = GRID[nr][nc]
                    if unlocked >> t & 1:
                        if t not in seen:
                            seen.add(t); q.append((t, route + [key]))
                        break
                    nr += dr; nc += dc
        if not path:
            raise RuntimeError(('no grid path', cur, index))
        tap(path[0], .3, 0)
    raise RuntimeError(('cursor failed', side, cursor(side), index))


def regs():
    r = call('read_registers')
    g = r.get('gpr', r)
    return {k.lower().lstrip('$'): int(str(v), 16) for k, v in g.items()}


SLOTS = 0x8006EEE8             # g_SfxSlots: 24 x 8 bytes, +0 voice | 0x8000 (0xFFFF free), +6 the id that played


class Tracer:
    """Execute breakpoints in Sfx_PlayInSlot pause the game; each stop is logged (entry: a0 slot, a1 id, g_SfxSide;
    found branch 8002D1AC: s4 = the id a loaded SFX table entry matched; not-found return 8002D1F8) and resumed."""
    def __init__(self):
        self.events = []

    def arm(self):
        call('breakpoint', action='clear')
        for a in (SFX_ENTRY, SFX_FOUND, SFX_MISS):
            call('breakpoint', action='add', type='execute', address=hex(a))

    def disarm(self):
        call('breakpoint', action='clear')
        if call('get_status').get('state') == 'paused':
            call('continue')

    def service(self, tag='', now=None):
        n = 0
        for _ in range(300):
            st = call('get_status')
            if st.get('state') != 'paused':
                break
            r = regs()
            pc = r.get('pc', 0)
            e = dict(t=now, f=st.get('frame_number'), tag=tag)
            if pc == SFX_ENTRY:
                e.update(at='call', slot=r['a0'] & 0xFFFF, id=hex(r['a1'] & 0xFFFF), ra=hex(r.get('ra', 0)),
                         sp_ra=struct.unpack('<I', rt(r['sp'] + 0x18, 4))[0] if r.get('ra') == 0x8002D2CC else None,
                         side=struct.unpack('<h', raw(0x80080676, 2))[0])
            elif pc == SFX_FOUND:
                e.update(at='found', id=hex(r['s4'] & 0xFFFF))
            elif pc == SFX_MISS:
                e.update(at='miss', id=hex(r['s4'] & 0xFFFF))
            else:
                e.update(at=hex(pc))
            self.events.append(e)
            call('continue')
            n += 1
        return n


OVERRIDE = 0x800527FC          # DEBUG P1 / P2 CPU LEVEL (RAM only; VERSUS's CPU LEVEL box writes P2's)
CURSORS = 0x80096EFC


def p1_cpu_level(level):
    """Options > DEBUG (page 1) > P1 CPU LEVEL = level (row 2 since DEBUG > STAGE SELECT was removed, 2026-11-19), then
    back to the title. P1 is then the CPU in every match of this boot (project rule: P1 CPU at 80 for port tests)."""
    options()
    for _ in range(4):
        tap('Down', .15)
    tap('Cross', .8)
    assert read(0x8009E58C, 1) == 3, read(0x8009E58C, 1)
    options_row(2)
    for _ in range(14):
        if rt(OVERRIDE, 1)[0] == level:
            break
        tap('Right', .3)
    assert rt(OVERRIDE, 1)[0] == level, rt(OVERRIDE, 2).hex()
    for _ in range(6):
        if read(STATE) == 7:
            break
        tap('Triangle', 1.0)
    wait(STATE, 7, 15)
    time.sleep(1)


def sfx_table():
    """g_SfxTable (80080678, 12-byte entries, decomp/main_executable/readable/sfx_lookup.c) in lookup order:
    runs of (vab, first id, last id, count)."""
    n = struct.unpack('<i', raw(0x8006EE98, 4))[0]
    t = raw(0x80080678, 12 * max(0, min(n, 0x6E)))
    runs = []
    for i in range(len(t) // 12):
        vab, prog, sid = struct.unpack_from('<hhH', t, 12 * i)
        if runs and runs[-1][0] == vab:
            runs[-1][2] = hex(sid); runs[-1][3] += 1
        else:
            runs.append([vab, hex(sid), hex(sid), 1])
    return dict(count=n, runs=runs)


def debug_match(p1obj, p1r1, p2obj, p2r1, stage, p2_level=90):
    """One-controller VERSUS (2026-11-19 rounds 6-7; DEBUG > STAGE SELECT is gone): P1 CPU 80 from DEBUG, P1 picks
    p1obj (+R1 variants), then controller 1 steers the CPU P2 to p2obj (+R1), its CPU LEVEL box to p2_level, stage."""
    boot(speed=3)
    p1_cpu_level(80)
    tap('Down', .4); tap('Cross', 1.5)               # Title > VS
    wait(STATE, 13, 20); time.sleep(1.5)
    steer(p1obj, 0)
    for _ in range(p1r1):
        tap('R1', .5, 0)
    tap('Cross', .8); tap('Cross', 1.2)               # P1: dancer, commands; the CPU grows in
    time.sleep(.8)
    steer(p2obj, 1)
    for _ in range(p2r1):
        tap('R1', .5, 0)
    call('take_screenshot', path=str(SHOTS / 'vs_select.png'))
    tap('Cross', 1.0)                                 # the CPU's dancer: command box
    tap('Cross', 1.0)                                 # its difficulty: the CPU LEVEL box
    for _ in range(10):
        lv = rt(CURSORS + 0x20 + 0x1D, 1)[0]
        if lv == p2_level:
            break
        tap('Down' if lv < p2_level else 'Up', .4)
    tap('Cross', .3)
    for _ in range(20):
        if read(0x80096CBC) == 3:
            break
        time.sleep(.3)
    else:
        raise RuntimeError('no stage choice')
    time.sleep(1)
    for _ in range(30):
        if read(0x80096F59, 1) == stage:
            break
        tap('Right', .35)
    assert read(0x80096F59, 1) == stage, read(0x80096F59, 1)
    tap('Cross', .3)
    for _ in range(100):
        if read(STATE) != 13:
            break
        time.sleep(.3)


def debug_mode(args):
    p1obj, p1r1, p2obj, p2r1, stage = (int(x) for x in args[:5])
    force = 'force' in args[5:] or 'both' in args[5:] or 'p1win' in args[5:]
    both = 'both' in args[5:]
    p1win = 'p1win' in args[5:]
    global mode_trace_all
    mode_trace_all = 'traceall' in args[5:]
    tag = '_'.join(args)
    out = dict(mode='debug', args=args, image=os.environ['BAG2CE_CANDIDATE'], endpoint=drv.URL)
    debug_match(p1obj, p1r1, p2obj, p2r1, stage)
    call('set_speed', speed=1)                       # intro at speed 1 (traced), match at 3, result at 1
    t = Tracer()
    out['packed'] = [read(PACKED, 1), read(PACKED + 1, 1)]
    out['game_type'] = read(GAMETYPE, 2)
    out['cpu_override'] = rt(OVERRIDE, 2).hex()
    log('match loading', out)
    states, scores, fever = [], [], []
    call('breakpoint', action='clear')
    clock = []
    clips_seen = []
    t.arm(); armed = 'intro'                         # the intro name calls, then fast through the match
    spu = []
    t0 = time.time(); ended = None
    tag_now = 'match'
    shots = set()
    beats = None
    while time.time() - t0 < 840:
        now = round(time.time() - t0, 2)
        t.service(tag_now, now)
        head = raw(STATE, 0x10)                      # 8005E7B4 state .. 8005E7C0 g_FlowSubStep (one relink shift)
        block = raw(0x8005FB80, 0x70)                # 8005FB89 winner, 8005FBB0 Fever mode, 8005FBE8 scores
        st, sub = struct.unpack_from('<I', head, 0)[0], struct.unpack_from('<I', head, 0xC)[0]
        win, fm = block[0x09], block[0x30]
        s = struct.unpack_from('<ii', block, 0x68)
        if not states or states[-1][1] != st:
            states.append((now, st)); log('state', st, now)
        if st in (15, 19) and force and not win:
            if beats is None:
                beats = read(BEATS, 4)
            if p1win:                                 # P1 wins with Fever: P1 3000 above P2 and the threshold
                thr = beats * 24000 // 256 + 3000
                need = max(s[1] + 3000, thr)
                if s[0] < need:
                    write(SCORE, struct.pack('<i', need))
            elif both:                                  # Fever mode 2: both above the threshold, within 1000
                thr = beats * 24000 // 256 + 3000
                if s[0] < thr or s[1] != max(s[0], thr) + 500:
                    write(SCORE, struct.pack('<ii', max(s[0], thr), max(s[0], thr) + 500))
            else:
                need = max(s[0] + 3000, beats * 24000 // 256 + 3000)
                if s[1] < need:
                    write(SCORE + 4, struct.pack('<i', need))
        tag_now = 'match' if not win else f'st{st}_win{win}_fever{fm}_sub{sub}'
        if st == 19 and now > 8 and 'table_match' not in out:
            out['table_match'] = sfx_table(); log('table', out['table_match'])
        if st == 19 and now > 25 and 'table_match2' not in out:
            out['table_match2'] = sfx_table(); log('table 25s', out['table_match2'])
        if win and 'table_result' not in out:
            out['table_result'] = sfx_table(); log('table at result', out['table_result'])
        if armed == 'intro' and sub >= 30 and now > 1:             # the match proper (sub-step 31 or 32)
            t.disarm(); armed = False; call('set_speed', speed=3); log('intro traced', now)
        if (win or (now > 20 and sub < 30) or mode_trace_all) and not armed:
            call('set_speed', speed=1); t.arm(); armed = True; log('tracing from', now, sub)
            cap = str(CAPTURES / f'{tag}_{int(time.time())}.mp4')
            try:
                out['capture'] = call('capture', action='start', path=cap); log('capture', out['capture'])
            except Exception as e:
                out['capture'] = repr(e)
        if win:                                      # both dancers' current clip (actor +0x154C) through the result
            cl = []
            for side in range(2):
                actor = read(0x80060E30 + side * 8, 4)
                cl.append(struct.unpack('<H', rt(actor + 0x154C, 2))[0] if 0x80000000 <= actor < 0x80200000 else None)
            if not clips_seen or clips_seen[-1][1:] != (sub, cl):
                clips_seen.append((now, sub, cl))
        if armed is True and (not spu or now - spu[-1]['t'] >= .5):
            v = call('get_spu_state', detail='voices')['voices']
            spu.append(dict(t=now, sub=sub, on=[(x['voice'], x['start_address'], x['adsr_volume'], x['endx'])
                                               for x in v if x['adsr_volume'] > 0 and not x['endx']]))
        if not fever or fever[-1][1:] != (st, fm, win, sub):
            fever.append((round(time.time() - t0, 1), st, fm, win, sub)); log('phase', fever[-1])
            if win and tag_now not in shots and len(shots) < 12:
                shots.add(tag_now); call('take_screenshot', path=str(SHOTS / f'{tag}_{tag_now}.png'))
        scores.append(s)
        if len(scores) % 25 == 0:                     # beat clock vs the XA clock (Match_UpdateFrame compares them)
            xa = raw(0x8008A34C, 0x10)
            clock.append(dict(t=now, beat=read(0x8005F7C0, 2), total=read(0x8005FCA2, 2), first=read(0x8005FB5A, 2),
                              xa_pos=hex(struct.unpack_from('<I', xa, 0)[0]), xa_track=struct.unpack_from('<i', xa, 4)[0],
                              xa_clock=struct.unpack_from('<i', xa, 8)[0], xa_start=hex(struct.unpack_from('<I', xa, 12)[0]),
                              wait=read(0x8005F7C4, 2), started=read(0x8005F7C8, 2), sub=sub))
            if len(clock) % 4 == 1:
                log('clock', clock[-1])
        if len(scores) > 300 and scores[-1] == scores[-300] and st == 19 and not win and 'stall' not in out:
            out['stall'] = dict(t=now, scores=s, sub=sub)     # the match stopped scoring: record what is on screen
            call('take_screenshot', path=str(SHOTS / f'{tag}_stall.png')); log('STALL', out['stall'])
            out['stall']['pc'] = call('get_status'); out['stall']['regs'] = regs()
            out['stall']['cdrom'] = call('get_cdrom_state', detail='basic')
            probe = []                                # does the VSync callback (8001ED0C) still run?
            for _ in range(3):
                probe.append(dict(frame=call('get_status').get('frame_number'), vsync_count=read(0x8005E7B0, 4),
                                  xa_clock=read(0x8008A354, 4, True), xa_track=read(0x8008A350, 2), fade=read(0x8008A348, 2)))
                time.sleep(1)
            out['stall']['probe'] = probe; log('probe', probe)
            epc = out['stall']['regs'].get('cop0_epc', 0)
            if 0x80000000 <= epc < 0x80200000:          # the code that trapped (cause 9 = break: a /0 guard)
                out['stall']['epc_code'] = rt((epc - 0x100) & ~3, 0x180).hex()
                out['stall']['epc_dis'] = call('disassemble', address=hex((epc - 0x40) & ~3), count=40)
                log('epc', hex(epc), 'cause', hex(out['stall']['regs'].get('cop0_cause', 0)))
            linked = drv.R.linked(0x8008A354, drv.EXE)
            call('breakpoint', action='add', type='write', address=hex(linked))
            writes = []
            for _ in range(30):
                st2 = call('get_status')
                if st2.get('state') == 'paused':
                    r = regs(); writes.append(dict(pc=hex(r['pc']), ra=hex(r['ra']))); call('continue')
                    if len(writes) >= 5: break
                time.sleep(.2)
            call('breakpoint', action='clear')
            if call('get_status').get('state') == 'paused':
                call('continue')
            out['stall']['xa_clock_writes'] = writes; log('xa clock writes', writes)
            break
        if len(scores) % 100 == 0:                    # hang check: the frame counter must move
            fr = call('get_status').get('frame_number')
            if out.get('_last_frame') == fr:
                out['hang'] = dict(t=now, frame=fr, status=call('get_status'))
                call('take_screenshot', path=str(SHOTS / f'{tag}_hang.png')); log('HANG', out['hang'])
                break
            out['_last_frame'] = fr
        if len(states) > 1 and st in (7, 13):
            ended = st
            break
        time.sleep(.1)
    t.disarm()
    if armed is True:
        try:
            call('capture', action='stop')
        except Exception as e:
            log('capture stop', e)
    out['spu'] = spu
    call('take_screenshot', path=str(SHOTS / f'debug_end_{tag}.png'))
    out['clock'] = clock
    out['result_clips'] = clips_seen
    log('result clips', clips_seen[:40])
    out.update(states=states, fever=fever, last_scores=scores[-5:], ended=ended, events=t.events)
    ids = {}
    for e in t.events:
        if e['at'] == 'call':
            ids[e['id']] = ids.get(e['id'], 0) + 1
    out['call_counts'] = ids
    out['misses'] = [e for e in t.events if e['at'] == 'miss']
    out['result_phase'] = [e for e in t.events if e['tag'] != 'match']
    (HERE / f'vs_{tag}.json').write_text(json.dumps(out, indent=1) + '\n', newline='\n')
    log('calls', ids)
    log('misses', out['misses'])
    log('result phase', out['result_phase'][:80])
    log('fever', fever)


def vsshot_mode(args):
    """VERSUS screen pictures: P1 P1OBJ (+R1), P2 P2OBJ (+R1), stage STAGE; screenshots every 0.4 s for 9 s after the
    stage is chosen (the VS portrait screen), with the packed bytes and the portrait rows read."""
    p1obj, p1r1, p2obj, p2r1, stage = (int(x) for x in args[:5])
    tag = 'vs_' + '_'.join(args)
    debug_match(p1obj, p1r1, p2obj, p2r1, stage)
    t0 = time.time(); k = 0; seen = []; recs = {}
    while time.time() - t0 < 9:
        call('take_screenshot', path=str(SHOTS / f'{tag}_{k:02d}.png')); k += 1
        if 3 <= k <= 8:                               # the VS screen: VRAM portrait pages and the TimTable records
            r = call('read_vram_region', x=512, y=0, width=512, height=512)
            import shutil
            shutil.copy(r['output_path'], SHOTS / f'{tag}_vram{k}.png')
            recs[k] = dict(p1=rt(0x800562CC, 0x120).hex(), p2=rt(0x8005644C, 0xC0).hex())
        lp = rt(0x8005F600, 0x80)                     # LoadPortraits [2][32] (linked, p2voices-3)
        seen.append(dict(t=round(time.time() - t0, 1), state=read(STATE), packed=[read(PACKED, 1), read(PACKED + 1, 1)],
                         slots=[struct.unpack_from('<2H', lp, 50), struct.unpack_from('<2H', lp, 0x40 + 50)]))
        time.sleep(.4)
    (HERE / f'{tag}.json').write_text(json.dumps(dict(seen=seen, records=recs), indent=1) + '\n', newline='\n')
    log('vsshot', seen[:3], '...', seen[-1])


def pause_mode(args):
    """READY/GO under the pause menu on a ported stage: VERSUS P1OBJ (+R1) v P2OBJ (+R1) on STAGE; Start is pressed
    when the XA clock is inside the BAG1 banner window (the last beats before the first one, Bag1Stage_ReadyGoDraw),
    screenshots while paused, then Start (RETRY: BAG2's pause menu has no continue) and pictures of the retried intro's
    banner window. Logs the pause flag, the XA
    clock and the first beat time throughout."""
    p1obj, p1r1, p2obj, p2r1, stage = (int(x) for x in args[:5])
    delay = int(args[5]) if len(args) > 5 else 0        # extra ticks into the window before pausing
    tag = 'pause_' + '_'.join(args)
    debug_match(p1obj, p1r1, p2obj, p2r1, stage)
    call('set_speed', speed=1)
    log_ = []
    def sample(note=''):
        bt = struct.unpack('<5h', raw(0x8005F7E0, 10))
        xa = read(0x8008A354, 4, True)
        log_.append(dict(t=round(time.time() - t0, 2), note=note, paused=read(0x8005FC07, 1), xa=xa,
                         remaining=bt[0] - xa, window=bt[4] - bt[0], state=read(STATE)))
        return log_[-1]
    t0 = time.time()
    while time.time() - t0 < 60:
        s = sample()
        if s['window'] > 0 and 0 < s['remaining'] <= s['window'] - delay:
            break
        time.sleep(.05)
    tap('Start', .3)
    for k in range(6):
        s = sample('paused'); call('take_screenshot', path=str(SHOTS / f'{tag}_paused{k}.png')); time.sleep(.5)
    tap('Start', .1)                                   # the menu's RETRY (cursor 0): the match restarts with its intro
    shown = 0
    for k in range(80):
        s = sample('retry')
        if s['window'] > 0 and 0 < s['remaining'] <= s['window'] and shown < 8:
            call('take_screenshot', path=str(SHOTS / f'{tag}_retry{shown:02d}.png')); shown += 1
        time.sleep(.25)
    (HERE / f'{tag}.json').write_text(json.dumps(log_, indent=1) + '\n', newline='\n')
    log('pause', [x for x in log_ if x['note'] == 'paused'], 'retry window samples', sum(1 for x in log_ if x['note'] == 'retry' and 0 < x['remaining'] <= x['window']))


def onep_mode(args):
    """Ordinary 1P campaign: P1 CPU 80 (DEBUG), Title > ONE PLAYER, select object OBJ (+R1 presses), commands; the first
    campaign match loads and runs. Logs the SFX table (P1's bank and the CPU rival's) and the state for 40 s."""
    obj, r1 = int(args[0]), int(args[1])
    tag = 'onep_' + '_'.join(args)
    out = dict(mode='onep', args=args, image=os.environ['BAG2CE_CANDIDATE'])
    boot(speed=3)
    p1_cpu_level(80)
    for _ in range(12):
        if read(STATE) == 13:
            break
        tap('Cross', 1.2)
    wait(STATE, 13, 20); time.sleep(1.5)
    out['game_type'] = read(GAMETYPE, 2)
    steer(obj, 0)
    for _ in range(r1):
        tap('R1', .5, 0)
    tap('Cross', .8); tap('Cross', 1.2)
    states, t0 = [], time.time()
    while time.time() - t0 < 120:
        st = read(STATE)
        if not states or states[-1][1] != st:
            states.append((round(time.time() - t0, 1), st)); log('state', st)
        if st == 19 and time.time() - t0 > 5 and 'table' not in out and struct.unpack_from('<I', raw(STATE, 0x10), 0xC)[0] >= 30:
            time.sleep(5)
            out['table'] = sfx_table(); log('table', out['table'])
            out['packed'] = [read(PACKED, 1), read(PACKED + 1, 1)]
            call('take_screenshot', path=str(SHOTS / f'{tag}_match.png'))
            break
        time.sleep(.3)
    time.sleep(20)
    out['state_after_20s'] = read(STATE)
    out['states'] = states
    call('take_screenshot', path=str(SHOTS / f'{tag}_later.png'))
    (HERE / f'{tag}.json').write_text(json.dumps(out, indent=1) + '\n', newline='\n')
    log('onep', out)


if __name__ == '__main__':
    mode = sys.argv[1]
    {'debug': debug_mode, 'onep': onep_mode, 'vsshot': vsshot_mode, 'pause': pause_mode}[mode](sys.argv[2:])
