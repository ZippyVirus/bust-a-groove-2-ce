"""Guarded Studio edits for Capoeira (BAG1) ("Capoeira (1G)", roster id 37).

NEW CE port tool (2026-11-13), tools/shorty1_studio.py's recipe: every change carries the current bytes as its
guard, so a second run changes nothing (and stops at its first guard). A roster character needs no ring, remap or
row edits (tools/stage_ring.py and tools/roster.py derive those at link), so only data the link does not own is here.

Songs (song_edits(); measured by tools/build_capoeira1.song_report()):
Main Executable, CE 224-entry XA tables (duration u16 at 80048CB0 + 2 * track, level u8 at 80048E70 + track):
  80048E16 duration of track 179 (BUST2E19.XA channel 3, his USA song "Capoeira", BAG1 USA DANCEXA2.XA channel 2,
           3231 sectors = 172.32 s): 1 -> 173 (chart: first beat 650 + 8355 frames = 9005 < 10380).
  80048E1C duration of track 182 (BUST2E19.XA channel 6, his JP song "Uwasa no Capoeira", BAG1 JP DANCEXA2.XA
           channel 2, 3139 sectors = 167.41 s): 1 -> 168 (the same chart: 9005 < 10080).
  80048F23 level of track 179: 165 -> 177. The USA song measures -12.46 dBFS RMS over 10..70 s against the native
           median -11.85 (notes/song_volume_20261026/levels.json): 165 * 10^(0.61/20) = 177; peak -0.28 dBFS.
  80048F26 level of track 182: 165 -> 255. The JP song measures -16.09 dBFS (4.24 dB below the median; 268 capped
           at 255 as the other JP port songs, so it stays about 0.4 dB quieter); peak -0.50 dBFS.
  Neither level was checked by ear. These entries exist already (duration 1, level 165: the silent channel's
  defaults); nothing else reads them.

SOUNDTRACK (options_edits()): his record has an alt_track, so tools/options_menus/soundtrack_rows.py lists a
"CAPOEIRA (1G)" row (save +0x3B bit mask 0x08) and the paged SOUNDTRACK C is re-imported with that row
(tools/options_menus/soundtrack_pages.py, Shorty (1G)'s design notes/shorty1_port/SOUNDTRACK.md).

    python tools/capoeira1_studio.py              # plan and print (writes BAG2_build/generated/capoeira1/studio/plan.json)
    python tools/capoeira1_studio.py --offline    # write the plan into this checkout's patches/ghidra/edits.json
    python tools/capoeira1_studio.py --apply      # canonical Studio (integration only, under the Studio lock)
"""
import argparse
import json
import math
import struct
import sys
from pathlib import Path

import hamm_studio as hs

ROOT = Path(__file__).resolve().parents[1]
WORK = ROOT / 'BAG2_build/generated/capoeira1/studio'
MAIN = 'Main Executable'

# track: (version, sectors, old duration, new duration, old level, new level, chart end)
SONG_TRACKS = {179: ('USA', 3231, 1, 173, 165, 177, 650 + 8355), 182: ('JP', 3139, 1, 168, 165, 255, 650 + 8355)}
DURATION = lambda t: 0x80048CB0 + 2 * t
LEVEL = lambda t: 0x80048E70 + t


def song_edits(p):
    """Guarded duration and level entries of his two tracks (hamm_studio.Plan p)."""
    for track, (version, sectors, old_d, new_d, old_l, new_l, end) in SONG_TRACKS.items():
        assert new_d == math.ceil(sectors / 18.75) and new_d * 60 > end, 'XA must outlast his chart'
        have = struct.unpack('<H', p.get(MAIN, DURATION(track), 2))[0]
        if have != new_d:
            assert have == old_d, f'track {track} duration is {have}, not {old_d}: in use'
            p.put(MAIN, DURATION(track), struct.pack('<H', new_d),
                  f'XA track {track} (Capoeira (BAG1), {version}) lasts {new_d} s', False)
        have = p.get(MAIN, LEVEL(track), 1)[0]
        if have != new_l:
            assert have == old_l, f'track {track} level is {have}, not {old_l}'
            p.put(MAIN, LEVEL(track), bytes([new_l]), f'XA track {track} (Capoeira (BAG1), {version}) level {new_l}',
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
