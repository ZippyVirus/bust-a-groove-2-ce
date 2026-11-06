"""Play genuine P1 commands (Strike (BAG1) port copy: task DuckStation 2353, image BAG2_build/tests/strike1) through a match and log both dancers' anchors.

Port of notes/hamm_movement_20261024/movement_inputs.py to the relinked native-id build:
globals at their linked addresses (relayout.linked), command rows read for the actual
character id from the relocated command tables (native_tables). No RAM writes; native
breakpoints only synchronise controller presses (beat judge 8009A38C, Game Flow code).

    python notes/pinky_port/runtime/moves/pinky_moves.py NAME [--attacks] [--target SCORE]

Run with a 1P match already started (e.g. after select_load.py ... 20).
"""
import argparse, json, struct, sys, time
from pathlib import Path
ROOT = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT/'tools'))
from duckstation_http import NativeMCP
import relayout as R, native_tables as nt

OUT = Path(__file__).resolve().parent
BUTTONS = {16: 'Triangle', 32: 'Circle', 64: 'Cross', 128: 'Square', 4096: 'Up', 8192: 'Right',
           16384: 'Down', 32768: 'Left', 8: 'R1', 4: 'L1', 2: 'R2', 1: 'L2'}
JUDGE = 0x8009A38C


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('name'); ap.add_argument('--attacks', action='store_true')
    ap.add_argument('--target', type=int, default=10**9)
    ap.add_argument('--pace', type=int, help='skip commands while ahead by more than this (to reach Fever)')
    ap.add_argument('--cpu', type=int, help='left side (P1) plays as CPU at this level (test rule: 80); no presses')
    ap.add_argument('--observe', action='store_true',
                    help='only read memory (levels come from Options > DEBUG > CPU LEVEL); no writes, no presses')
    ap.add_argument('--cpu2', type=int, help='right side (P2) CPU level (default: the game\'s own level)')
    ap.add_argument('--fever-score', type=int, help='set P1 score near the end (RAM write) to reach Fever Time')
    a = ap.parse_args()
    exe = (ROOT/'BAG2_build/tests/strike1/files/SLUS_011.59').read_bytes()
    L = lambda x: R.linked(x, exe)
    nt.layout(); tabs = {t.name: t for t in nt.TABLES}
    rows = []
    session = [NativeMCP('http://127.0.0.1:2353/mcp', timeout=60).__enter__()]
    if True:
        def call(n, **k):
            for attempt in range(3):              # the server drops long sessions: reconnect
                try:
                    r = session[0].call(n, k); break
                except RuntimeError as e:
                    if 'MCP-Session-Id' not in str(e) or attempt == 2: raise
                    session[0] = NativeMCP('http://127.0.0.1:2353/mcp', timeout=60).__enter__()
            if r.get('isError'): raise RuntimeError(r)
            return json.loads(r['content'][0]['text'])
        def raw(x, n): return bytes.fromhex(call('read_memory', address=hex(x), size=n)['data'])
        def val(x, n=4): return int.from_bytes(raw(x, n), 'little')
        def frames(n):
            for _ in range(n): call('frame_step')
        def press(mask, n=2):
            bs = [b for k, b in BUTTONS.items() if mask & k]
            for b in bs: call('press_button', button=b, slot=0)
            frames(n)
            for b in bs: call('release_button', button=b, slot=0)
            frames(2)
        def command(actor):
            cid = val(L(0x8005FC1A), 2); config = val(L(0x8005E6A6), 1)
            ident = raw(actor + 4, 2); cid_table = 'CommandTableShort' if cid < 50 else 'CommandTableLong'
            base = tabs[cid_table].new + ident[0] * 32 + config * 8 + ident[1] * 4
            p = val(val(base) + (cid if cid < 50 else cid - 50) * 4); masks = []
            for i in range(16):
                m = val(p + i * 2, 2)
                if not m: return cid, masks[::-1]
                masks.append(m)
            raise RuntimeError('unterminated command')
        # CPU mode never pauses the game: it only reads memory while the match runs at normal
        # speed. Input mode keeps the judge breakpoint, which times the presses exactly.
        poll = a.cpu is not None or a.observe
        call('breakpoint', action='clear')
        call('set_speed', speed=1 if poll else 2)
        for b in BUTTONS.values(): call('release_button', button=b, slot=0)
        if not poll:
            call('breakpoint', action='add', type='execute', address=hex(JUDGE))
        else:                                       # wait for the match itself (state 15, dancing)
            start = time.monotonic()
            while not (val(L(0x8005E7B4)) == 15 and val(L(0x8005E7B8)) == 1 and 0 < val(L(0x8005F7C0), 2) < 0x8000):
                if time.monotonic() - start > 120: raise RuntimeError('match did not start')
                time.sleep(.25)
        if call('get_status')['state'] == 'paused': call('continue')
        deadline = time.monotonic() + 30; last = -1; attack_bar = -1; cpu_set = False; row_fever_set = False
        while time.monotonic() < deadline:
            if poll:
                beat = val(L(0x8005F7C0), 2)
                if beat == last or beat >= 0x8000:
                    time.sleep(.03); continue
            else:
                if call('get_status')['state'] != 'paused': time.sleep(.02); continue
                regs = call('read_registers')
                if int(regs['pc'], 16) != JUDGE: call('continue'); continue
                beat = int(regs['v0'], 16) & 65535; call('step_into'); frames(1)
            # Test rule: P1 plays as CPU at level a.cpu. Match_UpdateFrame (8009A058) treats a side as
            # CPU when g_GameType (8005E6A4) is 0 (demo) or, in 1P, when it is not g_ActiveSide; so
            # the dance runs in demo control and 1P mode is restored before the last beat, which
            # keeps the native result, progression and Fever decision of a 1P match.
            game_type = L(0x8005E6A4)
            if a.cpu is not None and not cpu_set:
                saved_type = val(game_type, 2)
                call('write_memory', address=hex(game_type), data='0000')
                # per-side CPU level: g_MatchSide[side].cpu_level (+0x30), a CE field the match
                # reset fills from g_CpuLevel; the CPU code reads it instead of the global
                call('write_memory', address=hex(L(0x8005FC48)), data=f'{a.cpu:02x}')
                if a.cpu2 is not None:
                    call('write_memory', address=hex(L(0x8005FC7A)), data=f'{a.cpu2:02x}')
                cpu_set = True
            if a.fever_score and beat >= val(L(0x8005FCA2), 2) - 3 and not row_fever_set:
                # RAM write, stated in the evidence: Fever Time needs the 1P winner at or above
                # scoring beats * 24000 / 256 (match_end_vs_practice.c), beyond a level-40 CPU
                call('write_memory', address=hex(L(0x8005FBE8)), data=a.fever_score.to_bytes(4, 'little').hex())
                row_fever_set = True
            if a.cpu is not None and cpu_set and beat >= val(L(0x8005FCA2), 2) - 2:
                call('write_memory', address=hex(game_type), data=saved_type.to_bytes(2, 'little').hex())
            scores = struct.unpack('<2I', raw(L(0x8005FBE8), 8))
            actors = [val(L(0x80060E30) + side * 8) for side in (0, 1)]
            cid, masks = command(actors[0])
            row = dict(beat=beat, clock=val(L(0x8008A354)), scores=scores, cid=cid, masks=masks,
                       fever=val(L(0x8005FBB0), 1), actors=[])
            for actor in actors:
                row['actors'].append(dict(identity=raw(actor + 4, 3).hex(),
                    anchor=struct.unpack('<3i', raw(actor + 0x14B8, 12)),
                    spawn=struct.unpack('<3i', raw(actor + 0x1524, 12)),
                    position=struct.unpack('<3i', raw(actor + 0x810, 12)),
                    clip=val(actor + 0x154C), frame=val(actor + 0x1554)))
            rows.append(row)
            if any(x['clip'] == 74 for x in row['actors']):        # attack clip: capture the effect
                call('take_screenshot', path=str(OUT/f'{a.name}_attack_{beat:03d}.png'))
            if beat % 16 == 3:
                print(beat, scores, cid, [(x['clip'], x['anchor'][0] - x['spawn'][0], x['anchor'][2] - x['spawn'][2])
                                          for x in row['actors']], flush=True)
            if scores[0] >= a.target or beat >= val(L(0x8005FCA2), 2): break
            if a.cpu is not None or a.observe:
                masks = []
            if a.pace is not None and scores[0] > scores[1] + a.pace:
                masks = []                   # let the CPU catch up: Fever needs close, high scores
            if beat % 4 == 1:
                for m in masks[:-1]: press(m)
            if beat % 4 == 0 and masks:
                if a.attacks and val(L(0x8005FB4A), 1) == 3 and val(L(0x8005FC33), 1) and attack_bar != beat // 64:
                    press(8, 7); attack_bar = beat // 64; row['attack'] = True
                else:
                    press(masks[-1], 7)
            if beat == last: raise RuntimeError('beat did not advance')
            last = beat; deadline = time.monotonic() + 15
            if not poll: call('continue')
        call('breakpoint', action='clear'); call('continue')
        # after the last beat: Fever, result, winner and the next game state
        tail = []
        for i in range(60):
            tail.append(dict(t=i, state=val(L(0x8005E7B4)), phase=val(L(0x8005E7B8)), fever=val(L(0x8005FBB0), 1),
                             winner=val(L(0x8005FB89), 1), scores=struct.unpack('<2I', raw(L(0x8005FBE8), 8)),
                             clips=[val(val(L(0x80060E30) + 8 * s) + 0x154C) for s in (0, 1)]))
            if i % 6 == 0: call('take_screenshot', path=str(OUT/f'{a.name}_end_{i:02d}.png'))
            time.sleep(1)
    (OUT/(a.name + '_end.json')).write_text(json.dumps(tail, indent=1) + '\n')
    (OUT/(a.name + '_inputs.json')).write_text(json.dumps(rows, indent=1) + '\n')
    print('stopped at', rows[-1]['beat'], rows[-1]['scores'], flush=True)


if __name__ == '__main__':
    main()
