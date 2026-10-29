"""Differential runtime test of the global-data relink (tools/relayout.py).

Boots a reference disc and the relinked disc with the same frame-timed input,
dumps RAM at the same frames and compares them through the address map:
a word must be equal, or (a pointer into the moved range) larger by SHIFT.
The reference disc's executable is padded to the relinked size so both discs
have the same layout and load timing.

    python tools/relayout_diff.py run NAME CUE [frames...]   # dumps to BAG2_build/relayout_diff/NAME_<frame>.bin
    python tools/relayout_diff.py compare REF_NAME NEW_NAME frame
"""
import json, struct, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import relayout as R

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / 'BAG2_build/relayout_diff'
# Frame-timed input from a cold boot: skip the intro, start, choose the
# default characters and play into a match (no input during the match).
SEQUENCE = [([], 700), (['Start'], 6), ([], 240), (['Start'], 6), ([], 360)] +     [(['Cross'], 6), ([], 150)] * 12 + [([], 9000)]
FRAMES = (1500, 3000, 4500, 6000, 7500, 9000)


def run(name, cue, frames):
    from duckstation_http import NativeMCP
    OUT.mkdir(parents=True, exist_ok=True)
    session = [NativeMCP(timeout=120).__enter__()]
    if True:
        def call(n, **k):
            for attempt in range(4):           # DuckStation drops idle HTTP sessions; reconnect
                try:
                    r = session[0].call(n, k)
                    break
                except RuntimeError as error:
                    if 'Session' not in str(error) or attempt == 3:
                        raise
                    session[0] = NativeMCP(timeout=120).__enter__()
            t = r['content'][0].get('text', '')
            if r.get('isError'):
                raise RuntimeError(t)
            try:
                return json.loads(t)
            except Exception:
                return t
        if call('get_status').get('state') != 'shutdown':
            call('shutdown_system', save_resume_state=False)
        call('boot_game', path=str(Path(cue).resolve()), fast_boot=True, start_paused=True)
        call('input_sequence', sequence=[dict(buttons=b, duration_frames=n) for b, n in SEQUENCE])
        start = call('get_status')['frame_number']
        for f in frames:
            call('continue')
            while call('get_status')['frame_number'] - start < f - 20:
                time.sleep(0.2)
            call('pause')
            while call('get_status')['frame_number'] - start < f:
                call('frame_step')
            got = call('get_status')['frame_number'] - start
            path = (OUT / f'{name}_{f}.bin').resolve()
            call('dump_ram', path=str(path))
            call('take_screenshot', path=str(path.with_suffix('.png')))
            print(name, 'frame', got, '->', path.name)
        call('shutdown_system', save_resume_state=False)


def mapped(a):
    """Relinked address of reference address a (None if the slot was dropped)."""
    if R.SHIFT_LO <= a < R.DIRCACHE + 44 * R.DIR_SLOTS:
        return a + R.SHIFT
    if R.DIRCACHE + 44 * R.DIR_SLOTS <= a < R.DIRCACHE_END:
        return None
    return a


_EXPECTED = None


def expected():
    """address -> {(reference word, relinked word)} for every word the relink rewrites in any module."""
    global _EXPECTED
    if _EXPECTED is None:
        _EXPECTED = {}
        manifest, files, modules = R.load({n: ROOT / 'BAG2_build/candidate/prelink' / n
                                           for n in ('SLUS_011.59', 'BUST2.BIN')})
        prog = R.Program(modules)
        bodies, _ = R.relink(prog, R.all_flows(prog))
        for name, base, body in modules:
            new = bodies[name]
            for off in range(0, len(body) - 3, 4):
                x, y = struct.unpack_from('<I', body, off)[0], struct.unpack_from('<I', new, off)[0]
                if x != y:
                    _EXPECTED.setdefault(base + off, set()).add((x, y))
    return _EXPECTED


def compare(ref_name, new_name, frame):
    exp = expected()
    ref = (OUT / f'{ref_name}_{frame}.bin').read_bytes()
    new = (OUT / f'{new_name}_{frame}.bin').read_bytes()
    bad = []; pointers = 0; copies = 0
    pairs = set().union(*exp.values())
    for off in range(0, len(ref), 4):
        a = 0x80000000 + off
        m = mapped(a)
        if m is None:
            continue
        x = struct.unpack_from('<I', ref, off)[0]
        y = struct.unpack_from('<I', new, m - 0x80000000)[0]
        if x == y and (not R.moved(x) or a < 0x80010000):    # BIOS data keeps its own values
            continue
        if (x, y) in exp.get(a, ()):
            continue
        if (x, y) in pairs:                     # a load-buffer copy of relinked code
            copies += 1; continue
        if R.moved(x) and y == x + R.SHIFT:
            pointers += 1; continue
        if R.moved(0x80000000 | x & 0xFFFFFF) and y == x + R.SHIFT:    # GPU ordering-table link: size << 24 | address
            pointers += 1; continue
        if x == y:                                      # an in-range value left unshifted: a missed pointer, or data
            bad.append((a, x, y, 'unshifted')); continue
        bad.append((a, x, y, 'differs'))
    # the new data region must be what the relink put there (zeros until tables move in)
    region = new[R.BSS_START - 0x80000000:R.BSS_START + R.SHIFT - 0x80000000]
    print(f'frame {frame}: {pointers} shifted pointers, {copies} words in copies of relinked code, {len(bad)} mismatching words, '
          f'new region nonzero bytes {sum(1 for b in region if b)}')
    runs = []
    for a, x, y, why in bad:
        if runs and a - runs[-1][1] <= 16 and runs[-1][3] == why:
            runs[-1][1] = a; runs[-1][2] += 1
        else:
            runs.append([a, a, 1, why, x, y])
    for s, e, n, why, x, y in runs[:60]:
        print(f'  {s:08X}..{e:08X} {n:5d} {why} e.g. {x:08X} -> {y:08X}')
    return bad


if __name__ == '__main__':
    if sys.argv[1] == 'run':
        run(sys.argv[2], sys.argv[3], [int(x) for x in sys.argv[4:]] or FRAMES)
    elif sys.argv[1] == 'compare':
        compare(sys.argv[2], sys.argv[3], int(sys.argv[4]))
