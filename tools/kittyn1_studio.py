"""Guarded Studio edits for Kitty-N (BAG1) ("Kitty-N (1G)", roster id 36).

NEW CE port tool (2026-11-13), tools/shorty1_studio.py's recipe: every change carries the current bytes as its
guard, so a second run changes nothing (and stops at its first guard). A roster character needs no ring, remap or
row edits (tools/stage_ring.py and tools/roster.py derive those at link), so only data the link does not own is here.

Songs (song_edits(); measured by tools/build_kittyn1.song_report()):
Main Executable, CE 224-entry XA tables (duration u16 at 80048CB0 + 2 * track, level u8 at 80048E70 + track):
  80048E32 duration of track 193 (BUST2E21.XA channel 1, her USA song "Bust A Groove", BAG1 USA DANCEXA1.XA
           channel 7, 2822 sectors = 150.51 s): 1 -> 151 (USA chart: first beat 870 + 7397 frames = 8267 < 9060).
  80048E36 duration of track 195 (BUST2E21.XA channel 3, her JP song "Aozora no Knife", BAG1 JP DANCEXA1.XA
           channel 7, 2840 sectors = 151.47 s): 1 -> 152 (JP chart: first beat 1065 + 7393 frames = 8458 < 9120).
  80048F31 level of track 193: 165 -> 229. The USA song measures -14.70 dBFS RMS over 10..70 s against the native
           median -11.85 (notes/song_volume_20261026/levels.json): 165 * 10^(2.85/20) = 229; peak -0.29 dBFS.
  80048F33 level of track 195: 165 -> 255. The JP song measures -18.74 dBFS (6.89 dB below the median; 365 capped
           at 255 as the other JP port songs, so it stays about 3.1 dB quieter); peak -0.62 dBFS.
  Neither level was checked by ear. These entries exist already (duration 1, level 165: the silent channel's
  defaults); nothing else reads them.

SOUNDTRACK (options_edits()): her record has an alt_track, so tools/options_menus/soundtrack_rows.py lists a
"KITTY-N (1G)" row (save +0x3B bit 3) and the paged SOUNDTRACK C is re-imported with that row
(tools/options_menus/soundtrack_pages.py, Shorty (1G)'s design notes/shorty1_port/SOUNDTRACK.md).

    python tools/kittyn1_studio.py              # plan and print (writes BAG2_build/generated/kittyn1/studio/plan.json)
    python tools/kittyn1_studio.py --offline    # write the plan into this checkout's patches/ghidra/edits.json
    python tools/kittyn1_studio.py --apply      # canonical Studio (integration only, under the Studio lock)
"""
import argparse
import json
import math
import struct
import sys
from pathlib import Path

import hamm_studio as hs

ROOT = Path(__file__).resolve().parents[1]
WORK = ROOT / 'BAG2_build/generated/kittyn1/studio'
MAIN = 'Main Executable'

# track: (version, sectors, old duration, new duration, old level, new level, chart end)
SONG_TRACKS = {193: ('USA', 2822, 1, 151, 165, 229, 870 + 7397), 195: ('JP', 2840, 1, 152, 165, 255, 1065 + 7393)}
DURATION = lambda t: 0x80048CB0 + 2 * t
LEVEL = lambda t: 0x80048E70 + t


def song_edits(p):
    """Guarded duration and level entries of her two tracks (hamm_studio.Plan p)."""
    for track, (version, sectors, old_d, new_d, old_l, new_l, end) in SONG_TRACKS.items():
        assert new_d == math.ceil(sectors / 18.75) and new_d * 60 > end, 'XA must outlast her chart'
        have = struct.unpack('<H', p.get(MAIN, DURATION(track), 2))[0]
        if have != new_d:
            assert have == old_d, f'track {track} duration is {have}, not {old_d}: in use'
            p.put(MAIN, DURATION(track), struct.pack('<H', new_d),
                  f'XA track {track} (Kitty-N (BAG1), {version}) lasts {new_d} s', False)
        have = p.get(MAIN, LEVEL(track), 1)[0]
        if have != new_l:
            assert have == old_l, f'track {track} level is {have}, not {old_l}'
            p.put(MAIN, LEVEL(track), bytes([new_l]), f'XA track {track} (Kitty-N (BAG1), {version}) level {new_l}',
                  False)


def options_edits(p):
    """Guarded SOUNDTRACK pages edits; returns the import receipt (written on --offline / --apply)."""
    sys.path.insert(0, str(ROOT / 'tools/options_menus'))
    import soundtrack_pages
    return soundtrack_pages.options_edits(p)


def make():
    p = hs.Plan()
    song_edits(p)
    receipt = options_edits(p)
    return p, receipt


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--offline', action='store_true', help="write into this checkout's patches/ghidra/edits.json")
    ap.add_argument('--apply', action='store_true', help='canonical Studio (integration, Studio lock)')
    a = ap.parse_args()
    p, receipt = make()
    WORK.mkdir(parents=True, exist_ok=True)
    (WORK / 'plan.json').write_text(json.dumps(p.changes, indent=2) + '\n')
    print(json.dumps(p.changes, indent=1))
    if a.offline or a.apply:
        import soundtrack_pages
        soundtrack_pages.write_receipt(receipt)         # decomp/options/soundtrack_ports_import.json
    if a.offline:
        import widescreen
        widescreen.write_offline(p)
        print('wrote patches/ghidra/edits.json (offline)')
    if a.apply:
        import time
        for name, changes in p.changes.items():
            path = next(c['project_path'] for c in p.m['components'] if c['name'] == name)
            print(name, hs.request('patch_bytes', project='BAG2CE_Studio', path=path,
                                   changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))
            for attempt in range(40):
                try:
                    print(hs.request('save_program', project='BAG2CE_Studio', path=path))
                    break
                except RuntimeError as error:
                    if 'PROGRAM_BUSY' not in str(error) or attempt == 39:
                        raise
                    time.sleep(0.5)


if __name__ == '__main__':
    main()
