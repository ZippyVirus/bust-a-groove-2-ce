"""Live A/B of the mesh bounding-box cull on a running image that does not have it yet (RAM patch after a state load).

    ab.py perf  <stage> <tag> <ws 0|1> [seconds]        frame cost, original vs patched, from one saved moment (accurate CPU)
    ab.py audit <stage> <tag> <ws 0|1> [samples] [gap]  picture identity: at each sample both arms run six vblanks from one
                                                        state and the whole VRAM is compared byte for byte

The patch is tools/mesh_draw_skip.py's output for the relinked image (ordering-table pointer at 0x328(s2)): the dispatcher
tail 80029624-80029C3F (rare-type loop, renderer table, CE_MeshBoxCull) and mesh_draw_skip.edits(): two instructions of
Stage_DrawNode, the mesh draw's prologue 800295D8 and Stage_DrawNodeList 80029F04.
A state is only saved with the CPU stopped in Game_Main (8001EA3C, after VSync), never inside the code being replaced.
"""
import sys, json, struct, statistics, hashlib
from boot import *
import mesh_draw_skip as M

SH = 0x14A0
SYNC = 0x8001EA3C
EXE_RETAIL = M.EXE.read_bytes()
TAIL = M.build(EXE_RETAIL, 0x328)
import gte_waits as W
EDITS = M.edits(EXE_RETAIL)
WAITS = {None: W.edits(W.EXECUTABLE), 2: W.edits(W.COMET_STAGE), 5: W.edits(W.SHORTY_STAGE)}
STAGE = None        # set by perf()/audit(): the stage whose overlay is loaded
ACCURATE = bool(int(os.environ.get('AB_ACCURATE', '1')))     # audit frames in the accurate CPU mode (paired cost)
TMP = MY / 'vram_tmp.bin'


def wait_paused(t=20):
    end = time.monotonic() + t
    while call('wait_for_pause').get('status') != 'paused':
        assert time.monotonic() < end, 'not paused'
        time.sleep(.005)


def sync_pause():
    call('breakpoint', action='add', type='execute', address=hex(SYNC))
    call('continue'); wait_paused()
    call('breakpoint', action='remove', type='execute', address=hex(SYNC))


def patch(mode='cull'):
    for address, old, new in EDITS:
        assert rt(address, len(old)) == old, f'{address:08X} is not the retail code'
    tail = bytearray(TAIL)
    if mode == 'hide':          # control arm: CE_MeshBoxCull reports every mesh as off the picture
        at = M.BOX_CULL - M.COPY_START + 6 * 4
        tail[at:at + 12] = struct.pack('<3I', 0x240AFFFF, 0x03E00008, 0xAFAA0000 | M.NODE_FLAG)   # li t2,-1 / jr ra / sw t2,0x1c(sp)
    call('write_memory', address=hex(M.COPY_START), data=bytes(tail).hex())
    assert rt(M.COPY_START, len(tail)) == bytes(tail)
    for address, old, new in EDITS:
        call('write_memory', address=hex(address), data=new.hex())
        assert rt(address, len(new)) == new
    if 'nowaits' not in sys.argv:
        for address, old, new, why in WAITS[None] + WAITS.get(STAGE, []):
            assert rt(address, 4) == old, f'{address:08X} is not the retail wait loop'
            call('write_memory', address=hex(address), data=new.hex())


def timers():
    b = rt(0x8005E68C + SH, 0x44)
    f = lambda a: struct.unpack_from('<i', b, a - 0x8005E68C)[0]
    return f(0x8005E6C4), f(0x8005E6A8), f(0x8005E6AC), f(0x8005E6B0), f(0x8005E6BC)


def steps(n):
    for _ in range(n):
        call('frame_step'); wait_paused()


def vram():
    call('dump_vram', format='bin', path=str(TMP))
    return TMP.read_bytes()


def summary(rows, tag):
    cpu = [r[1] for r in rows]; gpu = [r[2] for r in rows]; vb = [r[4] for r in rows]
    q = lambda x, p: sorted(x)[int(len(x) * p)]
    return dict(tag=tag, frames=len(rows), cpu_mean=round(statistics.mean(cpu)), cpu_p95=q(cpu, .95), cpu_max=max(cpu),
                state_mean=round(statistics.mean(r[3] for r in rows)), gpu_mean=round(statistics.mean(gpu)), gpu_p95=q(gpu, .95),
                slow=sum(1 for v in vb if v > 2), slow_pct=round(100 * sum(1 for v in vb if v > 2) / len(rows), 1),
                cpu_over_137k_pct=round(100 * sum(1 for c in cpu if c > 137000) / len(rows), 1))


def perf(stage, tag, ws, secs):
    global STAGE; STAGE = stage
    start(stage, ws=bool(ws)); call('set_speed', speed=1)
    time.sleep(2); call('pause'); sync_pause(); call('save_state', slot=2)
    out = {}
    for arm in ('original', 'patched'):
        call('load_state', slot=2)
        if arm == 'patched': patch()
        call('breakpoint', action='add', type='execute', address='0x80010000'); call('continue')
        seen = {}; t0 = time.monotonic()
        while time.monotonic() - t0 < secs:
            t = timers(); seen.setdefault(t[0], t)
        call('breakpoint', action='remove', type='execute', address='0x80010000'); call('pause')
        rows = [v for k, v in sorted(seen.items())][2:]
        out[arm] = dict(summary=summary(rows, f'{tag}_{arm}'), rows=rows)
        print(out[arm]['summary'], flush=True)
    json.dump(out, open(MY / f'ab_perf_{tag}.json', 'w'))


def audit(stage, tag, ws, samples, gap):
    global STAGE; STAGE = stage
    start(stage, ws=bool(ws)); call('set_speed', speed=1)
    res = []
    for s in range(samples):
        time.sleep(gap); call('pause'); sync_pause(); call('save_state', slot=1)
        shots = {}
        for arm in ('original', 'cull') + (('hide',) if s % 8 == 0 else ()):
            call('load_state', slot=1)
            # Game_Main calls rand() once per pass of its wait for the GPU (8001EBC0), so the random sequence depends on
            # how long the frame's CPU work took. A faster arm then draws different random effects (the COMBO popup).
            # Both arms run without that call, so the pictures only differ if the drawing differs.
            assert rt(0x8001EBC0, 4) == bytes.fromhex('772d010c'), rt(0x8001EBC0, 4).hex()
            call('write_memory', address=hex(0x8001EBC0), data='00000000')
            if arm != 'original': patch(arm)
            if ACCURATE:        # a never-hit breakpoint keeps DuckStation in its I-cache-charging interpreter
                call('breakpoint', action='add', type='execute', address='0x80010000')
            steps(6)
            if ACCURATE:
                call('breakpoint', action='remove', type='execute', address='0x80010000')
            shots[arm] = (vram(), timers())
        a, b = shots['original'], shots['cull']
        px = lambda x, y: sum(1 for i in range(0, len(x[0]), 2) if x[0][i:i + 2] != y[0][i:i + 2])
        r = dict(sample=s, frame=a[1][0], same_timing=a[1][0] == b[1][0] and a[1][4] == b[1][4], differing_pixels=px(a, b),
                 cpu=(a[1][1], b[1][1]),     # the same frame's CPU-done ticks in both arms: a paired cost comparison
                 gpu=(a[1][2], b[1][2]))     # and its GPU-done ticks (2026-11-16)
        if 'hide' in shots: r['control_hide_all_pixels'] = px(a, shots['hide'])
        res.append(r); print(r, flush=True)
        if r['differing_pixels']:
            (MY / f'audit_{tag}_{s:02d}_original.bin').write_bytes(a[0]); (MY / f'audit_{tag}_{s:02d}_cull.bin').write_bytes(b[0])
        call('load_state', slot=1); call('continue')
        if state() not in (15, 33): break
    bad = [r for r in res if r['differing_pixels']]
    print('SAMPLES', len(res), 'DIFFERING', len(bad))
    same = [r['cpu'] for r in res if r['same_timing']]
    if same:
        d = sorted(x - y for x, y in same)
        print('PAIRED CPU ticks original-patched: mean', round(statistics.mean(d)), 'median', d[len(d) // 2],
              'min', d[0], 'max', d[-1], 'of', len(d), 'frames; original mean', round(statistics.mean(x for x, y in same)))
    dg = sorted(r['gpu'][0] - r['gpu'][1] for r in res if r['same_timing'])
    if dg:
        print('PAIRED GPU ticks original-patched: mean', round(statistics.mean(dg)), 'median', dg[len(dg) // 2],
              'min', dg[0], 'max', dg[-1], 'of', len(dg), 'frames', flush=True)
    json.dump(res, open(MY / f'ab_audit_{tag}.json', 'w'), indent=1)


if __name__ == '__main__':
    mode, stage, tag, ws = sys.argv[1], int(sys.argv[2]), sys.argv[3], int(sys.argv[4])
    if mode == 'perf':
        perf(stage, tag, ws, float(sys.argv[5]) if len(sys.argv) > 5 else 80)
    else:
        audit(stage, tag, ws, int(sys.argv[5]) if len(sys.argv) > 5 else 24, float(sys.argv[6]) if len(sys.argv) > 6 else 4)
