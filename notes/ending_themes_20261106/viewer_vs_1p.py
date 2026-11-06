"""Compare what ONE PLAYER and DEBUG > ENDING VIEWER commit for the same select input.
env: DUCKSTATION_MCP_URL, BAG2CE_CANDIDATE.   python viewer_vs_1p.py OUTJSON obj:r1[,obj:r1...]"""
import json, sys, time
from pathlib import Path
sys.path.insert(0, 'C:/workspace/ending-english-20261105/notes/css_variants_20261101/runtime')
from css import *   # noqa
import drv

cases = [tuple(int(x) for x in c.split(':')) for c in sys.argv[2].split(',')]
out = []


def player(side):
    return read(0x8005FB90 + 4 * side, 4, signed=True), read(0x8005FB58 + side, 1)


def pick(obj, r1):
    choose(obj)
    for _ in range(r1):
        tap('R1', .5)
    time.sleep(.4)


def after_select(viewer):
    t0 = time.time(); seen = []
    while time.time() - t0 < 25:
        s = read(STATE)
        if not seen or seen[-1] != s:
            seen.append(s)
        if s != 13 and s != 12:
            if viewer and s in (26, 27) or not viewer and s in (14, 15, 33, 16, 17):
                break
        time.sleep(.03)
    return seen


for obj, r1 in cases:
    for mode in ('1p', 'viewer'):
        boot(speed=2)
        if mode == '1p':
            one_player()
        else:
            options()
            for _ in range(4):
                tap('Down', .15)
            tap('Cross', .8)
            drv.options_row(1)
            tap('Cross', 1); wait(STATE, 13); time.sleep(1.5)
        pick(obj, r1)
        cs = cursor_state(0)
        tap('Cross', .6)
        if mode == '1p':
            tap('Cross', .2)
        seen = after_select(mode == 'viewer')
        rec = dict(mode=mode, obj=obj, r1=r1, cursor=cs, states=seen, p1=player(0), side=read(0x8005FBB8, 1),
                   gametype=read(GAMETYPE, 2), packed=raw(PACKED, 2).hex())
        print(rec, flush=True)
        out.append(rec)
        Path(sys.argv[1]).write_text(json.dumps(out, indent=1))
