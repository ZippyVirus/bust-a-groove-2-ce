"""How large the object radius allowance K must be for the edge bands (2026-11-18, read-only RAM patches).

    ksweep.py <stage> <tag> [samples=12] [gap=5] [mults=2,3,4,6]

Per sample (state saved in Game_Main after VSync), 6 frames each:
  built     as built
  forced    Exe_FrameUpdateB's flag and range rejects removed (every object in front of the camera)
  K*m       g_StageCullScale[kind] (80052E1C) multiplied by m, nothing else changed
and, for the first frame, every object's otz / sx / sy / FLAG result at 8002F31C (breakpoint), giving the allowance
each object would need: need = max(-sx, sx - 512, -sy, sy - 240) * otz (0 when the origin is on the picture).
Pixels differing from `forced` per band (x 0-63 / 64-447 / 448-511) go to shots/<tag>.json: an arm that matches
`forced` shows everything the depth window lets through.
"""
import json, struct, sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused, sync_pause
from diag import bands, vis, REJECTS          # noqa (diag guarded below)

stage, tag = int(sys.argv[1]), sys.argv[2]
samples = int(sys.argv[3]) if len(sys.argv) > 3 else 12
gap = float(sys.argv[4]) if len(sys.argv) > 4 else 5
mults = [float(m) for m in (sys.argv[5] if len(sys.argv) > 5 else '2,3,4,6').split(',')]
SHOTS = MY / 'shots'; SHOTS.mkdir(exist_ok=True)
TABLE = 0x80052E1C
PROBE = 0x8002F31C


def frames(path):
    for _ in range(6):
        call('frame_step'); wait_paused()
    v = vis()
    call('take_screenshot', path=str(path))
    return v


def objects():
    """Per-object projection of the next frame: one stop at 8002F31C per object that passes the depth window."""
    sp_stage = int.from_bytes(raw(0x8008A2C8, 4), 'little')
    n = rt(sp_stage + 1, 1)[0]
    out = {}
    call('breakpoint', action='add', type='execute', address=hex(PROBE))
    try:
        while True:
            call('continue'); wait_paused()
            r = call('read_registers')
            i = int(r['s2'], 16)
            if i in out:
                break
            sp = int(r['sp'], 16)
            sx, sy = struct.unpack('<hh', rt(sp + 0x70, 4))
            flag_in = struct.unpack('<I', rt(sp + 0x84, 4))[0]
            otz = int(r['v1'], 16); res = int(r['v0'], 16)
            need = max(-sx, sx - 512, -sy, sy - 240, 0) * otz
            out[i] = dict(otz=otz, sx=sx, sy=sy, flag=f'{flag_in:08X}', rej_flag=res >= 0x80000000, need=need)
            if len(out) >= n:
                break
    finally:
        call('breakpoint', action='remove', type='execute', address=hex(PROBE))
    return out


start(stage, ws=True)
call('set_speed', speed=1)
time.sleep(3)
sp_stage = int.from_bytes(raw(0x8008A2C8, 4), 'little')
kind = rt(sp_stage, 1)[0]
K0 = read(TABLE + 4 * kind)
orig = {a: raw(a, 4) for a in REJECTS}
print('kind', kind, 'K', hex(K0), flush=True)
rows = []
for k in range(samples):
    time.sleep(gap)
    sync_pause()
    call('save_state', slot=9)
    objs = objects()
    arms = {}
    for name in ['forced', 'built'] + [f'K*{m:g}' for m in mults]:
        call('load_state', slot=9)
        for a in REJECTS:
            call('write_memory', address=hex(a), data='00000000' if name == 'forced' else orig[a].hex())
        K = K0 if name in ('forced', 'built') else int(K0 * float(name[2:]))
        write(TABLE + 4 * kind, struct.pack('<I', K))
        p = SHOTS / f'{tag}_{k}_{name.replace("*", "x")}.png'
        arms[name] = dict(vis=frames(p), path=p)
    for a in REJECTS:
        call('write_memory', address=hex(a), data=orig[a].hex())
    write(TABLE + 4 * kind, struct.pack('<I', K0))
    call('load_state', slot=9)
    ref = arms['forced']['path']
    row = dict(k=k, beat=read(0x8005F7C0, 2), objects=objs)
    for name, a in arms.items():
        row[name] = dict(admitted=a['vis'].count('1'), diff_vs_forced=[0, 0, 0] if name == 'forced' else bands(ref, a['path']))
    # objects admitted when forced but not as built: what they would need
    fv, bv = arms['forced']['vis'], arms['built']['vis']
    row['extra'] = {i: objs.get(i) for i in range(len(fv)) if fv[i] == '1' and bv[i] == '0'}
    rows.append(row)
    print(k, {n: (row[n]['admitted'], row[n]['diff_vs_forced']) for n in arms},
          {i: (o and (o['need'] // max(K0, 1), o['rej_flag'])) for i, o in row['extra'].items()}, flush=True)
    call('continue')
(SHOTS / f'{tag}.json').write_text(json.dumps(rows, indent=1, default=str) + '\n')
