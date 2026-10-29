"""Measure current raw disc size and estimate packed XA cost for arcade songs.

Reads inputs only; prints estimates, does not build or change game assets.
"""
from pathlib import Path
import math
import wave

ROOT = Path(__file__).resolve().parents[1]
RAW_SECTOR = 2352
image = ROOT / 'BAG2_build/BAG2CE_USA.bin'
size = image.stat().st_size
assert size % RAW_SECTOR == 0
sectors = size // RAW_SECTOR
print(f'Published image: {size:,} bytes; {sectors:,} sectors; {size / 1e6:.3f} MB; {size / 2**20:.3f} MiB')
for minutes in (74, 80):
    limit = minutes * 60 * 75
    free = limit - sectors
    print(f'{minutes}-minute nominal capacity: {limit:,} sectors; remaining {free:,} sectors ({free * RAW_SECTOR / 1e6:.3f} raw MB)')
tracks = []
for index in [*range(19, 25), *range(26, 38)]:
    path = ROOT / f'BAG2_decoded/ARCADE_HDD/{index:03}.wav'
    with wave.open(str(path), 'rb') as wav:
        seconds = wav.getnframes() / wav.getframerate()
    tracks.append((seconds, index))
tracks.sort(reverse=True)
print(f'Arcade candidate set: {len(tracks)} tracks; {sum(t[0] for t in tracks)/60:.3f} minutes')
extra = 0
for first in range(0, len(tracks), 8):
    group = tracks[first:first+8]
    # Stereo 37.8 kHz 4-bit XA = 2016 sample frames/sector = 18.75 sectors/s.
    # Eight interleaved slots; the longest stream determines the file length.
    allocated = math.ceil(group[0][0] * 18.75) * 8
    extra += allocated
    print(f'  group {[t[1] for t in group]}: longest {group[0][0]:.3f}s; {allocated:,} sectors')
print(f'Arcade-only audio addition: {extra:,} sectors; {extra * RAW_SECTOR / 1e6:.3f} raw MB')
print(f'Projected current + arcade audio: {sectors+extra:,} sectors; {(sectors+extra)*RAW_SECTOR/1e6:.3f} raw MB')
dummy = (ROOT / 'extracted/USA/DUMMY.BIN').stat().st_size // 2048
print(f'DUMMY.BIN: {dummy:,} Mode-1/Form-1 payload sectors; reclaiming equivalent raw space would save {dummy*RAW_SECTOR/1e6:.3f} MB')
print('Estimates exclude new charts, characters/stages, alignment, filesystem growth, and mastering safety margin.')
