"""XA regroup: repack every XA channel by length, losslessly (NEW CE, 2026-11-27; not retail logic).

Why: CE must fit within 71:00 on one disc (docs/BUILD_WORKFLOW.md "Disc size limit"). A BAG2 XA file interleaves 8
channels (sector i belongs to channel i % 8, stereo 37.8 kHz = one sector in eight at 2x) and is as long as its longest
channel, so a quarter of the XA sectors were silent interleave filler. Nothing is re-encoded: every audio sector keeps
its payload; only the subheader file/channel bytes and the form-2 EDC change.

How:
  * Every physical slot (file << 3 | channel) a logical track reaches through the CE track map (xa_track_map.map_bytes)
    is a "channel": its sectors from row 0 to its last audio row (channels start at row 0 in every input; checked).
  * Identical channels (same submode/coding/payload sequence) are stored once.
  * Channels normal play reads (soundtrack songs and retail tracks 0..31) and ending-only channels are packed
    separately, each class sorted by length and cut into groups of 8 (optimal for the sum of group maxima). Play
    groups take the lowest file indices, so they sit inward on the disc (tools/disc_layout.py orders by index).
  * A file is its group's longest channel plus one row; the last sector is an EOF sector, as in the retail E files.
  * **Adjacent files never share an XA file number**: even file indexes are written as file 1, odd ones as file 9, and
    the CE channel stub (decomp/main_executable/c_build/xa_map.c XaMap_Channel) sets the CdlSetfilter file number from
    the same parity. The drive reads past a track's end until Xa_Update stops it (measured lead 1.6 s, tools/xa_extend.py
    GUARD_ROWS); that overrun now reaches only filler or the next file, which the filter rejects, so no guard rows are
    needed. (Retail wrote every file as file 1.)
  * Unused file names (the regroup needs fewer than 28 files) are copies of the smallest regrouped file; disc_layout
    shares their extent, so they take no disc space. Xa_Init still finds all 28 names; no track maps to them.
  * The composed map final[t] = R[map[t]] (R: old slot -> new slot; silent slots -> an empty channel) is written to
    plan.json; xa_track_map.install() links it into XaMap.

verify() replays, for every logical track, what the XA filter passes from its file (the audio sectors of its channel and
file number) before and after, and requires the same payload sequence, and checks the parity alternation.

    python tools/xa_regroup.py            # regroup the build's current inputs and print the report
"""
import hashlib, json, os, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

SECTOR = 2336
FILES = [f'BUST2_0{i}.XA' for i in range(1, 5)] + [f'BUST2E{i:02d}.XA' for i in range(1, 25)]
GENERATED = Path(os.environ.get('BAG2_XA_GENERATED') or ROOT / 'BAG2_build/generated')
OUT = GENERATED / 'xa_regroup'
PLAN = OUT / 'plan.json'
FILE_NUMBERS = (1, 9)                     # even / odd file index (bit 3 of the map byte; XaMap_Channel: (map & 8) | 1)
GEN = 1


def file_number(index):
    return FILE_NUMBERS[index & 1]


def relabel(sectors, fnum, channels):
    """Both subheader copies take file number fnum and, where channels[k] is not None, that channel; the form-2 EDC is
    recomputed. Submode, coding and payload are kept."""
    import numpy as np, xa_extend
    sec = np.frombuffer(b''.join(sectors), np.uint8).reshape(-1, SECTOR).copy()
    sec[:, 0] = sec[:, 4] = fnum
    for k, ch in enumerate(channels):
        if ch is not None:
            sec[k, 1] = sec[k, 5] = ch
    sec[:, 2332:2336] = xa_extend._edc(sec[:, :2332]).astype('<u4').view(np.uint8).reshape(-1, 4)
    return sec.tobytes()


def _sectors(data):
    if len(data) % SECTOR:
        raise ValueError('not a 2336-byte-sector XA file')
    return [data[i:i + SECTOR] for i in range(0, len(data), SECTOR)]


def _audio(s):
    return bool(s[2] & 4)


def heard(data, channel, fnum):
    """What the XA filter (fnum, channel) passes from the start of this file to its end: the audio sectors' submode,
    coding and payload, in order (the subheader file/channel bytes and the EDC are not part of the sound)."""
    return [s[2:4] + s[8:2332] for s in _sectors(data) if s[0] == fnum and s[1] == channel and _audio(s)]


def _digest(paths):
    h = hashlib.sha256()
    for name in FILES:
        h.update(name.encode())
        h.update(hashlib.sha256(Path(paths[name]).read_bytes()).digest())
    return h.hexdigest()


def play_tracks():
    import soundtrack_songs
    return set(soundtrack_songs.tracks()) | set(range(32))


def regroup(inputs):
    """inputs: {name: path} for the 28 XA files as the build would otherwise use them. Writes OUT/<name> and PLAN;
    returns {name: path} of the regrouped files and the plan."""
    import xa_track_map
    m = list(xa_track_map.map_bytes())
    data = {n: Path(inputs[n]).read_bytes() for n in FILES}
    secs = {n: _sectors(data[n]) for n in FILES}
    filler = eof = None
    for n in FILES[4:]:                       # the retail E files: silent-slot filler and the closing EOF sector
        s = secs[n]
        if s[-1][2] == 0x80 and not _audio(s[-1]):
            eof = eof or s[-1]
        for x in s[:-1]:
            if x[2] == 0 and x[6] == 0 and not _audio(x):
                filler = filler or x
                break
    if filler is None or eof is None:
        raise ValueError('no filler / EOF sector found in the E files')
    play = play_tracks()
    reached = {}
    for t, p in enumerate(m):
        reached.setdefault(p, set()).add(t)
    # channels: physical slot -> its rows (sectors at row r, this channel) from row 0 to its last audio row
    chans = {}
    for p in sorted(reached):
        f, c = FILES[p >> 3], p & 7
        s = secs[f]
        rows = s[c::8]
        last = max((r for r, x in enumerate(rows) if _audio(x) and x[1] == c), default=-1)
        if last < 0:
            continue                          # silent slot: tracks reaching it stay silent
        if not (_audio(rows[0]) and rows[0][1] == c):
            raise ValueError(f'{f} channel {c}: audio does not start at row 0')
        for x in rows[:last + 1]:
            if _audio(x) and x[1] != c:
                raise ValueError(f'{f} channel {c}: foreign audio inside the channel')
        chans[p] = rows[:last + 1]
    # identical channels are stored once
    key = {p: hashlib.sha256(b''.join(x[2:4] + x[8:2332] for x in rows)).hexdigest() for p, rows in chans.items()}
    rep = {}
    for p in sorted(chans):
        rep.setdefault(key[p], p)
    is_play = {}
    for p in chans:
        is_play[rep[key[p]]] = is_play.get(rep[key[p]], False) or bool(reached[p] & play)
    groups = []
    for cls in (True, False):
        units = sorted((u for u in set(rep.values()) if is_play[u] == cls), key=lambda u: (-len(chans[u]), u))
        groups += [(cls, units[i:i + 8]) for i in range(0, len(units), 8)]
    if len(groups) > len(FILES):
        raise ValueError(f'regroup needs {len(groups)} files, the game has {len(FILES)} names')
    if groups[-1][0] or len(groups[-1][1]) == 8:
        raise ValueError('no empty ending channel left for the silent slot')
    new_slot = {}
    out_files = {}
    OUT.mkdir(parents=True, exist_ok=True)
    for i, (cls, units) in enumerate(groups):
        fnum = file_number(i)
        nrows = max(len(chans[u]) for u in units) + 1
        grid = [None] * (nrows * 8)
        for c, u in enumerate(units):
            new_slot[u] = i * 8 + c
            for r, x in enumerate(chans[u]):
                grid[r * 8 + c] = x
        sectors = [filler if x is None else x for x in grid]
        sectors[-1] = eof
        channels = [k % 8 if _audio(x) else None for k, x in enumerate(sectors)]
        body = relabel(sectors, fnum, channels)
        name = FILES[i]
        path = OUT / name
        path.write_bytes(body)
        out_files[name] = path
    smallest = min(out_files, key=lambda n: out_files[n].stat().st_size)
    for name in FILES[len(groups):]:
        path = OUT / name
        path.write_bytes(out_files[smallest].read_bytes())
        out_files[name] = path
    silent = (len(groups) - 1) * 8 + len(groups[-1][1])
    R = {p: (new_slot[rep[key[p]]] if p in chans else silent) for p in range(224)}
    final = [R[p] for p in m]
    plan = dict(gen=GEN, inputs_sha256=_digest(inputs), map_sha256=hashlib.sha256(bytes(m)).hexdigest(),
                final=final, R={str(k): v for k, v in R.items()}, silent_slot=silent,
                files={n: dict(sectors=out_files[n].stat().st_size // SECTOR,
                               channels=[] if j >= len(groups) else
                               [dict(slot=u, source=[FILES[u >> 3], u & 7], rows=len(chans[u])) for u in groups[j][1]],
                               play=j < len(groups) and groups[j][0], alias_of=None if j < len(groups) else smallest)
                       for j, n in enumerate(FILES)},
                play_files=len([g for g in groups if g[0]]), used_files=len(groups),
                sectors_before=sum(len(secs[n]) for n in FILES),
                sectors_after=sum(out_files[n].stat().st_size // SECTOR for n in FILES[:len(groups)]))
    PLAN.write_text(json.dumps(plan, indent=1) + '\n')
    verify(inputs, out_files, plan)
    return out_files, plan


def verify(inputs, outputs, plan=None):
    """Per logical track, the filter's output from its file is the same sound before and after; adjacent used files
    differ in file number. Raises on any difference."""
    import xa_track_map
    plan = plan or json.loads(PLAN.read_text())
    m = list(xa_track_map.map_bytes())
    final = plan['final']
    old = {n: Path(inputs[n]).read_bytes() for n in FILES}
    new = {n: Path(outputs[n]).read_bytes() for n in FILES}
    for t in range(224):
        a = heard(old[FILES[m[t] >> 3]], m[t] & 7, 1)
        b = heard(new[FILES[final[t] >> 3]], final[t] & 7, file_number(final[t] >> 3))
        if a != b:
            raise ValueError(f'track {t}: regrouped audio differs ({len(a)} vs {len(b)} sectors)')
    for i in range(plan['used_files']):
        if any(s[0] != file_number(i) or s[4] != file_number(i) for s in _sectors(new[FILES[i]])):
            raise ValueError(f'{FILES[i]}: a sector does not carry file number {file_number(i)}')
    return True


def inputs_from(replace, src_dir):
    return {n: replace.get('XA/' + n) or os.path.join(src_dir, 'XA', n) for n in FILES}


def plan_for(map_bytes):
    """The current plan if it was made for this map, else None."""
    if not PLAN.exists():
        return None
    plan = json.loads(PLAN.read_text())
    if plan.get('gen') != GEN or plan['map_sha256'] != hashlib.sha256(bytes(map_bytes)).hexdigest():
        return None
    return plan


def main():
    src = ROOT / 'extracted/USA'
    gen = GENERATED / 'port_songs'
    replace = {('XA/' + n): str(gen / n) for n in FILES if (gen / n).exists()}
    out, plan = regroup(inputs_from(replace, str(src)))
    print(f"XA regroup: {plan['sectors_before']:,} -> {plan['sectors_after']:,} sectors "
          f"({plan['sectors_before'] - plan['sectors_after']:,} saved), {plan['used_files']} files "
          f"({plan['play_files']} play), verified per track")


if __name__ == '__main__':
    main()
