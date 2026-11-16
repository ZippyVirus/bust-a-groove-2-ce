"""Cold boots of the compacted test image (2026-11-12). NEW CE test, task-owned DuckStation on MCP port 2392.

Real pad input, no save states, private memory card copy. What it checks is what the two changes could break:
the archive directory the game holds in RAM, rows loaded through it (natives and roster characters, whose
records carry row sectors), and the opening movie, which is now the last file on the disc.

    python rt.py dir       # boot to the title; RAM directory against the file's
    python rt.py opening   # boot with no input; the opening movie runs to its end and the game goes on
    python rt.py vs        # VS: P1 Kelly (1G) v P2 Shorty (1G) (roster ids 33, 34)
    python rt.py camp      # ONE PLAYER: Burger Dog (roster id 32), first campaign match

The candidate: DISC_COMPACT_MCP_URL=http://127.0.0.1:2346/mcp BAG2CE_CANDIDATE=<root>/BAG2_build/candidate; results in candidate/.
"""
import json, os, struct, sys, time
from pathlib import Path
TASK = Path(__file__).resolve().parent
ROOT = TASK.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('DISC_COMPACT_MCP_URL', 'http://127.0.0.1:2392/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests/disc-compact-20261112'))
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
sys.path.insert(0, str(ROOT / 'tools'))
from css import *            # noqa: F401,F403
import drv
import archive_dir as D
import roster

MODE = sys.argv[1]
IMAGE = Path(os.environ['BAG2CE_CANDIDATE'])
OUT_DIR = TASK / 'candidate' if IMAGE.name == 'candidate' else TASK       # the candidate's runs keep their own results
SHOTS = OUT_DIR / 'shots'; SHOTS.mkdir(parents=True, exist_ok=True)
ARCHIVE = (IMAGE / 'files/BUST2.BIN').read_bytes()
LAYOUT = (json.loads((IMAGE / 'DISC_COMPACT.json').read_text()) if (IMAGE / 'DISC_COMPACT.json').exists() else
          {'bin_sha256': json.loads((IMAGE / 'BUILD.json').read_text())['BAG2CE_USA.bin']})
RESULTS = {'mode': MODE, 'image': str(drv.CUE), 'bin_sha256': LAYOUT['bin_sha256'], 'endpoint': drv.URL, 'checks': []}


def check(name, ok, **info):
    RESULTS['checks'].append(dict(name=name, ok=bool(ok), **info))
    print(('PASS ' if ok else 'FAIL ') + name, info if info else '', flush=True)


def finish():
    (OUT_DIR / f'{MODE}_results.json').write_text(json.dumps(RESULTS, indent=1) + '\n')
    bad = [c['name'] for c in RESULTS['checks'] if not c['ok']]
    print('FAILED:' if bad else 'ALL PASS', bad)


def mounted():
    info = call('get_status')
    disc = call('get_disc_info') if info.get('state') != 'shutdown' else {}
    return info, disc


def file_entry(row):
    offset, size = D.read_header(ARCHIVE)[1][row]
    return (offset >> 11, (size + 15) >> 4) if size else (0, 0)


def ram_entry(row):
    return struct.unpack('<HH', rt(D.DIR_START + row * 4, 4))


def directory():
    """Rows 0..556 of the RAM directory are the boot copy of the file's; 557..567 are window rows."""
    bad = [r for r in range(roster.WINDOW) if ram_entry(r) != file_entry(r)]
    check('RAM directory rows 0..556 equal the compacted file directory', not bad, differing=bad[:8],
          rows=roster.WINDOW, sample={r: ram_entry(r) for r in (0, 2, 123, 231, 500, 501)})


def windows(name, roster_id, side):
    """The window rows a bound roster character wrote must be its rows' entries in the compacted file."""
    character = next(c for c in roster.port_registry.ROSTER if c['id'] == roster_id)
    rows = character['rows']
    own = dict(tex=rows['tex1' if side == 0 else 'tex2'], alt_tex=rows['alt_tex1' if side == 0 else 'alt_tex2'],
               model=rows['model'], alt_model=rows['alt_model'], fever=rows['fever'])
    got = {k: ram_entry(roster.window_row(k, side)) for k in roster.WINDOW_KEYS}
    want = {k: file_entry(own[k]) for k in roster.WINDOW_KEYS}
    slot = read(0x8005FB90 + 4 * side, 4, signed=True)
    check(f'{name} side {side + 1}: bound to slot {25 + side}, window rows point at its compacted rows',
          got == want and slot == 25 + side, slot=slot, got=got, want=want)


def stage_window(expect_rows):
    got = ram_entry(roster.STAGE_WINDOW)
    want = {r: file_entry(r) for r in expect_rows}
    check('stage window row is a roster stage row of the compacted file', got in want.values(), got=got, want=want)


def cd_file():
    """Which disc file the drive is reading (LBA from the emulator against the image's own file table)."""
    state = call('get_cdrom_state')
    text = json.dumps(state)
    return state, text


def pick(obj, side, variant):
    choose(obj, side=side)
    for _ in range(variant):
        tap('R1', .5, side)


def commit(side):
    tap('Cross', .6, side)
    for _ in range(10):
        if cursor_state(side)['state'] == 2:
            break
        time.sleep(.2)
    tap('Cross', .8, side)


def run_match(tag, state_value, seconds=60):
    end = time.monotonic() + seconds
    while time.monotonic() < end and read(STATE) != state_value:
        time.sleep(.3)
    time.sleep(6)
    call('pause'); shot(f'{tag}_match_0', SHOTS)
    frames = [call('get_status').get('frame_number')]
    for k in range(1, 4):
        call('continue'); time.sleep(5); call('pause'); shot(f'{tag}_match_{k}', SHOTS)
        frames.append(call('get_status').get('frame_number'))
    check(f'{tag}: match state {state_value} reached and frames advance', read(STATE) == state_value
          and all(b > a for a, b in zip(frames, frames[1:])), state=read(STATE), frames=frames)


if MODE == 'dir':
    boot(speed=2)
    info, disc = mounted()
    RESULTS['status'], RESULTS['disc'] = info, disc
    check('title reached on the test image', state() == 7, state=state(), serial=info.get('game_serial'))
    directory()
    shot('dir_title', SHOTS)
    finish()
elif MODE == 'opening':
    if call('get_status').get('state') != 'shutdown':
        call('shutdown_system', save_resume_state=False)
    call('boot_game', path=str(drv.CUE.resolve()), fast_boot=True)
    call('breakpoint', action='clear')
    call('set_speed', speed=1)
    log, seen_movie = [], False
    start = time.monotonic()
    for k in range(260):                      # up to 130 s of wall time, no input at all
        time.sleep(.5)
        st, text = cd_file()
        frame = call('get_status').get('frame_number')
        log.append((round(time.monotonic() - start, 1), frame, state(), text[:400]))
        if k in (30, 60, 100, 140, 180, 220, 259):
            shot(f'opening_{k:03d}', SHOTS)
    RESULTS['log'] = log[::10]
    RESULTS['last'] = log[-1]
    check('frames advanced through the whole run with no input', all(b[1] > a[1] for a, b in zip(log, log[1:])),
          first=log[0][:3], last=log[-1][:3])
    finish()
elif MODE == 'vs':
    boot(speed=2); two_player(); time.sleep(1)
    pick(4, 0, 2); pick(5, 1, 2)                       # Kelly (1G), Shorty (1G): variant 03 of their families
    shot('vs_select', SHOTS)
    commit(0); commit(1)
    for _ in range(20):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    tap('Cross', .3)
    run_match('vs', 19)
    windows('Kelly (BAG1)', 33, 0); windows('Shorty (BAG1)', 34, 1)
    RESULTS['cdrom'] = cd_file()[1][:600]
    call('continue')
    finish()
elif MODE == 'camp':
    boot(speed=2); one_player(); time.sleep(1)
    pick(22, 0, 0)                                     # Burger Dog
    shot('camp_select', SHOTS)
    commit(0)
    for _ in range(12):
        if read(STATE) != 13:
            break
        tap('Cross', 1.0)
    run_match('camp', 15, seconds=90)
    windows('Burger Dog', 32, 0)
    check('ONE PLAYER campaign', read(GAMETYPE, 2) == 1, gametype=read(GAMETYPE, 2),
          p2=read(0x8005FB94, 4, signed=True))
    RESULTS['cdrom'] = cd_file()[1][:600]
    call('continue')
    finish()
else:
    raise SystemExit(__doc__)
