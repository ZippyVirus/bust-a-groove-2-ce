"""Shared DuckStation driver for Gas-O follow-up checks (native MCP, real pad input, cold boots).

Addresses passed to read()/raw() are Studio (pre-relink) addresses, translated with
relayout.linked() against the candidate's executable. Import from a script in this folder:

    from drv import *
    boot(); options(); rivals(); pool()
"""
import json, os, struct, sys, time
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
# Another DuckStation instance (its own MCPServerPort): DUCKSTATION_MCP_URL=http://127.0.0.1:2348/mcp
URL = os.environ.get('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2346/mcp')
sys.path.insert(0, str(ROOT/'tools'))
from duckstation_http import NativeMCP
import relayout as R

HERE = Path(__file__).resolve().parent
import ce_paths                     # BAG2CE_CANDIDATE: a copy of the candidate (rebuilds stay unblocked)
CUE = ce_paths.CANDIDATE/'BAG2CE_USA.cue'
EXE = (ce_paths.CANDIDATE/'files/SLUS_011.59').read_bytes()
GRID = [[0, 2, 5, 1], [3, 10, 9, 8], [7, 4, 11, 6], [12, 13, 16, 14], [15, 17, 18, 19], [20, 21, 22, 23]]


_session = []


def call(tool, **args):
    """One persistent MCP session (a new connection per call ran out of sockets in long logs)."""
    for attempt in range(4):
        try:
            if not _session:
                _session.append(NativeMCP(URL, timeout=120).__enter__())
            r = _session[0].call(tool, args)
            if r.get('isError'):
                raise RuntimeError(r)
            t = r['content'][0].get('text', '')
            try:
                return json.loads(t)
            except Exception:
                return t
        except Exception as e:
            if attempt == 3 or (isinstance(e, RuntimeError) and 'MCP-Session-Id' not in str(e)):
                raise
            _session.clear()
            time.sleep(.5)


def raw(a, n):
    return bytes.fromhex(call('read_memory', address=hex(R.linked(a, EXE)), size=n)['data'])


def rt(a, n):
    """Bytes at a runtime address (a pointer read from the game: no relink translation)."""
    return bytes.fromhex(call('read_memory', address=hex(a), size=n)['data'])


def read(a, n=4, signed=False):
    return int.from_bytes(raw(a, n), 'little', signed=signed)


def write(a, data):
    call('write_memory', address=hex(R.linked(a, EXE)), data=data.hex())


def tap(button, wait=.5, slot=0):
    call('press_button', button=button, slot=slot, duration_frames=3)
    time.sleep(.16)
    call('release_button', button=button, slot=slot)
    time.sleep(wait)


def shot(name, folder=HERE):
    p = Path(folder)/f'{name}.png'
    call('take_screenshot', path=str(p))
    return p


def wait(a, value, seconds=30, n=4):
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        if read(a, n) == value:
            return
        time.sleep(.2)
    raise RuntimeError(f'timeout {a:X} != {value}, actual {read(a, n)}')


def state():
    return read(0x8005E7B4)


def boot(speed=2):
    if call('get_status').get('state') != 'shutdown':
        call('shutdown_system', save_resume_state=False)
    call('boot_game', path=str(CUE.resolve()), fast_boot=True)
    call('breakpoint', action='clear')
    call('set_speed', speed=speed)
    for _ in range(60):
        if state() == 7:
            break
        tap('Start', .6)
    else:
        raise RuntimeError('title timeout')
    time.sleep(2)


def options():
    tap('Up'); tap('Cross', 1); wait(0x8005E7B4, 21); time.sleep(1)


def options_row(n):
    """Rows of the current Options page (cursor byte 80191AD5, CE Options Menus)."""
    for _ in range(10):
        if read(0x80191AD5, 1) == n:
            return
        tap('Down', .2)
    raise RuntimeError(('row', n, read(0x80191AD5, 1)))


def rivals():
    """Options > TWEAKS > RIVALS (page 5)."""
    for _ in range(3):
        tap('Down', .15)
    tap('Cross', .8); tap('Down', .15); tap('Cross', .8)
    assert read(0x8009E58C, 1) == 5, read(0x8009E58C, 1)


def pool():
    """RIVALS > CHARACTER POOL (row 3; RANDOM SELECT must be ON)."""
    options_row(3); tap('Cross', 1); wait(0x8005E7B4, 13); time.sleep(1.5)
    assert read(0x8002ED48, 1) == 4


def cursor(side=0):
    return read(0x80096F16 + side * 32, 1)


def choose(index, side=0):
    """Walk the select cursor to object `index` by d-pad (shortest path over unlocked cells)."""
    from collections import deque
    pos = {v: (r, c) for r, row in enumerate(GRID) for c, v in enumerate(row)}
    unlocked = read(0x80096CCC)
    for _ in range(24):
        cur = cursor(side)
        if cur == index:
            time.sleep(.4)
            return
        q, seen, path = deque([(cur, [])]), {cur}, None
        while q:
            v, route = q.popleft()
            if v == index:
                path = route
                break
            r, c = pos[v]
            for key, dr, dc in (('Up', -1, 0), ('Down', 1, 0), ('Left', 0, -1), ('Right', 0, 1)):
                nr, nc = r + dr, c + dc
                while 0 <= nr < 6 and 0 <= nc < 4:
                    t = GRID[nr][nc]
                    if unlocked >> t & 1:
                        if t not in seen:
                            seen.add(t); q.append((t, route + [key]))
                        break
                    nr += dr; nc += dc
        if not path:
            raise RuntimeError(('no grid path', cur, index, hex(unlocked)))
        tap(path[0], .3, side)
    raise RuntimeError(('cursor failed', cursor(side), index))


def poolmask():
    """The live pool as select_pool.c pool_load() decodes it (expanded save at 800548CC, linked)."""
    save = bytes.fromhex(call('read_memory', address=hex(0x800548CC), size=148)['data'])
    v = save[0x91]
    rawmask = save[0x45] | save[0x46] << 8 | (save[0x47] & 0xC0) << 10
    m = (rawmask & ~64) | ((rawmask & 64) << 12)
    if v & 3 == 3:
        m |= (v & 0x20) << 1 | (v & 12) << 17 | (v & 16) << 18 | (v & 0x40) << 15
    else:
        m &= ~(1 << 11)
    return m ^ 0x7BF


def practice(obj, slot):
    """Title > PRACTICE, pick select object `obj` (NORMAL commands) and stage ring slot `slot`,
    then start. Returns at the moment the stage is chosen (the song is loading)."""
    tap('Down'); tap('Down'); tap('Cross', 1.5)
    wait(0x8005E7B4, 13); time.sleep(1.5)
    assert read(0x8005E6A4, 2) == 3, 'not Practice'
    choose(obj); tap('Cross', 2.5); tap('Cross', 2.5)
    for _ in range(18):
        if read(0x80096F56, 1) == slot:
            break
        tap('Left', .6)
    assert read(0x80096F56, 1) == slot
    tap('Cross', .3)


def cpu_level(side, level):
    """On the DEBUG page 1: P1/P2 CPU LEVEL rows (3/4 since the 2026-11-18 PAGE row; were 2/3) stepped with
    Right to `level` (RAM-only bytes 800527FC/FD, OFF = 0xFF at boot)."""
    options_row(3 + side)
    for _ in range(14):
        if read(0x800527FC + side, 1) == level:
            return
        tap('Right', .3)
    raise RuntimeError(('cpu level', side, read(0x800527FC + side, 1)))


def debug_stage(slot, obj=None, p1_cpu=None, p2_cpu=None):
    """Options > DEBUG > STAGE SELECT: optional CPU levels first, pick P1 (`obj`, default the
    cursor's), the CPU rival, then stage ring slot `slot`; starts the match."""
    options()
    for _ in range(4):
        tap('Down', .15)
    tap('Cross', .8); assert read(0x8009E58C, 1) == 3
    if p1_cpu is not None:
        cpu_level(0, p1_cpu)
    if p2_cpu is not None:
        cpu_level(1, p2_cpu)
    options_row(1)                          # STAGE SELECT (row 1 under the PAGE row since 2026-11-18)
    tap('Cross', 1); wait(0x8005E7B4, 13); time.sleep(1)
    if obj is not None:
        choose(obj)
    for _ in range(10):
        if read(0x80096CBC) == 3:
            break
        tap('Cross', .8)
    else:
        raise RuntimeError('debug picker did not reach the stage choice')
    for _ in range(24):                     # the ring has 20+ slots since the ports (was 18)
        if read(0x80096F56, 1) == slot:
            break
        tap('Right', .35)
    assert read(0x80096F56, 1) == slot
    tap('Cross', .3)
