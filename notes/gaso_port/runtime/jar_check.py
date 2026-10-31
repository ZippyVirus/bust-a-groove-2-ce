"""Gas-O's jar must trap the victim standing and still (BAG1), not knock it down.

    python jar_check.py NAME [--slot RING_SLOT] [--frames N]

Cold boot; Options > DEBUG: P1 CPU LEVEL 80 (test rule; P2 keeps the game's own level: at P2
CPU 0 he never attacked); STAGE SELECT with Gas-O (object 21) on P1. Breaks on his gas_attack. Runs at speed until P2 is hit while Gas-O's
attack runs, then frame-steps and logs the victim: clip (+0x154C), frame (+0x1554), controller
speed (80060CC8 + 0x98 +0x14), hips height (node 0 world y), recover_bars. No RAM writes beyond
the menu's own; screenshots along the way.
"""
import argparse, json, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from drv import *

ap = argparse.ArgumentParser()
ap.add_argument('name'); ap.add_argument('--slot', type=int, default=15)
ap.add_argument('--frames', type=int, default=420)
ap.add_argument('--attach', action='store_true', help='already paused in gas_attack (value 1): log from here')
a = ap.parse_args()
OUT = HERE/'fixes'
OUT.mkdir(exist_ok=True)
SIDE = 0x8005FC18                     # g_match_side[2][0x32]: +0x22 recover, +0x2C attack, +0x2D hit
ACTOR = 0x80060E30                    # g_actor[side][object]
CTRL = 0x80060CC8 + 0x98              # P2's clip controller

if not a.attach:
    boot()
    debug_stage(a.slot, 21, p1_cpu=80)
NM = ROOT/'tools/toolchains/psn00bsdk-0.24/bin/mipsel-none-elf-nm.exe'
import subprocess
SYMS = {l.split()[2]: int(l.split()[0], 16) & 0xFFFFFFFF for l in subprocess.run(
    [str(NM), str(ROOT/'BAG2_build/generated/gaso/overlay/gaso_overlay_801CC510.elf')],
    capture_output=True, text=True, check=True).stdout.splitlines() if len(l.split()) == 3}
G = SYMS['G']                         # P1 overlay state; hit at +2160, frozen at +2175 (layout below)
CTRL_ACTOR = None


def row(i, victim):
    s = raw(SIDE, 0x64)
    v = rt(victim, 0x1560)
    ctrl = raw(CTRL, 0x20)
    nodes = int.from_bytes(v[0x28:0x2C], 'little')
    hips = int.from_bytes(rt(nodes + 0x44, 4), 'little', signed=True) if nodes else None
    return dict(i=i, clip=int.from_bytes(v[0x154C:0x1550], 'little', signed=True),
                frame=int.from_bytes(v[0x1554:0x1558], 'little', signed=True),
                speed=int.from_bytes(ctrl[0x14:0x18], 'little', signed=True),
                ctrl_actor=hex(int.from_bytes(ctrl[:4], 'little')), hips_y=hips,
                recover=int.from_bytes(s[0x32 + 0x22:0x32 + 0x24], 'little', signed=True),
                hit=s[0x32 + 0x2D], attack=s[0x2C], beat=read(0x8005FBDA, 2, True),
                g_hit=int.from_bytes(rt(G + 2160, 4), 'little', signed=True), g_frozen=rt(G + 2175, 1)[0])


def wait_attack(seconds=900):
    """Run until his gas_attack is entered with value 1 (the jar); leaves the emulator paused."""
    call('set_speed', speed=3)
    call('breakpoint', action='add', type='execute', address=hex(SYMS['gas_attack']))
    end = time.monotonic() + seconds
    while True:
        if time.monotonic() > end:
            raise RuntimeError('no attack within the time limit')
        if read(0x8005E7B4) not in (15, 19) and time.monotonic() > end - seconds + 60:
            raise RuntimeError(('match over', read(0x8005E7B4)))
        if call('get_status').get('state') == 'paused':
            value = call('read_registers').get('a1')
            print('gas_attack value', value, 'beat', read(0x8005FBDA, 2, True), flush=True)
            if value is not None and int(str(value), 0) == 1:
                break
            call('continue')
        time.sleep(.05)
    call('breakpoint', action='clear')
    call('set_speed', speed=1)


attempts = []
rows = []
for attempt in range(6):
    if not (a.attach and attempt == 0):
        wait_attack()
    call('pause')
    victim = int.from_bytes(raw(ACTOR + 8, 4), 'little')
    rows = []
    fresh = False                               # the hit byte keeps an earlier dodge's 3 until the new attack sets it
    for i in range(a.frames):
        r = row(i, victim)
        rows.append(r)
        fresh = fresh or r['g_hit'] != 3
        if fresh and r['g_hit'] == 3:           # dodged: the jar goes at once; wait for the next one
            break
        if i in (0, 60, 120, 200, 300, 450) or i == a.frames - 1:
            shot(f'{a.name}_{i:03d}', OUT)
        call('frame_step')
    attempts.append(dict(beat=rows[0]['beat'], dodged=fresh and rows[-1]['g_hit'] == 3, frames=len(rows)))
    print('attempt', attempts[-1], flush=True)
    call('continue')
    if not attempts[-1]['dodged']:
        break
(OUT/f'{a.name}.json').write_text(json.dumps(rows, indent=0))
prev = None
for r in rows:
    key = (r['clip'], r['speed'] == 0, r['recover'], r['hit'], r['g_hit'], r['g_frozen'])
    if key != prev:
        print(r, flush=True)
    prev = key
