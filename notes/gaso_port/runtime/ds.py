"""Tiny DuckStation driver for manual runtime checks (native MCP; real controller input).

    python notes/gaso_port/runtime/ds.py boot
    python notes/gaso_port/runtime/ds.py tap Down Down Cross [--wait 0.6] [--slot 1]
    python notes/gaso_port/runtime/ds.py shot NAME
    python notes/gaso_port/runtime/ds.py read STUDIO_ADDRESS SIZE      (relinked address used)
    python notes/gaso_port/runtime/ds.py state

Addresses given to `read` are Studio (pre-relink) addresses; they are translated with
relayout.linked() against the candidate's linked executable.
"""
import json, sys, time
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
from duckstation_http import NativeMCP
import relayout as R

OUT = Path(__file__).resolve().parent
CUE = ROOT/'BAG2_build/candidate/BAG2CE_USA.cue'
EXE = (ROOT/'BAG2_build/candidate/files/SLUS_011.59').read_bytes()


def main():
    args = sys.argv[1:]
    wait = 0.6; slot = 0
    if '--wait' in args:
        i = args.index('--wait'); wait = float(args[i + 1]); del args[i:i + 2]
    if '--slot' in args:
        i = args.index('--slot'); slot = int(args[i + 1]); del args[i:i + 2]
    with NativeMCP(timeout=120) as c:
        def call(n, **k):
            r = c.call(n, k)
            if r.get('isError'):
                raise RuntimeError(r)
            t = r['content'][0].get('text', '')
            try:
                return json.loads(t)
            except Exception:
                return t
        def read(a, n):
            return bytes.fromhex(call('read_memory', address=hex(R.linked(a, EXE)), size=n)['data'])
        cmd = args[0]
        if cmd == 'boot':
            if call('get_status').get('state') != 'shutdown':
                call('shutdown_system', save_resume_state=False)
            call('boot_game', path=str(CUE.resolve()), fast_boot=True)
            print('booted')
        elif cmd == 'tap':
            for b in args[1:]:
                call('press_button', button=b, duration_frames=10, slot=slot); time.sleep(wait)
            print('tapped', args[1:])
        elif cmd == 'shot':
            p = OUT/f'{args[1]}.png'; call('take_screenshot', path=str(p)); print(p)
        elif cmd == 'read':
            print(read(int(args[1], 16), int(args[2])).hex())
        elif cmd == 'state':
            s = read(0x8005E7B4, 8)
            print('state', int.from_bytes(s[:4], 'little'), 'phase', int.from_bytes(s[4:], 'little'),
                  'packed', read(0x8008A318, 2).hex(), 'debug', read(0x8002ED48, 2).hex(),
                  'cursor', read(0x80096F16, 1).hex(), 'ring', read(0x80096F56, 4).hex())


if __name__ == '__main__':
    main()
