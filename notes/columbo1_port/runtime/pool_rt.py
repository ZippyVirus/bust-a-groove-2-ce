"""Nine-entry rival pool, split pool-editor icons and the Robo-Z final fight (NEW CE driver, 2026-11-25).

Own DuckStation (MCP 2481, private card), cold boot, controller 1. Options > TWEAKS > RIVALS: RANDOM SELECT on,
CHARACTER POOL:
  - pool_open        the default pool: Heat, Strike, Kelly, Shorty, Hiro, Kitty-N, Capoeira icons show their left half lit
                     (BAG2 self in the pool) and the right half dark (1st Groove entry out); Robo-Z: Gold only
  - columbo_1g       Columbo's cell, R1 to Columbo (1G), Cross: in (pool bit 31, save +0x3A bit 7); his icon: left dark,
                     right lit
  - robo_both        Robo-Z's cell, R1 to Robo-Z (1G), Cross: both Robo-Zs (whole icon lit)
  - heat_1g_only     Heat's cell: R1 Heat (1G) in, L1 BAG2 Heat out: left dark, right lit
Then the title and ONE PLAYER: the refill's route row: the final-fight nodes 7/12/15 hold one Robo-Z (11 or 38), no Robo-Z
elsewhere, Pander (16) kept. `runs` repeats the ONE PLAYER part on fresh boots with the same pool (RAM only, so the pool
is set again each boot) to see both Robo-Zs.

    python pool_rt.py [runs]
"""
import json, os, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
ROOT = ME.parents[2]
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2481/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests/columbo1'))
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv
from drv import boot, options, choose, tap, read, rt, call, shot, wait, options_row

SH = ME / 'shots'; SH.mkdir(exist_ok=True)
SAVE = 0x800548CC                    # expanded save (linked address; rt reads raw)
ROUTE, ROUTE_INDEX = 0x800526AC, 0x8005FB50
ICONS = 0x80097000
ENTRY = 23                           # pool entry k = bit 23 + k (select_pool.c POOL_PORT_BIT, 2026-11-25)
RUNS = int(sys.argv[1]) if len(sys.argv) > 1 else 1
OUT = dict(image=str(drv.CUE), checks=[], runs=[])


def check(name, ok, **info):
    OUT['checks'].append(dict(name=name, ok=bool(ok), **info))
    print(('PASS ' if ok else 'FAIL ') + name, info if info else '', flush=True)


def poolmask():
    """select_pool.c pool_load (2026-11-25 layout) from the live save block."""
    s = rt(SAVE, 148); v = s[0x91]
    raw = s[0x45] | s[0x46] << 8 | (s[0x47] & 0xC0) << 10
    m = (raw & ~64) | (raw & 64) << 12
    if v & 3 == 3:
        m |= (v & 0x20) << (ENTRY - 4) | (v & 12) << 17 | (v & 16) << 18 | (v & 0x40) << 15 \
             | (s[0x3A] & 0x3F) << (ENTRY + 2) | (s[0x3A] & 0x80) << (ENTRY + 1)
    else:
        m &= ~(1 << 11)
    m ^= 0x7BF
    m = (m & ~(1 << 6 | 1 << 11)) | (m >> 11 & 1) << ENTRY
    if v & 3 != 3 or not s[0x3A] & 0x40 or not m & (1 << 11 | 1 << (ENTRY + 7)):
        m |= 1 << 11
    return m


def shades():
    return {n: rt(ICONS + 0x0C + n * 0x1C + 0x18, 1)[0] for n in range(24)}


def step(name):
    m = poolmask()
    rec = dict(pool=hex(m), byte3a=hex(rt(SAVE + 0x3A, 1)[0]), shades=shades(), cursor=drv.cursor())
    OUT[name] = rec
    print(name, rec['pool'], rec['byte3a'], flush=True)
    shot(f'pool_{name}', SH)
    return m


def to_pool_editor():
    boot(speed=3)
    options()
    for _ in range(3):                       # Options: TWEAKS is the 4th row
        tap('Down', .15)
    tap('Cross', .8)
    tap('Cross', .8)                         # TWEAKS: RIVALS, the first row
    if not rt(SAVE + 0x47, 1)[0] & 0x10:     # RANDOM SELECT (row 0)
        options_row(0)
        for key in ('Right', 'Cross', 'Left'):
            tap(key, .5)
            if rt(SAVE + 0x47, 1)[0] & 0x10:
                break
    OUT['random_select'] = bool(rt(SAVE + 0x47, 1)[0] & 0x10)
    drv.pool()
    call('set_speed', speed=1)


def want(bit, on):
    """Cross on the entry the cursor shows until pool bit `bit` is `on` (the editor toggles)."""
    if bool(poolmask() >> bit & 1) != on:
        tap('Cross', .6)
    return bool(poolmask() >> bit & 1) == on


def edit_pool(record=True):
    if record:
        m = step('pool_open')
        check('card pool loads (nine-entry layout)', m >> 11 & 1 or m >> (ENTRY + 7) & 1, pool=hex(m))
    choose(12); want(12, False); tap('R1', .6)            # BAG2 Columbo out, Columbo (1G) in: left dark, right lit
    ok = want(ENTRY + 8, True)
    m = step('columbo_1g') if record else poolmask()
    if record:
        check('Columbo (1G) is pool bit 31, saved in +0x3A bit 7, BAG2 Columbo out',
              ok and m >> 31 & 1 and rt(SAVE + 0x3A, 1)[0] & 0x80 and not m >> 12 & 1, pool=hex(m))
    choose(11); want(11, True); tap('R1', .6)
    ok = want(ENTRY + 7, True)
    m = step('robo_both') if record else poolmask()
    if record:
        check('both Robo-Zs chosen', ok and m >> 11 & 1 and m >> (ENTRY + 7) & 1, pool=hex(m))
    choose(0); tap('R1', .6); want(ENTRY, True); tap('L1', .6)
    ok = want(0, False)
    m = step('heat_1g_only') if record else poolmask()
    if record:
        check('Heat (1G) in (bit 23), BAG2 Heat out', ok and m >> ENTRY & 1 and not m & 1, pool=hex(m))
        sh = OUT['heat_1g_only']['shades']
        check('split icons lit while one half is in (Heat, Columbo)', sh[0] == 0x80 and sh[12] == 0x80, shades=[sh[0], sh[12]])
    return m


def one_player(run):
    tap('Triangle', 2.0)
    for _ in range(12):
        if read(0x8005E7B4) == 7:
            break
        tap('Triangle', 1.0)
    wait(0x8005E7B4, 7, 30); time.sleep(1)
    tap('Cross', 1.5)
    for _ in range(12):
        if read(0x8005E7B4) == 13:
            break
        tap('Cross', 1.2)
    wait(0x8005E7B4, 13, 20); time.sleep(2)
    index = read(ROUTE_INDEX, 1)
    row = list(drv.raw(ROUTE + index * 17, 17))
    shot(f'pool_onep_{run}', SH)
    r = dict(index=index, row=row, final=[row[7], row[12], row[15]],
             robo_elsewhere=[n for n in range(17) if n not in (7, 12, 15, 16) and row[n] in (11, 38)])
    OUT['runs'].append(r)
    print('run', run, r, flush=True)
    check(f'run {run}: one Robo-Z on the final nodes', len(set(r['final'])) == 1 and r['final'][0] in (11, 38), final=r['final'])
    check(f'run {run}: no Robo-Z elsewhere, Pander kept', not r['robo_elsewhere'] and row[16] == 6, row=row)


def main():
    for run in range(RUNS):
        to_pool_editor()
        edit_pool(record=run == 0)
        one_player(run)
    (ME / 'pool_rt.json').write_text(json.dumps(OUT, indent=1) + '\n')
    bad = [c['name'] for c in OUT['checks'] if not c['ok']]
    print('FAILED:' if bad else 'ALL PASS', bad, flush=True)


if __name__ == '__main__':
    main()
