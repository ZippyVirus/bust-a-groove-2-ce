"""Groove bar/lottery bonus on ported stages, and Hiro's JP cigarette smoke and select icon. Cold boots, real pad input.

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2347/mcp
    set BAG2CE_CANDIDATE=...\\BAG2_build\\tests\\port-fixes-20261109
    python bonus_rt.py comet heat1 strike1 kelly1 hamm pinky gaso frida hiro_p2

The lamp finale is set up the way the balance research did it (harness.py --diagnostic finale): the HUD's own lamp
state is written once, then the native HUD publishes the match and the stage must request the bonus. Nothing
writes the sentinel, the scores, the counters or the request. That tests the stage link, not how often players match.
Matches are left unfinished, so the card is not written. Results: <case>_results.json and shots/.
"""
import json
import struct
import sys
import time
from pathlib import Path

THIS = Path(__file__).resolve().parent
ROOTX = THIS.parents[2]
sys.path.insert(0, str(ROOTX / 'notes/css_variants_20261101/runtime'))
sys.path.insert(0, str(ROOTX / 'tools'))
from css import *  # noqa: E402,F401,F403
import drv  # noqa: E402
import hiro_jp  # noqa: E402
import stage_bonus_bridge as bonus  # noqa: E402
from build_frida_model import kids  # noqa: E402

HERE, ROOT = THIS, ROOTX
SHOTS = HERE / 'shots' / 'bonus'
SHOTS.mkdir(parents=True, exist_ok=True)
IMAGE = drv.CUE.parent
FILES = IMAGE / 'files'
STAGE_RING_SLOT, FLOW_STEP, BEAT, STAGE_ID = 0x80096F56, 0x8005E7BC, 0x8005F7C0, 0x8005FB56
SENTINEL, OWNERS, LATCH, COUNTERS, SCORES = 0x8005FBC5, 0x8005FBF4, 0x8005FB52, 0x8005FBDC, 0x8005FBE8
LAMP = 0x8009EE80
HIRO, KITTY = 8, 7
FRIDA = next(f['object'] for f in json.loads((ROOT / 'tools/select_variants.json').read_text())['families'] if f['name'] == 'Frida')
# name: p1, p2, ring slot, archive row of a ported stage (None for native). Added stages run as host stage 0, so
# the stage id in RAM says nothing: the loaded BAG1 body is compared with that stage's row on disc instead.
CASES = {
    'comet':   (HIRO, KITTY, 2, None),
    'heat1':   (HIRO, KITTY, 1, 230),
    'strike1': (HIRO, KITTY, 5, 152),
    'kelly1':  (HIRO, KITTY, 11, 591),
    'frida':   (HIRO, KITTY, 15, 41),
    'hamm':    (HIRO, KITTY, 16, 49),
    'pinky':   (HIRO, KITTY, 17, 150),
    'gaso':    (HIRO, KITTY, 18, 210),
    'hiro_p2': (KITTY, HIRO, 2, None),
    'hiro_c2': (HIRO, KITTY, 2, None),         # second costume: packed byte poked, because Circle no longer selects it
    'hiro_c2_p2': (KITTY, HIRO, 2, None),
}
HIRO_COSTUME2 = 0x28


def finale_state():
    """The lamp block with all three columns matched, as harness.py --diagnostic finale wrote it."""
    state = bytearray(0xEE)
    for column in range(3):
        state[column * 0x4C + 0x48] = state[column * 0x4C + 0x49] = 1
        state[column * 0x4C + 0x2E] = 6
    state[0xE6] = 1
    state[0xE8] = state[0xE9] = state[0xEA] = 1
    state[0xEC] = 5
    return bytes(state)


class Case:
    def __init__(self, name):
        self.name, self.result = name, dict(case=name, image=str(IMAGE), checks=[], timeline=[])

    def check(self, label, ok, **info):
        self.result['checks'].append(dict(name=label, ok=bool(ok), **info))
        print(('PASS ' if ok else 'FAIL ') + label, info or '', flush=True)

    def save(self, label):
        shot(f'{self.name}_{label}', SHOTS)

    def finish(self):
        (HERE / f'{self.name}_results.json').write_text(json.dumps(self.result, indent=1) + '\n')
        return [c['name'] for c in self.result['checks'] if not c['ok']]


def wait_dance(seconds=100):
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        if read(STATE) == 19 and read(FLOW_STEP) == 3 and 8 < read(BEAT, 2) < 0x8000:
            return True
        time.sleep(.2)
    return False


def smoke_state_address(side):
    return (0x801CC510 if side == 0 else 0x801D3B64) + hiro_jp.SMOKE_STATE


def check_select_icon(case):
    """Hiro's select cell in VRAM must be the built one, which differs from the art before the fix."""
    x, y, w, h = hiro_jp.CSS_ATLAS
    info = call('read_vram_region', x=x, y=y, width=w, height=h, format='raw')
    vram = Path(info['output_path']).read_bytes()
    built = (FILES / 'BUST2.BIN').read_bytes()
    at = built.find(struct.pack('<4H', x, y, w, h)) + 8
    y0, y1 = hiro_jp.CSS_CELL[:2]
    stride = w * 2
    cell = lambda data, start: [data[start + r * stride:start + r * stride + stride] for r in range(y0, y1)]
    case.check('select atlas in VRAM equals the built atlas (Hiro rows)', cell(vram, 0) == cell(built, at))


def play(name):
    p1, p2, slot, row = CASES[name]
    case = Case(name)
    boot(speed=2)
    two_player()
    time.sleep(1)
    choose(p1, side=0)
    choose(p2, side=1)
    if HIRO in (p1, p2):
        case.save('select')
        check_select_icon(case)
    tap('Cross', .8, 0)
    tap('Cross', .6, 0)
    tap('Cross', .8, 1)
    tap('Cross', 1.5, 1)
    for _ in range(25):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    time.sleep(.8)
    for _ in range(30):
        if read(STAGE_RING_SLOT, 1) == slot:
            break
        tap('Right', .35)
    case.check(f'stage ring slot {slot}', read(STAGE_RING_SLOT, 1) == slot)
    costume2 = name.startswith('hiro_c2')
    hiro_side = 0 if p1 == HIRO else 1
    if costume2:
        packed = bytearray(raw(PACKED, 2))
        packed[hiro_side] = HIRO_COSTUME2
        write(PACKED, bytes(packed))
    tap('Cross', .3)
    case.check('dance section reached', wait_dance())
    case.result['stage_id'] = read(STAGE_ID, 2)
    if costume2:
        case.check('second costume stayed packed', raw(PACKED, 2)[hiro_side] == HIRO_COSTUME2, packed=raw(PACKED, 2).hex())
        base = 0x801CC510 if hiro_side == 0 else 0x801D3B64
        row = 167 if hiro_side == 0 else 168
        child = 1 if hiro_side == 0 else 0
        dbi = kids(kids((FILES / 'BUST2.BIN').read_bytes())[row])[child]
        case.check('second-costume overlay in RAM has the smoke call', rt(base + hiro_jp.RETURN, 8) == dbi[12 + hiro_jp.RETURN:12 + hiro_jp.RETURN + 8])
    if row is not None and not costume2:
        body = kids(kids((FILES / 'BUST2.BIN').read_bytes())[row])[0][12:]
        window = lambda address, size: body[address - 0x801DB1B8:address - 0x801DB1B8 + size]
        case.check('this stage is the one loaded (BAG1 body equals its row)', rt(bonus.END, 256) == window(bonus.END, 256))
        case.check('bonus callback in RAM equals the disc', rt(bonus.ADDRESS, len(bonus.CODE)) == window(bonus.ADDRESS, len(bonus.CODE)))
    before = dict(sentinel=read(SENTINEL, 1, signed=True), latch=read(LATCH, 1), scores=list(struct.unpack('<2i', raw(SCORES, 8))))
    case.result['before'] = before
    case.check('no bonus before the finale', before['sentinel'] >= 0 and before['latch'] == 0, **before)
    import os as _os
    if _os.environ.get('STALE_EVENT_SHOT'):
        # NEW 2026-11-16: what an earlier native-stage match leaves in the stage-event shot bytes (mode 0 = slot shot,
        # slot 0x1B, 8 beats), as after playing native stages in the same power-on.
        write(0x8005FBA8, bytes([0])); write(0x8005FBA1, bytes([0x1B])); write(0x8005FBAA, (0x800).to_bytes(2, 'little'))
        case.result['stale_event_shot'] = True
    call('write_memory', address=hex(LAMP), data=finale_state().hex())
    start = time.monotonic()
    owners = sentinel_at = latch_at = None
    peak = [0, 0]
    seen_counts = set()
    while time.monotonic() - start < 70:
        s = read(SENTINEL, 1, signed=True)
        o = read(OWNERS, 1)
        c = list(raw(COUNTERS, 2))
        beat = read(BEAT, 2)
        if o and owners is None:
            owners = o
            case.result['timeline'].append(dict(event='owners', owners=o, beat=beat))
        if s < 0 and sentinel_at is None:
            sentinel_at = beat
            case.result['timeline'].append(dict(event='sentinel negative', beat=beat))
            case.save('bonus_start')
        if read(LATCH, 1) and latch_at is None:
            latch_at = beat
            case.result['timeline'].append(dict(event='latch', beat=beat, counters=c))
        cam = dict(beat=beat, eye=[read(0x8005E538 + 4 * i, 4, signed=True) for i in range(3)],
                   target=[read(0x8005E4A8 + 4 * i, 4, signed=True) for i in range(3)],
                   event_shot=read(0x8005E3E8, 1), cue_changed=read(0x8005FB64, 1), sentinel=s)
        case.result.setdefault('camera', []).append(cam)
        if sentinel_at is not None and len(case.result['camera']) % 6 == 0 and len([x for x in case.result['camera'] if x['sentinel'] < 0]) < 60:
            case.save(f'cam_{beat}')
        peak = [max(a, b) for a, b in zip(peak, c)]
        seen_counts.add(tuple(c))
        if latch_at is not None and max(c) == 0 and time.monotonic() - start > 20:
            break
        time.sleep(.12)
    case.check('no stage-event camera shot (8005E3E8 stays 0)', all(x['event_shot'] == 0 for x in case.result.get('camera', [])),
               seen=sorted({x['event_shot'] for x in case.result.get('camera', [])}))
    case.check('native HUD published the match', owners is not None, owners=owners)
    case.check('sentinel went negative', sentinel_at is not None, beat=sentinel_at)
    case.check('bonus latched', latch_at is not None, beat=latch_at)
    case.check('both sides got eight measures', peak == [8, 8] or peak[0] == 8 or peak[1] == 8, peak=peak)
    case.check('counters ran down', len(seen_counts) > 3, distinct=len(seen_counts))
    if HIRO in (p1, p2):
        side = 0 if p1 == HIRO else 1
        at = smoke_state_address(side)
        end = time.monotonic() + 30
        states = {}
        changes = 0
        last = None
        while time.monotonic() < end:
            v = rt(at, 1)[0]
            states[v] = states.get(v, 0) + 1
            if v != last and last is not None:
                changes += 1
            last = v
            if v == 1 and states[v] == 1:
                case.save('smoke_state_1')
            time.sleep(.05)
        case.result['smoke_states'] = {str(k): n for k, n in states.items()}
        case.check('smoke state machine runs', changes > 0 and states.get(1, 0) > 0, states=case.result['smoke_states'], changes=changes)
    a = read(BEAT, 2)
    total = read(0x8005FCA2, 2)
    time.sleep(3)
    b = read(BEAT, 2)
    case.check('match running, or its song finished', b != a or a >= total, beats=[a, b], total=total)
    case.result['after'] = dict(sentinel=read(SENTINEL, 1, signed=True), scores=list(struct.unpack('<2i', raw(SCORES, 8))))
    case.save('end')
    return case


def main():
    failures = {}
    for name in sys.argv[1:]:
        print('=== ', name, flush=True)
        try:
            case = play(name)
        except Exception as error:
            case = Case(name)
            case.check('completed without exception', False, error=repr(error))
        failures[name] = case.finish()
    print('FAILED' if any(failures.values()) else 'ALL PASS', failures, flush=True)
    call('shutdown_system', save_resume_state=False)


if __name__ == '__main__':
    main()
