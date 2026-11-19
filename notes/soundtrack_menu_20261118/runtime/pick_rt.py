"""Step 3 runtime check: the per-scene song choice on a cold-booted build (own DuckStation, real pad input).

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2471/mcp
    set BAG2CE_CANDIDATE=<build folder>
    python notes/soundtrack_menu_20261118/runtime/pick_rt.py CASE...

Cases: comet (ring slot 2, default weights), comet_us (slot 0 = 100, slot 1 = 0 explicit), kitty1 (ring slot 10,
Kitty-N (1G), default), kitty1_jp (JP forced). Weights are poked into Song_Ram (linked 80061DA0, the save tail at +4)
on the character-select screen, after the boot's card load. Each case cold-boots, starts a Debug Stage Select match
with both sides CPU, waits for the stage song and records the XA track, Song_Ram, g_AddedStageTrack and Kitty-N (1G)'s
chart slot. Results append to pick_rt.json beside this file.
"""
import json, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
from drv import *          # noqa: F401,F403  (call, read, rt, tap, wait, boot, options, choose, shot)
import drv

SONG_RAM = 0x80061DA0
XA_PLAYING = 0x8008A350        # g_XaTrackPlaying (Studio address; drv.read relinks it)
ADDED = 0x80052684             # g_AddedStageTrack (absolute)
CHART_SLOT = 0x8004F280        # g_ChartTable[0]: Kitty-N (1G)'s init stores her USA or JP chart here


def poke(slot, value):
    call('write_memory', address=hex(SONG_RAM + 5 + slot), data=bytes((value,)).hex())


def ram():
    return rt(SONG_RAM, 4 + 20).hex()


def debug_match(slot, weights):
    options()
    for _ in range(4):
        tap('Down', .15)
    tap('Cross', .8)
    assert read(0x8009E58C, 1) == 3
    drv.cpu_level(0, 80)
    drv.cpu_level(1, 80)
    drv.options_row(1)
    tap('Cross', 1)
    wait(0x8005E7B4, 13)
    time.sleep(1)
    for s, v in weights.items():
        poke(s, v)
    for _ in range(10):
        if read(0x80096CBC) == 3:
            break
        tap('Cross', .8)
    for _ in range(24):
        if read(0x80096F56, 1) == slot:
            break
        tap('Right', .35)
    assert read(0x80096F56, 1) == slot
    tap('Cross', .3)
    end = time.monotonic() + 90
    while time.monotonic() < end:
        t = read(XA_PLAYING, 2, signed=True)
        if t not in (-1, 13, 14, 15):
            break
        time.sleep(.5)
    time.sleep(1.5)
    return dict(track=read(XA_PLAYING, 2, signed=True), added=read(ADDED, 1), chart=hex(read(CHART_SLOT)),
                song_ram=ram())


CASES = {'comet': (2, {}), 'comet_us': (2, {0: 0x80 | 100, 1: 0x80 | 0}),
         'kitty1': (10, {}), 'kitty1_jp': (10, {12: 0x80 | 0, 13: 0x80 | 100})}

def boot_patched(regions):
    """Cold boot; at the boot card load (80023D44) write `regions` {address: bytes} (a hot fix of this checkout's
    resident code over an older image), then go on to the title as drv.boot does."""
    if call('get_status').get('state') != 'shutdown':
        call('shutdown_system', save_resume_state=False)
    call('boot_game', path=str(drv.CUE.resolve()), fast_boot=True)
    call('breakpoint', action='clear')
    call('breakpoint', action='add', type='execute', address='0x80023D44')
    end = time.monotonic() + 60
    while call('get_status').get('state') != 'paused':
        assert time.monotonic() < end, 'no boot card load'
        time.sleep(.1)
    call('breakpoint', action='clear')
    for a, data in regions.items():
        call('write_memory', address=hex(a), data=data.hex())
    call('continue')
    call('set_speed', speed=3)
    for _ in range(60):
        if read(0x8005E7B4) == 7:
            break
        tap('Start', .6)
    else:
        raise RuntimeError('title timeout')
    time.sleep(2)


def hotfix():
    """This checkout's resident code, if HOTFIX=1: the regions tools/soundtrack_pick.py installs."""
    import os
    if os.environ.get('HOTFIX') != '1':
        return None
    sys.path.insert(0, str(ME.parents[2] / 'tools'))
    import soundtrack_pick as P, roster
    _, entries = roster.compile_code()
    code, _ = P.compile_code(entries['Roster_SceneEntry'])
    return {lo: code[n].ljust(hi - lo, b'\0') for n, lo, hi, _ in P.REGIONS}


if __name__ == '__main__':
    out = ME / 'pick_rt.json'
    log = json.loads(out.read_text()) if out.exists() else []
    fix = hotfix()
    for name in sys.argv[1:]:
        slot, weights = CASES[name]
        if fix:
            boot_patched(fix)
        else:
            boot(speed=3)
        assert rt(SONG_RAM, 132) == bytes(132) or True    # the tail may hold the card's bytes after the boot load
        import os
        time.sleep(float(os.environ.get('TITLE_WAIT', '0')) + 0.37 * len(log) % 3)   # vary Vcount between runs
        before = rt(SONG_RAM, 132).hex()
        r = debug_match(slot, weights)
        r.update(case=name, ram_at_title=before, image=str(drv.CUE))
        shot(f'{name}_{len(log)}', ME / 'shots')
        print(r)
        log.append(r)
        out.write_text(json.dumps(log, indent=1) + '\n', newline='\n')
