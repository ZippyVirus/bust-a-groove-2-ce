"""Forbidden-input traps at runtime (NEW CE 2026-11-22, P4 group A; decomp/combat_fx/combat_fx_module.c).

Cold boot, VERSUS, the trap character on one side:
  cpu   P1 = the trap character (CPU 80), P2 = VERSUS's pick at CPU `--victim-cpu` (default 40): the CPU slip path.
  human P1 = a human side (Heat) that presses nothing, P2 = the trap character at CPU 100, set up by the match
        harness (harness.Game.prepare: both pads pick, then the DEBUG CPU LEVEL override makes P2 the CPU). While P2's
        trap is armed and not sprung, the probe presses every step button at once (pad 1) on one command (the marked one springs it), and
        leaves the next trapped command alone: the read path, the penalty once per command, the countdown.
Logs every change of either side's CombatSide status (status, level, count, purify flags, window key, kd), the
scores and meters, and takes screenshots of an armed and a sprung marker.

    python notes/combat_rebalance_20261117/runtime/trap_probe.py cpu OBJ [--seconds 120] [--victim-cpu 40]
    python notes/combat_rebalance_20261117/runtime/trap_probe.py human OBJ [--seconds 150]
Writes runtime/trap_probe_<mode>_<obj>.json and trap_<mode>_<obj>_*.png.
"""
import json, os, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
ENV = json.loads((HERE.parent / 'harness/environment.json').read_text())
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('COMBAT_MCP_URL', ENV['endpoint'])
os.environ['BAG2CE_CANDIDATE'] = str(Path(ENV['disc']).parent)
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv  # noqa: E402

SYM = json.loads((ROOT / 'decomp/timing_display/imported.json').read_text())['symbols']
COMBAT = SYM['CE_Combat']                   # CE pool data: runtime address, no relink translation
STEP_BUTTONS = ['Up', 'Right', 'Down', 'Left', 'Circle', 'Cross', 'Triangle', 'Square']


def side_state(raw, s):
    b = 16 * s
    return dict(status=raw[b + 10], level=raw[b + 11], count=raw[b + 12], purify=raw[b + 13], fx=raw[b + 8],
                kd=raw[b + 9], key=raw[b + 4] | raw[b + 5] << 8, meter=raw[b] | raw[b + 1] << 8)


def scores():
    return [drv.read(0x8005FBE8 + 4 * s, 4, True) for s in (0, 1)]


def vs_match(p1_obj, p2_obj, p1_cpu, p2_cpu):
    """drv.debug_stage with P2's dancer chosen too (stage: the ring's slot 0 when the select asks)."""
    drv.options()
    for _ in range(4):
        drv.tap('Down', .15)
    drv.tap('Cross', .8)
    if p1_cpu is not None:
        drv.cpu_level(0, p1_cpu)
    if p2_cpu is not None:
        drv.cpu_level(1, p2_cpu)
    for _ in range(8):
        if drv.state() == 7:
            break
        drv.tap('Triangle', 1)
    drv.tap('Down'); drv.tap('Cross', 1.2)
    drv.wait(0x8005E7B4, 13); time.sleep(1.5)
    if p1_obj is not None:
        drv.choose(p1_obj)
    drv.tap('Cross', .6, 0); drv.tap('Cross', .8, 0)
    if p2_obj is not None and drv.state() == 13:   # one-pad VERSUS: controller 1 steers P2 once P1 has decided
        tap = drv.tap
        drv.tap = lambda b, wait=.5, slot=0: tap(b, wait, 0)
        try:
            drv.choose(p2_obj, 1)
            drv.tap('Cross', .6); drv.tap('Cross', .8)
        finally:
            drv.tap = tap
    else:
        drv.tap('Cross', .6, 1); drv.tap('Cross', .8, 1)
    for _ in range(40):
        if drv.state() != 13:
            return
        if drv.read(0x80096CBC) == 3:
            time.sleep(1)
            drv.tap('Cross', .3)
            return
        time.sleep(.3)


def wait_dancing(seconds=150):
    end = time.monotonic() + seconds
    while time.monotonic() < end and drv.read(0x8005E7BC) != 3:
        time.sleep(.3)
    time.sleep(2)


def harness_match(p1, p2, cpu):
    """The match harness's own VERSUS setup (both cursors with both pads, then the CPU overrides), left running."""
    sys.path.insert(0, str(HERE.parent / 'harness'))
    import harness
    with harness.Game() as g:
        g.prepare(p1, p2, 0, 0, cpu)          # boots, sets the overrides, starts the match paused
        g.call('continue')                      # prepare() leaves the emulator paused


def run(mode, obj, seconds, victim_cpu, status=6):
    if mode == 'cpu':
        drv.boot(speed=2)
        vs_match(obj, None, 80, victim_cpu)
        victim = 1
    else:                                       # P1 a human that presses nothing, P2 the trap character at CPU 100
        harness_match(0, obj, [None, 100])
        victim = 0
    drv.call('set_speed', speed=1)
    wait_dancing()
    chars = [drv.rt(drv.read(0x80060E30 + 8 * s) + 4, 1)[0] for s in (0, 1)]
    rec = dict(mode=mode, obj=obj, characters=chars, victim=victim, disc=ENV['disc'], log=[], shots=[], pressed=[])
    print('characters', chars)
    end, last, shots, pressed_keys, left_alone = time.monotonic() + seconds, None, set(), set(), set()
    while time.monotonic() < end:
        raw = drv.rt(COMBAT, 32)
        sides = [side_state(raw, s) for s in (0, 1)]
        v = sides[victim]
        now = [(d['status'], d['level'], d['count'], d['purify'], d['key'], d['kd']) for d in sides]
        if now != last:
            entry = dict(t=round(seconds - (end - time.monotonic()), 1), score=scores(), sides=sides)
            rec['log'].append(entry)
            print(json.dumps(entry))
            last = now
        if status == 7 and v['status'] == 7 and v['purify'] & 1:     # a transformed command on the row
            cid = drv.read(0x8005FC18 + 0x32 * victim + 2, 2)
            if cid not in rec.setdefault('transformed', {}).values():
                rec['transformed'][str(len(rec['transformed']))] = cid
                print('transformed', v, 'command', cid, 'replaced', v['key'])
                if len(shots) < 3:
                    shots.add(len(shots))
                    rec['shots'].append(str(drv.shot(f'xform_{obj}_{len(shots)}', HERE).name))
        if status == 6 and v['status'] == 6 and v['purify'] & 2:
            tag = 'sprung' if v['purify'] & 1 else 'armed'
            if tag not in shots:
                shots.add(tag)
                rec['shots'].append(str(drv.shot(f'trap_{mode}_{obj}_{tag}', HERE).name))
            if mode == 'human' and not v['purify'] & 1 and v['key'] not in pressed_keys | left_alone:
                if not pressed_keys:                  # the first armed command: press everything once
                    before = scores()[victim]
                    while (drv.read(0x8008A354) & 0xFFFF) < v['key'] + 8:   # past the window's opening (+5 ticks)
                        time.sleep(.03)
                    for b in STEP_BUTTONS:
                        drv.call('press_button', button=b, slot=victim, duration_frames=3)
                    time.sleep(.2)
                    for b in STEP_BUTTONS:
                        drv.call('release_button', button=b, slot=victim)
                    time.sleep(.3)
                    raw = drv.rt(COMBAT, 32)
                    after = side_state(raw, victim)
                    rec['pressed'].append(dict(key=v['key'], score_before=before, score_after=scores()[victim],
                                               purify_after=after['purify'], meter_before=v['meter'],
                                               meter_after=after['meter']))
                    print('pressed', rec['pressed'][-1])
                    pressed_keys.add(v['key'])
                else:
                    left_alone.add(v['key'])
        time.sleep(.1)
    out = HERE / f'{"trap" if status == 6 else "xform"}_probe_{mode}_{obj}.json'
    out.write_text(json.dumps(rec, indent=1))
    print('wrote', out.name)
    return rec


if __name__ == '__main__':
    a = sys.argv[1:]
    seconds = int(a[a.index('--seconds') + 1]) if '--seconds' in a else (120 if a[0] == 'cpu' else 150)
    vc = int(a[a.index('--victim-cpu') + 1]) if '--victim-cpu' in a else 40
    run(a[0], int(a[1]), seconds, vc, int(a[a.index('--status') + 1]) if '--status' in a else 6)
