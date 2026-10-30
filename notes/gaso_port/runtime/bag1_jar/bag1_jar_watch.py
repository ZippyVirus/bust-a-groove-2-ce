"""BAG1: what does Gas-O's trapped victim play? Run during a 2P match, Gas-O on P1 (the P2 pad idle,
so it never dodges).

    b1.py boot; (title) ... to_match.py; then, once the match is on:
    python bag1_jar_watch.py NAME [--frames N] [--tries SECONDS]

Presses Triangle (BAG1's attack command: command lists 80056CA0[mode][7] -> action 110) on each
bar's downbeat, the only moment BAG1 matches commands, until the landed-hit branch for attacker 9
runs (breakpoint 80022578: the victim gets state 0x7B, BAG1 80022564..8002257C; s4 = the victim's
side, its MatchSide +0x12 = 9), then frame-steps (one row per vsync; BAG1 updates every second)
and logs the victim:
  actor (80069390[side*2]): +0x43F0 clip, +0x43F4 previous clip, +0x43F8 frame, +0x43FC next frame,
        +0x43EA blend weight; clip header (+0x3710[clip] -> {+0 ?, +2 frames, +4, +5 hold flag})
  controller 800693A8 + side*0x88: +4 blend, +0xC phase, +0x10 speed, +0x14 frames left
  MatchSide 80068758 + side*0x14: +0 state, +6 flags, +0xA knock-down timer (bars)
Screenshots along the way. No RAM writes. Run heat1 (2026-10-30): heat1/log.json, heat1/f*.png
(the subset kept, half size).
"""
import argparse, json, struct, time
from b1 import *
from b1 import _session

ap = argparse.ArgumentParser()
ap.add_argument('name'); ap.add_argument('--frames', type=int, default=700)
ap.add_argument('--tries', type=int, default=240, help='seconds to try')
a = ap.parse_args()
OUT = HERE/a.name
OUT.mkdir(exist_ok=True)

CHARS = 0x80069390
CTRL = 0x800693A8
SIDE = 0x80068758
HIT_BRANCH = 0x80022578          # attacker == 9: s2 = 0x7B (delay slot of j 800225C0)
GAS_ATTACK = 0x801DAAA4          # his overlay attack event (P1 copy P_GAS_A1)
SHOTS = {0, 4, 8, 12, 16, 24, 32, 48, 64, 96, 128, 160, 200, 260, 320, 400, 500, 600}

call('breakpoint', action='clear')
call('breakpoint', action='add', type='execute', address=hex(HIT_BRANCH))
call('breakpoint', action='add', type='execute', address=hex(GAS_ATTACK))
call('set_speed', speed=1)
BEAT = 0x80068440                # beats passed (h)
BEAT_TIME = 0x80068458           # beat times in frames (h[beat]); now = 80097A68 (w)
NOW = 0x80097A68


def stopped():
    """Paused at one of our breakpoints? Returns its pc (or None)."""
    if call('get_status').get('state') != 'paused':
        return None
    r = call('read_registers')
    pc = int(str(r['pc']), 0)
    return (pc, r) if pc in (HIT_BRANCH, GAS_ATTACK) else None


# BAG1 evaluates commands once per bar, 5 frames after the downbeat (80021B74..80021BE4 set
# 80068704 bit 2 when beats & 3 == 0), over the last few input entries: Triangle has to be pressed
# on the downbeat, like the final button of a dance command. Frame-step up to it and press there.
hit = False
regs = None
deadline = time.monotonic() + a.tries
while time.monotonic() < deadline and not hit:
    s = stopped()
    if s:
        pc, regs = s
        if pc == HIT_BRANCH:
            hit = True
            break
        print('gas_attack value', regs.get('a1'), 'beat', read(BEAT, 2), flush=True)
        call('continue')
        continue
    beat = read(BEAT, 2)
    if beat % 4 != 3:
        time.sleep(.05)
        continue
    due = read(BEAT_TIME + 2 * beat, 2)
    if due - read(NOW) > 40:
        time.sleep(.05)
        continue
    call('pause')
    while read(NOW) < due - 3 and read(BEAT, 2) == beat:
        call('frame_step')
    call('press_button', button='Triangle', slot=0, duration_frames=6)
    for _ in range(12):
        call('frame_step')
        s = stopped()
        if s:
            break
    if s and s[0] == HIT_BRANCH:
        regs = s[1]; hit = True
        break
    if s:
        print('gas_attack value', s[1].get('a1'), 'beat', read(BEAT, 2), flush=True)
    call('continue')
if not hit:
    raise SystemExit('no landed Gas-O hit')
print('hit branch: regs', {k: regs.get(k) for k in ('pc', 's4', 's0', 's2', 'a2', 'v1')}, flush=True)
call('breakpoint', action='clear')
side = int(str(regs['s4']), 0)       # the victim's side (its MatchSide +0x12 = attacker id 9)
victim = read(CHARS + side * 8)
print('victim side', side, 'actor', hex(victim), flush=True)


def clip_header(o, clip):
    tab = struct.unpack('<I', raw(o + 0x3710, 4))[0]
    p = struct.unpack('<I', raw(tab + 4 * clip, 4))[0]
    cnt_tab = struct.unpack('<I', raw(o + 0x370C, 4))[0]
    frames = struct.unpack('<H', raw(cnt_tab + 2 * clip, 2))[0]
    return dict(ptr=hex(p), head=raw(p, 8).hex(), frames=frames)


def row(i):
    v = raw(victim + 0x43E8, 0x18)
    c = raw(CTRL + side * 0x88, 0x24)
    s = raw(SIDE + side * 0x14, 0x14)
    s16 = lambda b, o: struct.unpack_from('<h', b, o)[0]
    s32 = lambda b, o: struct.unpack_from('<i', b, o)[0]
    return dict(i=i, clip=s32(v, 8), prev_clip=s32(v, 0xC), frame=s32(v, 0x10), next_frame=s32(v, 0x14),
                weight=struct.unpack_from('<H', v, 2)[0], ctrl_blend=struct.unpack_from('<H', c, 4)[0],
                phase=hex(struct.unpack_from('<I', c, 0xC)[0]), speed=s32(c, 0x10), left=s32(c, 0x14),
                c18=s32(c, 0x18), c1c=s32(c, 0x1C), state=s16(s, 0), flags=hex(struct.unpack_from('<H', s, 6)[0]),
                timer=s16(s, 0xA), frame_step=read(0x800774E8))


rows = []
clips = {}
for i in range(a.frames):
    r = row(i)
    rows.append(r)
    if r['clip'] not in clips:
        clips[r['clip']] = clip_header(victim, r['clip'])
        print('clip', r['clip'], clips[r['clip']], flush=True)
    if i in SHOTS or (i and (r['clip'] != rows[-2]['clip'])):
        shot(f'f{i:03d}', OUT)
    if i > 40 and r['state'] != 0x7B and r['timer'] <= 0 and rows[-2]['state'] == 0x7B:
        print('released at', i, flush=True)
    call('frame_step')
call('release_button', button='Triangle', slot=0)
(OUT/'log.json').write_text(json.dumps(dict(victim=hex(victim), side=side, clips={str(k): v for k, v in clips.items()},
                                            rows=rows), indent=0))
prev = None
for r in rows:
    key = (r['clip'], r['state'], r['speed'], r['left'] > 0, r['timer'] > 0)
    if key != prev:
        print(r, flush=True)
    prev = key
call('continue')
_session[0].close()
