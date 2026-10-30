"""Prototype of gaso_attack.c pose_lend on the CURRENT candidate (ff36e10, built with state 0x6A):
does BAG2 play BAG1's lent clip 70 on a native victim, and how does it look?

    python bag2_lend_proto.py NAME [--slot RING_SLOT] [--frames N]

Cold boot; Options > DEBUG: P1 CPU LEVEL 80; STAGE SELECT with Gas-O (object 21) on P1 (the
main checkout's drv.py, env DUCKSTATION_MCP_URL). Breaks on his gas_attack (value 1) and then does
by RAM writes what the new overlay does in code: HitReactionClip[22][0] = 0x6C, a copy of BAG1
Heat's clip 70 with the victim's stance root (hips * pose_hip) at free RAM 801D3000 (P1 overlay
window past his state), victim clip slot 70 -> it (frames 2, events at +332). Logs the victim per
frame (clip +0x154C, frame +0x1554, hips = node 0 world y, recover_bars) with screenshots, and
gives the slot back once the victim has left clip 70. RAM writes: only those; a prototype, not
evidence about the rebuilt candidate. Its gas_attack address comes from the main checkout's generated
Gas-O elf (the ff36e10 build at the time of run proto1).
"""
import argparse, json, os, re, struct, subprocess, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2347/mcp')
from drv_copy import *     # noqa: E402  (main checkout's drv.py on a private candidate copy)

ap = argparse.ArgumentParser()
ap.add_argument('name'); ap.add_argument('--slot', type=int, default=15)
ap.add_argument('--frames', type=int, default=520)
a = ap.parse_args()
OUT = ME/a.name
OUT.mkdir(exist_ok=True)
SIDE = 0x8005FC18
ACTOR = 0x80060E30
HIT_REACTION = 0x8005F170          # linked HitReactionClip (native_tables layout), [id][2]
POSE_AT = 0x801D3000
SRC = (ME.parents[3]/'decomp/gaso/overlay/gaso_attack.c').read_text()
POSE = bytes(int(x, 16) for x in re.search(r'bag1_pose\[POSE_SIZE\][^{]*\{([^}]*)\}', SRC).group(1).replace(',', ' ').split())
_hip = re.search(r'pose_hip\[32\] = \{([^}]*)\}', SRC).group(1)
HIP = [int(x) for l in _hip.splitlines() for x in re.findall(r'\d+', l.split('/*')[0])]
assert len(POSE) == 348 and len(HIP) == 32, (len(POSE), len(HIP))

NM = Path('C:/Bust a Groove 2 CE/tools/toolchains/psn00bsdk-0.24/bin/mipsel-none-elf-nm.exe')
SYMS = {l.split()[2]: int(l.split()[0], 16) & 0xFFFFFFFF for l in subprocess.run(
    [str(NM), 'C:/Bust a Groove 2 CE/BAG2_build/generated/gaso/overlay/gaso_overlay_801CC510.elf'],
    capture_output=True, text=True, check=True).stdout.splitlines() if len(l.split()) == 3}
G = SYMS['G']


def w32(addr, v):
    call('write_memory', address=hex(addr), data=struct.pack('<I', v & 0xFFFFFFFF).hex())


def root_at(clip, k):
    p = clip + struct.unpack('<I', rt(clip, 4))[0] + 4
    for _ in range(k):
        p += struct.unpack('<H', rt(p, 2))[0]
    return p + 2


def lend(victim):
    vid = rt(victim + 4, 1)[0]
    count, clips, frames, events = struct.unpack('<4I', rt(victim + 0x820, 16))
    stance = struct.unpack('<I', rt(clips + 71 * 4, 4))[0]
    pose = bytearray(POSE)
    off = struct.unpack_from('<I', pose)[0]
    roots = []
    for k in range(3):
        v = struct.unpack('<h', rt(root_at(stance, k), 2))[0]
        if k == 1:
            v = v * HIP[vid & 31] >> 12
        roots.append(v)
        struct.pack_into('<h', pose, off + 4 + 5 * k + 2, v)
    saved = dict(clip=struct.unpack('<I', rt(clips + 70 * 4, 4))[0], frames=struct.unpack('<H', rt(frames + 140, 2))[0],
                 events=struct.unpack('<I', rt(events + 70 * 4, 4))[0], clips=clips, frames_t=frames, events_t=events)
    call('write_memory', address=hex(POSE_AT), data=bytes(pose).hex())
    ev = POSE_AT + off + struct.unpack_from('<I', pose, off)[0]
    w32(events + 70 * 4, ev)
    call('write_memory', address=hex(frames + 140), data=struct.pack('<H', 2).hex())
    w32(clips + 70 * 4, POSE_AT)
    call('write_memory', address=hex(HIT_REACTION + 22 * 2), data='6c')
    print('lent: victim id', vid, 'count', count, 'roots', roots, 'saved', {k: hex(v) for k, v in saved.items()}, flush=True)
    return saved


def give_back(s):
    if struct.unpack('<I', rt(s['clips'] + 70 * 4, 4))[0] == POSE_AT:
        w32(s['clips'] + 70 * 4, s['clip'])
        call('write_memory', address=hex(s['frames_t'] + 140), data=struct.pack('<H', s['frames']).hex())
        w32(s['events_t'] + 70 * 4, s['events'])
        print('given back', flush=True)


def wait_attack(seconds=900):
    call('set_speed', speed=3)
    call('breakpoint', action='add', type='execute', address=hex(SYMS['gas_attack']))
    end = time.monotonic() + seconds
    while True:
        if time.monotonic() > end:
            raise RuntimeError('no attack within the time limit')
        if call('get_status').get('state') == 'paused':
            value = call('read_registers').get('a1')
            print('gas_attack value', value, 'beat', read(0x8005FBDA, 2, True), flush=True)
            if value is not None and int(str(value), 0) == 1:
                break
            call('continue')
        time.sleep(.05)
    call('breakpoint', action='clear')
    call('set_speed', speed=1)


def row(i, victim):
    s = raw(SIDE, 0x64)
    v = rt(victim, 0x1560)
    nodes = int.from_bytes(v[0x28:0x2C], 'little')
    return dict(i=i, clip=int.from_bytes(v[0x154C:0x1550], 'little', signed=True),
                next_clip=int.from_bytes(v[0x1550:0x1554], 'little', signed=True),
                frame=int.from_bytes(v[0x1554:0x1558], 'little', signed=True),
                blend=int.from_bytes(v[0x1546:0x1548], 'little'),
                hips_y=int.from_bytes(rt(nodes + 0x44, 4), 'little', signed=True) if nodes else None,
                recover=int.from_bytes(s[0x32 + 0x22:0x32 + 0x24], 'little', signed=True),
                hit=s[0x32 + 0x2D], beat=read(0x8005FBDA, 2, True),
                slot70=hex(int.from_bytes(rt(int.from_bytes(v[0x824:0x828], 'little') + 280, 4), 'little')))


boot()
debug_stage(a.slot, 21, p1_cpu=80)
SHOTS = {0, 40, 70, 75, 80, 90, 100, 130, 200, 260, 300, 330, 360, 420, 500}
for attempt in range(6):
    wait_attack()
    victim = int.from_bytes(raw(ACTOR + 8, 4), 'little')
    saved = lend(victim)
    rows, seen, back = [], False, False
    for i in range(a.frames):
        r = row(i, victim)
        rows.append(r)
        if r['clip'] == 70:
            seen = True
        if i in SHOTS or (i and r['clip'] != rows[-2]['clip']):
            shot(f'{a.name}_{i:03d}', OUT)
        if not back and ((seen and r['clip'] != 70) or (rows[-1]['hit'] == 0 and i > 150 and not seen)):
            give_back(saved); back = True
        call('frame_step')
    (OUT/f'{a.name}_{attempt}.json').write_text(json.dumps(rows, indent=0))
    if not back:
        give_back(saved)
    prev = None
    for r in rows:
        key = (r['clip'], r['recover'], r['hit'], r['blend'] >= 0x1000)
        if key != prev:
            print(r, flush=True)
        prev = key
    call('continue')
    if seen:
        break
    print('attempt', attempt, 'no hit (dodged?)', flush=True)
