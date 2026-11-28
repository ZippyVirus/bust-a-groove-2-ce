"""Beta report 2026-11-27: "the text that says 'parry' should be removed before a solo because you can't parry when a
solo is about to start". Checks the PARRY hint against the judge that would take the counter.

VERSUS, both sides CPU 80, stage STAGE, Combat_CpuLaunch patched in RAM (test only) so both sides launch whenever
they can. Samples every ~50 ms while the match runs: each side's hint word/alpha (CE_ActionHints), the bar
(g_BarBeat, g_BarJudged), g_BeatAheadIndex, g_SectionBeatsLeft, g_SectionTurn, g_NextSectionType, both sides'
attack_state / attack_power. A bar is "judged" when g_BarJudged goes 0 -> 1; the counter rule (match_judge.c D6c)
cancels a Just Reflect judged with g_SectionBeatsLeft < 4. Reports every bar whose judge ran with fewer than 4
section beats left while a side showed PARRY at full alpha during that bar (the reported bug), and every bar
where PARRY was hidden although the judge had >= 4 left and an attack was incoming (too early).

usage: parry_probe.py OBJ1 OBJ2 STAGE TAG [--seconds S]
"""
import os, sys, time, json, struct
HERE = os.path.dirname(os.path.abspath(__file__))
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2741/mcp')
sys.path.insert(0, HERE)
sys.path.insert(0, r'C:\Bust a Groove 2 CE\notes\gaso_port\runtime')
import drv
from drv import call, read, rt, raw

a = sys.argv[1:]
OBJ1, OBJ2, STAGE, TAG = int(a[0]), int(a[1]), int(a[2]), a[3]
SECONDS = float(a[a.index('--seconds') + 1]) if '--seconds' in a else 150
POOL = json.loads(open(r'C:\workspace\beta-fixes-20261127\BAG2_build\generated\game_flow_extension\pool\default\symbols.json').read())
LAUNCH, HINTS = POOL['Combat_CpuLaunch'], POOL['CE_ActionHints']


def log(*x):
    print(time.strftime('%H:%M:%S'), *x, flush=True)


def s16(b, o):
    return struct.unpack_from('<h', b, o)[0]


def main():
    import jammer_crash_nav as nav
    drv.boot()
    nav.versus(STAGE, OBJ1, OBJ2)
    call('set_speed', speed=1); call('continue')
    t0 = time.monotonic()
    while not read(0x8005FC06, 1):
        time.sleep(.3)
        assert time.monotonic() - t0 < 120, 'match did not start'
    assert rt(LAUNCH, 4).hex() == '32000224', rt(LAUNCH, 4).hex()
    call('write_memory', address=hex(LAUNCH), data=struct.pack('<2I', 0x03E00008, 0x24020020).hex())
    rows, t1 = [], time.monotonic()
    while time.monotonic() - t1 < SECONDS:
        h = rt(HINTS, 12)
        g = raw(0x8005FB48, 4)            # left (s16), turn (s16 at +2)
        bar = s16(raw(0x8005FB74, 2), 0)
        ahead = s16(raw(0x8005FBDA, 2), 0)
        flags = raw(0x8005FC01, 13)       # +0 judged, +5 commands started, +0xC next section type
        side = raw(0x8005FC18, 100)
        rows.append(dict(t=round(time.monotonic() - t1, 2), clock=read(0x8008A354), left=s16(g, 0), turn=s16(g, 2),
                         bar=bar, ahead=ahead, judged=flags[0], next=flags[12],
                         word=[h[3], h[9]], alpha=[h[5], h[11]],
                         st=[side[0x2C], side[0x32 + 0x2C]], pw=[side[0x2D], side[0x32 + 0x2D]]))
        time.sleep(.03)
    json.dump(rows, open(os.path.join(HERE, 'out', f'parry_{TAG}.json'), 'w'))
    # judges: judged 0 -> 1
    bad, early, judges = [], [], 0
    for i in range(1, len(rows)):
        p, r = rows[i - 1], rows[i]
        if not (p['judged'] == 0 and r['judged'] == 1):
            continue
        judges += 1
        barrows = [x for x in rows[:i] if x['bar'] == p['bar'] and x['judged'] == 0]
        for s in (0, 1):
            shown = any(x['word'][s] == 8 and x['alpha'][s] == 128 for x in barrows)
            incoming = any((x['st'][s ^ 1] and x['pw'][s ^ 1] & 1) or (x['st'][s] and not x['pw'][s] & 1) for x in barrows)
            if shown and r['left'] < 4:
                bad.append(dict(side=s, bar=p['bar'], judge_left=r['left'], next=r['next'], clock=r['clock']))
            if incoming and not shown and r['left'] >= 4 and r['turn'] == 3:
                early.append(dict(side=s, bar=p['bar'], judge_left=r['left'], next=r['next'], clock=r['clock']))
    rep = dict(stage=STAGE, samples=len(rows), judges=judges, parry_shown_but_cancelled=bad, hidden_but_valid=early[:20])
    json.dump(rep, open(os.path.join(HERE, 'out', f'parry_{TAG}_report.json'), 'w'), indent=1)
    log(json.dumps(rep)[:3000])


main()
