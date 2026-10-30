"""Run THIS worktree's compiled gaso_attack.c on the current candidate (ff36e10) by RAM injection:
the closest check of the new C short of a rebuild.

    python bag2_inject_test.py NAME [--slot RING_SLOT] [--frames N]

Cold boot; Options > DEBUG: P1 CPU LEVEL 80; STAGE SELECT with Gas-O (object 21) on P1 (main
checkout drv.py, env DUCKSTATION_MCP_URL). At the first call of his per-frame hook (P1 HandlerB
801CF5A4, the exe calling in: no overlay code on the stack) it writes tools/gaso_overlay.py's
P1 blocks over his loaded overlay (what install() puts in the DBI_ body), zeroes the new state
range (what the DBI loader does), and sets HitReactionClip[22][0] = 0x6C (what native_tables now
builds). Then it waits for the new gas_attack (value 1) and logs per frame: the victim (clip
+0x154C, frame, blend +0x1546, hips, slot 70 pointer), recover_bars/hit, and G (hit, active,
lent[0] actor/seen). RAM writes: only those.
"""
import argparse, json, os, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
WT = ME.parents[3]
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2347/mcp')
from drv_copy import *     # noqa: E402  (main checkout's drv.py on a private candidate copy)
sys.path.insert(0, str(WT/'tools'))
import gaso_overlay as go  # noqa: E402  (this worktree's C)
assert Path(go.__file__).resolve().parents[1] == WT, go.__file__

ap = argparse.ArgumentParser()
ap.add_argument('name'); ap.add_argument('--slot', type=int, default=15)
ap.add_argument('--frames', type=int, default=560)
a = ap.parse_args()
OUT = ME/a.name
OUT.mkdir(exist_ok=True)
SIDE = 0x8005FC18
ACTOR = 0x80060E30
HIT_REACTION = 0x8005F170          # linked HitReactionClip (native_tables layout), [id][2]
BASE = go.P1
blocks, names = go.link_side(BASE)
G = names['G']
# G layout (gaso_attack.c): hit +2160, active +2170, pose +2176 (348), lent[2] +2524 (16 each:
# actor, clip, events, u16 frames, u8 seen)
OFF_HIT, OFF_ACTIVE, OFF_POSE, OFF_LENT = 2160, 2170, 2176, 2524
assert names['__state_end'] - G >= OFF_LENT + 32, hex(names['__state_end'] - G)
HANDLER_B = BASE + go.offset(BASE, 0x250C)


def g(off, n):
    return rt(G + off, n)


def inject():
    for name, (off, room, code, text) in blocks.items():
        call('write_memory', address=hex(BASE + off), data=code.hex())
        assert rt(BASE + off, len(code)) == code, name
    lo, hi = names['__state_start'], names['__state_end']
    call('write_memory', address=hex(lo), data=bytes(hi - lo).hex())
    call('write_memory', address=hex(HIT_REACTION + 22 * 2), data='6c')
    print('injected', {k: hex(BASE + v[0]) for k, v in blocks.items()}, 'state', hex(lo), hex(hi),
          'gas_attack', hex(names['gas_attack']), flush=True)


def row(i, victim):
    s = raw(SIDE, 0x64)
    v = rt(victim, 0x1560)
    nodes = int.from_bytes(v[0x28:0x2C], 'little')
    lent = g(OFF_LENT, 16)
    return dict(i=i, clip=int.from_bytes(v[0x154C:0x1550], 'little', signed=True),
                frame=int.from_bytes(v[0x1554:0x1558], 'little', signed=True),
                blend=int.from_bytes(v[0x1546:0x1548], 'little'),
                hips_y=int.from_bytes(rt(nodes + 0x44, 4), 'little', signed=True) if nodes else None,
                recover=int.from_bytes(s[0x32 + 0x22:0x32 + 0x24], 'little', signed=True),
                hit=s[0x32 + 0x2D], beat=read(0x8005FBDA, 2, True),
                slot70=hex(int.from_bytes(rt(int.from_bytes(v[0x824:0x828], 'little') + 280, 4), 'little')),
                frames70=int.from_bytes(rt(int.from_bytes(v[0x828:0x82C], 'little') + 140, 2), 'little'),
                g_hit=int.from_bytes(g(OFF_HIT, 4), 'little', signed=True), g_active=g(OFF_ACTIVE, 1)[0],
                lent_actor=hex(int.from_bytes(lent[:4], 'little')), seen=lent[14])


boot()
# Inject before any of his code runs: injecting into a running overlay crashed (runs inj0/inj0b:
# the recompiler kept its translation of the old HandlerB wrapper `j 801CEA24`, which now landed
# mid-jar_draw -> PropMatrices -> bus error at 8001F0C8; MCP writes do not invalidate translated
# code). So stop at the DBI loader's return (8001F864, after its cache flush) once his P1 body is
# in (HandlerB wrapper still Bi-O-layout's `j 801CEA24` = the ff36e10 gas_frame) and write there.
OLD_WRAPPER = 0x08000000 | (0x801CEA24 >> 2) & 0x3FFFFFF
debug_stage(a.slot, 21, p1_cpu=80)               # returns as the stage is chosen
call('breakpoint', action='add', type='execute', address='0x8001F864')
end = time.monotonic() + 180
while True:
    if time.monotonic() > end:
        raise RuntimeError('his overlay was never loaded')
    if call('get_status').get('state') == 'paused':
        if int.from_bytes(rt(HANDLER_B, 4), 'little') == OLD_WRAPPER:
            break
        call('continue')
    time.sleep(.05)
call('breakpoint', action='clear')
inject()
call('set_speed', speed=3)
call('breakpoint', action='add', type='execute', address=hex(names['gas_attack']))
call('continue')
SHOTS = {0, 70, 75, 80, 90, 100, 130, 200, 280, 300, 360, 380, 400, 420, 500}
victim = None
for attempt in range(6):
    end = time.monotonic() + 900
    beat_at = time.monotonic()
    while True:
        if time.monotonic() > end:
            raise RuntimeError('no attack within the time limit')
        st = call('get_status').get('state')
        if time.monotonic() > beat_at:
            print('  waiting: state', st, 'flow', read(0x8005E7B4), 'beat', read(0x8005FBDA, 2, True),
                  'P1 attack_state', raw(SIDE, 0x32)[0x2C], 'stock', raw(SIDE, 0x32)[0x1B], flush=True)
            shot(f'{a.name}_wait', OUT)
            beat_at = time.monotonic() + 30
        if st == 'shutdown':
            raise RuntimeError('emulator shut down')
        if st == 'paused':
            value = call('read_registers').get('a1')
            print('gas_attack value', value, 'beat', read(0x8005FBDA, 2, True), flush=True)
            if value is not None and int(str(value), 0) == 1:
                break
            call('continue')
        time.sleep(.05)
    call('breakpoint', action='clear')
    call('set_speed', speed=1)
    victim = int.from_bytes(raw(ACTOR + 8, 4), 'little')
    native70 = int.from_bytes(rt(int.from_bytes(rt(victim + 0x824, 4), 'little') + 280, 4), 'little')
    rows, ended = [], None
    for i in range(a.frames):
        if i == 2:
            roots = g(OFF_POSE + 34, 2) + g(OFF_POSE + 39, 2) + g(OFF_POSE + 44, 2)
            print('lent pose head', g(OFF_POSE, 8).hex(), 'root x/y/z', struct.unpack('<hhh', roots), flush=True)
        r = row(i, victim)
        rows.append(r)
        if i in SHOTS or (i and (r['clip'] != rows[-2]['clip'] or r['g_active'] != rows[-2]['g_active'])):
            shot(f'{a.name}_{i:03d}', OUT)
        if ended is None and i > 2 and r['g_active'] == 0:
            ended = i
        if r['g_hit'] == 3 or (ended is not None and i >= ended + 80):
            break
        call('frame_step')
    (OUT/f'{a.name}_{attempt}.json').write_text(json.dumps(dict(native70=hex(native70), rows=rows), indent=0))
    prev = None
    for r in rows:
        key = (r['clip'], r['recover'], r['hit'], r['blend'] >= 0x1000, r['g_hit'], r['g_active'], r['seen'], r['slot70'])
        if key != prev:
            print(r, flush=True)
        prev = key
    print('native slot 70', hex(native70), 'final slot 70', rows[-1]['slot70'], flush=True)
    if rows[-1]['g_hit'] != 3:
        break
    print('attempt', attempt, 'dodged', flush=True)
    call('set_speed', speed=3)
    call('breakpoint', action='add', type='execute', address=hex(names['gas_attack']))
    call('continue')
call('continue')
