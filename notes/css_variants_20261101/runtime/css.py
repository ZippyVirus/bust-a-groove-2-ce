"""Character-select variant checks: shared driver on top of notes/gaso_port/runtime/drv.py.

Real controller input over native DuckStation MCP, cold boots, no save states. Studio
addresses are translated with relayout.linked() by drv.read()/raw().

    from css import *
    boot(); one_player(); shot('baseline_1p')
"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
from drv import *          # noqa: F401,F403  boot, tap, read, raw, rt, write, shot, wait, choose, call
OUT = Path(__file__).resolve().parent
import drv

STATE = 0x8005E7B4          # game state (13 = character select)
SELECT = 0x80096CBC         # g_SelectScreen (Character Select module, not moved)
CURSOR = 0x80096EFC         # g_SelectCursor[3], 0x20 bytes each
PACKED = 0x8008A318         # P1/P2 packed character bytes (costume << 5 | id)
GAMETYPE = 0x8005E6A4


def one_player():
    """Title > ONE PLAYER > character select."""
    for _ in range(12):
        if read(STATE) == 13:
            break
        tap('Cross', 1.2)
    wait(STATE, 13, 20)
    time.sleep(1.5)


def two_player():
    """Title > VS (second row) > character select; P2 joins with its own Cross."""
    tap('Down', .4); tap('Cross', 1.5)
    wait(STATE, 13, 20)
    time.sleep(1.5)


def cursor_state(side):
    b = raw(CURSOR + side * 0x20, 0x20)
    return dict(anim=b[0x18], side=b[0x19], index=b[0x1A], costume=b[0x1C], state=b[0x1E],
                mode=b[0x1F])


def snap(name):
    return shot(name, OUT)
