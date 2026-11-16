"""Stage survey (runtime, own emulator): for each DEBUG > STAGE SELECT ring slot, the stage id and the
XA track that actually plays, and whether VRAM rows 240..255 (x < 512) stay free outside the song
title blocks. Writes survey.json.  Usage: python survey.py [first_slot] [last_slot]"""
import json, sys, time
from pathlib import Path
import numpy as np
OUT = Path(__file__).resolve().parent
sys.path.insert(0, str(OUT.parents[1]/'gaso_port'/'runtime'))
from drv import *          # noqa

TRACK = 0x8008A350         # g_XaTrackPlaying (s16, -1 none)
OWN = [(396, 496)]         # song-title blocks of this build (x ranges in rows 240..255)


def gap_check(tag):
    p = OUT/f'survey_{tag}.bin'
    call('dump_vram', path=str(p), format='bin')
    v = np.fromfile(p, '<u2').reshape(512, 1024)[240:256, :512]
    p.unlink()
    mask = np.ones(512, bool)
    for a, b in OWN:
        mask[a:b] = False
    used = np.flatnonzero(v[:, mask].any(axis=0))
    return [int(x) for x in np.flatnonzero(mask)[used]][:20]


results = []
first, last = (int(sys.argv[1]), int(sys.argv[2])) if len(sys.argv) > 2 else (0, 19)
path = OUT/'survey.json'
if path.exists():
    results = json.loads(path.read_text())
for slot in range(first, last + 1):
    r = dict(slot=slot)
    try:
        boot(speed=1)
        debug_stage(slot, p1_cpu=80)
        end = time.monotonic() + 60
        while time.monotonic() < end and read(TRACK, 2, True) < 0:
            time.sleep(.3)
        r.update(stage=read(0x8005FB56, 2, True), track=read(TRACK, 2, True), gtype=read(0x8005E6A4, 2))
        time.sleep(12)
        r['gap_used_early'] = gap_check(f'{slot}a')
        time.sleep(25)
        r['gap_used_late'] = gap_check(f'{slot}b')
        r['track_late'] = read(TRACK, 2, True)
    except Exception as e:
        r['error'] = repr(e)[:300]
    print(json.dumps(r), flush=True)
    results = [x for x in results if x['slot'] != slot] + [r]
    path.write_text(json.dumps(sorted(results, key=lambda x: x['slot']), indent=1))
