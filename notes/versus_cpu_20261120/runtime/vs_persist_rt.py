"""Round 13 (2026-11-23, user): the last VERSUS dancers and command difficulties kept, and the variant marks' places.
NEW CE driver for my own DuckStation (MCP 2517, [Pad2] None, private card), cold boot, controller 1 only.

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2517/mcp & set BAG2CE_CANDIDATE=<build> & python vs_persist_rt.py [vs|onep]

vs    VERSUS: P1 one cell right of where it opens, its command box Down Down (difficulty 2), decided; the CPU (P2) one cell
      right of Comet, its box Down (1), the CPU LEVEL box, decided: the stage select (screenshot: the VERSUS marks),
      the save tail's VS_LAST bytes; Triangle back out to the title, VERSUS again: P1's cursor on its cell, its command box
      on 2; P1 decided: the CPU joins on its cell, its box on 1 (screenshots).
onep  ONE PLAYER: Heat, R1 (variant 02, the alt costume): the number and ALT beside the stats card (screenshot).
"""
import json, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
sys.path.insert(0, str(ME.parents[2] / 'tools'))
import drv
from drv import read, rt, tap, call, shot, boot, wait
import soundtrack_pick, soundtrack_songs

SHOTS = (ME / 'shots').resolve()
STATE, CURSORS, SCREEN = 0x8005E7B4, 0x80096EFC, 0x80096CBC
LAST = soundtrack_pick.song_ram() + 4 + soundtrack_songs.VS_LAST_AT     # linked: rt()


def cur(side):
    c = rt(CURSORS + side * 0x20, 0x20)
    return dict(index=c[0x1A], state=c[0x1E], mode=c[0x1F], level=c[0x1D])


def snap(name):
    return dict(p1=cur(0), p2=cur(1), last=rt(LAST, 3).hex(), screen=struct.unpack('<i', rt(SCREEN, 4))[0], tag=name)


def to_versus():
    tap('Down', .4); tap('Cross', 1.5)
    wait(STATE, 13, 20)
    time.sleep(1.5)
    call('set_speed', speed=1)


def vs_case():
    out = []
    boot(speed=3)
    to_versus()
    out.append(snap('entry'))
    tap('Right', .6); tap('Cross', 1.0)                         # P1: the next cell, its command box
    out.append(snap('p1_box'))
    tap('Down', .4); tap('Down', .4)
    out.append(snap('p1_box_2'))
    tap('Cross', 1.5)                                           # P1 decided: the CPU grows in
    tap('Right', .6); tap('Cross', 1.0)                         # the CPU one cell right, its command box
    out.append(snap('cpu_box'))
    tap('Down', .4)
    tap('Cross', 1.0)                                           # its difficulty: the CPU LEVEL box
    tap('Cross', 2.5)                                           # level decided: the stage select
    out.append(snap('stage'))
    shot('vp_stage', SHOTS)
    for _ in range(12):                                         # back out to the title
        if read(STATE) != 13:
            break
        tap('Triangle', 1.0)
    for _ in range(40):
        if read(STATE) == 7:
            break
        time.sleep(.5)
    time.sleep(2)
    out.append(dict(snap('title'), state=read(STATE)))
    to_versus()
    out.append(snap('again'))
    shot('vp_again', SHOTS)
    tap('Cross', 1.0)
    out.append(snap('again_p1_box'))
    shot('vp_again_box', SHOTS)
    tap('Cross', 2.0)                                           # P1 decided: the CPU joins
    out.append(snap('again_cpu'))
    tap('Cross', 1.0)
    out.append(snap('again_cpu_box'))
    shot('vp_again_cpu_box', SHOTS)
    return out


def onep_case():
    boot(speed=3)
    tap('Cross', 1.5)
    wait(STATE, 13, 30)
    time.sleep(1.5)
    call('set_speed', speed=1)
    for _ in range(6):
        if cur(0)['index'] == 0:
            break
        tap('Left', .4)
    tap('R1', 1.0)
    shot('vp_onep', SHOTS)
    return [snap('onep')]


if __name__ == '__main__':
    for case in sys.argv[1:] or ['vs', 'onep']:
        for r in (vs_case if case == 'vs' else onep_case)():
            print(json.dumps(r))
