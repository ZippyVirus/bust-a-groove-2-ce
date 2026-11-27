"""A level-up mid-chain starts a fresh chain (NEW CE 2026-11-27, user: "Start a fresh chain"; command_select.c).

Cold boot of the harness disc, VERSUS Heat v Kitty-N, both CPU 100. In a both section, once P1 holds a chain of at
least 3 on a normal move (last result 1..42), the probe pauses and writes CE_LevelUp[0] = 1 and P1's level + 1 (at
most 4) (FORCED, recorded), as Tier_Update / the groove prize do. Then it follows P1 bar by bar: the next offered
command must be the new level's first (g_CmdByLevel 8004ED8C[level]) and the streak must restart (0, then 1 on the
first success), never running past 8.

    python levelup_chain_probe.py
Writes levelup_chain.json beside this file.
"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
from defence_live import step
drv = T.drv
MS = 0x8005FC18
UP = T.SYM['CE_LevelUp']                        # pool data: runtime address
out = dict(disc=T.ENV['disc'], forced='CE_LevelUp[0] = 1 and P1 level + 1 mid-chain', bars=[])


def p1():
    return dict(cmd=drv.read(MS + 0x02, 2), last=drv.read(MS + 0x18, 2, True), streak=drv.read(MS + 0x16, 2, True),
                level=drv.read(MS + 0x1C, 2), turn=drv.read(0x8005FB4A, 1), up=drv.rt(UP, 1)[0])


try:
    T.harness_match(0, 7, [100, 100])
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    t0 = time.monotonic()
    while time.monotonic() - t0 < 240:
        s = p1()
        if s['turn'] == 3 and s['streak'] >= 3 and 1 <= s['last'] <= 42 and s['level'] < 4 and s['cmd']:
            break
        time.sleep(0.05)
    else:
        raise SystemExit('no chain of 3 in a both section')
    drv.call('pause')
    before = p1()
    lv = min(before['level'] + 1, 4)
    drv.write(MS + 0x1C, lv.to_bytes(2, 'little'))
    drv.call('write_memory', address=hex(UP), data='01')
    out['before'] = before
    out['level_start'] = drv.read(0x8004ED8C + lv, 1)
    print('before', before, 'new level', lv, 'route start', out['level_start'], flush=True)
    drv.call('continue')
    seen, t1 = None, time.monotonic()
    while time.monotonic() - t1 < 40 and len(out['bars']) < 12:
        s = p1()
        key = (s['cmd'], s['last'], s['streak'])
        if key != seen:
            out['bars'].append(s)
            print(s, flush=True)
            seen = key
        time.sleep(0.05)
    cmds = [b['cmd'] for b in out['bars']]
    out['offered_route_start'] = out['level_start'] in cmds
    out['max_streak_after'] = max(b['streak'] for b in out['bars'])
    first = next((b for b in out['bars'] if b['cmd'] == out['level_start']), None)
    out['streak_when_offered'] = first['streak'] if first else None
    out['verdict'] = ('route start offered with streak %s, max streak after %d' % (out['streak_when_offered'], out['max_streak_after'])
                      if first else 'route start not offered')
finally:
    (HERE / 'levelup_chain.json').write_text(json.dumps(out, indent=1))
    print('done', out.get('verdict'), flush=True)
