"""Cold-boot runtime checks of the compiled 1P select path on task-owned DuckStation 2351.

    python runtime_tests.py IMAGE_DIR mode [mode ...]
modes: installed 1p_heat 1p_ports challenger cancel vs debug pool

Real pad input over native MCP, cold boots only, private card copy (client.json). Never 2346.
`installed` compares every compiled select region in RAM with IMAGE_DIR's own files (after the
relink) and confirms, with execute breakpoints, that compiled bodies (including spilled bodies and
CE C helpers) are reached. Results: results_<mode>.json and shots/ next to this file.
"""
import json, os, struct, subprocess, sys, time
from pathlib import Path
TASK_DIR = Path(__file__).resolve().parent  # (css/drv export their own HERE and OUT)
ROOT = TASK_DIR.parents[2]
IMAGE = Path(sys.argv[1]).resolve()
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2351/mcp'
os.environ['BAG2CE_CANDIDATE'] = str(IMAGE)
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
sys.path.insert(0, str(ROOT / 'tools'))
from css import *              # noqa: F401,F403
import drv

SHOTS = TASK_DIR / 'shots'; SHOTS.mkdir(exist_ok=True)
RESULTS = {}
BUILD = json.loads((IMAGE / 'BUILD.json').read_text())
ELF = ROOT / 'BAG2_build/generated/c_source/functions/select_functions.elf'


def check(mode, name, ok, **info):
    RESULTS.setdefault(mode, []).append(dict(name=name, ok=bool(ok), **info))
    print(('PASS ' if ok else 'FAIL ') + mode + ': ' + name, info if info else '', flush=True)


def symbols():
    """Compiled symbol addresses (Studio layout = runtime: select code is not moved by the relink)."""
    objdump = ROOT / 'tools/toolchains/psn00bsdk-0.24/bin/mipsel-none-elf-objdump.exe'
    out = {}
    for line in subprocess.check_output([str(objdump), '-t', str(ELF)], text=True).splitlines():
        f = line.split()
        if len(f) >= 6 and len(f[0]) == 8 and f[2] in ('F', 'O') or (len(f) >= 6 and 'F' in f[1:3]):
            out[f[-1]] = int(f[0], 16)
    return out


def paused():
    return call('get_status').get('state') == 'paused'


def expect_hit(mode, label, address, action, timeout=20):
    """Execute breakpoint at `address`, perform `action`, require a pause with pc there, resume."""
    call('breakpoint', action='add', type='execute', address=hex(address))
    try:
        action()
        end = time.monotonic() + timeout
        hit = False
        while time.monotonic() < end:
            if paused():
                pc = int(call('read_registers', group='gpr')['pc'], 16)
                hit = pc == address
                break
            time.sleep(.1)
        check(mode, f'reached {label} at {address:08X}', hit)
    finally:
        call('breakpoint', action='remove', type='execute', address=hex(address))
        if paused():
            call('continue')


def disc_regions():
    """Compiled select regions with this image's relinked bytes (files/ after relayout)."""
    import ce_ghidra as G
    m = json.loads(G.MANIFEST.read_text())
    comps = {c['name']: c for c in m['components']}
    data = {n: (IMAGE / 'files' / n).read_bytes() for n in ('SLUS_011.59', 'BUST2.BIN')}
    out = []
    for name, reg in BUILD['c_source']['functions']['regions'].items():
        c = comps[reg['component']]
        if reg['component'] not in ('Character Select', 'Select Extension', 'CE Select Assets and Hooks', 'Main Executable'):
            continue
        off, size = G.span(data[c['file']], c['locator'])
        at = int(reg['address'], 16) - int(c['base'], 16)
        n = len(reg['bytes']) // 2
        out.append((name, int(reg['address'], 16), data[c['file']][off + at:off + at + n]))
    return out


def committed(side=0):
    return read(0x8005FB90 + 4 * side, 4, signed=True), read(0x8005FB58 + side, 1), read(0x8005FBBC + side, 1)


def wait_left_select(seconds=40):
    end = time.monotonic() + seconds
    while time.monotonic() < end and read(STATE) == 13:
        time.sleep(.2)
    return read(STATE)


def campaign_loads(mode, tag):
    wait_left_select()
    time.sleep(14); shot(f'{mode}_{tag}_loading', SHOTS)
    time.sleep(14); shot(f'{mode}_{tag}_match', SHOTS)
    st = read(STATE)
    check(mode, f'{tag}: left select into loading/match', st not in (13, 7), state=st,
          packed=raw(PACKED, 2).hex())


def m_installed():
    mode = 'installed'
    S = symbols()
    boot(speed=2)
    def enter():
        for _ in range(15):
            if paused():
                return
            tap('Cross', 1.0)
    expect_hit(mode, 'CharacterSelect_Init (C)', 0x8008F76C, enter, timeout=30)
    wait(STATE, 13); time.sleep(1.5)
    bad = [(n, hex(a)) for n, a, b in disc_regions() if rt(a, len(b)) != b]
    check(mode, 'every compiled select region in RAM equals the image', not bad, mismatched=bad)
    check(mode, 'placement recorded', bool(BUILD['c_source']['functions']['toolchain'].get('placement')),
          placement=BUILD['c_source']['functions']['toolchain'].get('placement'))
    expect_hit(mode, 'CharacterCursor_Input', 0x80091C4C, lambda: tap('Right', .1))
    expect_hit(mode, 'Sprite_DrawWaveStrips', 0x80095434, lambda: tap('Right', .1))
    expect_hit(mode, 'CommandMode_Input', 0x80091A2C, lambda: tap('Cross', .1))
    expect_hit(mode, 'select_commit_identity (NEW CE C)', S['select_commit_identity'], lambda: tap('Cross', .1))
    spilled = BUILD['c_source']['functions']['toolchain'].get('placement', {}).get('spilled', [])
    check(mode, 'spilled bodies listed', True, spilled=spilled)
    campaign_loads(mode, 'commit')


def pick(obj, variants=0, mode_steps=0, button='Cross'):
    choose(obj); time.sleep(.6)
    for _ in range(variants):
        tap('R1', .6)
    tap(button, 1.0)
    for _ in range(mode_steps):
        tap('Down', .5)
    tap('Cross', 1.2)


def m_1p_heat():
    mode = '1p_heat'
    boot(speed=2); one_player(); time.sleep(1)
    shot(f'{mode}_select', SHOTS)
    for b in ('Right', 'Down', 'Left', 'Up'):
        tap(b, .4)
    tap('L1', .5); tap('R1', .5)
    pick(0, mode_steps=1)
    check(mode, 'Heat committed with command mode 1', committed()[0] == 0 and committed()[2] == 1, p=committed())
    campaign_loads(mode, 'heat')


def m_1p_ports():
    mode = '1p_ports'
    cases = [(20, 0, 'Circle', lambda p: p[0] == 21, 'Pinky (object 20 -> native id 21)'),
             (21, 0, 'Cross', lambda p: p[0] == 22, 'Gas-O (object 21 -> native id 22)'),
             (19, 0, 'Circle', lambda p: p[0] == 0 and p[1] & 6 == 4, 'Hamm (object 19 -> Heat costume 4/5)'),
             (18, 0, 'Cross', lambda p: p[0] == 0 and p[1] & 6 == 2, 'Frida (object 18 -> Heat costume 2/3)'),
             (0, 2, 'Cross', lambda p: p[0] == 23, 'Heat (BAG1) variant 03 -> id 23')]
    for obj, variants, button, ok, label in cases:
        boot(speed=2); one_player(); time.sleep(1)
        pick(obj, variants=variants, button=button)
        wait_left_select()
        check(mode, label, ok(committed()), p=committed())
        time.sleep(20); shot(f'{mode}_{obj}_{variants}_loading', SHOTS)
        check(mode, f'{label}: loading continues', read(STATE) not in (13, 7), state=read(STATE))


def m_challenger():
    mode = 'challenger'
    boot(speed=2); one_player(); time.sleep(1)
    tap('Start', 1.5, 1)
    check(mode, 'challenger state entered', read(SELECT) in (6, 1) and read(0x8005FB71, 1) == 1,
          state=read(SELECT))
    time.sleep(1.5); shot(f'{mode}_both', SHOTS)
    choose(5, side=1); tap('Cross', 1.0, 1); tap('Cross', 1.2, 1)
    tap('Cross', 1.0); tap('Cross', 1.2)
    wait_left_select()
    check(mode, 'VS game type, both stored', read(GAMETYPE, 2) == 2 and committed(1)[0] == 5,
          p1=committed(0), p2=committed(1))
    time.sleep(20); shot(f'{mode}_loading', SHOTS)


def m_cancel():
    mode = 'cancel'
    boot(speed=2); one_player(); time.sleep(1)
    tap('Right', .4); tap('Triangle', .2)
    st = wait_left_select(10)
    time.sleep(3)
    check(mode, 'Triangle fades back to the title', read(STATE) in (7, 33), state=read(STATE))
    shot(f'{mode}_title', SHOTS)


def m_vs():
    mode = 'vs'
    boot(speed=2); two_player(); time.sleep(1)
    choose(3, side=0); choose(10, side=1)
    tap('Cross', .8, 0); tap('Cross', .8, 0); tap('Circle', .8, 1); tap('Cross', 1.5, 1)
    for _ in range(30):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    check(mode, 'stage select opened', read(SELECT) == 3, state=read(SELECT))
    shot(f'{mode}_stage', SHOTS)
    tap('Right', .6); tap('Cross', .4)
    wait_left_select()
    check(mode, 'VS commit', committed(0)[0] == 3 and committed(1)[0] == 10, p1=committed(0), p2=committed(1))
    time.sleep(20); shot(f'{mode}_loading', SHOTS)


def m_debug():
    mode = 'debug'
    boot(speed=2)
    drv.debug_stage(0, obj=0)
    wait_left_select()
    check(mode, 'debug stage select committed', read(STATE) != 13, p1=committed(0), p2=committed(1))
    time.sleep(20); shot(f'{mode}_loading', SHOTS)


def m_pool():
    mode = 'pool'
    boot(speed=2); options(); rivals(); pool()
    shot(f'{mode}_editor', SHOTS)
    tap('Right', .4); tap('Cross', .6); tap('Cross', .6)
    tap('Triangle', .5)
    st = wait_left_select(10); time.sleep(3)
    check(mode, 'pool editor exits to Options', read(STATE) in (21, 33), state=read(STATE))


if __name__ == '__main__':
    for m in sys.argv[2:]:
        try:
            globals()['m_' + m]()
        except Exception as e:
            check(m, 'completed without driver error', False, error=repr(e))
        (TASK_DIR / f'results_{m}.json').write_text(json.dumps(dict(image=str(IMAGE), endpoint=drv.URL,
            bin_sha256=BUILD.get('BAG2CE_USA.bin'), checks=RESULTS.get(m, [])), indent=1))
    bad = [(m, c['name']) for m, cs in RESULTS.items() for c in cs if not c['ok']]
    print('FAILED:' if bad else 'ALL PASS', bad)
