"""The arcade's 18 extra songs in BAG2CE (NEW CE tool, 2026-11-18; plan notes/arcade_songs_20261118/PLAN.md).

"Bust A Move 2 Dance Tengoku Mix" (MAME set bam2) has six alternate songs ("NEO <character>", Japan/English cabinet)
and twelve Korean songs (Korea cabinet) that the console never had. Each one plays on its character's own BAG2 stage
with the arcade's own chart for it (own tempo, beat count, first beat and sections: arcade_songs.json, read from the
stage overlays in flash ROM u19). Per song the arcade changes only the audio file, the stop time, the level and the
chart pointer (PLAN.md s3); so does this port:

  audio   the hard-disk recording (BAG2_decoded/ARCADE_HDD/NNN.wav, 44.1 kHz 16-bit, exported by tools/bam2hdd.py),
          encoded to standard XA by tools/xa_encode.py and laid into a free song-length channel with no disc growth
          (tools/xa_track_map.py moves the short clips out of those channels; the song's logical track maps there)
  chart   the arcade chart bytes, unchanged, in one archive row that the chart switch reads (tools/arcade_charts.py)
  length  ceil(sectors / 18.75) s, the stop rule every port uses (docs/PORTING_BAG1.md s5): never the arcade's table
  level   measured against the native songs' median (tools/arcade_songs_studio.py)
  title   the arcade's own title strip where it has one (tools/arcade_lettering.py), see TITLES
  menu    an entry of its stage's group in tools/soundtrack_songs.json (25 %, offered after the stage's first play)

Inputs are never committed: the WAVs and ROMs stay where tools/bam2hdd.py and MAME left them; the encoded audio is
cached in BAG2_build/generated/arcade_songs and pinned by hash in tools/audio_assets/arcade_songs.json.

    python tools/arcade_songs.py            # encode what is missing (minutes), check the pins, print the table
    python tools/arcade_songs.py pin        # (re)write the pins after a deliberate encoder change
"""
import hashlib
import json
import math
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

DATA = ROOT / 'notes/arcade_songs_20261118/arcade_songs.json'
WAVS = ROOT / 'BAG2_decoded/ARCADE_HDD'
CACHE = ROOT / 'BAG2_build/generated/arcade_songs'
PINS = ROOT / 'tools/audio_assets/arcade_songs.json'
ROWS_PER_SECOND = 18.75

STAGES = ('HEAT', 'STRIKE', 'COMET', 'TUTOMU', 'KELLY', 'SHORTY', 'PANDER', 'KITTY', 'HIRO', 'BIO', 'CAPOEIRA', 'ROBOZ')

# (key, arcade set, arcade slot, stage id, logical XA track, destination file, destination channel)
# Destinations: the song-length channels tools/xa_track_map.py frees (zero growth; E21 channel 7 stays spare).
# Logical tracks: a song in a channel that was empty keeps that channel's own number; a song in a channel a clip left
# takes a free number (python tools/xa_extend.py logical), because the clip keeps its own number (ending lists ask for it).
SONGS = (
    ('neo_heat',    'jp_neo',  'HEAT',     0, 209, 'BUST2E22.XA', 1),
    ('neo_bio',     'jp_neo',  'BIO',      9, 202, 'BUST2E22.XA', 2),
    ('kr_bio',      'kr_main', 'BIO',      9, 204, 'BUST2E22.XA', 4),
    ('neo_roboz',   'jp_neo',  'ROBOZ',   11, 205, 'BUST2E22.XA', 5),
    ('kr_comet',    'kr_main', 'COMET',    2, 207, 'BUST2E22.XA', 7),
    ('neo_kelly',   'jp_neo',  'KELLY',    4, 210, 'BUST2E19.XA', 0),
    ('kr_pander',   'kr_main', 'PANDER',   6, 211, 'BUST2E19.XA', 1),
    ('kr_strike',   'kr_main', 'STRIKE',   1, 178, 'BUST2E19.XA', 2),
    ('kr_hiro',     'kr_main', 'HIRO',     8, 180, 'BUST2E19.XA', 4),
    ('kr_capoeira', 'kr_main', 'CAPOEIRA', 10, 212, 'BUST2E19.XA', 5),
    ('kr_shorty',   'kr_main', 'SHORTY',   5, 213, 'BUST2E19.XA', 7),
    ('neo_comet',   'jp_neo',  'COMET',    2, 214, 'BUST2_03.XA', 6),
    ('kr_tutomu',   'kr_main', 'TUTOMU',   3, 215, 'BUST2_04.XA', 4),
    ('kr_roboz',    'kr_main', 'ROBOZ',   11, 217, 'BUST2_04.XA', 6),
    ('kr_heat',     'kr_main', 'HEAT',     0, 218, 'BUST2E21.XA', 0),
    ('kr_kitty',    'kr_main', 'KITTY',    7, 194, 'BUST2E21.XA', 2),
    ('kr_kelly',    'kr_main', 'KELLY',    4, 196, 'BUST2E21.XA', 4),
    ('neo_shorty',  'jp_neo',  'SHORTY',   5, 219, 'BUST2E21.XA', 5),
)
SIX = tuple(s[0] for s in SONGS if s[1] == 'jp_neo')
KOREAN = tuple(s[0] for s in SONGS if s[1] == 'kr_main')


def table():
    """[{key, set, slot, stage, track, file, channel, hdd, chart: bytes, first_beat, duration, beats, ...}]"""
    data = json.loads(DATA.read_text(encoding='utf-8'))['sets']
    out = []
    for key, set_, slot, stage, track, name, ch in SONGS:
        e = next(x for x in data[set_] if x['slot'] == slot)
        if STAGES.index(slot) != stage or e['track'] % 16 != stage:
            raise ValueError(f'{key}: arcade slot {slot} is not stage {stage}')
        c = e['chart']
        out.append(dict(key=key, set=set_, slot=slot, stage=stage, track=track, file=name, channel=ch,
                        hdd=e['hdd_file'].split('.')[0], chart=bytes.fromhex(c['hex']), first_beat=c['first_beat_frame'],
                        duration_frames=c['duration_frames'], beats=c['beats'], intro_beats=c['intro_beats'],
                        sections=c['sections'], arcade_level=e['level'], arcade_stop=e['stop_seconds'],
                        u19_offset=c['u19_offset']))
    return out


def song(key):
    return next(s for s in table() if s['key'] == key)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def pins():
    return json.loads(PINS.read_text()) if PINS.exists() else {}


def cached(hdd):
    return CACHE / f'{hdd}.xa'


def encode_missing(keys=None, batch=6):
    """Encode every song whose cached audio is missing (all streams of a batch together; minutes)."""
    import numpy as np
    import xa_encode as E
    todo = [s for s in table() if (keys is None or s['key'] in keys) and not cached(s['hdd']).exists()]
    CACHE.mkdir(parents=True, exist_ok=True)
    for i in range(0, len(todo), batch):
        part = todo[i:i + batch]
        pcms = []
        for s in part:
            pcm, rate = E.read_wav(WAVS / f"{s['hdd']}.wav")
            if rate != E.RATE_IN:
                raise ValueError(f"{s['hdd']}.wav: {rate} Hz")
            pcms.append(E.resample(pcm))
        for s, pcm, (payloads, decoded) in zip(part, pcms, E.encode_songs(pcms)):
            raw = b''.join(E.sectors(payloads, 1, 0))
            cached(s['hdd']).write_bytes(raw)
            n = len(pcm)
            err = pcm.astype(np.float64) - decoded[:n].astype(np.float64)
            snr = 10 * np.log10((pcm.astype(np.float64) ** 2).sum() / max((err ** 2).sum(), 1.0))
            (CACHE / f"{s['hdd']}.json").write_text(json.dumps(dict(samples=n, sectors=len(payloads), snr_db=round(snr, 2))))
            print(f"encoded {s['key']} ({s['hdd']}.wav): {len(payloads)} sectors, SNR {snr:.2f} dB", flush=True)


def audio_sectors(key):
    """The song's XA audio sectors (file 1, channel 0; tools/xa_extend.relabel renames them), checked against the pin."""
    s = song(key)
    raw = cached(s['hdd']).read_bytes()
    pin = pins().get('songs', {}).get(key)
    if pin and pin['xa_sha256'] != sha(raw):
        raise ValueError(f"{key}: cached audio {cached(s['hdd'])} does not match its pin (re-encode or re-pin)")
    return [raw[i:i + 2336] for i in range(0, len(raw), 2336)]


def duration_entry(sectors):
    return math.ceil(sectors / ROWS_PER_SECOND)


def song_placements():
    """tools/xa_extend.PORT_SONGS hook: each song in its channel under its logical track (the map sends it there)."""
    return [dict(file=s['file'], channel=s['channel'], track=s['track'], kind='song',
                 label=f"arcade {s['key']} ({s['hdd']}.wav)", sectors=audio_sectors(s['key'])) for s in table()]


def charts():
    """[(logical track, chart bytes)] in chart-row order (tools/song_charts.py)."""
    return [(s['track'], s['chart']) for s in table()]


def write_pins():
    out = dict(about='sha256 of the arcade songs\' inputs and of their encoded XA (tools/arcade_songs.py, tools/xa_encode.py). '
                     'Inputs: BAG2_decoded/ARCADE_HDD (tools/bam2hdd.py from MAME bam2). Re-pin only after a deliberate '
                     'encoder change, and say so in the handoff.', songs={})
    for s in table():
        wav = (WAVS / f"{s['hdd']}.wav").read_bytes()
        raw = cached(s['hdd']).read_bytes()
        meta = json.loads((CACHE / f"{s['hdd']}.json").read_text())
        out['songs'][s['key']] = dict(hdd=s['hdd'], wav_sha256=sha(wav), xa_sha256=sha(raw), sectors=len(raw) // 2336,
                                      snr_db=meta['snr_db'])
    PINS.parent.mkdir(parents=True, exist_ok=True)
    PINS.write_text(json.dumps(out, indent=1) + '\n', newline='\n')


def check_pins():
    p = pins().get('songs', {})
    for s in table():
        if s['key'] not in p:
            raise ValueError(f"{s['key']}: no pin")
        if sha((WAVS / f"{s['hdd']}.wav").read_bytes()) != p[s['key']]['wav_sha256']:
            raise ValueError(f"{s['key']}: {s['hdd']}.wav is not the pinned recording")
        audio_sectors(s['key'])


def main():
    if sys.argv[1:2] == ['pin']:
        encode_missing()
        write_pins()
        print('pinned', PINS)
        return
    encode_missing()
    if PINS.exists():
        check_pins()
    for s in table():
        n = len(cached(s['hdd']).read_bytes()) // 2336
        end = s['first_beat'] + s['duration_frames']
        print(f"{s['key']:12} {s['hdd']} stage {s['stage']:2} track {s['track']:3} {s['file']} ch{s['channel']} "
              f"{n} sectors = {duration_entry(n)} s; chart {len(s['chart'])} B, {s['beats']} beats, ends {end / 60:.1f} s")


if __name__ == '__main__':
    main()
