"""Retail campaign clear -> ending (entry 3, "Stage Play") -> host's first event -> Title, live (2026-11-25).
Checks are named after RUNTIME_CHECKS.md (E*).

    python trace_ending.py <tag>

Cold boot of the untouched USA disc; 1P, Heat NORMAL, no input. Fixture B of RUNTIME_CHECKS.md (data only): when the
first match is over, at GameFlow_FinishMatch entry 80096A94 write node 8005FC7C = 7, winner 8005FB89 = active side + 1,
challenger 8005FB71 = 0: FinishMatch takes the final-win branch (stands in for winning node 7 / Robo-Z). Card safety:
8004F6D0 = 0 before state 32 (no card I/O). Entry-3 and stage-12/host breakpoints are armed only after entry 3 is
installed (the same PCs hold Game Flow code before). After the host's first director event the run waits a few
seconds, then presses START to skip; exit score 8005FBA4 = 0 so the exit lands on Title.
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


def w(a): return f'{rd(a):08X}'


def st(r=None):
    return dict(state=rd(0x8005E7B4), phase=rd(0x8005E7B8), node=rd(0x8005FC7C, 1), winner=rd(0x8005FB89, 1),
                active=rd(0x8005FBB8, 1), q=[w(0x80060A40), w(0x80060A44), w(0x80060A48)], mode=rd(0x80060CC4, 1),
                next=rd(0x80060CC0), card=rd(0x8004F6D0, 1))


def p_arch(r):
    toc = rd(0x8005E7F0)
    return dict(entry=r['a0'], dst=f"{r['a1']:08X}", size=rd(toc + 8 + r['a0'] * 8 + 4) if r['a0'] < 400 else None,
                ra=f"{r['ra']:08X}", state=rd(0x8005E7B4))


def p_inst(r):
    return dict(src=f"{r['a0']:08X}", dst=f"{r['a1']:08X}", hdr=mem(r['a0'], 12).hex(), ra=f"{r['ra']:08X}")


def p_e6(r):
    return dict(game_type=rd(0x8005E6A4, 2), p1=rd(0x8008A318, 1), p2=rd(0x8008A319, 1), stage=rd(0x8008A308, 1),
                buf1=w(0x8008A310), buf2=w(0x8008A314), heap=w(0x8008A304))


def p_e11(r):
    return dict(ptr=w(0x801C9E70), timer=rd(0x801C9EA0), kind=rd(0x801D9218, 1), a0=f"{r['a0']:08X}")


GF_POINTS = lambda: [Point(0x80096BB0, 'E1_record_clear', st, max_hits=3),
                     Point(0x80096DF0, 'E2_finish_tail', st, max_hits=3)]
EXE_POINTS = lambda: [Point(0x80024EA0, 'E3_state32', st, max_hits=20),
                      Point(0x800256F0, 'E4_phase100', st, max_hits=5),
                      Point(0x8002A7B0, 'E5_state33_load', st, max_hits=5),
                      Point(0x8001F7E0, 'E8_INST', p_inst, max_hits=20),
                      Point(0x8001F5E8, 'E7_ARCH', p_arch, max_hits=60),
                      Point(0x80035760, 'E12_Xa_Play', lambda r: dict(a0=r['a0'], a1=r['a1'], timer=rd(0x801C9EA0)), max_hits=5)]
E3_POINTS = lambda: [Point(0x80092450, 'E6_state26', p_e6, max_hits=3),
                     Point(0x80092878, 'E10_prepare_scene', lambda r: dict(timer=rd(0x801C9EA0)), max_hits=3),
                     Point(0x800928A4, 'E10_winner_handler', lambda r: dict(v0=f"{r['v0']:08X}"), max_hits=3),
                     Point(0x8009278C, 'E10_entry246', lambda r: dict(a0=r['a0'], a1=f"{r['a1']:08X}"), max_hits=3),
                     Point(0x80092994, 'E11_director', p_e11, max_hits=12),
                     Point(0x8009218C, 'E11_stage_cmd', lambda r: dict(a0=r['a0']), max_hits=20),
                     Point(0x80092A1C, 'E11_cmd12', lambda r: dict(a0=r['a0']), max_hits=20),
                     Point(0x8009242C, 'E15_end', lambda r: dict(timer=rd(0x801C9EA0)), max_hits=5),
                     Point(0x80095258, 'E16_exit', st, max_hits=3)]
SLOT_POINTS = lambda: [Point(0x801DDFF0, 'E9_stage12_init', lambda r: dict(so=w(0x8008A2C8), kind=rd(rd(0x8008A2C8), 1)), max_hits=3),
                       Point(0x801D6958, 'E9_host_init', lambda r: dict(a0=f"{r['a0']:08X}"), max_hits=3)]


def run_until(cond, seconds, hook=None):
    t0 = time.monotonic()
    if paused(): call('continue')
    while time.monotonic() - t0 < seconds:
        if paused():
            p = handle_hit(OUT)
            if hook: hook(p)
            call('continue'); continue
        if cond(): return True
        time.sleep(.05)
    return False


def main():
    emit('setup', disc=str(CUE), md5=BIN_MD5, port=PORT)
    boot(speed=3)
    to_select(0)
    tap('Cross', 1.5); tap('Cross', .5)
    for _ in range(900):
        if state() == 15 and rd(0x8005E7B8) == 1:
            break
        time.sleep(.2)
    emit('match_running', stage=rd(0x8008A308, 1), opponent=rd(0x8005FB94), route=rd(0x8005FB50, 1), node=rd(0x8005FC7C, 1))
    # fixture B at FinishMatch entry (first time phase 2 runs)
    fx = Point(0x80096A94, 'FX_finish_entry', lambda r: st(), once=True)
    arm([fx] + GF_POINTS())
    call('set_speed', speed=3)

    def fixture(p):
        if p is fx:
            wr(0x8005FC7C, bytes([7])); wr(0x8005FB89, bytes([rd(0x8005FBB8, 1) + 1])); wr(0x8005FB71, bytes([0]))
            wr(0x8004F6D0, bytes([0]))
            emit('fixture_B', **st())
    # the match plays out; a 1P loss shows the CONTINUE countdown; FinishMatch runs when it expires
    run_until(lambda: rd(0x8005E7B4) == 32, 900, fixture)
    emit('state32_reached', **st())
    disarm(); arm(EXE_POINTS())
    installed = {'e3': False}

    def after(p):
        if p and p.name == 'E8_INST' and not installed['e3'] and rd(0x80092450) == 0x27BDFFE8:
            installed['e3'] = True
            arm(E3_POINTS())
            emit('entry3_installed', words=[w(0x80092450), w(0x800927F8)])
        if p and p.name == 'E8_INST' and rd(0x801DDFF0) and p.hits >= 4 and 0x801DDFF0 not in ARMED:
            arm(SLOT_POINTS())
    run_until(lambda: ARMED.get(0x80092994) is not None and ARMED[0x80092994].hits >= 1, 600, after)
    emit('first_director_event', **st(), timer=rd(0x801C9EA0))
    time.sleep(4)
    wr(0x8005FBA4, (0).to_bytes(4, 'little'))
    emit('exit_fixture_score0')
    for _ in range(3):
        tap('Start', 1.0)
        if rd(0x8005E7B4) == 33:
            break
    run_until(lambda: rd(0x8005E7B4) in (6, 7), 120, after)
    emit('end', **st(), so=w(0x8008A2C8), stage12_slot=mem(0x801DB1B8, 8).hex(), host_slot=mem(0x801D3B64, 8).hex())


if __name__ == '__main__':
    try:
        main()
    finally:
        try:
            call('breakpoint', action='clear'); call('continue')
        except Exception:
            pass
