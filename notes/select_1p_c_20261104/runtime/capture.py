"""Capture real select-screen RAM for the frame-level differential harness (tools/test_select_frames.py).

Task-owned DuckStation 2351 (notes/select_1p_c_20261104/client.json), cold boot, real pad input,
private card copy. Never 2346. Pauses on the state-13 frame handler's entry and saves:
<out>/<name>.ram (2 MiB main RAM), <name>.scratch (1 KiB scratchpad), <name>.json (GPRs, state).

    python capture.py 1p          ONE PLAYER, cursor choosing
    python capture.py vs          VS, both cursors choosing
"""
import json, os, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2351/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE', str(Path(r'C:/Bust a Groove 2 CE/BAG2_build/candidate')))
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
from css import *            # noqa: F401,F403
import drv

OUT = Path(os.environ.get('SELECT_SNAPSHOTS', r'C:/Bust a Groove 2 CE/BAG2_build/tests/select-1p-c/snapshots'))
HANDLER = 0x8008F9B0         # CharacterSelect_Update (overlay address, not relinked)


def capture(name):
    OUT.mkdir(parents=True, exist_ok=True)
    call('breakpoint', action='clear')
    call('breakpoint', action='add', type='execute', address=hex(HANDLER))
    call('wait_for_pause')
    regs = call('read_registers', group='gpr')
    call('read_memory', address='0x80000000', size=0x200000, path=str(OUT / f'{name}.ram'))
    call('read_memory', address='0x1F800000', size=0x400, path=str(OUT / f'{name}.scratch'))
    status = call('get_status')
    (OUT / f'{name}.json').write_text(json.dumps(dict(registers=regs, status=status, image=str(drv.CUE),
                                                      endpoint=drv.URL, handler=hex(HANDLER)), indent=1))
    call('breakpoint', action='clear')
    print('captured', name, OUT / f'{name}.ram')


if __name__ == '__main__':
    mode = sys.argv[1]
    boot(speed=2)
    if mode == '1p':
        one_player()
    elif mode == 'vs':
        two_player(); tap('Cross', 1.0, 1)
    time.sleep(1.0)
    capture(sys.argv[2] if len(sys.argv) > 2 else mode)
    call('continue')
