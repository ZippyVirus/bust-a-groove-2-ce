"""Extend a short BUST2Exx ending XA file so a silent channel can carry a whole song (NEW CE tool, 2026-11-09).

First use: Shorty (1G)'s two songs (tools/build_shorty1.py). Design: notes/character_capacity/DESIGN.md s6
("XA silent channels"): the 24 BUST2Exx files hold 89 silent channels whose track numbers already have
duration and level entries in the CE 224-entry XA tables, but a channel only plays as long as its file. This
tool lays song sectors into such a channel and grows the file with empty interleave until the song fits.

Layout rules (checked by tools/test_xa_extend.py):
- sector i of a BAG2 XA file belongs to channel i % 8 (8-way interleave, one audio sector in eight at 2x);
- every original sector before the file's last one keeps its bytes and its position (existing clips play
  exactly as before); the original last sector (the file EOF sector, submode 0x80) moves to the new end;
- the target channel must be silent (no audio sector) in the input file;
- every new slot that is not song audio is a copy of one of the file's own silent-slot sectors (subheader
  01 00 00 00, submode 0: not audio, so the ADPCM decoder skips it), as the retail files fill unused slots;
- song sectors keep their payload and their own EOF flags; only the file/channel bytes of both subheader
  copies are rewritten and the form-2 EDC recomputed (as tools/build_kelly1.install_songs does);
- the file's last slot is never song audio (a row is added when it would be);
- **a song never ends at the end of its file** (2026-11-10): Xa_Update stops a track when its clock reaches the
  duration entry, ceil(sectors / 18.75) seconds, up to a second after the song's last sector, and the drive runs
  ahead of that clock (measured 1.6 s: at clock 155.8 s the read position was row 2952 of a 2907-row song). Until
  the stop the drive keeps reading, and the XA filter (file number 1, the song's channel) also passes the next file
  on the disc (BUST2E23 channel 0, Heat's ending clip, follows BUST2E22). So the file is at least
  ceil(duration entry * 18.75) + GUARD_ROWS rows long: the read stays in this file's silent slots.

Channel policy (eligible()): a port song takes any channel that is silent in the retail ending file. (Until
2026-11-13 tools/ending_themes.py, removed, owned some channels and the ending music list moved requests on
channels 2/4/5/7 by +4/+8; both rules went with it.)

Build order: port songs are laid on the retail ending file by generate(), which writes
BAG2_build/generated/port_songs/<file> and report.json. Ports register their placements in PORT_SONGS
(module names with a song_placements() function).

    python tools/xa_extend.py                 # generate every registered port song file
    python tools/xa_extend.py channels        # list eligible channels per ending file
    python tools/xa_extend.py logical         # logical track numbers a new port song may take
    python tools/xa_extend.py slots [SECTORS] # free song-length slots and the cost of each extension (track map)

Track map (tools/xa_track_map.py, 2026-11-12, rebased 2026-11-14): a placement may carry a logical `track` that differs
from its slot (file * 8 + channel); Xa_Play then finds it through the map. Such a slot must also satisfy
eligible_physical(): its own track number is never requested by an ending music list.
"""
import hashlib
import json
import math
import os
import struct
import sys
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

SECTOR = 2336
RETAIL = ROOT / 'extracted/USA/XA'
GENERATED = Path(os.environ.get('BAG2_XA_GENERATED') or ROOT / 'BAG2_build/generated')   # a test build isolates its own
OUT = GENERATED / 'port_songs'
PORT_SONGS = ('build_shorty1', 'build_hiro1', 'build_kittyn1', 'build_capoeira1', 'build_robo1',
              'xa_track_map', 'arcade_songs')   # modules with song_placements(); later ports add theirs here
                                # (xa_track_map: clips moved out of song channels; arcade_songs: the arcade's 18 songs)
GEN = 2                                    # bump to invalidate cached outputs
ROWS_PER_SECOND = 18.75                    # one channel's sectors a second (150 sectors / 8 channels)
GUARD_ROWS = 150                           # 8 s of silent rows after the duration entry's cutoff (the drive's
                                           # read position led the clock by 1.6 s in the runtime log, 2026-11-10)


def duration_entry(sectors):
    """The XA length-table value of a song of this many audio sectors (docs/PORTING_BAG1.md s5)."""
    return math.ceil(sectors / ROWS_PER_SECOND)


def rows_for(sectors):
    """Rows a file needs so a song of this many sectors is cut off (duration entry) inside the file."""
    return math.ceil(duration_entry(sectors) * ROWS_PER_SECOND) + GUARD_ROWS


def file_index(name):
    """Disc name -> XA table file index (track >> 3): BUST2_01..04 = 0..3, BUST2E01..E24 = 4..27."""
    stem = Path(name).stem.upper()
    if stem.startswith('BUST2E'):
        return int(stem[6:]) + 3
    return int(stem[6:]) - 1


def file_name(index):
    return f'BUST2_0{index + 1}.XA' if index < 4 else f'BUST2E{index - 3:02d}.XA'


def track_of(name, channel):
    return file_index(name) * 8 + channel


def sectors_of(data):
    if len(data) % SECTOR:
        raise ValueError('not a 2336-byte-sector XA file')
    return [data[i:i + SECTOR] for i in range(0, len(data), SECTOR)]


def is_audio(sector):
    return bool(sector[2] & 4)


def channel_audio(data, channel):
    """Audio sectors of a channel, in file order (the song as an XA filter on that channel plays it)."""
    return [s for s in sectors_of(data) if s[1] == channel and is_audio(s)]


def audio_counts(data):
    counts = [0] * 8
    for s in sectors_of(data):
        if is_audio(s) and s[1] < 8:
            counts[s[1]] += 1
    return counts


_EDC_TABLE = None


def _edc(blocks):
    """CD-ROM XA form-2 EDC of many equal-length byte strings at once (uint8[k, n] -> uint32[k]). Was
    ending_themes.edc_many (that tool was removed 2026-11-13)."""
    global _EDC_TABLE
    if _EDC_TABLE is None:
        table = []
        for i in range(256):
            e = i
            for _ in range(8):
                e = (e >> 1) ^ (0xD8018001 if e & 1 else 0)
            table.append(e)
        _EDC_TABLE = np.array(table, np.uint32)
    e = np.zeros(len(blocks), np.uint32)
    for i in range(blocks.shape[1]):
        e = (e >> np.uint32(8)) ^ _EDC_TABLE[(e ^ blocks[:, i]) & 0xFF]
    return e


def relabel(sectors, file_number, channel):
    """Song sectors with both subheader copies naming this file and channel and the EDC recomputed. The
    payload, coding byte, submode (including the song's own EOF flag) and bytes 2312..2331 are kept."""
    if not sectors:
        return []
    sec = np.frombuffer(b''.join(sectors), np.uint8).reshape(-1, SECTOR).copy()
    if not (sec[:, 2] & 4).all():
        raise ValueError('song sectors must all be audio')
    sec[:, 0] = sec[:, 4] = file_number
    sec[:, 1] = sec[:, 5] = channel
    sec[:, 2332:2336] = _edc(sec[:, :2332]).astype('<u4').view(np.uint8).reshape(-1, 4)
    return [bytes(s) for s in sec]


def filler_of(sectors):
    """One of the file's own silent-slot sectors (not audio, submode 0, before the EOF sector)."""
    for s in sectors[:-1]:
        if s[2] == 0 and s[6] == 0 and not is_audio(s):
            return s
    raise ValueError('the file has no silent-slot sector to copy')


def extend(data, songs):
    """data: an XA file whose last sector is its EOF sector. songs: {channel: [audio sectors]} for silent
    channels. Returns the extended file (bytes)."""
    old = sectors_of(data)
    eof = old[-1]
    in_place = all(rows_for(len(s)) <= len(old) // 8 and (ch != 7 or len(s) < len(old) // 8) for ch, s in songs.items())
    if not eof[2] & 0x80 or (is_audio(eof) and not (in_place and 7 not in songs)):
        # BUST2_01..04 end with channel 7's last audio sector (EOF flag set): fine while nothing grows or touches ch 7
        raise ValueError('the last sector is not the file EOF sector')
    counts = audio_counts(data)
    for ch, secs in songs.items():
        if not 0 <= ch < 8:
            raise ValueError(f'channel {ch}')
        if counts[ch]:
            raise ValueError(f'channel {ch} is not silent ({counts[ch]} audio sectors)')
        if not secs:
            raise ValueError(f'channel {ch}: empty song')
    filler = filler_of(old)
    file_number = eof[0]
    placed = {ch: relabel(secs, file_number, ch) for ch, secs in songs.items()}
    rows = max([math.ceil(len(old) / 8)] + [rows_for(len(s)) for s in placed.values()])
    if 7 in placed and len(placed[7]) >= rows:
        rows += 1                                     # keep the last slot for the EOF sector
    total = rows * 8
    out = []
    for i in range(total):
        ch, row = i % 8, i // 8
        if ch in placed and row < len(placed[ch]):
            out.append(placed[ch][row])
        elif i < len(old) - 1:
            out.append(old[i])
        else:
            out.append(filler)
    if out[-1] is not filler and out[-1] is not old[-1]:
        raise AssertionError('the last slot would hold song audio')
    out[-1] = eof
    return b''.join(out)


def check_extended(original, extended, songs):
    """Raise unless extended is original with songs laid in (the invariants in the module docstring)."""
    old, new = sectors_of(original), sectors_of(extended)
    if len(new) % 8 or len(new) < len(old) or new[-1] != old[-1]:
        raise ValueError('size or EOF sector wrong')
    for i, s in enumerate(old[:-1]):
        if i % 8 not in songs and new[i] != s:
            raise ValueError(f'original sector {i} changed')
    for ch, secs in songs.items():
        got = channel_audio(extended, ch)
        if len(got) != len(secs) or any(a[8:2332] != b[8:2332] or a[2:4] != b[2:4] for a, b in zip(got, secs)):
            raise ValueError(f'channel {ch} does not hold the song')
        idx = [i for i, s in enumerate(new) if is_audio(s) and s[1] == ch]
        if idx != list(range(ch, ch + 8 * len(secs), 8)):
            raise ValueError(f'channel {ch}: song not contiguous from slot 0')
    for ch in range(8):
        if ch not in songs and audio_counts(extended)[ch] != audio_counts(original)[ch]:
            raise ValueError(f'channel {ch} audio count changed')
    for ch, secs in songs.items():
        if len(new) // 8 < rows_for(len(secs)):
            raise ValueError(f'channel {ch}: the file ends before the song is cut off (duration entry + guard)')


# ------------------------------------------------------------------------------------------------
# Policy: which channels a port song may take, and where the build's copy of a file lives.
def base_path(name):
    """The file as the build has it before port songs: the retail ending file, or, for a file that a moved clip left
    (tools/xa_track_map.py SOURCES: BUST2_03/04 from frida_model, BUST2E19/E21/E22 from retail), its cleared copy."""
    import xa_track_map
    if name in xa_track_map.SOURCES:
        path = xa_track_map.CLEARED / name
        if not path.exists():
            xa_track_map.write_cleared()
        return path
    return RETAIL / name


def eligible(name):
    """Channels of a file a port song may take: silent in its base file (retail ending files; BUST2_03/04 only once a
    clip has left a channel)."""
    stem = Path(name).stem.upper()
    if not stem.startswith('BUST2E') and name not in __import__('xa_track_map').SOURCES:
        raise ValueError('only the BUST2Exx ending files and the files the moved clips left have silent channels')
    counts = audio_counts(base_path(name).read_bytes())
    return [ch for ch in range(8) if not counts[ch]]


_REQUESTED = None


def requested_tracks():
    """Every logical track an ending music list requests (all 18 endings' lists, read from the disc archive)."""
    global _REQUESTED
    if _REQUESTED is None:
        import bag2endings
        read, table, _ = bag2endings.load('USA', str(ROOT / 'extracted/USA'))
        out = set()
        for c in range(18):
            d, _ = read(c, table(0, c), 8 * 32)
            for i in range(0, len(d) - 7, 8):
                t, tr = struct.unpack_from('<ii', d, i)
                if t < 0:
                    break
                out.add(tr)
        _REQUESTED = out
    return _REQUESTED


def eligible_physical(name):
    """Channels of an ending file a track may be *mapped onto* (tools/xa_track_map.py): silent in the retail file and
    whose own track number (file * 8 + channel) no ending music list requests, so no request that used to play
    silence now plays the moved audio."""
    reserved = requested_tracks() - __import__('xa_track_map').moved_away()   # a moved clip's number follows the clip
    return [ch for ch in eligible(name) if track_of(name, ch) not in reserved]


_LOGICAL = {}


def placements():
    """{file name: {channel: (module, label, sectors)}} from every PORT_SONGS module."""
    import importlib
    out = {}
    for module in PORT_SONGS:
        for p in importlib.import_module(module).song_placements():
            chans = out.setdefault(p['file'], {})
            if p['channel'] in chans:
                raise ValueError(f"{p['file']} channel {p['channel']} is placed twice ({module})")
            chans[p['channel']] = (module, p['label'], p['sectors'])
            _LOGICAL[(p['file'], p['channel'])] = p.get('track')
    return out


def current_file(n):
    """The build's copy of XA file n (BUST2_01..04 = 0..3, BUST2E01..E24 = 4..27) with every port song and moved
    clip laid in: the port_songs output if it exists, else the cleared BUST2_03/04, frida_model's copy, retail."""
    name = file_name(n)
    from xa_track_map import CLEARED, GENERATED as FRIDA
    for path in (OUT / name, CLEARED / name, FRIDA / name, RETAIL / name):
        if path.exists():
            return path.read_bytes()
    raise FileNotFoundError(name)


def slots(sectors=2907):
    """Where a song of this many audio sectors can go (tools/xa_track_map.py lets any eligible silent channel carry
    any logical track): free song-length channels (no disc growth), then each ending file's cost to be extended to
    song length, per song it could then hold. Returns (zero_growth, extensions); extensions sorted by cost per song."""
    need = rows_for(sectors)
    zero, ext = [], []
    for n in range(28):
        name = file_name(n)
        data = current_file(n)
        rows = len(data) // SECTOR // 8
        counts = audio_counts(data)
        if n < 4:
            free = [c for c in range(8) if not counts[c]]
        else:
            free = [c for c in eligible_physical(name) if not counts[c]]
        if not free:
            continue
        if rows >= need:
            zero += [(name, c) for c in free]
        else:
            cost = (need - rows) * 8
            ext.append(dict(file=name, rows=rows, channels=free, sectors=cost, per_song=round(cost / len(free))))
    return zero, sorted(ext, key=lambda e: e['per_song'])


def free_logical(count=None):
    """Logical track numbers a new port song may take (>= 32): no ending requests it, its own natural slot is silent in
    the build, and no placement already uses it (as logical track or as slot). The song's physical slot is any entry
    of slots(); xa_track_map.pairs() records the pair."""
    import importlib
    reserved = requested_tracks()
    used = set()
    for module in PORT_SONGS:
        for p in importlib.import_module(module).song_placements():
            used |= {p.get('track'), track_of(p['file'], p['channel'])}
    out = []
    for t in range(32, 224):
        if t in reserved or t in used:
            continue
        if audio_counts(current_file(t >> 3))[t & 7] == 0:
            out.append(t)
    return out if count is None else out[:count]


def generate():
    """Write every file that carries a port song into OUT; returns the report (also OUT/report.json)."""
    import xa_track_map
    report = dict(schema=1, gen=GEN, files={}, tracks={})
    report['cleared'] = xa_track_map.write_cleared()     # the files the moved clips left: the bases of their songs
    report['moves'] = {str(t): dict(file=f, channel=c) for t, _, _, f, c, _ in xa_track_map.MOVES}
    chosen = placements()
    for name in xa_track_map.SOURCES:                     # a file a clip left that takes no song is still written
        chosen.setdefault(name, {})
    for name, chans in sorted(chosen.items()):
        allowed, allowed_mapped = eligible(name), eligible_physical(name)
        for ch in chans:
            mapped = _LOGICAL.get((name, ch)) not in (None, track_of(name, ch))
            ok = allowed_mapped if mapped else allowed
            if ch not in ok:
                raise ValueError(f'{name} channel {ch} is not eligible (allowed {ok})')
        src = base_path(name)
        data = src.read_bytes()
        songs = {ch: secs for ch, (_, _, secs) in chans.items()}
        ext = extend(data, songs) if songs else data
        check_extended(data, ext, songs)
        OUT.mkdir(parents=True, exist_ok=True)
        (OUT / name).write_bytes(ext)
        report['files'][name] = dict(base=str(src.relative_to(ROOT)).replace('\\', '/'),
                                     base_sha256=hashlib.sha256(data).hexdigest(),
                                     sectors=len(ext) // SECTOR, grown=(len(ext) - len(data)) // SECTOR,
                                     sha256=hashlib.sha256(ext).hexdigest())
        for ch, (module, label, secs) in sorted(chans.items()):
            logical = _LOGICAL.get((name, ch))
            report['tracks'][str(track_of(name, ch) if logical is None else logical)] = dict(
                file=name, channel=ch, module=module, label=label, physical_track=track_of(name, ch),
                sectors=len(secs), duration_entry=duration_entry(len(secs)),
                silent_rows_after=len(ext) // SECTOR // 8 - len(secs))
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / 'report.json').write_text(json.dumps(report, indent=1) + '\n')
    return report


def main():
    if len(sys.argv) > 1 and sys.argv[1] == 'logical':
        free = free_logical()
        print(len(free), 'free logical tracks:', free)
        return
    if len(sys.argv) > 1 and sys.argv[1] == 'slots':
        count = int(sys.argv[2]) if len(sys.argv) > 2 else 2907
        zero, ext = slots(count)
        print(f'a song of {count} audio sectors needs {rows_for(count)} rows (duration entry {duration_entry(count)})')
        print(f'{len(zero)} slots with no disc growth:', zero)
        for e in ext:
            print(f"extend {e['file']} ({e['rows']} rows): +{e['sectors']} sectors for up to {len(e['channels'])} songs "
                  f"on channels {e['channels']} ({e['per_song']} sectors per song)")
        return
    if len(sys.argv) > 1 and sys.argv[1] == 'channels':
        for n in range(1, 25):
            name = f'BUST2E{n:02d}.XA'
            print(name, len(base_path(name).read_bytes()) // SECTOR, 'sectors, eligible',
                  [(ch, track_of(name, ch)) for ch in eligible(name)])
        return
    report = generate()
    grown = sum(f['grown'] for f in report['files'].values())
    print(f'port songs: {len(report["tracks"])} tracks in {len(report["files"])} files, +{grown} sectors -> {OUT}')


if __name__ == '__main__':
    main()
