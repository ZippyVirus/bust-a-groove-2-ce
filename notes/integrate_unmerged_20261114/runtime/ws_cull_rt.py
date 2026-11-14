"""Integration control (2026-11-14): WIDESCREEN cull routine CE_WsCullFlag at 8004BD18 (placed in the old LIBAPI PAD
module) on the integrated image. Cold boot with the private card (its automatic load runs), execute breakpoints on the
old PAD entry points PAD_init 8004BBC8 / InitPAD 8004BC58 / StartPAD 8004BCE8 (must never fire), WIDESCREEN on,
Debug Stage Select stage 5 (Shorty's tunnel stage), P1 CPU 80; then the cull routine must run (breakpoint on 8004BD18)
and the match must keep running. Env: WS_MCP_URL (own DuckStation), BAG2CE_CANDIDATE (image)."""
import json, os, sys, time
from pathlib import Path
MY = Path(__file__).resolve().parent
os.environ['DUCKSTATION_MCP_URL'] = os.environ['WS_MCP_URL']
WS = MY.parents[1] / 'widescreen_edges_20261113/runtime'
sys.path[:0] = [str(WS)]
src = (WS / 'e0_boot.py').read_text(encoding='utf-8').replace(
    "os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2348/mcp'", '')
exec(compile(src.split("if __name__ == '__main__':")[0], str(WS / 'e0_boot.py'), 'exec'))
SHOTS = MY / 'shots'; SHOTS.mkdir(exist_ok=True)

PAD = {'PAD_init': 0x8004BBC8, 'InitPAD': 0x8004BC58, 'StartPAD': 0x8004BCE8}
results = {'image': str(drv.CUE), 'endpoint': drv.URL, 'checks': []}


def check(name, ok, **info):
    results['checks'].append(dict(name=name, ok=bool(ok), **info))
    print(('PASS ' if ok else 'FAIL ') + name, info, flush=True)


def regs(): return call('read_registers')


def wait_paused(t=10):
    end = time.time() + t
    while time.time() < end:
        if call('get_status')['state'] == 'paused': return
        time.sleep(.1)
    raise TimeoutError('not paused')


def paused_at():
    st = call('get_cpu_execution_state')
    return st


def pad_hit():
    if call('get_status')['state'] != 'paused':
        return None
    pc = int(regs()['pc'], 16)
    return next((n for n, a in PAD.items() if a == pc), None)


def boot_armed(speed=2):
    """drv.boot, but the PAD breakpoints are armed right after its breakpoint clear (it runs before the game executable
    starts), so they cover game init and the automatic card load."""
    if call('get_status').get('state') != 'shutdown':
        call('shutdown_system', save_resume_state=False)
    call('boot_game', path=str(drv.CUE.resolve()), fast_boot=True)
    call('breakpoint', action='clear')
    for a in PAD.values():
        call('breakpoint', action='add', type='execute', address=hex(a))
    call('set_speed', speed=speed)
    for _ in range(60):
        if call('get_status')['state'] == 'paused':
            return
        if state() == 7:
            break
        tap('Start', .6)
    time.sleep(2)


boot_armed()
results['breakpoints_after_boot'] = call('breakpoint', action='list')
check('no old PAD entry ran during boot and card load', pad_hit() is None, pc=regs()['pc'])
set_ws(True)
check('WIDESCREEN bit set', ws_flag() & 0x80, flag=hex(ws_flag()))
debug_stage_id(5)
time.sleep(25)                                   # into the match
call('breakpoint', action='add', type='execute', address='0x8004BD18')
hit = False
try:
    wait_paused(15); hit = int(regs()['pc'], 16) == 0x8004BD18
except Exception as e:
    print('no pause', e)
call('breakpoint', action='remove', type='execute', address='0x8004BD18')
check('cull routine 8004BD18 runs in the stage 5 match', hit)
if hit:
    call('continue')
check('no old PAD entry ran during the match', pad_hit() is None, pc=regs()['pc'])
results['breakpoints_end'] = call('breakpoint', action='list')
call('breakpoint', action='clear')
t0 = read(0x8005FB90, 4, signed=True); time.sleep(8); t1 = read(0x8005FB90, 4, signed=True)
shot('ws_stage5', SHOTS)
check('match keeps running after the checks', state() != 0 and t1 != t0, state=state(), counter=(t0, t1),
      stage=read(0x8005FB56, 2))
(MY / 'ws_cull_results.json').write_text(json.dumps(results, indent=1) + '\n')
bad = [c['name'] for c in results['checks'] if not c['ok']]
print('FAILED:' if bad else 'ALL PASS', bad)
