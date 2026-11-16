"""Guarded Studio edits for Shorty (BAG1) ("Shorty (1G)", roster id 34).

NEW CE port tool (2026-11-09), tools/kelly1_studio.py's recipe: every change carries the current bytes as its
guard, so a second run changes nothing (and stops at its first guard). A roster character needs no ring,
remap or row edits (tools/stage_ring.py and tools/roster.py derive those at link), so only data the link does
not own is here.

Songs (song_edits(); measured by tools/build_shorty1.song_report(), checked by tools/test_xa_extend.py):
Main Executable, CE 224-entry XA tables (duration u16 at 80048CB0 + 2 * track, level u8 at 80048E70 + track):
  80048E40 duration of track 200 (BUST2E22.XA channel 0, her USA song, BAG1 USA DANCEXA1.XA channel 5,
           2907 sectors = 155.04 s): 1 -> 156 (chart: first beat 871 + 7953 frames = 8824 < 156 * 60).
  80048E46 duration of track 203 (BUST2E22.XA channel 3, her JP song, BAG1 JP DANCEXA1.XA channel 5,
           2834 sectors = 151.15 s): 1 -> 152 (8824 < 152 * 60 = 9120).
  80048F38 level of track 200: 165 -> 237. The USA song measures -15.01 dBFS RMS over 10..70 s against the
           native median -11.85 (notes/song_volume_20261026/levels.json, tracks 0..11): 165 * 10^(3.16/20)
           = 237; peak -0.04 dBFS. Not checked by ear.
  80048F3B level of track 203: 165 -> 255. The JP song measures -18.11 dBFS (6.26 dB below the median:
           165 * 10^(6.26/20) = 340, capped at 255 as Pinky's, Hamm's and Kelly's JP songs, so it stays about
           2.5 dB quieter than the native median); peak -0.75 dBFS. Not checked by ear.
These entries exist already (duration 1, level 165: the silent channel's defaults); nothing else reads them.

    python tools/shorty1_studio.py              # plan and print (writes BAG2_build/generated/shorty1/studio/plan.json)
    python tools/shorty1_studio.py --offline    # write the plan into this checkout's patches/ghidra/edits.json
    python tools/shorty1_studio.py --apply      # canonical Studio (integration only, under the Studio lock)
"""
import argparse
import json
import math
import struct
from pathlib import Path

import hamm_studio as hs

ROOT = Path(__file__).resolve().parents[1]
WORK = ROOT / 'BAG2_build/generated/shorty1/studio'
MAIN = 'Main Executable'


# ------------------------------------------------------------------------------------------------
# Songs (durations and levels)
# track: (version, sectors, old duration, new duration, old level, new level)
SONG_TRACKS = {200: ('USA', 2907, 1, 156, 165, 237), 203: ('JP', 2834, 1, 152, 165, 255)}
CHART_END = 871 + 7953
DURATION = lambda t: 0x80048CB0 + 2 * t
LEVEL = lambda t: 0x80048E70 + t


def song_edits(p):
    """Guarded duration and level entries of her two tracks (hamm_studio.Plan p)."""
    for track, (version, sectors, old_d, new_d, old_l, new_l) in SONG_TRACKS.items():
        assert new_d == math.ceil(sectors / 18.75) and new_d * 60 > CHART_END, 'XA must outlast her chart'
        have = struct.unpack('<H', p.get(MAIN, DURATION(track), 2))[0]
        if have != new_d:
            assert have == old_d, f'track {track} duration is {have}, not {old_d}: in use'
            p.put(MAIN, DURATION(track), struct.pack('<H', new_d),
                  f'XA track {track} (Shorty (BAG1), {version}) lasts {new_d} s', False)
        have = p.get(MAIN, LEVEL(track), 1)[0]
        if have != new_l:
            assert have == old_l, f'track {track} level is {have}, not {old_l}'
            p.put(MAIN, LEVEL(track), bytes([new_l]), f'XA track {track} (Shorty (BAG1), {version}) level {new_l}', False)


# ------------------------------------------------------------------------------------------------
# TWEAKS > SOUNDTRACK pages (options_edits(); the logic and its documentation are in
# tools/options_menus/soundtrack_pages.py, design notes/shorty1_port/SOUNDTRACK.md, test tools/test_soundtrack_pages.py):
#   CE Options Menus 800A6600..800A6DEF  paged SOUNDTRACK C (soundtrack_ports.c; was Kelly (1G)'s single row 5),
#                                        rows generated from the registry (soundtrack_rows.py): page 1 COMET,
#                                        SHORTY, KITTY-N, KELLY; page 2 KELLY (1G), SHORTY (1G) (save +0x3B bit 1);
#   CE Options Menus 800A0000 / 800A0010 chain heads -> its wrappers (predecessors kept: WIDESCREEN);
#   CE Options Pages 8009E5D8..8009E5E7  SOUNDTRACK label pointers rows 1..4 -> "" (the C draws the rows);
#   CE Options Pages 8009E642..8009E645  packed SOUNDTRACK bits rows 1..4 -> 0 (the C opens and stores).
def options_edits(p):
    """Guarded SOUNDTRACK pages edits; returns the import receipt (written on --offline / --apply)."""
    import sys
    sys.path.insert(0, str(ROOT / 'tools/options_menus'))
    import soundtrack_pages
    return soundtrack_pages.options_edits(p)


# ------------------------------------------------------------------------------------------------
# Plan, offline write and canonical apply (kelly1_studio).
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
    print(json.dumps({k: len(v) for k, v in p.changes.items()}))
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
