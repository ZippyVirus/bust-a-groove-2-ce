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

Channel policy (eligible()): since 2026-11-06 tools/ending_themes.py owns, in BUST2E01..E23, every track in
its report (BAG2_build/generated/ending_themes/report.json), and the ending music list moves requests on
channels 2/4/5/7 of an ending file by +4/+8 when a soundtrack bit is set (docs/PORTING_BAG1.md s7a). A port
song therefore takes a silent channel that the report does not list and that is not 2, 4, 5 or 7: in practice
0, 1, 3 or 6. Channel 6 is also the +4 target of channel 2 of the same file, so it is eligible only while
channel 2 of that file is silent.

Build order: ending_themes.py rewrites BUST2E01..E23 from retail on every input change, so port songs are
laid on top of its output (or on retail for a file it does not write, BUST2E24) by generate(), which writes
BAG2_build/generated/port_songs/<file> and report.json. Ports register their placements in PORT_SONGS
(module names with a song_placements() function).

    python tools/xa_extend.py                 # generate every registered port song file
    python tools/xa_extend.py channels        # list eligible channels per ending file
"""
import hashlib
import json
import math
import sys
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

SECTOR = 2336
RETAIL = ROOT / 'extracted/USA/XA'
THEMES = ROOT / 'BAG2_build/generated/ending_themes'
OUT = ROOT / 'BAG2_build/generated/port_songs'
MOVED_CHANNELS = (2, 4, 5, 7)              # ending music-list soundtrack moves (ending_themes.JP_OFFSET)
PORT_SONGS = ('build_shorty1', 'build_hiro1', 'build_kittyn1', 'build_capoeira1')   # modules with song_placements(); later ports add theirs here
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


def _edc(blocks):
    import ending_themes
    return ending_themes.edc_many(blocks)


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
    if not eof[2] & 0x80 or is_audio(eof):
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
# Policy: which channels a port song may take, and where the build's current copy of a file lives.
def themes_report():
    path = THEMES / 'report.json'
    return json.loads(path.read_text()) if path.exists() else None


def base_path(name):
    """The file as the build has it before port songs: ending_themes output if that tool writes it, else
    retail."""
    themed = THEMES / name
    return themed if themed.exists() else RETAIL / name


def eligible(name, report=None):
    """Channels of an ending file a port song may take: silent in the build's copy, not owned by the ending
    themes report, not a soundtrack-moved channel (2/4/5/7), and 6 only while channel 2 is silent."""
    if not Path(name).stem.upper().startswith('BUST2E'):
        raise ValueError('only the BUST2Exx ending files have silent channels')
    report = themes_report() if report is None else report
    owned = {int(t) for t in report['tracks']} if report else set()
    counts = audio_counts(base_path(name).read_bytes())
    out = []
    for ch in range(8):
        if counts[ch] or ch in MOVED_CHANNELS or track_of(name, ch) in owned:
            continue
        if ch == 6 and (counts[2] or track_of(name, 2) in owned):
            continue
        out.append(ch)
    return out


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
    return out


def generate():
    """Write every file that carries a port song into OUT; returns the report (also OUT/report.json)."""
    report = dict(schema=1, gen=GEN, files={}, tracks={})
    themes = themes_report()
    for name, chans in sorted(placements().items()):
        allowed = eligible(name, themes)
        for ch in chans:
            if ch not in allowed:
                raise ValueError(f'{name} channel {ch} is not eligible (allowed {allowed})')
        src = base_path(name)
        data = src.read_bytes()
        songs = {ch: secs for ch, (_, _, secs) in chans.items()}
        ext = extend(data, songs)
        check_extended(data, ext, songs)
        OUT.mkdir(parents=True, exist_ok=True)
        (OUT / name).write_bytes(ext)
        report['files'][name] = dict(base=str(src.relative_to(ROOT)).replace('\\', '/'),
                                     base_sha256=hashlib.sha256(data).hexdigest(),
                                     sectors=len(ext) // SECTOR, grown=(len(ext) - len(data)) // SECTOR,
                                     sha256=hashlib.sha256(ext).hexdigest())
        for ch, (module, label, secs) in sorted(chans.items()):
            report['tracks'][str(track_of(name, ch))] = dict(file=name, channel=ch, module=module, label=label,
                                                             sectors=len(secs),
                                                             duration_entry=duration_entry(len(secs)),
                                                             silent_rows_after=len(ext) // SECTOR // 8 - len(secs))
    (OUT / 'report.json').write_text(json.dumps(report, indent=1) + '\n')
    return report


def main():
    if len(sys.argv) > 1 and sys.argv[1] == 'channels':
        report = themes_report()
        for n in range(1, 25):
            name = f'BUST2E{n:02d}.XA'
            print(name, len(base_path(name).read_bytes()) // SECTOR, 'sectors, eligible',
                  [(ch, track_of(name, ch)) for ch in eligible(name, report)])
        return
    report = generate()
    grown = sum(f['grown'] for f in report['files'].values())
    print(f'port songs: {len(report["tracks"])} tracks in {len(report["files"])} files, +{grown} sectors -> {OUT}')


if __name__ == '__main__':
    main()
