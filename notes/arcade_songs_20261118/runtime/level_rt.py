"""A picked song version plays at its own level (2026-11-19, user: Strike's Korean song too quiet). NEW CE driver: cold
boot, Debug Stage Select with both sides CPU, the stage's group forced to one version by its weight bytes (as
arcade_rt.py), then the XA track that plays, the master BGM volume (8008A332), the track's level byte (80048E70 + t)
and the applied CD-mix volume (8008A35C = master * level / 127).

    set DUCKSTATION_MCP_URL=... & set BAG2CE_CANDIDATE=<build> & python level_rt.py STAGE TRACK [STAGE TRACK ...]
"""
import json, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
ROOT = ME.parents[2]
sys.path.insert(0, str(ME))
sys.path.insert(0, str(ROOT / 'tools'))
import arcade_rt as A
from arcade_rt import read, call, boot
import select_soundtrack as SS

RING = SS.port_registry_ring()


def case(stage, track):
    g = dict(SS.stage_lists())[stage]
    weights = {e['slot']: 0x80 | (100 if e['track'] == track else 0) for e in g['entries']}
    boot(speed=3)
    A.start_match(RING.index(stage), weights)
    got = A.song_started()
    time.sleep(1.0)
    master, applied = read(0x8008A332, 1), read(0x8008A35C, 1)
    level = A.drv.raw(0x80048E70 + got, 1)[0]
    default = A.drv.raw(0x80048E70 + g['entries'][0]['track'], 1)[0]
    return dict(stage=stage, want=track, track=got, master=master, level=level, default_level=default,
                applied=applied, expected=master * level // 127 & 0xFF, image=str(A.drv.CUE))


if __name__ == '__main__':
    path = ME / 'level_rt.json'
    log = json.loads(path.read_text()) if path.exists() else []
    args = [int(x) for x in sys.argv[1:]]
    for stage, track in zip(args[::2], args[1::2]):
        r = case(stage, track)
        print(json.dumps(r), flush=True)
        log.append(r)
        path.write_text(json.dumps(log, indent=1) + '\n', newline='\n')
