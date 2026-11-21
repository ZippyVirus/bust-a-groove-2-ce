"""EARLY / LATE miss text, live, in an ordinary ONE PLAYER campaign match (also the campaign smoke test).

Task-owned DuckStation (MCP port 2431, private card copy), image BAG2_build/tests/gaso-jar-timing, cold boot,
ONE PLAYER, Gas-O (select object 21), first campaign match. P1 is the human pad: in each bar the driver presses
Cross alone (a wrong command, so every judged bar is a miss) at a chosen time against the bar's 4th beat
(g_BeatTimes[g_BarBeat + 3], XA clock 8008A354): 'early' 25 ticks before it, 'late' 80 ticks before it (about
beat 1.5: nearer the previous bar's 4th beat, more than half a bar early), 'near' 2 ticks before (inside the Good
window: MISS), 'after' 12 ticks after it (after the judge: the next bar reads it before its own start, input_time < 0,
so natively nothing is judged). After each judge it reads the side's timing_offset (SideAnim +0xC), the miss
flag (MatchSide +0x29) and g_BarFrames, works out the expected word (gaso_jar_timing HANDOFF rule) and takes a
screenshot 0.15 s later. No RAM writes.

    python miss_rt.py [bars] [kinds, e.g. late or early,late,near]
"""
import json, os, sys, time
from pathlib import Path
MINE = Path(__file__).resolve().parent
ROOT = MINE.parents[1]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('JAR_MCP_URL', 'http://127.0.0.1:2431/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests/gaso-jar-timing'))
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
from css import *            # noqa: F401,F403
import drv

BARS = int(sys.argv[1]) if len(sys.argv) > 1 else 12
XA, BAR_BEAT, BEAT_TIMES, BAR_FRAMES = 0x8008A354, 0x8005FB74, 0x8005F7E0, 0x8005FC04
OFFSET, MISS, GOOD, JUDGED = 0x8005E2F4, 0x8005FC41, 0x8005FBF1, 0x8005FC01
PLAN = {'early': -25, 'late': -80, 'near': -2, 'after': 12}
shots = MINE / 'runtime' / 'shots'
shots.mkdir(parents=True, exist_ok=True)


def s16(a):
    return read(a, 2, signed=True)


boot(speed=2); one_player(); time.sleep(1)
choose(21)
packed = raw(PACKED, 2).hex()
tap('Cross', 1.0); tap('Cross', 1.5)
end = time.monotonic() + 150; seen = []
while time.monotonic() < end:
    st = read(STATE); seen.append(st)
    if st == 15 and read(0x8005F7C0, 2) > 4:
        break
    if st in (13, 26, 27, 28):
        tap('Cross', 1.0)
    time.sleep(.5)
call('set_speed', speed=1)
b0 = read(0x8005F7C0, 2); time.sleep(3); b1 = read(0x8005F7C0, 2)
campaign = dict(states=sorted(set(seen)), state=read(STATE), beats=[b0, b1], packed_at_select=packed,
                shot=shot('campaign_gaso', shots).name, ok=read(STATE) == 15 and b1 > b0)
print('campaign', campaign, flush=True)

results = []
kinds = sys.argv[2].split(',') if len(sys.argv) > 2 else list(PLAN)
for n in range(BARS):
    kind = kinds[n % len(kinds)]
    bar = s16(BAR_BEAT)
    target = s16(BEAT_TIMES + 2 * (bar + 3)) + PLAN[kind]
    t0 = time.monotonic()
    while read(XA) < target - 1 and time.monotonic() - t0 < 6:
        time.sleep(.005)
    call('press_button', button='Cross', slot=0, duration_frames=2)
    pressed_at = read(XA)
    # wait for the judge that reads this press: the next bar's for 'late'
    judge_bar = bar + (4 if kind == 'after' else 0)
    t0 = time.monotonic()
    while time.monotonic() - t0 < 8:
        if s16(BAR_BEAT) > judge_bar or (s16(BAR_BEAT) == judge_bar and read(JUDGED, 1)):
            break
        time.sleep(.01)
    off, good, barf, miss = s16(OFFSET), read(GOOD, 1, signed=True), s16(BAR_FRAMES), read(MISS, 1)
    want = 'LATE' if off < -(barf >> 1) or off > good else 'EARLY' if off < -good else 'MISS'
    time.sleep(.15)
    p = shot(f'miss_{n:02d}_{kind}_{want}', shots)
    r = dict(n=n, kind=kind, bar=bar, pressed_clock=pressed_at, target=target, offset=off, good=good,
             bar_frames=barf, miss=miss, expected_word=want if miss else None, shot=p.name)
    results.append(r)
    print(r, flush=True)
    if read(STATE) != 15:
        break
    # next bar
    t0 = time.monotonic()
    while s16(BAR_BEAT) <= judge_bar and time.monotonic() - t0 < 8:
        time.sleep(.02)

out = dict(image=str(drv.CUE), endpoint=drv.URL, campaign=campaign, bars=results)
(MINE / 'runtime' / ('miss_results.json' if len(sys.argv) < 3 else f"miss_results_{sys.argv[2].replace(',', '_')}.json")).write_text(json.dumps(out, indent=1) + '\n')
words = sorted({r['expected_word'] for r in results if r['expected_word']})
print('campaign ok', campaign['ok'], 'words seen', words)
call('set_speed', speed=1)
