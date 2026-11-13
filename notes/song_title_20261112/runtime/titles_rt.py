"""All-titles runtime check (own emulator, see ../HANDOFF.md).

For each DEBUG > STAGE SELECT ring slot: the playing track, a screenshot of the settled name (and
of the beat pulse), and integrity checks that nothing else wrote over the song-title data during the
match: both VRAM bands (y 240 x 0..511 with the static block, y 496 x 32..511) equal what the HUD
pack carries (children 11 and 12).

    python titles_rt.py slots [first] [last]        -> titles_rt.json, shots/titles_<slot>_*.png
    python titles_rt.py jp                          -> SOUNDTRACK JP bits forced on, slots for tracks 2/4/5/7 + ports
"""
import json, os, sys, time
from pathlib import Path
import numpy as np
OUT = Path(__file__).resolve().parent
sys.path.insert(0, str(OUT.parents[1]/'gaso_port'/'runtime'))
sys.path.insert(0, str(OUT.parents[2]/'tools'))
from drv import *          # noqa
import song_title as S

SHOTS = OUT/'shots'; SHOTS.mkdir(exist_ok=True)
SONG = 0x800958F0          # CE_SongTitle (s16 timer, u8 alpha); updated below from the build's symbols
TRACK = 0x8008A350


def expected():
    """band A and band B from the image's HUD pack."""
    k = S.kids(S.kids((ce_paths.CANDIDATE/'files/BUST2.BIN').read_bytes())[S.HUD_ENTRY])
    return k[11], k[12]


def symbols_song():
    import json as j
    sym = j.loads((OUT.parents[2]/'BAG2_build/generated/timing_display/symbols.json').read_text())
    return sym['CE_SongTitle']


def integrity(tag):
    band_a, band_b = EXP
    p = OUT/f'_v_{tag}.bin'
    call('dump_vram', path=str(p), format='bin')
    v = np.fromfile(p, '<u2').reshape(512, 1024)
    if not os.environ.get('KEEP_VRAM'): p.unlink()
    got_a = v[240:256, 0:512].astype('<u2').tobytes()
    got_b = v[496:512, 32:512].astype('<u2').tobytes()
    return dict(band_a=got_a == band_a, band_b=got_b == band_b, b_left=bool(v[496:512, 0:32].any()))


def sample():
    t = rt(SONG, 4)
    return int.from_bytes(t[:2], 'little', signed=True), t[2]


SOUNDTRACK_BITS = 0x80054913   # runtime: expanded save +0x47, bits 0..3 = Kitty-N, Kelly, Shorty, Comet JP
PORT_ALT_BITS = 0x80054907     # runtime: expanded save +0x3B, bit 0 Kelly (1G) JP, bit 1 Shorty (1G) JP
JP_SLOTS = (2, 11, 3, 8, 12, 4)  # tracks 2/4/5/7 (-> 18/20/21/23), Kelly (1G) 16 -> 19, Shorty (1G) 200 -> 203


def all_jp():
    for at, bits in ((SOUNDTRACK_BITS, 0x0F), (PORT_ALT_BITS, 0x03)):
        v = rt(at, 1)[0] | bits
        call('write_memory', address=hex(at), data=bytes([v]).hex())


def slot_run(slot, tag='', pre=None):
    r = dict(slot=slot, tag=tag)
    boot(speed=1)
    if pre:
        pre()
        r['bits'] = [rt(SOUNDTRACK_BITS, 1)[0], rt(PORT_ALT_BITS, 1)[0]]
    debug_stage(slot, p1_cpu=80)
    end = time.monotonic() + 90
    while time.monotonic() < end:
        timer, alpha = sample()
        if alpha == 128 and timer >= 150:
            break
        time.sleep(.1)
    r['track'] = read(TRACK, 2, True); r['stage'] = read(0x8005FB56, 2, True)
    r['timer'], r['alpha'] = sample()
    r['shot'] = str(shot(f'titles_{tag}{slot:02d}_settled', SHOTS))
    # a beat pulse: wait for frames-since-beat 0..3
    for _ in range(200):
        if read(0x8005FB5E, 2, True) in (1, 2, 3):
            r['pulse'] = str(shot(f'titles_{tag}{slot:02d}_pulse', SHOTS)); break
        time.sleep(.02)
    r['early'] = integrity(f'{slot}a')
    time.sleep(30)
    r['late'] = integrity(f'{slot}b')
    r['track_late'] = read(TRACK, 2, True)
    return r


if __name__ == '__main__':
    SONG = symbols_song()
    EXP = expected()
    cmd = sys.argv[1]
    path = OUT/'titles_rt.json'
    results = json.loads(path.read_text()) if path.exists() else []
    if cmd == 'slots':
        first, last = (int(sys.argv[2]), int(sys.argv[3])) if len(sys.argv) > 3 else (0, 19)
        for slot in range(first, last + 1):
            try:
                r = slot_run(slot)
            except Exception as e:
                r = dict(slot=slot, tag='', error=repr(e)[:300])
            print(json.dumps(r), flush=True)
            results = [x for x in results if (x['slot'], x.get('tag')) != (slot, '')] + [r]
            path.write_text(json.dumps(results, indent=1))
    elif cmd == 'jp':
        for slot in JP_SLOTS:
            try:
                r = slot_run(slot, 'jp', all_jp)
            except Exception as e:
                r = dict(slot=slot, tag='jp', error=repr(e)[:300])
            print(json.dumps(r), flush=True)
            results = [x for x in results if (x['slot'], x.get('tag')) != (slot, 'jp')] + [r]
            path.write_text(json.dumps(results, indent=1))
