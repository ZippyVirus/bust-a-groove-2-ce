"""Offline bar-level simulator of the combat rebalance meter (NEW CE, 2026-11-18; plan sections 8.2, 15).

Rules come from tools/combat/combat_tuning.json (the same file the game's combat_tuning.h is generated
from); the gain arithmetic is the integer form of plan 8.1, identical to decomp/game_flow/match_judge/
combat.c (tools/test_combat_rules.py checks the compiled code against the same model). Song shapes are
the retail charts as decoded for the plan (section 3.9: scoring beats N, shared bars and own-solo bars
per side); the retail charts live in the stage overlays, not in the executable.

Method of plan 8.2: an expected-value walk over a song's bars, shared and own-solo bars interleaved in
proportion; 0.9 judged commands per bar (two-bar moves); a side launches a light attack as soon as it has
a circle in a shared bar, and the launch bar earns nothing; no finisher or streak bonus; equal scores
(no comeback) unless a deficit is given. Arithmetic, not a measurement.

    python tools/combat_sim.py                  # the 8.2 table for the default rewards
    python tools/combat_sim.py --rewards 8 12   # another Good / Just pair
"""
import json
import sys
from pathlib import Path

TUNING = json.loads((Path(__file__).resolve().parent / 'combat/combat_tuning.json').read_text())
# Plan 3.9 (retail charts): stage -> (scoring beats N, shared bars, own-solo bars per side)
SONGS = {'Kelly': (224, 32, 12), 'Heat': (248, 38, 12), 'Strike': (224, 40, 8), 'Shorty': (288, 48, 12),
         'Hiro': (248, 40, 8), 'Comet': (288, 48, 12), 'Robo-Z': (304, 52, 12), 'Pander': (384, 64, 16)}
# Baseline harness profiles (plan 8.2): share of judged commands that are Just, and that succeed at all.
PLAYERS = {'Expert': (0.99, 1.0), 'Accurate': (0.87, 1.0), 'Good': (0.0, 1.0), 'Beginner': (0.3, 0.45)}
COMMANDS_PER_BAR = 0.9


def gain_q8(base, deficit=0, n=256, solo=False, rate_q7=128):
    """Plan 8.1 in integers (as combat.c Combat_GainQ8)."""
    full = TUNING['comeback']['deficit'] * n // 256
    f = min(256, deficit * 256 // full) if deficit > 0 and full > 0 else 0
    g = base * 256 * rate_q7 >> 7
    g = g * (256 + (TUNING['comeback']['slope_q8'] * f >> 8)) >> 8
    return g * TUNING['gain']['solo_q8'] >> 8 if solo else g


def attacks(song, player, good=None, just=None, deficit=0, solo_factor=True):
    """Light attacks one side launches over a song (expected-value walk)."""
    n, shared, solo = SONGS[song]
    p_just, p_ok = PLAYERS[player]
    good = TUNING['gain']['good'] if good is None else good
    just = TUNING['gain']['just'] if just is None else just
    circle = TUNING['meter']['circle'] * 256
    meter, count, total = TUNING['meter']['start'] * 256, 0, shared + solo
    for i in range(total):
        is_solo = (i * solo) // total != ((i + 1) * solo) // total     # solo bars spread in proportion
        if not is_solo and meter >= circle:
            meter -= circle
            count += 1
            continue                                                  # the launch bar earns nothing
        per = p_ok * COMMANDS_PER_BAR * (p_just * gain_q8(just, deficit, n, is_solo and solo_factor)
                                         + (1 - p_just) * gain_q8(good, deficit, n, is_solo and solo_factor))
        meter = min(TUNING['meter']['capacity'] * 256, meter + per)
    return count


def table(good=None, just=None, solo_factor=True):
    """(stage, Accurate, Good, Accurate at the full comeback) light attacks per side. solo_factor=False is
    the plan 8.2 method (solo bars at full rate); True is the shipped half rate."""
    rows = []
    for song in ('Kelly', 'Heat', 'Shorty', 'Robo-Z', 'Pander'):
        n = SONGS[song][0]
        rows.append((song, attacks(song, 'Accurate', good, just, solo_factor=solo_factor),
                     attacks(song, 'Good', good, just, solo_factor=solo_factor),
                     attacks(song, 'Accurate', good, just, deficit=10000 * n // 256 * 2, solo_factor=solo_factor)))
    return rows


if __name__ == '__main__':
    good = just = None
    if '--rewards' in sys.argv:
        k = sys.argv.index('--rewards')
        good, just = int(sys.argv[k + 1]), int(sys.argv[k + 2])
    for title, solo in (('plan 8.2 method (solo bars at full rate)', False), ('shipped (solo bars at half rate)', True)):
        print(title)
        print(f"{'Stage':8s} Accurate  Good  Accurate at 1.40x")
        for song, a, g, c in table(good, just, solo):
            print(f'{song:8s} {a:8d} {g:5d} {c:8d}')
