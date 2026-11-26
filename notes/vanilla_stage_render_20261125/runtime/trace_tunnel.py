"""Reproducible tunnel trace on the UNTOUCHED USA retail disc (2026-11-25).

    python trace_tunnel.py <tag> [frames=0,15,30,60,90,120,180,240] [--force]

Cold boot -> title -> 1 PLAYER GAME -> Character Select. Test fixture (data, not code): node 0 of all four route
rows in the executable's route table 800526AC (+17 per route) is set to 5 (Shorty), so the first opponent is Shorty
and his stage (stage 5, BUST2.BIN entry 242) loads through the ordinary 1P path whatever route rand() picks. Then
Heat, NORMAL. No input during the match.

Frame 0 = the first execution of the overlay store at 801DB5B8 (step 11: tunnel flag 801E67D8 = 1). For each
requested frame N (the N-th Exe_FrameUpdateB entry after frame 0) it records:
  A  at 8002F278 (camera loaded, before the loop): all GTE registers, RAM dump
  B  at 8002F2FC, every loop pass: object index s2, otz v0, SXY at sp+0x70, FLAG at sp+0x84
  C  at 8002F394 (after the loop, before the overrides): vis[] on the stack
  D  at 8002F4E0 (after the draw loop): stage+0x0C results, RAM dump
  E  at 8001EB0C (jal DrawOTagEnv): a0 = list head, RAM dump; the list walk maps linked packets to stage nodes
--force: one extra frame where every rejected object is admitted at C (stack bytes written; no code is changed),
to see what a rejected object would have put on screen.
Output: runtime/out/<tag>/frames.json + RAM dumps (git-ignored) + screenshots.
"""
import json, sys, time, hashlib
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from vdrv import *
import stage_ram
from stage_ram import Ram, stage_objects, mesh_info, walk_ot, polys_in_packet, gpu_drops
stage_ram.SO_ADDR = A(0x8008A2C8)
WS = next((a.split('=', 1)[1] for a in sys.argv if a.startswith('--ws=')), None)   # CE: on / off

HERE = Path(__file__).resolve().parent
tag = sys.argv[1]
FRAMES = [int(x) for x in (sys.argv[2] if len(sys.argv) > 2 and not sys.argv[2].startswith('--') else
                           '0,15,30,60,90,120,180,240').split(',')]
FORCE = []                                   # --force=N[,N...]: an extra admitted-everything frame at N+1
for a in sys.argv:
    if a == '--force':
        FORCE = [None]
    elif a.startswith('--force='):
        FORCE = [int(x) for x in a.split('=', 1)[1].split(',')]
OUT = HERE / 'out' / tag
OUT.mkdir(parents=True, exist_ok=True)
ROUTE = 0x800526AC
PAYLOAD = (HERE.parent / 'bin' / 'e242_0.bin').read_bytes()[12:]


def wait_paused(t=60):
    end = time.monotonic() + t
    while call('wait_for_pause').get('status') != 'paused':
        if time.monotonic() > end:
            raise RuntimeError('not paused')
        time.sleep(.003)


def run_to(addr, t=60):
    call('breakpoint', action='add', type='execute', address=hex(addr))
    call('continue'); wait_paused(t)
    call('breakpoint', action='remove', type='execute', address=hex(addr))


def regs():
    return {k: int(v, 16) for k, v in call('read_registers', group='gpr').items()}


def dump(name):
    p = OUT / f'{name}.ram'
    call('dump_ram', path=str(p))
    return Ram(p.read_bytes())


def to_title():
    for _ in range(60):
        if state() == 7:
            return
        tap('Start', .8)
    raise RuntimeError('no title')


def setup():
    boot(speed=3)
    to_select(0)
    before = mem(ROUTE, 68)
    for r in range(4):
        wr(ROUTE + 17 * r, bytes([5]))
    log = dict(route_before=before.hex(), route_after=mem(ROUTE, 68).hex())
    if WS is not None:
        log.update(set_ws(WS == 'on'))
    tap('Cross', 1.5); tap('Cross', .5)                 # Heat, NORMAL
    for _ in range(300):
        st = rd(A(0x8008A2C8))
        if state() == 15 and st and rd(st, 1) == 5 and rd(A(0x8005E7B8)) == 1:
            break
        time.sleep(.2)
    else:
        raise RuntimeError('stage 5 not loaded')
    log['opponent_FB56'] = rd(A(0x8005FB56), 2)
    ovl = mem(0x801DB1B8, len(PAYLOAD))
    diff = [i for i in range(len(PAYLOAD)) if ovl[i] != PAYLOAD[i]]
    log['overlay_bytes'] = len(PAYLOAD)
    log['overlay_diff_count'] = len(diff)
    log['overlay_diff_ranges'] = ranges(diff, 0x801DB1B8)
    if not CE:
        ok, _ = exe_check()
        exe = Path('C:/Bust a Groove 2 CE/extracted/USA/SLUS_011.59').read_bytes()[0x800:]
        for lo, hi in ((0x80013000, 0x80038100), (0x80045000, 0x80047000)):
            log[f'exe_{lo:08X}_{hi:08X}_equal'] = mem(lo, hi - lo) == exe[lo - 0x80010000:hi - 0x80010000]
    if WS is not None:
        log['after_load'] = dict(ws_byte=rd(WS_BYTE, 1), view_aspect_800527D4=f'{rd(0x800527D4, 2):04X}')
    return log


WS_BYTE = 0x8005495D          # CE: g_Save + 0x91 after the save-block relink, bit 7 = WIDESCREEN (memory note)


def set_ws(on):
    v = rd(WS_BYTE, 1)
    wr(WS_BYTE, bytes([(v | 0x80) if on else (v & 0x7F)]))
    return dict(ws_requested=on, ws_byte_before=v, ws_byte_after=rd(WS_BYTE, 1), view_aspect_800527D4=f'{rd(0x800527D4, 2):04X}')


def ranges(idx, base):
    out, s = [], None
    for k, i in enumerate(idx):
        if s is None:
            s = p = i
        elif i == p + 1:
            p = i
        else:
            out.append(f'{base + s:08X}-{base + p:08X}'); s = p = i
    if s is not None:
        out.append(f'{base + s:08X}-{base + p:08X}')
    return out


def capture(n, force=False):
    row = dict(frame=n)
    run_to(0x8002F278)
    row['gte'] = call('get_gte_registers')
    row['step'] = rd(0x801E4365, 1); row['flag_67D8'] = rd(0x801E67D8, 1, signed=True)
    row['cam_quarter'] = rd(A(0x8005E4C4), 1)
    ramA = dump(f'f{n:04d}{"F" if force else ""}_A')
    st = ramA.u32(A(0x8008A2C8))
    count = ramA.u8(st + 1)
    row['count'] = count
    call('breakpoint', action='add', type='execute', address='0x8002F2FC')
    passes = []
    for _ in range(count):
        call('continue'); wait_paused()
        r = regs()
        sp = r['sp']
        sxy = mem(sp + 0x70, 4); fl = rd(sp + 0x84)
        passes.append(dict(i=r['s2'], otz=r['v0'], sx=int.from_bytes(sxy[:2], 'little', signed=True),
                           sy=int.from_bytes(sxy[2:], 'little', signed=True), flag=fl))
    call('breakpoint', action='remove', type='execute', address='0x8002F2FC')
    row['passes'] = passes
    run_to(0x8002F394)
    sp = regs()['sp']
    row['vis_after_loop'] = list(mem(sp + 0x10, 0x60))
    if force:
        _, objs = stage_objects(ramA)
        forced = [i for i in range(len(objs)) if not row['vis_after_loop'][i]]
        for i in forced:
            wr(sp + 0x10 + i, b'\x01')
        row['forced'] = forced
    run_to(0x8002F4E0)
    ramD = dump(f'f{n:04d}{"F" if force else ""}_D')
    row['result'] = list(ramD.d[ramD.u32(st + 0x0C) & 0x1FFFFF:][:0x60])
    row['node_flags'] = list(ramD.d[ramD.u32(st + 0x14) & 0x1FFFFF:][:ramD.u8(st + 2)])
    row['ot_bias'] = [ramD.s16(ramD.u32(st + 0x10) + 2 * k) for k in range(ramD.u8(st + 2))]
    row['buffer'] = ramD.u32(A(0x8006EE90))
    run_to(0x8001EB0C)
    head = regs()['a0']
    ramE = dump(f'f{n:04d}{"F" if force else ""}_E')
    row['ot_head'] = head
    row['ot_top_8006EE74'] = ramE.u32(A(0x8006EE74))
    row['shot'] = str(OUT / f'f{n:04d}{"F" if force else ""}.png')
    call('take_screenshot', path=row['shot'])
    return row


def capture_series(frames, forced_set, label, rows):
    n = 0
    call('breakpoint', action='add', type='execute', address='0x8002F1EC')
    targets = sorted(frames)
    while targets:
        call('continue'); wait_paused()
        if n == targets[0]:
            call('breakpoint', action='remove', type='execute', address='0x8002F1EC')
            global OUT
            base = OUT
            OUT = base / label; OUT.mkdir(exist_ok=True)
            row = capture(n, force=n in forced_set)
            OUT = base
            row['frame_number'] = call('get_status')['frame_number']
            row['series'] = label
            rows.append(row)
            print(label, n, 'step', row['step'], 'drawn', sum(row['result'][:row['count']]), 'of', row['count'], flush=True)
            targets.pop(0)
            call('breakpoint', action='add', type='execute', address='0x8002F1EC')
        n += 1
    call('breakpoint', action='clear')


def replay_main():
    """--replay: cold boot to the anchor, save state slot 1 there, then three series from that state: A and B normal
    (must be identical: exact reproducibility), C with every rejected object admitted at the same frames (A/B
    against C shows what the cull removed at the same moment)."""
    pid = ensure_emulator()
    log = dict(tag=tag, disc=str(CUE), ce=CE, ws=WS, bin_md5=None if CE else BIN_MD5, emulator=str(DS), port=PORT, pid=pid, frames=FRAMES, mode='replay')
    log.update(setup())
    call('set_speed', speed=1)
    run_to(0x801DB5B8, t=600)
    log['anchor_frame_number'] = call('get_status')['frame_number']
    call('save_state', slot=1)
    log['anchor_state'] = 'slot 1 of ' + str(DS / 'savestates')
    rows = []
    want = next((a.split('=', 1)[1].split(',') for a in sys.argv if a.startswith('--series=')), ['A', 'B', 'C'])
    for label, forced in [x for x in (('A', set()), ('B', set()), ('C', set(FRAMES))) if x[0] in want]:
        call('load_state', slot=1)
        time.sleep(1)
        if call('wait_for_pause').get('status') != 'paused':
            call('pause'); wait_paused()
        capture_series(FRAMES, forced, label, rows)
    log['rows'] = rows
    (OUT / 'frames.json').write_text(json.dumps(log, indent=1) + '\n')
    call('continue')
    print('done', OUT)


if __name__ == '__main__' and '--replay' in sys.argv:
    replay_main(); sys.exit(0)

if __name__ == '__main__':
    pid = ensure_emulator()
    log = dict(tag=tag, disc=str(CUE), ce=CE, ws=WS, bin_md5=None if CE else BIN_MD5, emulator=str(DS), port=PORT, pid=pid, frames=FRAMES)
    log.update(setup())
    print({k: v for k, v in log.items() if 'route' not in k}, flush=True)
    call('set_speed', speed=1)
    run_to(0x801DB5B8, t=600)                         # frame 0: tunnel flag about to be set
    log['anchor_frame_number'] = call('get_status')['frame_number']
    rows, n = [], 0
    call('breakpoint', action='add', type='execute', address='0x8002F1EC')
    if FORCE == [None]:
        FORCE = [max(FRAMES)]
    forced_at = {n + 1 for n in FORCE}
    targets = sorted(set(FRAMES) | forced_at)
    while targets:
        call('continue'); wait_paused()
        if n == targets[0]:
            call('breakpoint', action='remove', type='execute', address='0x8002F1EC')
            row = capture(n, force=n in forced_at)
            row['frame_number'] = call('get_status')['frame_number']
            rows.append(row)
            print(n, 'step', row['step'], 'drawn', sum(row['result'][:row['count']]), 'of', row['count'], flush=True)
            targets.pop(0)
            call('breakpoint', action='add', type='execute', address='0x8002F1EC')
        n += 1
    call('breakpoint', action='clear')
    log['rows'] = rows
    (OUT / 'frames.json').write_text(json.dumps(log, indent=1) + '\n')
    call('continue')
    print('done', OUT)
