"""Ordinary game modes on the built image, WIDESCREEN on: the stage draw runs through CE_MeshBoxCull everywhere.

    modes.py campaign <select object>      ONE PLAYER, first campaign match (5 = Shorty, 2 = Comet)
    modes.py vs <stage id>                 TWO PLAYERS, Comet (P1) vs Shorty (P2) on that stage (5 Shorty's, 2 Comet's)

Checks that the match loads and its beat counter advances for 25 s with no emulator fault, and saves a screenshot.
Cold boots, real pad input, private card. Emulator/image: boot.py (WSPERF_B, BAG2CE_CANDIDATE).
"""
import sys, json
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'css_variants_20261101/runtime'))
from css import one_player, two_player, SELECT

mode, arg = sys.argv[1], int(sys.argv[2])
SHOTS = MY / 'shots'; SHOTS.mkdir(exist_ok=True)
res = dict(mode=mode, arg=arg, image=str(drv.CUE), checks=[])


def check(name, ok, **info):
    res['checks'].append(dict(name=name, ok=bool(ok), **info)); print('PASS' if ok else 'FAIL', name, info, flush=True)


def play(tag):
    for _ in range(200):
        if state() != 13 and read(0x8005FC06, 1): break
        time.sleep(.3)
    set_ws(True); time.sleep(3)
    sp = int.from_bytes(raw(0x8008A2C8, 4), 'little')
    kind = rt(sp, 1)[0]
    beats = []
    for _ in range(5):
        beats.append(read(0x8005F7C0, 2)); time.sleep(5)
    check('match running, beat counter advances', len(set(beats)) >= 4, state=state(), stage=kind, beats=beats)
    check('emulator still running', call('get_status')['state'] == 'running')
    call('take_screenshot', path=str(SHOTS / f"{tag}.png"))
    res['added_stage_track'] = rt(0x80052684, 1)[0]      # g_AddedStageTrack as CE_WsCullFlag reads it
    print('g_AddedStageTrack', res['added_stage_track'], flush=True)
    return kind


ensure_emulator(); boot(); set_ws(True)
if mode == 'campaign':
    one_player(); time.sleep(1); choose(arg); tap('Cross', 1.0); tap('Cross', 1.5)
    kind = play(f'campaign_{arg}')
    check('campaign match loaded a stage', kind < 32, stage=kind)
else:
    two_player(); time.sleep(1); choose(2, side=0); choose(5, side=1)
    tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
    for _ in range(20):
        if read(SELECT) == 3: break
        time.sleep(.3)
    time.sleep(1)
    for _ in range(30):
        if read(0x80096F59, 1) == arg: break
        tap('Right', .4)
    check('stage picker previews the stage', read(0x80096F59, 1) == arg, shown=read(0x80096F59, 1))
    tap('Cross', .3)
    kind = play(f'vs_{arg}')
    check('VS match is on the chosen stage', kind == arg, stage=kind)
json.dump(res, open(MY / f'modes_{mode}_{arg}.json', 'w'), indent=1)
print('ALL PASS' if all(c['ok'] for c in res['checks']) else 'SOME FAILED')
