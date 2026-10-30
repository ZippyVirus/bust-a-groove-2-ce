"""BAG1 (SCUS_942.63) driver for watching Gas-O's jar attack (DuckStation native MCP, port 2347).

    python b1.py boot                    cold boot the BAG1 disc (no save states)
    python b1.py tap Cross Down ...      real pad input (P1), [--wait S] [--slot N]
    python b1.py shot NAME               screenshot into this folder
    python b1.py read ADDR N             raw RAM bytes (hex)
    python b1.py status

One MCP session per process (import call/read/tap/shot from another script to reuse it).
Addresses are BAG1 runtime addresses (no relink).
"""
import json, os, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT/'tools'))
from duckstation_http import NativeMCP

URL = os.environ.get('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2347/mcp')
CUE = Path('C:/Bust a Groove 2 CE/roms/Bust A Groove (USA)/Bust A Groove (USA).cue')
_session = []


def call(tool, **args):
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
    return bytes.fromhex(call('read_memory', address=hex(a), size=n)['data'])


def read(a, n=4, signed=False):
    return int.from_bytes(raw(a, n), 'little', signed=signed)


def tap(button, wait=.5, slot=0, frames=3):
    call('press_button', button=button, slot=slot, duration_frames=frames)
    time.sleep(.16)
    call('release_button', button=button, slot=slot)
    time.sleep(wait)


def shot(name, folder=HERE):
    p = Path(folder)/f'{name}.png'
    call('take_screenshot', path=str(p))
    return p


def boot(speed=1):
    if call('get_status').get('state') != 'shutdown':
        call('shutdown_system', save_resume_state=False)
    call('boot_game', path=str(CUE), fast_boot=True)
    call('breakpoint', action='clear')
    call('set_speed', speed=speed)


def main():
    args = sys.argv[1:]
    wait = .5; slot = 0
    if '--wait' in args:
        i = args.index('--wait'); wait = float(args[i + 1]); del args[i:i + 2]
    if '--slot' in args:
        i = args.index('--slot'); slot = int(args[i + 1]); del args[i:i + 2]
    cmd = args[0]
    if cmd == 'boot':
        boot(); print('booted')
    elif cmd == 'tap':
        for b in args[1:]:
            tap(b, wait, slot)
        print('tapped', args[1:])
    elif cmd == 'shot':
        print(shot(args[1]))
    elif cmd == 'read':
        print(raw(int(args[1], 16), int(args[2], 0)).hex())
    elif cmd == 'status':
        print(call('get_status'))
    elif cmd == 'call':
        print(call(args[1], **json.loads(args[2] if len(args) > 2 else '{}')))
    if _session:
        _session[0].close()


if __name__ == '__main__':
    main()
