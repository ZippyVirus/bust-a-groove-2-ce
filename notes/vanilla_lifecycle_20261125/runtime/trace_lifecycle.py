"""Retail lifecycle trace: select -> load -> match -> pause/RETRY -> pause/QUIT -> menu, on Shorty's stage (2026-11-25).

    python trace_lifecycle.py <tag> [1p|vs|practice]

Cold boot of the UNTOUCHED USA disc (vdrv.py). Checks are named after RUNTIME_CHECKS.md (R*, M*, S*, T*, V*).
1p:   Character Select with the route-table fixture (node 0 of every route = 5, data at 800526AC; the code path is
      the ordinary first-opponent read), Heat NORMAL, Shorty's stage. Pause -> RETRY, then pause -> QUIT.
vs:   2 PLAYER GAME, P1 Heat, P2 Shorty (no fixture). Exit through the VS menu.
practice: PRACTICE, stage ring to Shorty's stage.
Writes runtime/out/<tag>/events.jsonl, RAM dumps at selected hits (git-ignored) and screenshots.
"""
import hashlib, json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from events import *

tag = sys.argv[1]
mode = sys.argv[2] if len(sys.argv) > 2 else '1p'
OUT = HERE / 'out' / tag
OUT.mkdir(parents=True, exist_ok=True)
open_log(OUT / 'events.jsonl')
CODE_END = 0x801E41A0                      # Shorty overlay: code/const below, run-time variables above (tunnel trace)
E242 = Path('C:/workspace/vanilla-render-20261125/notes/vanilla_stage_render_20261125/bin/e242_0.bin').read_bytes()
SLUS = Path('C:/Bust a Groove 2 CE/extracted/USA/SLUS_011.59').read_bytes()


def sha(b):
    return hashlib.sha256(b).hexdigest()


def shot(name):
    call('take_screenshot', path=str(OUT / f'{name}.png'))


def w(a): return f'{rd(a):08X}'


# ---- probes (run at a breakpoint; r = registers) -----------------------------------------------------------
def p_mode(r):  return dict(mode=rd(0x80060CC4, 1), next=rd(0x80060CC0))
def p_scene(r): return {k: w(a) for k, a in (('8008A310', 0x8008A310), ('8008A314', 0x8008A314), ('8008A304', 0x8008A304))} | dict(stage=rd(0x8008A308, 1), p1=rd(0x8008A318, 1), p2=rd(0x8008A319, 1), game_type=rd(0x8005E6A4, 2))
def p_tables(r):
    return {f'{t:08X}[5]': w(t + 20) for t in (0x80052F10, 0x80052F44, 0x80052F78, 0x80055F98)}
def p_head(r):  return dict(dst=f"{r['a1']:08X}", head=mem(r['a1'], 16).hex())
def p_init(r):  return dict(flag_67D8=rd(0x801E67D8, 1), heap8008A300=w(0x8008A300), a0=f"{r['a0']:08X}", v0=f"{r['v0']:08X}")
def p_sp(r):    return dict(sp=f"{r['sp']:08X}")


def p_after_install(name, base, payload):
    def f(r):
        got = mem(base, len(payload))
        return dict(equal_payload=got == payload, sha=sha(got)[:16], first=got[:8].hex())
    return f


LOAD_POINTS = lambda: [
    Point(0x8002A7B0, 'M1_state33_load', p_mode),
    Point(0x8002A700, 'M2_mode_archive_load', p_sp),
    Point(0x8002A76C, 'M3_overlay_install', p_sp, dump=True),
    Point(0x8001F834, 'M4_after_zero_loop', lambda r: dict(s1=f"{r['s1']:08X}")),
    Point(0x8002A7D0, 'M6_next_state', lambda r: dict(a0=r['a0'])),
]
def p_arch(r):
    toc = rd(0x8005E7F0)
    e = r['a0']
    return dict(entry=e, dst=f"{r['a1']:08X}", size=rd(toc + 8 + e * 8 + 4) if toc and e < 400 else None,
                ra=f"{r['ra']:08X}")


def p_inst(r):
    return dict(src=f"{r['a0']:08X}", dst=f"{r['a1']:08X}", hdr=mem(r['a0'], 12).hex(), ra=f"{r['ra']:08X}")


# Callee entries: arguments are final there (a breakpoint ON a jal shows stale a0/a1: delay slot / load delay).
CALLEE_POINTS = lambda: [
    Point(0x8001F5E8, 'ARCH_Archive_StartRead', p_arch, max_hits=400),
    Point(0x8001F7E0, 'INST_Overlay_Install', p_inst, max_hits=50),
]
SCENE_POINTS = lambda: [
    Point(0x80096574, 'S1_scene_request', p_scene),
    Point(0x800328A4, 'S8_stage_build', lambda r: dict(a1=f"{r['a1']:08X}", a2=f"{r['a2']:08X}",
                                                         stage_ovl=p_after_install('', 0x801DB1B8, E242[12:])(r))),
    Point(0x80031E30, 'S10_stage_init', p_init, dump=True),
]
FIRST_FRAME = lambda: [
    Point(0x80013644, 'S11_first_update', lambda r: dict(phase=rd(0x8005E7B8), so=w(0x8008A2C8)), once=True),
    Point(0x80029F04, 'R7_stage_draw_sp', p_sp, once=True),
    Point(0x80029D4C, 'R8_dancer_draw_sp', p_sp, once=True),
]


def stage_code_equal():
    n = CODE_END - 0x801DB1B8
    return mem(0x801DB1B8, n) == E242[12:12 + n]


def stage5_running():
    st = rd(0x8008A2C8)
    return state() in (15, 19, 23) and rd(0x8005E7B8) == 1 and st and rd(st, 1) == 5


def main():
    pid = ensure_emulator()
    emit('setup', mode=mode, disc=str(CUE), md5=BIN_MD5, port=PORT, pid=pid, emulator=str(DS))
    boot(speed=2)
    # R1: Game_Main entry sp
    arm([Point(0x8001E840, 'R1_game_main_entry', lambda r: dict(sp=f"{r['sp']:08X}",
                                                               w80038320=w(0x80038320)), once=True)])
    pump(lambda: 0x8001E840 not in ARMED, 60)           # R1 hit (it disarms itself)
    call('breakpoint', action='clear')
    emit('static_state', state_table=[w(0x8004F778 + 4 * i) for i in range(34)],
         mode_entries=list(mem(0x80052CBC, 12)), tables=p_tables(None), exe_text_equal=exe_check()[0])
    for a in (0x80052F24, 0x80052F58, 0x80052F8C, 0x80055FAC):          # R5: index-5 words of the callback tables
        watch_write(a)
    arm(LOAD_POINTS() + CALLEE_POINTS())
    item = {'1p': 0, 'vs': 1, 'practice': 2}[mode]
    # to the select screen with the load points armed (state 33 -> entry 5)
    t0 = time.monotonic()
    while state() != 13 and time.monotonic() - t0 < 180:
        if paused():
            handle_hit(OUT); call('continue'); continue
        if state() == 7:
            time.sleep(.6)
            for _ in range(item):
                tap('Down', .3)
            tap('Cross', .3)
            for _ in range(30):
                if paused() or state() != 7:
                    break
                time.sleep(.2)
        elif state() != 13 and state() != 33 and state() != 12:
            tap('Start', .8)
        time.sleep(.1)
    while paused():
        handle_hit(OUT); call('continue')
    time.sleep(2); shot('select')
    emit('at_select', state=state())
    if mode == '1p':
        before = mem(0x800526AC, 68)
        for r in range(4):
            wr(0x800526AC + 17 * r, bytes([5]))
        emit('fixture_route_table', before=before.hex(), after=mem(0x800526AC, 68).hex())
        inputs = [(0.5, 'Cross', 0), (2.0, 'Cross', 0)]
    elif mode == 'vs':
        inputs = select_vs_inputs()
    else:
        inputs = practice_inputs()
    arm([Point(0x8008FC54, 'M5_select_request', lambda r: dict(s1=r['s1'], s2=r['s2'], s3=r['s3']))])
    arm(LOAD_POINTS() + SCENE_POINTS() + CALLEE_POINTS())
    ok = pump(stage5_running, 300, inputs, OUT)
    emit('match_running', ok=ok, state=state(), stage=rd(rd(0x8008A2C8), 1) if rd(0x8008A2C8) else None,
         stage_id_8008A308=rd(0x8008A308, 1), tables=p_tables(None), stage_code_equal=stage_code_equal())
    disarm()
    arm(FIRST_FRAME())
    pump(lambda: not ARMED, 30, (), OUT)
    disarm()
    # wait for the DANCE step (g_FlowStep 8005E7BC = 3), then R9: min sp in Mesh_Draw over one frame
    if paused(): call('continue')
    t0 = time.monotonic()
    while rd(0x8005E7BC) != 3 and time.monotonic() - t0 < 120:
        time.sleep(.5)
    emit('dance_step', step=rd(0x8005E7BC), shorty_step=rd(0x801E4365, 1))
    time.sleep(3)
    min_sp = mesh_draw_min_sp()
    emit('R9_mesh_draw_min_sp', **min_sp)
    shot('match')
    retry_and_quit()
    emit('end', state=state())


def mesh_draw_min_sp():
    """Every Mesh_Draw entry (80029588; a mid-block PC such as 80029590 is not reliable under the recompiler) during
    one frame, between two Exe_FrameUpdateB entries; sp after the prologue = sp at entry - 0x848."""
    if paused(): call('continue')
    call('breakpoint', action='add', type='execute', address='0x80029588')
    sps, ras = [], {}
    f0 = None
    while True:
        if paused(): call('continue')
        while not paused(): time.sleep(.003)
        r = regs()
        f = call('get_status')['frame_number']
        f0 = f if f0 is None else f0
        if f > f0 + 1:                     # two whole frames of Mesh_Draw calls
            break
        sps.append(r['sp'] - 0x848); ras[f"{r['ra']:08X}"] = ras.get(f"{r['ra']:08X}", 0) + 1
        if len(sps) > 3000:
            break
    call('breakpoint', action='clear')
    call('continue')
    return dict(calls=len(sps), min_sp=f'{min(sps):08X}' if sps else None, max_sp=f'{max(sps):08X}' if sps else None,
                callers=ras)


def retry_and_quit():
    """Pause -> RETRY (T1-T4), let it restart, pause -> QUIT (T5, T6)."""
    for a in (0x80052F24, 0x80052F58, 0x80052F8C, 0x80055FAC):
        watch_write(a)
    arm([Point(0x8009761C, 'T1_retry', lambda r: dict(fc92=rd(0x8005FC92, 1))),
         Point(0x80032234, 'T2_retry_stage_init', p_init),
         Point(0x8001F5E8, 'T3_archive_read', lambda r: dict(a0=r['a0']), max_hits=20),
         Point(0x8001F7E0, 'T3_overlay_install', lambda r: dict(a0=f"{r['a0']:08X}", a1=f"{r['a1']:08X}")),
         Point(0x80096574, 'T3_scene_request_step1', p_scene),
         Point(0x8009659C, 'T3_prepare_step3', lambda r: dict(fc92=rd(0x8005FC92, 1), flag_67D8=rd(0x801E67D8, 1))),
         Point(0x80096668, 'T4_retry_flag_clear', lambda r: dict(fc92=rd(0x8005FC92, 1)))])
    emit('before_pause', flag_67D8=rd(0x801E67D8, 1), step=rd(0x801E4365, 1))
    if paused(): call('continue')
    for _ in range(5):
        tap('Start', 1.0)
        if rd(0x8005FC07, 1):
            break
    shot('pause_menu')
    emit('pause_menu', pause_active_8005FC07=rd(0x8005FC07, 1), flow_step=rd(0x8005E7BC))
    # the menu is read from the screenshot; RETRY is assumed one row down (checked by T1 firing)
    # pause menu: g_PauseChoice 8005FC08 = 0 RETRY (default), 1 QUIT (match_lifecycle_retail.c)
    emit('pause_choice', choice=rd(0x8005FC08, 1))
    t4 = ARMED[0x80096668]
    pump(lambda: t4.hits >= 1, 90, [(0.5, 'Cross', 0)], OUT)        # T4 = Match_Prepare step 3 finished the retry
    emit('after_retry', state=state(), phase=rd(0x8005E7B8), flag_67D8=rd(0x801E67D8, 1), step=rd(0x801E4365, 1),
         stage_code_equal=stage_code_equal(), so=w(0x8008A2C8))
    disarm()
    if paused(): call('continue')
    time.sleep(2); shot('after_retry')
    arm([Point(0x80097664, 'T5_quit', p_mode)] + LOAD_POINTS() + CALLEE_POINTS())
    t0 = time.monotonic()
    while rd(0x8005E7BC) != 3 and time.monotonic() - t0 < 120:
        time.sleep(.5)
    time.sleep(3)
    for _ in range(5):
        tap('Start', 1.0)
        if rd(0x8005FC07, 1):
            break
    shot('pause_menu2'); emit('pause_menu2', pause_active_8005FC07=rd(0x8005FC07, 1))
    pump(lambda: state() not in (15, 19, 23, 33) and rd(0x8005E7B8) != 99, 120, [(0.5, 'Down', 0), (1.2, 'Cross', 0)], OUT)
    st = rd(0x8008A2C8)
    emit('after_quit', state=state(), so=f'{st:08X}', so_first_words=mem(st, 16).hex() if st else None,
         stage_slot_code_still_shorty=stage_code_equal(),
         p1_slot=mem(0x801CC510, 16).hex(), tables=p_tables(None))
    disarm(); call('continue'); time.sleep(2); shot('menu_after_quit')


def select_vs_inputs():
    """2 PLAYER select (retail layout read from screenshots): P2 starts on Comet; Down, Left, Left = Shorty (the girl
    icon); P1 stays on Heat; NORMAL for both; VS Stage Select ring from HEAT: Heat, Comet, Shorty -> two Rights."""
    t, seq = 0.5, []
    for b, slot in (('Down', 1), ('Left', 1), ('Left', 1), ('Cross', 1), ('Cross', 1), ('Cross', 0), ('Cross', 0)):
        seq.append((t, b, slot)); t += 0.8
    t += 1.5
    for b in ('Right', 'Right', 'Cross'):
        seq.append((t, b, 0)); t += 0.8
    return seq


def practice_inputs():
    raise NotImplementedError


def exit_match():
    raise NotImplementedError


if __name__ == '__main__':
    try:
        main()
    finally:
        try:
            call('breakpoint', action='clear'); call('continue')
        except Exception:
            pass
