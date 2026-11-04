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
                                                      endpoint=drv.URL, handler=hex(HANDLER),
                                                      frame_entry=hex(struct_word(OUT / f'{name}.ram', 0x4F7AC))), indent=1))
    call('breakpoint', action='clear')
    print('captured', name, OUT / f'{name}.ram')


INIT = 0x8008F76C            # CharacterSelect_Init (overlay entry)
REPLAYED = {0x8001F6C0: 'Archive_LoadEntry', 0x8002CDF4: 'Sound_OpenBankGroup'}


def ram_now(tag):
    p = OUT / f'_{tag}.bin'
    call('read_memory', address='0x80000000', size=0x200000, path=str(p))
    return p.read_bytes()


def regs():
    return {k: int(v, 16) for k, v in call('read_registers', group='gpr').items()}


def run_to(stops, limit=50):
    """Continue until the CPU is paused on one of `stops` (a pause elsewhere is resumed)."""
    for _ in range(limit):
        call('continue'); call('wait_for_pause')
        for _ in range(50):
            if call('get_status').get('state') == 'paused':
                break
            time.sleep(.05)
        r = regs()
        if r['pc'] in stops:
            return r
    raise RuntimeError(f"no stop in {[hex(x) for x in stops]}; last pc {r['pc']:08X}")


def capture_init(name):
    """Pause on CharacterSelect_Init, save the snapshot, then record every CD/SPU-bound call it makes
    (the archive loads and the sound-bank open): arguments, return value and the RAM it changed."""
    call('breakpoint', action='clear')
    call('breakpoint', action='add', type='execute', address=hex(INIT))
    for _ in range(40):
        if call('get_status').get('state') == 'paused':
            break
        tap('Cross', 1.0)
    else:
        raise RuntimeError('Init breakpoint not reached')
    call('breakpoint', action='clear')
    entry = regs()
    if entry['pc'] != INIT:
        raise RuntimeError(f"paused at {entry['pc']:08X}")
    call('read_memory', address='0x80000000', size=0x200000, path=str(OUT / f'{name}.ram'))
    call('read_memory', address='0x1F800000', size=0x400, path=str(OUT / f'{name}.scratch'))
    back = entry['ra']
    for a in REPLAYED:
        call('breakpoint', action='add', type='execute', address=hex(a))
    call('breakpoint', action='add', type='execute', address=hex(back))
    calls = []
    while True:
        r = run_to(set(REPLAYED) | {back})
        if r['pc'] == back:
            break
        if r['pc'] not in REPLAYED:
            raise RuntimeError(f"unexpected pause at {r['pc']:08X}")
        before = ram_now('before')
        ret = r['ra']
        call('breakpoint', action='add', type='execute', address=hex(ret))
        after_regs = run_to({ret})
        call('breakpoint', action='remove', type='execute', address=hex(ret))
        after = ram_now('after')
        writes, i = [], 0
        while i < len(after):
            if before[i:i + 4] != after[i:i + 4]:
                j = i
                while j < len(after) and (before[j:j + 4] != after[j:j + 4] or before[j + 4:j + 8] != after[j + 4:j + 8]):
                    j += 4
                writes.append([0x80000000 + i, after[i:j].hex()])
                i = j
            else:
                i += 4
        calls.append(dict(fn=REPLAYED[r['pc']], a0=r['a0'], a1=r['a1'], v0=after_regs['v0'], writes=writes))
        print('recorded', REPLAYED[r['pc']], hex(r['a0']), hex(r['a1']), 'v0', hex(after_regs['v0']),
              sum(len(w[1]) // 2 for w in writes), 'bytes changed')
    call('breakpoint', action='clear')
    (OUT / f'{name}.json').write_text(json.dumps(dict(registers={k: f'{v:08X}' for k, v in entry.items()},
        status=call('get_status'), image=str(drv.CUE), endpoint=drv.URL, handler=hex(INIT), init_return=hex(back),
        frame_entry=hex(struct_word(OUT / f'{name}.ram', 0x4F7AC))), indent=1))
    (OUT / f'{name}.replay.json').write_text(json.dumps(calls))
    for t in ('before', 'after'):
        (OUT / f'_{t}.bin').unlink(missing_ok=True)
    print('captured', name, len(calls), 'replayed calls')


def struct_word(path, offset):
    import struct
    return struct.unpack_from('<I', Path(path).read_bytes(), offset)[0]


if __name__ == '__main__':
    mode = sys.argv[1]
    boot(speed=2)
    if mode == 'init':
        capture_init(sys.argv[2] if len(sys.argv) > 2 else 'init1p')
        call('continue')
        sys.exit(0)
    if mode == '1p':
        one_player()
    elif mode == 'vs':
        two_player()                                  # both cursors choose from the start
    elif mode == 'pool':
        options(); rivals(); pool()                   # Options > TWEAKS > RIVALS > CHARACTER POOL (marker 4)
    elif mode == 'debug':
        options()                                     # Options > DEBUG > STAGE SELECT (marker 2)
        for _ in range(4):
            tap('Down', .15)
        tap('Cross', .8)
        options_row(0); tap('Cross', 1); wait(0x8005E7B4, 13)
    time.sleep(1.0)
    capture(sys.argv[2] if len(sys.argv) > 2 else mode)
    call('continue')
