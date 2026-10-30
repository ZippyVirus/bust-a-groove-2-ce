"""Campaign route to a ported stage: RANDOM SELECT ON, CHARACTER POOL = one ported rival, ONE PLAYER.

    python campaign_setup.py RIVAL_OBJECT [P1_OBJECT]      (setup only, then use retry_log.py --attach)

Real pad input on a cold boot. The pool editor shares normal select's unlocked roster; only if the
rival is locked there is the editor's unlock mask (80096CCC, its RAM copy) widened before toggling
(a RAM write, reported as 'unlock_written'; on 2026-10-30 the ports were already unlocked).
Returns once the campaign match is loading.
"""
import os, sys, time
from pathlib import Path
MAIN = Path(os.environ.get('BAG2CE_MAIN', 'C:/Bust a Groove 2 CE'))
sys.path.insert(0, str(MAIN/'notes/gaso_port/runtime'))
from drv import *          # noqa: F401,F403

OUT = Path(__file__).resolve().parent/'runs'


def setup(rival, p1=0):
    boot(); options(); rivals()
    options_row(1)
    tap('Cross', .6); tap('Down', .4); tap('Cross', .8)      # RANDOM SELECT: OFF/ON drop-down -> ON
    shot('rivals_on', OUT)
    pool()                                                   # asserts the editor opened (marker 4)
    unlocked = read(0x80096CCC)
    out = dict(unlocked=hex(unlocked), pool_start=hex(poolmask()))
    if not unlocked >> rival & 1:
        write(0x80096CCC, (unlocked | 1 << rival).to_bytes(4, 'little'))
        out['unlock_written'] = hex(read(0x80096CCC))
    choose(rival); tap('Cross', .5)
    for obj in range(24):
        if obj != rival and poolmask() >> obj & 1:
            choose(obj); tap('Cross', .5)
    out['pool'] = hex(poolmask())
    shot('pool_one', OUT)
    tap('Triangle', 2.5)
    tap('Triangle', 1.2); tap('Triangle', 1.2)              # RIVALS -> TWEAKS -> Options
    shot('options_back', OUT)
    out['options_page'] = read(0x8009E58C, 1)
    options_row(4)                  # DEBUG page: P1 CPU level 80 (ported-character test rule)
    tap('Cross', .8)
    out['debug_page'] = read(0x8009E58C, 1)
    if out['debug_page'] == 3:
        cpu_level(0, 80)
        out['p1_cpu'] = read(0x800527FC, 1)
        tap('Triangle', 1.2)
    # back to the title
    for _ in range(6):
        if state() == 7:
            break
        tap('Triangle', 1.5)
    out['title_state'] = state()
    # ONE PLAYER is the title menu's first row
    tap('Cross', 2)
    wait(0x8005E7B4, 13); time.sleep(1.5)
    out['game_type'] = read(0x8005E6A4, 2)
    choose(p1); tap('Cross', 2.5)
    shot('campaign_after_select', OUT)
    tap('Cross', 2.5)
    return out


if __name__ == '__main__':
    print(setup(int(sys.argv[1]), int(sys.argv[2]) if len(sys.argv) > 2 else 0))
