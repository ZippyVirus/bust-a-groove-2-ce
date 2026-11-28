"""Retail camera shots, live (2026-11-25): every shot change with frame, event and shot id, on Shorty's stage and on
Heat's stage. Checks are named after RUNTIME_CHECKS.md (C*).

    python trace_camera.py <tag> shorty|heat

shorty: 1P, route-table fixture (first opponent Shorty, stage 5), Heat NORMAL, no input; near the end of the song
        (beat >= 290) P1's score (8005FBE8) is set high so P1 wins, to reach the result shot and Fever Time
        (controlled input, data only; recorded in the log).
heat:   VS, P1 Heat vs P2 Kitty-N on Heat's stage (stage 0), no input (a draw: the draw reset C20).
Shot id: the path pointer 8005E4A0 is mapped to its slot in the stage list (stage +0xA0 count, +0xA4 index) or the
shared list (*8005E668), as RUNTIME_CHECKS.md section 0 describes.
"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / 'vanilla_lifecycle_20261125' / 'runtime'))
from events import *

tag, which = sys.argv[1], sys.argv[2]
OUT = HERE / 'out' / tag
OUT.mkdir(parents=True, exist_ok=True)
open_log(OUT / 'events.jsonl')


def s16(a): return rd(a, 2, signed=True)


def slot_of(path):
    st = rd(0x8008A2C8)
    if st:
        cnt, idx = rd(st + 0xA0), rd(st + 0xA4)
        if 0 < cnt < 64 and idx:
            words = [int.from_bytes(mem(idx, 4 * cnt)[4 * i:4 * i + 4], 'little') for i in range(cnt)]
            if path in words:
                return words.index(path)
    L = rd(0x8005E668)
    if L:
        cnt, idx = rd(L), rd(L + 4)
        if 0 < cnt < 64 and idx:
            words = [int.from_bytes(mem(idx, 4 * cnt)[4 * i:4 * i + 4], 'little') for i in range(cnt)]
            if path in words:
                return 0x100 + words.index(path)
    return None


def cam(r=None):
    return dict(step=rd(0x8005E7BC), beat=s16(0x8005F7C0), turn=rd(0x8005FB4A, 1), left=s16(0x8005FB48),
                mode=rd(0x8005E520), path=f'{rd(0x8005E4A0):08X}', slot=slot_of(rd(0x8005E4A0)), intro=rd(0x8005E4CC),
                scale=s16(0x8005E49C), owner=rd(0x8005E525, 1), event=rd(0x8005E3E8, 1, signed=True),
                dist=s16(0x8005E548), quarter=rd(0x8005E4C4, 1), rail=f'{rd(0x8005E414):08X}',
                shorty_step=rd(0x801E4365, 1) if which == 'shorty' else None,
                tunnel=rd(0x801E67D8, 1) if which == 'shorty' else None)


def p_args(*ns):
    return lambda r: {n: f"{r[n]:08X}" for n in ns} | dict(a0_slot=slot_of(r['a0'])) | cam()


def p_slot(r):
    return dict(shot=r['a0'], a1=f"{r['a1']:08X}", ra=f"{r['ra']:08X}") | cam()


POINTS = lambda: [
    Point(0x80013F00, 'C1_intro', p_args('a0', 'a1', 'a2'), max_hits=5),
    Point(0x80014328, 'C3_play_slot', p_slot, max_hits=300),
    Point(0x800166EC, 'C4_play_window', p_args('a0', 'a2', 'a3', 'ra'), max_hits=100),
    Point(0x80013694, 'C5_start_dance', lambda r: cam(), max_hits=5),
    Point(0x80014F54, 'C6_blend', lambda r: dict(a0=r['a0'], ra=f"{r['ra']:08X}") | cam(), max_hits=200),
    Point(0x8001452C, 'C8_start_track', lambda r: dict(a0=r['a0'], ra=f"{r['ra']:08X}") | cam(), max_hits=200),
    Point(0x80013A94, 'C11_presolo_arm', lambda r: cam(), max_hits=100),
    Point(0x800160D4, 'C12_orbit_cut', lambda r: dict(a0=r['a0'], ra=f"{r['ra']:08X}") | cam(), max_hits=100),
    Point(0x80018584, 'C13_flash', lambda r: cam(), max_hits=100),
    Point(0x80013CAC, 'C14_section_shot', lambda r: cam() | dict(prev_turn=rd(0x8005E41C, 1)), max_hits=200),
    Point(0x80013C10, 'C15_stage_event', lambda r: cam() | dict(cue=rd(0x8005FB46, 1), type=rd(0x8005FBA8, 1),
                                                               slot_req=rd(0x8005FBA1, 1), len=s16(0x8005FBAA)), max_hits=50),
    Point(0x8001841C, 'C16_end_event', lambda r: cam(), max_hits=50),
    Point(0x80018434, 'C16b_end_event', lambda r: cam(), max_hits=50),
    Point(0x80013CD8, 'C19_result_shot', lambda r: cam() | dict(winner=rd(0x8005FB89, 1)), max_hits=5),
    Point(0x800156B8, 'C20_draw_reset', lambda r: cam(), max_hits=5),
    Point(0x80099168, 'C23_fever_start', lambda r: cam(), max_hits=5),
    Point(0x80015B78, 'C24_fever_shot', lambda r: dict(a0=r['a0']) | cam(), max_hits=100),
    Point(0x80015B90, 'C24b_fever_shot', lambda r: dict(a0=r['a0']) | cam(), max_hits=100),
    Point(0x80015A4C, 'C25_fever_finale', lambda r: cam(), max_hits=5),
    Point(0x80015A68, 'C25b_fever_finale', lambda r: cam(), max_hits=5),
]
SHORTY_POINTS = lambda: [Point(0x801DB5B8, 'C26_tunnel_on', lambda r: cam(), max_hits=5),
                         Point(0x801DB638, 'C26_tunnel_off', lambda r: cam(), max_hits=5)]


def run_until(cond, seconds, on_frame=None):
    t0 = time.monotonic()
    if paused(): call('continue')
    while time.monotonic() - t0 < seconds:
        if paused():
            handle_hit(OUT); call('continue'); continue
        if on_frame: on_frame()
        if cond(): return True
        time.sleep(.1)
    return False


def main():
    emit('setup', which=which, disc=str(CUE), md5=BIN_MD5, port=PORT)
    boot(speed=3)
    if which == 'shorty':
        to_select(0)
        for r in range(4):
            wr(0x800526AC + 17 * r, bytes([5]))
        emit('fixture_route_table')
        tap('Cross', 1.5); tap('Cross', .5)
        want_state = 15
    else:
        to_select(1)
        for b, slot in (('Down', 1), ('Down', 1), ('Cross', 1), ('Cross', 1), ('Cross', 0), ('Cross', 0)):
            tap(b, .6, slot)
        time.sleep(2)
        call('breakpoint', action='add', type='execute', address='0x80031E30')   # armed before the stage choice
        tap('Cross', .2)                                    # stage ring starts on HEAT
        want_state = 19
    # arm as soon as Game Flow is in (state want_state) and the stage overlay is installed
    for _ in range(900):
        st = rd(0x8008A2C8)
        if state() == want_state and st and rd(st, 1) == (5 if which == 'shorty' else 0) and rd(0x8005E7B8) == 0 \
                and rd(0x8005E7BC) >= 2:
            break
        time.sleep(.1)
    for a in (0x8005E548,):
        watch_write(a)
    arm(POINTS() + (SHORTY_POINTS() if which == 'shorty' else []))
    emit('armed', **cam())
    call('set_speed', speed=3)
    poked = {'done': False}

    def score_poke():
        if which == 'shorty' and not poked['done'] and rd(0x8005E7BC) == 3 and s16(0x8005F7C0) >= 290:
            wr(0x8005FBE8, (90000).to_bytes(4, 'little'))
            poked['done'] = True
            emit('fixture_score_poke', p1_score=rd(0x8005FBE8), p2_score=rd(0x8005FBEC), **cam())
    # whole song, results, Fever if it comes, until the match leaves the result/Fever steps
    run_until(lambda: rd(0x8005E7BC) >= 8 or rd(0x8005E7B8) == 2, 900, score_poke)
    emit('song_done', **cam(), fever_mode=rd(0x8005FBB0, 1), winner=rd(0x8005FB89, 1))
    run_until(lambda: rd(0x8005E7B8) == 2 or state() not in (15, 19), 300)
    emit('end', state=state(), **cam())


if __name__ == '__main__':
    try:
        main()
    finally:
        try:
            call('breakpoint', action='clear'); call('continue')
        except Exception:
            pass
