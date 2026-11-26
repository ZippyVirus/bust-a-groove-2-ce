"""Driver for this task's own DuckStation on the UNTOUCHED USA retail disc (2026-11-25).

  runtime  C:/workspace/ds_vanilla_render_20261125 (portable, private card), MCP http://127.0.0.1:2525/mcp
  disc     C:/Bust a Groove 2 CE/roms/Bust A Groove 2 (USA).cue  (bin MD5 a91343a99ddc96854a556df6461a1587)
Retail addresses are runtime addresses (no CE relink translation). Cold boots only.
"""
import hashlib, json, os, socket, subprocess, struct, sys, time
from pathlib import Path
PORT = int(os.environ.get('VANILLA_DS_PORT', '2525'))
DS = Path('C:/workspace/ds_vanilla_render_20261125')
CUE = Path(os.environ.get('VANILLA_CUE', 'C:/Bust a Groove 2 CE/roms/Bust A Groove 2 (USA).cue'))
# CE images (2026-11-26): VANILLA_CE=1 translates retail BSS addresses through the CE relink (+0x14A0, save block)
CE = os.environ.get('VANILLA_CE') == '1'
BIN_MD5 = 'a91343a99ddc96854a556df6461a1587'
URL = f'http://127.0.0.1:{PORT}/mcp'
sys.path.insert(0, 'C:/workspace/vanilla-render-20261125/tools')
from duckstation_http import NativeMCP
_s = []


def A(a):
    """Runtime address of a retail global on the mounted image (identity on retail)."""
    if not CE:
        return a
    import relayout
    return relayout.linked(a)


def call(tool, **args):
    for attempt in range(4):
        try:
            if not _s:
                _s.append(NativeMCP(URL, timeout=120, client_name='vanilla-render-20261125').__enter__())
            r = _s[0].call(tool, args)
            if r.get('isError'):
                raise RuntimeError(r)
            t = r['content'][0].get('text', '') if r.get('content') else ''
            try:
                return json.loads(t)
            except Exception:
                return t
        except Exception as e:
            if attempt == 3 or (isinstance(e, RuntimeError) and 'MCP-Session-Id' not in str(e)):
                raise
            _s.clear(); time.sleep(.5)


def mem(a, n):
    out = b''
    while len(out) < n:                      # one large read_memory call hung (37 KB); 4 KB calls take ~10 ms
        k = min(0x1000, n - len(out))
        out += bytes.fromhex(call('read_memory', address=hex(a + len(out)), size=k)['data'])
    return out


def rd(a, n=4, signed=False):
    return int.from_bytes(mem(a, n), 'little', signed=signed)


def wr(a, data):
    call('write_memory', address=hex(a), data=data.hex())


def tap(button, wait=.5, slot=0, frames=3):
    call('press_button', button=button, slot=slot, duration_frames=frames)
    time.sleep(.16)
    call('release_button', button=button, slot=slot)
    time.sleep(wait)


def state():
    return rd(A(0x8005E7B4))


def wait_state(v, seconds=60):
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        if state() == v:
            return
        time.sleep(.2)
    raise RuntimeError(f'state {state()} != {v}')


def port_open():
    try:
        socket.create_connection(('127.0.0.1', PORT), timeout=1).close(); return True
    except OSError:
        return False


def ensure_emulator():
    if port_open():
        return None
    p = subprocess.Popen([str(DS / 'duckstation-qt-x64-ReleaseLTCG.exe')], cwd=str(DS),
                         creationflags=0x00000008 | 0x00000200)
    for _ in range(80):
        time.sleep(.5)
        if port_open():
            break
    else:
        raise RuntimeError('emulator did not start')
    time.sleep(3); _s.clear()
    return p.pid


def boot(speed=1):
    """Cold boot of the retail disc (fast boot skips only the BIOS logo)."""
    ensure_emulator()
    if call('get_status').get('state') != 'shutdown':
        call('shutdown_system', save_resume_state=False)
    call('boot_game', path=str(CUE), fast_boot=True)
    call('breakpoint', action='clear')
    call('set_speed', speed=speed)


def exe_check():
    """The executable in RAM equals the pinned retail SLUS_011.59 text (0x80010000..+0x4E800)."""
    want = Path('C:/Bust a Groove 2 CE/extracted/USA/SLUS_011.59').read_bytes()[0x800:0x800 + 0x4E800]
    got = mem(0x80010000, 0x4E800)
    return hashlib.sha256(got).hexdigest() == hashlib.sha256(want).hexdigest(), got


def to_select(button_down=0, seconds=180):
    """Title menu -> the menu item `button_down` rows below 1 PLAYER GAME (0 1P, 1 2P, 2 Practice) -> its select
    screen (state 13). Retries: state 7 is both the press-start logo and the menu, and the demo (state 11) starts
    after an idle timeout."""
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        s = state()
        if s == 13:
            return
        if s != 7:
            tap('Start', .8); continue
        time.sleep(.6)
        for _ in range(button_down):
            tap('Down', .3)
        tap('Cross', .3)
        for _ in range(25):
            if state() in (12, 13, 33):
                break
            time.sleep(.2)
        else:
            tap('Start', .8); continue
        for _ in range(100):
            if state() == 13:
                time.sleep(1.5); return
            time.sleep(.2)
    raise RuntimeError(f'no select screen, state {state()}')
