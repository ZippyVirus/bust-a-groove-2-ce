"""Disc budget with a lossless XA re-layout (2026-11-18). Reads disc_space.json and arcade_songs.json; builds nothing.

Layouts compared for the XA audio:
  today     every recording where it is now
  in_place  the 18 arcade songs in channels that are empty today or hold a short clip in a song-length file (the clips
            move to empty channels of the short ending files): no file grows
  regroup   every recording sorted by length, 8 to a file, each starting at row 0; a file is 8 * (longest + GUARD) rows

    python notes/arcade_songs_20261118/research/disc_budget.py
"""
import json
import math
from pathlib import Path

HERE = Path(__file__).resolve().parents[1]
GUARD = 150            # silent rows after a recording (tools/xa_extend.py GUARD_ROWS: the drive runs on before it stops)
FMV = 36698            # BAG1 ending movies still to add (notes/disc_compact_20261112/HANDOFF.md)
CD74, CD80 = 333000, 360000

space = json.loads((HERE / 'disc_space.json').read_text())
songs = json.loads((HERE / 'arcade_songs.json').read_text())
arcade = [math.ceil(r['wav_seconds'] * 18.75) for s in ('jp_neo', 'kr_main') for r in songs['sets'][s] if 'hdd_file' in r]
assert len(arcade) == 18
existing = [t[2] for t in space['track_rows']]
other = space['sectors'] - space['xa_sectors']


def regroup(rows, per_file=8):
    rows = sorted(rows, reverse=True)
    return sum(per_file * (rows[i] + GUARD) for i in range(0, len(rows), per_file))


def line(label, xa, extra=0):
    total = other + xa + extra
    print(f'{label:58s} XA {xa:7d}  disc {total:7d}  free on 74 min {CD74 - total:7d}  on 80 min {CD80 - total:7d}')
    return total


print(f'non-XA files and overhead: {other} sectors; arcade songs: {sum(arcade)} rows of sound')
line('today', space['xa_sectors'])
line('today + 18 arcade songs as three new files', space['xa_sectors'] + 62752)
line('in place: 18 arcade songs in free channels', space['xa_sectors'])
line('in place + ending movies', space['xa_sectors'], FMV)
line('regroup: today\'s recordings', regroup(existing))
line('regroup: + 18 arcade songs', regroup(existing + arcade))
line('regroup: + 18 arcade songs + ending movies', regroup(existing + arcade), FMV)
for more in (8, 14):
    line(f'regroup: + arcade + movies + {more} more songs of 155 s', regroup(existing + arcade + [2907] * more), FMV)
