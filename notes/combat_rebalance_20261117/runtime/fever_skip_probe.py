"""A P2 CPU's Fever Time skipped with P1's Start (NEW CE 2026-11-25; user: "allow for start to skip player 2 cpus fever
time"). Harness disc (environment.json), cold boot, VERSUS Heat (P1, a player who presses nothing) v Kitty-N (P2, CPU
100): P2 wins; once the match step is Fever (6 with sub-step > 1, or 7), P1 presses Start; PASS when the match leaves
its play phase within 5 s. Writes fever_skip.json.
    python fever_skip_probe.py [--force]    (--force: P1 0 / P2 30000 written until the result, FORCED)"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
drv = T.drv
FLOW_STEP, FLOW_SUB, FLOW_PHASE, STATE = 0x8005E7BC, 0x8005E7C0, 0x8005E7B8, 0x8005E7B4


def say(*a):
    print(time.strftime('%H:%M:%S'), *a, flush=True)


FORCE = '--force' in sys.argv
out = {'forced': 'scores P1 0 / P2 30000 until the result' if FORCE else None}
say('VS Heat (idle player) v Kitty-N (CPU 100)')
T.harness_match(0, 7, [None, 100]); T.wait_dancing()
say('dancing; waiting for the song end and P2\'s Fever')
end, seen = time.monotonic() + 300, None
while time.monotonic() < end:
    step, sub = drv.read(FLOW_STEP, 4), drv.read(FLOW_SUB, 4)
    if FORCE and step < 6:                       # FORCED (2026-11-26): P2 far ahead, above the Fever threshold
        drv.write(0x8005FBE8, (0).to_bytes(4, 'little'))
        drv.write(0x8005FBEC, (30000).to_bytes(4, 'little'))
    if (step == 6 and sub > 1) or step == 7:
        seen = (step, sub)
        break
    time.sleep(0.25)
out['fever'] = seen
out['winner'] = drv.read(0x8005FB89, 1)
say('fever step', seen, 'winner', out['winner'], 'phase', drv.read(FLOW_PHASE, 4))
if seen:
    time.sleep(1.0)
    say('P1 presses Start')
    drv.tap('Start', slot=0)
    t0, left = time.monotonic(), None
    while time.monotonic() - t0 < 5:
        if drv.read(FLOW_PHASE, 4) != 1 or drv.read(STATE, 4) != 19:
            left = round(time.monotonic() - t0, 2)
            break
        time.sleep(0.1)
    out.update(skipped_after_s=left, phase=drv.read(FLOW_PHASE, 4), state=drv.read(STATE, 4))
    out['verdict'] = 'PASS' if left is not None else 'FAIL: Start did not skip'
else:
    out['verdict'] = 'NO FEVER reached (P2 may not have won with Fever)'
(HERE / 'fever_skip.json').write_text(json.dumps(out, indent=1))
say('result', out)
