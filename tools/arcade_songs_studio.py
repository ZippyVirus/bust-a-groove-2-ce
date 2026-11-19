"""Guarded Studio edits for the arcade songs (NEW CE tool, 2026-11-18; tools/capoeira1_studio.py's recipe).

Main Executable, CE 224-entry XA tables, indexed by the songs' logical tracks (tools/arcade_songs.py SONGS):
  duration u16 at 80048CB0 + 2 * track: 1 -> ceil(sectors / 18.75), the stop rule of every port (docs/PORTING_BAG1.md
           s5); asserted to outlast the song's chart (first beat + duration frames < duration * 60). The arcade's own
           stop table is not used (its Korean Pander entry says 160 s for a 143.7 s recording).
  level    u8 at 80048E70 + track: 165 -> the native default within 1 dB of the native songs' median RMS (10..70 s,
           notes/song_volume_20261026/levels.json), else 165 scaled by the difference, capped at 255
           (tools/build_capoeira1.level_for). Measured on the encoded audio (decoded by tools/xa_split.py).
Every entry held the unused defaults (duration 1, level 165) when checked on 2026-11-18; the guard stops otherwise.

    python tools/arcade_songs_studio.py              # plan and print (BAG2_build/generated/arcade_songs/studio/plan.json)
    python tools/arcade_songs_studio.py --offline    # write the plan into this checkout's patches/ghidra/edits.json
    python tools/arcade_songs_studio.py --apply      # canonical Studio (integration only, under the Studio lock)
"""
import argparse
import json
import math
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import hamm_studio as hs  # noqa: E402

WORK = ROOT / 'BAG2_build/generated/arcade_songs/studio'
MAIN = 'Main Executable'
OLD_DURATION, OLD_LEVEL = 1, 165
DURATION = lambda t: 0x80048CB0 + 2 * t
LEVEL = lambda t: 0x80048E70 + t


def report():
    """Per song: sectors, duration entry, chart end, RMS/peak, level. Cached in WORK/report.json by audio hash."""
    import arcade_songs as A
    import build_capoeira1 as C
    median = C.native_median()
    out = []
    for s in A.table():
        sectors = A.audio_sectors(s['key'])
        rms, peak = C.measure(sectors)
        end = s['first_beat'] + s['duration_frames']
        out.append(dict(key=s['key'], track=s['track'], sectors=len(sectors), seconds=round(len(sectors) / 18.75, 2),
                        duration=math.ceil(len(sectors) / 18.75), chart_end_frames=end,
                        rms_dbfs=round(rms, 2), peak_dbfs=round(peak, 2), native_median_dbfs=round(median, 2),
                        level=C.level_for(rms, median), arcade_level=s['arcade_level'], arcade_stop=s['arcade_stop']))
    return out


def song_edits(p, rows=None):
    for r in rows or report():
        t = r['track']
        assert r['duration'] * 60 > r['chart_end_frames'], f"{r['key']}: the XA stops before the chart ends"
        have = struct.unpack('<H', p.get(MAIN, DURATION(t), 2))[0]
        if have != r['duration']:
            assert have == OLD_DURATION, f'track {t} duration is {have}, not {OLD_DURATION}: in use'
            p.put(MAIN, DURATION(t), struct.pack('<H', r['duration']),
                  f"XA track {t} (arcade {r['key']}) lasts {r['duration']} s", False)
        have = p.get(MAIN, LEVEL(t), 1)[0]
        if have != r['level']:
            assert have == OLD_LEVEL, f'track {t} level is {have}, not {OLD_LEVEL}'
            p.put(MAIN, LEVEL(t), bytes([r['level']]), f"XA track {t} (arcade {r['key']}) level {r['level']}", False)


def make():
    rows = report()
    p = hs.Plan()
    song_edits(p, rows)
    return p, rows


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--offline', action='store_true', help="write into this checkout's patches/ghidra/edits.json")
    ap.add_argument('--apply', action='store_true', help='canonical Studio (integration, Studio lock)')
    a = ap.parse_args()
    p, rows = make()
    WORK.mkdir(parents=True, exist_ok=True)
    (WORK / 'plan.json').write_text(json.dumps(p.changes, indent=2) + '\n')
    (WORK / 'report.json').write_text(json.dumps(rows, indent=1) + '\n')
    for r in rows:
        print(f"{r['key']:12} track {r['track']:3} {r['seconds']:7.2f} s -> {r['duration']:3} s, chart ends "
              f"{r['chart_end_frames'] / 60:6.1f} s, RMS {r['rms_dbfs']:6.2f} peak {r['peak_dbfs']:5.2f} -> level "
              f"{r['level']} (arcade {r['arcade_level']})")
    if a.offline:
        import widescreen
        widescreen.write_offline(p)
        print('wrote patches/ghidra/edits.json (offline)')
    if a.apply:                                           # capoeira1_studio.py's apply loop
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
                    __import__('time').sleep(3)


if __name__ == '__main__':
    main()
