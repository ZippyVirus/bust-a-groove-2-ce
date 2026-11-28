"""Retail jammer, live (2026-11-25): judgment -> clip -> attack event -> character overlay -> resolution -> cleanup,
for Heat and Kitty-N in both slots. Checks are named after RUNTIME_CHECKS.md (J*, H*, K*, V*).

    python trace_jammer.py <tag> A|B

A: VS, P1 Heat vs P2 Kitty-N (Heat P1 overlay, Kitty-N P2 overlay); B: P1 Kitty-N vs P2 Heat.
Cold boot of the untouched USA disc, 2 PLAYER GAME, Heat's stage (first in the VS stage ring). Jammers are forced
the deterministic way RUNTIME_CHECKS.md section 0 describes (controlled input, data only): at 8009B2C4 (judgment,
s5 = side, s4 = SideAnim) write input_time = 0, entered command = 0x6E, timing = 0 for the attacking side while the
attack window is open; the other side presses nothing (a hit). First P1 attacks, then, after that attack has
resolved and cleaned up, P2 attacks.
"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / 'vanilla_lifecycle_20261125' / 'runtime'))
from events import *

tag, run = sys.argv[1], sys.argv[2]
OUT = HERE / 'out' / tag
OUT.mkdir(parents=True, exist_ok=True)
open_log(OUT / 'events.jsonl')
HEAT, KITTY = 0, 7
P1, P2 = (HEAT, KITTY) if run == 'A' else (KITTY, HEAT)


def s16(a): return rd(a, 2, signed=True)


def side_state(side):
    ms = 0x8005FC18 + side * 0x32
    return dict(stock=rd(ms + 0x1B, 1), attack=rd(ms + 0x2C, 1), power=rd(ms + 0x26, 1), timer=s16(ms + 0x1E),
                t24=s16(ms + 0x24), hit_a=rd(ms + 0x2D, 1), sitout=rd(ms + 0x20, 1))


def window():
    return dict(turn=rd(0x8005FB4A, 1), beats_left=s16(0x8005FB48), bar=s16(0x8005FB74), clock=rd(0x8008A354, 4, signed=True),
                p1=side_state(0), p2=side_state(1))


def p_r(*names):
    def f(r):
        return {n: (f"{r[n]:08X}" if isinstance(r.get(n), int) else None) for n in names} | dict(clock=rd(0x8008A354, 4, signed=True))
    return f


# overlay PCs: P1 slot = listed, P2 Heat = +0x7654; Kitty-N P2 has its own layout (table in RUNTIME_CHECKS.md)
HEAT_PC = {'H1': (0x801CC730, 0x801D3D84), 'H2': (0x801CCCC4, 0x801D4318), 'H3': (0x801CD0A8, 0x801D46FC),
           'H4a': (0x801CC8FC, 0x801D3F50), 'H4b': (0x801CCAB0, 0x801D4104), 'H4c': (0x801CCB10, 0x801D4164),
           'H5': (0x801CE110, 0x801D5764), 'Hcheck': (0x801CC860, 0x801D3EB4)}
KITTY_PC = {'K1': (0x801CDD08, 0x801D4B24), 'K3': (0x801CE014, 0x801D4E30), 'K4a': (0x801CE8E0, 0x801D56FC),
            'K4b': (0x801CE8C4, 0x801D56E0), 'K4c': (0x801CE950, 0x801D576C), 'K5a': (0x801CE5D0, 0x801D53EC),
            'K5b': (0x801CE750, 0x801D556C)}


def points():
    pts = [
        Point(0x8009AF08, 'J1_judge_tick', lambda r: window(), max_hits=200),
        Point(0x8009B34C, 'J2_result', p_r('a0', 's5', 's4'), max_hits=50),
        Point(0x8009B61C, 'J3_launch_flag', p_r('fp', 'v0'), max_hits=50),
        Point(0x8009BC14, 'J4_attack_state', lambda r: p_r('a2', 't0')(r) | window(), max_hits=50),
        Point(0x8009C4F0, 'J5_clip_len', p_r('a0', 's4'), max_hits=400),
        Point(0x8009D4B4, 'J6_request_clip', lambda r: p_r('a0', 'a1', 'a2', 'a3')(r) | dict(arg5=rd(r['sp'] + 0x10)), max_hits=800),
        Point(0x8002AF60, 'J9_attack_event', p_r('a0', 'a1', 'a2', 's5'), max_hits=50),
        Point(0x800306EC, 'J10_char_handler', p_r('v0', 'a0'), max_hits=50),
        Point(0x8009B894, 'V1_victim_clip', p_r('v1', 's4'), max_hits=50),
        Point(0x8009B8C4, 'V2_victim_effect', p_r('a0', 'a1'), max_hits=50),
        Point(0x8009B820, 'V6_attack_end', lambda r: window(), max_hits=50),
        Point(0x8009B738, 'V7_counter', lambda r: window(), max_hits=50),
        Point(0x8001B2EC, 'V3_effect_end', p_r('s6'), max_hits=50),
    ]
    for side, ch in ((0, P1), (1, P2)):
        tab = HEAT_PC if ch == HEAT else KITTY_PC
        for k, pcs in tab.items():
            pts.append(Point(pcs[side], f'{k}_{"heat" if ch == HEAT else "kitty"}_p{side + 1}',
                             p_r('a0', 'a1', 'a2', 'a3', 't0', 's1', 's2', 'v0'), max_hits=(400 if k == 'K3' else 50)))
    return pts


FORCE = {'side': None, 'done': []}


def force_hook(r):
    """At 8009B2C4 (judgment): s5 = side, s4 = SideAnim. Poke the jammer for the wanted side inside the window."""
    side = r['s5']
    w = window()
    me = w['p1'] if side == 0 else w['p2']
    other = w['p2'] if side == 0 else w['p1']
    rec = dict(side=side, wanted=FORCE['side'], window=w)
    if (FORCE['side'] == side and w['turn'] == 3 and w['beats_left'] >= 4 and me['stock'] > 0 and me['attack'] == 0
            and other['attack'] == 0 and me['sitout'] == 0):
        s4 = r['s4']
        wr(s4 + 0x08, (0).to_bytes(2, 'little')); wr(s4 + 0x14, (0x6E).to_bytes(2, 'little'))
        wr(s4 + 0x0C, (0).to_bytes(2, 'little'))
        rec['poked'] = f'{s4:08X}'
        FORCE['done'].append(side); FORCE['side'] = None
    return rec


def select_inputs():
    seq, t = [], 0.5
    if run == 'A':
        p2 = ['Down', 'Down']                    # Comet -> Tsutomu(10) -> Kitty-N (can)
        p1 = []
    else:
        p1 = ['Down', 'Down', 'Right']           # Heat -> Strike -> Hiro -> Kitty-N
        p2 = ['Left']                            # Comet -> Heat
    for b in p1:
        seq.append((t, b, 0)); t += .6
    for b in p2:
        seq.append((t, b, 1)); t += .6
    for slot in (1, 1, 0, 0):
        seq.append((t, 'Cross', slot)); t += .8
    t += 1.5
    seq.append((t, 'Cross', 0))                  # stage ring starts on HEAT
    return seq


def main():
    emit('setup', run=run, p1=P1, p2=P2, disc=str(CUE), md5=BIN_MD5, port=PORT)
    boot(speed=3)
    to_select(1)
    t0 = time.monotonic()
    for at, b, slot in select_inputs():
        while time.monotonic() - t0 < at:
            time.sleep(.05)
        tap(b, .05, slot)
    for _ in range(600):
        st = rd(0x8008A2C8)
        if state() == 19 and rd(0x8005E7B8) == 1 and st:
            break
        time.sleep(.2)
    emit('match_loaded', chars=[rd(0x8005FB90), rd(0x8005FB94)], stage=rd(0x8008A308, 1),
         table_P1=f'{rd(0x80056674 + 4 * P1):08X}', table_P2=f'{rd(0x80056674 + 4 * (18 + P2)):08X}',
         slot_words=[f'{rd(a):08X}' for a in (0x801CFDE4, 0x801D690C, 0x801CFAF0, 0x801D7438)])
    arm(points())
    pf = Point(0x8009B2C4, 'F_force', force_hook, max_hits=400)
    arm([pf])
    call('set_speed', speed=2)
    for side in (0, 1):
        FORCE['side'] = side
        # wait for the poke, then for two more judgments (resolution at bar N+1) and the cleanup frames
        ok = wait_for(lambda: side in FORCE['done'], 240)
        emit('forced', side=side, ok=ok, **window())
        j1 = ARMED.get(0x8009AF08)
        n0 = j1.hits if j1 else 0
        wait_for(lambda: (ARMED.get(0x8009AF08).hits if ARMED.get(0x8009AF08) else 999) >= n0 + 3, 120)
        emit('after_resolution', side=side, **window())
    disarm()
    emit('end', state=state())


def wait_for(cond, seconds):
    t0 = time.monotonic()
    call('continue') if paused() else None
    while time.monotonic() - t0 < seconds:
        if paused():
            handle_hit(OUT)
            if cond():
                call('continue'); return True
            call('continue'); continue
        if cond():
            return True
        time.sleep(.02)
    return False


if __name__ == '__main__':
    try:
        main()
    finally:
        try:
            call('breakpoint', action='clear'); call('continue')
        except Exception:
            pass
