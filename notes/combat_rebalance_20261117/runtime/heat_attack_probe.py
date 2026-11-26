"""Heat's BAG2 Jammer (the fire spiral) on screen: per-frame log of his attack slots (NEW CE 2026-11-20, user: "fix
Heat's 2nd groove attack not rendering").

Heat (id 0, costume COSTUME) as P1 against Kitty-N (7), both CPU at level 80, on the task-owned DuckStation
(COMBAT_MCP_URL, port 2433), cold boot, two pads, VERSUS with the DEBUG CPU LEVEL overrides (drv.debug_stage).
Rules: argv[1] 'revised' or 'classic' (the RAM byte 800527FF written before the match). When P1's attack goes out
(MatchSide[0].attack_state 0 -> 1) the emulator is paused and stepped frame by frame for FRAMES frames, logging
Heat's three attack slots (P1 overlay 801D1380 + i*0x14: active, stage, result, elapsed, duration, wait; see
decomp/heat/readable/heat_attack_result.c), both sides' attack state / power / hit flag, the bar counters and
CE_Combat flight, with a screenshot every SHOT_EVERY frames. Repeats for up to ATTACKS launches.
Writes runtime/heat_attack_<rules>_c<costume>.json and shots/heat_<rules>_c<costume>_<n>_<frame>.png.

    python notes/combat_rebalance_20261117/runtime/heat_attack_probe.py revised [costume]
"""
import json, os, struct, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('COMBAT_MCP_URL', 'http://127.0.0.1:2433/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests/combat-rebalance'))
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv  # noqa: E402

RULES_ARG = sys.argv[1] if len(sys.argv) > 1 else 'revised'
COSTUME = int(sys.argv[2]) if len(sys.argv) > 2 else 0
RULES = 0x800527FF
MS = 0x8005FC18
SLOTS = 0x801D1380                  # P1 overlay (base 801CC510): g_HeatAttack[3], 0x14 each
COMBAT = json.loads((ROOT / 'decomp/timing_display/imported.json').read_text())['symbols']['CE_Combat']
FRAMES, SHOT_EVERY, ATTACKS = 110, 6, 3
SHOTS = HERE / 'shots'
SHOTS.mkdir(exist_ok=True)
TAG = f'heat_{RULES_ARG}_c{COSTUME}'


def sides():
    out = []
    for s in (0, 1):
        b = drv.raw(MS + s * 0x32, 0x32)
        out.append(dict(state=b[0x2C], power=struct.unpack_from('<h', b, 0x26)[0], hit=b[0x2D],
                        timer=struct.unpack_from('<h', b, 0x24)[0], sitout=struct.unpack_from('<h', b, 0x20)[0],
                        cmd=struct.unpack_from('<h', b, 2)[0]))
    return out


def slots():
    b = drv.rt(SLOTS, 0x3C)
    return [dict(zip(('active', 'stage', 'result', 'elapsed', 'duration', 'wait'),
                     struct.unpack_from('<6h', b, 0x14 * i))) for i in range(3)]


def main():
    drv.boot(speed=2)
    if os.environ.get('OPTIONS_RAM_FIX'):     # 2026-11-20: image BBD3AC33 / its successor chain the DEBUG page to
        # Controller Remap's pre-candidate entries (fixed in edits.json); the three call words, on the relinked bytes
        for a, w in ((0x800A7810, 0x0C0288D8), (0x800A798C, 0x08028B1B), (0x800A79A8, 0x0C028B1B)):
            drv.call('write_memory', address=hex(a), data=w.to_bytes(4, 'little').hex())
    drv.call('write_memory', address=hex(RULES), data='01' if RULES_ARG == 'classic' else '00')
    drv.debug_stage(0, obj=0, p1_cpu=80, p2_cpu=80)
    drv.call('set_speed', speed=1)
    out = dict(rules=RULES_ARG, costume=COSTUME, image=str(drv.CUE), characters=None, attacks=[])
    end = time.monotonic() + 260
    while time.monotonic() < end and drv.read(0x8005E7BC, 4, True) != 3:     # match flow phase 3: dancing
        time.sleep(.3)
    out['characters'] = [drv.rt(drv.read(0x80060E30 + 8 * k) + 4, 2).hex() for k in (0, 1)]
    if os.environ.get('HEAT_SCALE_RAM_FIX'):  # 2026-11-20: stage11_view fix (edits.json) before the next build:
        for a in (0x801CCF00, 0x801CDE2C, 0x801CDE4C, 0x801CDE6C, 0x801CDF98, 0x801CE648):   # P1 Heat, +6 -> +4
            w = int.from_bytes(drv.rt(a, 4), 'little')
            if w >> 26 == 0x21 and w & 0xFFFF == 6:
                drv.call('write_memory', address=hex(a), data=((w & ~0xFFFF) | 4).to_bytes(4, 'little').hex())
    prev = 0
    while time.monotonic() < end and len(out['attacks']) < ATTACKS:
        st = drv.raw(MS + 0x2C, 1)[0]
        if st == 1 and prev != 1:
            drv.call('pause')
            log = []
            for f in range(FRAMES):
                rec = dict(f=f, sides=sides(), slots=slots(), flight=[drv.rt(COMBAT + 16 * s + 7, 1)[0] for s in (0, 1)],
                           judge_tick=drv.read(0x8005FBC8, 1), bar_beat=drv.read(0x8005FBF5, 1))
                log.append(rec)
                if f % SHOT_EVERY == 0:
                    drv.shot(f'{TAG}_{len(out["attacks"])}_{f:03d}', SHOTS)
                drv.call('frame_step')
            drv.call('continue')
            out['attacks'].append(log)
            a = log
            print('attack', len(out['attacks']), 'slot0 stages', [r['slots'][0]['stage'] for r in a][::5],
                  'active', [r['slots'][0]['active'] for r in a][::5], 'result', [r['slots'][0]['result'] for r in a][::10],
                  'hit2', [r['sides'][1]['hit'] for r in a][::10], flush=True)
        prev = st
        time.sleep(.05)
    (HERE / f'{TAG}.json').write_text(json.dumps(out, indent=1) + '\n')
    print('done', len(out['attacks']), 'attacks', flush=True)


if __name__ == '__main__':
    main()
