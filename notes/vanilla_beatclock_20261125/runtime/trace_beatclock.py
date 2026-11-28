"""Retail beat clock, live (2026-11-25): XA start -> VSync clock -> beats/bars -> judgement, through song end,
CONTINUE, pause (no resume), RETRY and an early RETRY. Checks are named after RUNTIME_CHECKS.md (X*, P*, R*, E*).

    python trace_beatclock.py <tag>

Cold boot of the untouched USA disc; 1P with the route-table fixture (node 0 of every route = 5: Shorty's stage,
track 5) as in the lifecycle trace; Heat, NORMAL; no input during play, so P1 loses.
Match 1 plays to its end (X1..X13, E1..E4), then CONTINUE (START in the countdown) -> match 2 (R2..R7 path via
80096D70); in match 2 pause during the dance, wait > 3 s (P1..P3), RETRY -> match 3; in match 3 pause and RETRY
within 1 s (fade still running); then QUIT.
"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / 'vanilla_lifecycle_20261125' / 'runtime'))
from events import *

tag = sys.argv[1]
OUT = HERE / 'out' / tag
OUT.mkdir(parents=True, exist_ok=True)
open_log(OUT / 'events.jsonl')


def s16(a): return rd(a, 2, signed=True)


def snap(r=None):
    return dict(clock=rd(0x8008A354, 4, signed=True), vbl=rd(0x8005E7B0), step=rd(0x8005E7BC), phase=rd(0x8005E7B8),
                beat=s16(0x8005F7C0), ahead=s16(0x8005FBDA), bar=s16(0x8005FB74), judged=rd(0x8005FC01, 1),
                track=s16(0x8008A350), wait=rd(0x8005F7C4), cur=f'{rd(0x8008A34C):08X}', start=f'{rd(0x8008A358):08X}',
                fade=rd(0x8008A331, 1), xflags=rd(0x8008A348, 2), vsync=rd(0x8005E6CC), pause=rd(0x8005FC07, 1),
                retry=rd(0x8005FC92, 1), finished=rd(0x8005FC02, 1))


def p_xa_play(r):  return dict(a0=r['a0'], a1=r['a1'], ra=f"{r['ra']:08X}", stage=rd(0x8008A308, 1)) | snap()
def p_beat(r):     return dict(old=r.get('t3'), bt_old=rd(0x8005F7E0 + 2 * (r.get('t3') or 0), 2)) | snap()
def p_snap(r):     return snap()


BEAT_POINTS = lambda: [
    Point(0x80035760, 'X1_Xa_Play', p_xa_play, max_hits=20),
    Point(0x80098818, 'X3_step0to1_tick0', p_snap, max_hits=10),
    Point(0x80098858, 'X5_step1to2', p_snap, max_hits=10),
    Point(0x80098888, 'X8_step2to3', p_snap, max_hits=10),
    Point(0x8009A308, 'X7_bar_start', p_snap, max_hits=400),
    Point(0x8009ADA4, 'X9_FinishBar_P1', p_snap, max_hits=400),
    Point(0x8009ADBC, 'X9_FinishBar_P2', p_snap, max_hits=400),
    Point(0x800988C0, 'X11_step3to4', p_snap, max_hits=10),
    Point(0x80035B44, 'X12_Xa_StopNow_length', lambda r: dict(ra=f"{r['ra']:08X}") | snap(), max_hits=10),
    Point(0x80098F28, 'X13_match_finished', p_snap, max_hits=10),
    Point(0x80035A34, 'X14_CdlGetlocL', p_snap, max_hits=3),
    Point(0x800974C0, 'P1_pause_fade', p_snap, max_hits=10),
    Point(0x80035B78, 'P3_fade_end_stop', p_snap, max_hits=10),
    Point(0x8009761C, 'R1_retry', p_snap, max_hits=10),
    Point(0x8009649C, 'R2_xa_stop', p_snap, max_hits=10),
    Point(0x80096604, 'R4_chart_load', lambda r: dict(a0=r['a0']) | snap(), max_hits=10),
    Point(0x80096680, 'R6_prepare_done', p_snap, max_hits=10),
    Point(0x80096768, 'C1_continue', p_snap, max_hits=10),
    Point(0x80096D70, 'C2_continue_reset', p_snap, max_hits=10),
    Point(0x80096574, 'NO_scene_request', p_snap, max_hits=10),
]


def wait_cond(cond, seconds, step=.5):
    t0 = time.monotonic()
    while time.monotonic() - t0 < seconds:
        if paused():
            handle_hit(OUT); call('continue'); continue
        if cond():
            return True
        time.sleep(step)
    return False


def pause_now():
    for _ in range(6):
        tap('Start', .8)
        if rd(0x8005FC07, 1):
            return True
    return False


def main():
    emit('setup', disc=str(CUE), md5=BIN_MD5, port=PORT)
    boot(speed=3)
    to_select(0)
    for r in range(4):
        wr(0x800526AC + 17 * r, bytes([5]))
    emit('fixture_route_table')
    tap('Cross', 1.5); tap('Cross', .5)
    arm(BEAT_POINTS())
    call('set_speed', speed=3)
    # ---- match 1: full song, no input
    wait_cond(lambda: rd(0x8005FC02, 1) == 1 and rd(0x8005E7BC) >= 5, 600)
    emit('match1_finished', **snap())
    # ---- song end -> CONTINUE countdown (1P loss): START
    ok = wait_cond(lambda: rd(0x8005E7BC) == 8, 120)
    emit('continue_countdown', ok=ok, **snap())
    for _ in range(4):
        tap('Start', .6)
        if rd(0x8005FC92, 1):
            break
    # ---- match 2: dance, pause, wait > 3 s, RETRY
    wait_cond(lambda: rd(0x8005E7B8) == 1 and rd(0x8005E7BC) == 3 and s16(0x8005F7C0) > 40, 240)
    emit('match2_dancing', **snap())
    pause_now()
    emit('paused', **snap())
    samples = []
    t0 = time.monotonic()
    while time.monotonic() - t0 < 4:
        if paused():
            handle_hit(OUT); call('continue'); continue
        samples.append(snap()); time.sleep(.25)
    emit('pause_samples', samples=samples)
    for b in ('Triangle', 'Circle', 'Square', 'Select'):           # P4: nothing happens
        tap(b, .3)
    emit('after_other_buttons', **snap())
    tap('Cross', .3)                                                # RETRY (choice 0)
    # ---- match 3: early RETRY
    wait_cond(lambda: rd(0x8005E7B8) == 1 and rd(0x8005E7BC) == 3 and s16(0x8005F7C0) > 40, 240)
    emit('match3_dancing', **snap())
    pause_now(); time.sleep(.3)
    emit('early_retry_paused', **snap())
    tap('Cross', .3)
    wait_cond(lambda: rd(0x8005E7B8) == 1 and rd(0x8005E7BC) == 3 and s16(0x8005F7C0) > 20, 240)
    emit('match4_dancing', **snap())
    disarm()
    pause_now(); tap('Down', .4); tap('Cross', .3)
    wait_cond(lambda: state() in (6, 7), 60)
    emit('end', state=state())


if __name__ == '__main__':
    try:
        main()
    finally:
        try:
            call('breakpoint', action='clear'); call('continue')
        except Exception:
            pass
