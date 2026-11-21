"""WIDESCREEN ending pictures (2026-11-19, user: black bars beside the endings' slideshow instead of the show stage).
NEW CE driver: cold boot, WIDESCREEN set in RAM only (g_Save+0x91 bit 7; never the card), Options > DEBUG > ENDING
VIEWER, the character's ending at fast-forward.

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2491/mcp & set BAG2CE_CANDIDATE=<build> & python ending_ws_rt.py OBJ [LABEL]

Samples, about every 0.4 s: the ending timer, whether a full-screen CG picture (display type 2 or 3) is in an active
slot of g_EndingDisplay (801C9DA8), and the WIDESCREEN frame flags ws_drawn3d / ws_shown3d (800527D6/D8, resident.json).
With tools/ending_ws_bars.py both flags are 0 while a picture is up (the frame is shown pillarboxed and unsqueezed); the
studio scenes stay 3D. Screenshots: the first picture frame and a studio frame (paused for each). Appends to
ending_ws_rt.json.
"""
import json, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
ROOT = ME.parents[2]
sys.path.insert(0, str(ME))
import arcade_rt as A
from arcade_rt import read, tap, call, shot, boot, wait

STATE, TIMER, SLOTS = 0x8005E7B4, 0x801C9EA0, 0x801C9DA8
WS_FLAGS = 0x800548CC + 0x91              # runtime address of g_Save+0x91
DRAWN3D, SHOWN3D = 0x800527D6, 0x800527D8
SHOTS = ME / 'shots'


def pictures():
    b = A.drv.rt(SLOTS, 16 * 12)
    return sorted({b[12 * i + 8] for i in range(16) if struct.unpack_from('<i', b, 12 * i)[0] >= 0} & {2, 3})


def flags():
    b = A.drv.rt(DRAWN3D, 4)
    return struct.unpack('<HH', b)


def main(obj, label):
    out = dict(case='ending_ws', obj=obj, label=label, image=str(A.drv.CUE))
    boot(speed=3)
    ws = A.drv.rt(WS_FLAGS, 1)[0]
    call('write_memory', address=hex(WS_FLAGS), data=bytes([ws | 0x80]).hex())
    A.options()
    for _ in range(4):
        tap('Down', .15)
    tap('Cross', .8)
    assert read(0x8009E58C, 1) == 3, read(0x8009E58C, 1)
    A.drv.options_row(2)                                   # ENDING VIEWER (DEBUG page 1, row 2)
    tap('Cross', 1); wait(STATE, 13); time.sleep(1.5)
    A.drv.choose(obj)
    time.sleep(.4); tap('Cross', 1.0)
    call('set_speed', fast_forward=True)
    samples, shots, t0, fast = [], {}, time.time(), True
    dense = [int(x) for x in sys.argv[3].split(',')] if len(sys.argv) > 3 else None   # timer window at speed 1
    while time.time() - t0 < 400:
        s, t = read(STATE), read(TIMER, 4, signed=True)
        if s != 27:
            if samples and samples[-1][1] > 1000:
                break
            time.sleep(.5)
            continue
        if dense and fast == (dense[0] <= t <= dense[1]):
            fast = not fast
            call('set_speed', fast_forward=fast)
        if dense and t > dense[1] + 200:
            break
        pic = pictures()
        d3, s3 = flags()
        samples.append((round(time.time() - t0, 1), t, pic, d3, s3))
        key = 'picture' if pic else 'studio' if t > 600 else None
        if key and key not in shots:
            call('pause'); shots[key] = shot(f'ending_ws_{label}_{obj}_{key}_t{t}', SHOTS).name
            shots[key + '_flags'] = flags(); call('continue')
        time.sleep(.4 if fast else .1)
    call('set_speed', fast_forward=False)
    out['samples'] = samples
    out['shots'] = shots
    pic_rows = [r for r in samples if r[2]]
    out['picture_samples'] = len(pic_rows)
    out['picture_with_3d_flag'] = [r for r in pic_rows if r[3] or r[4]]
    out['studio_3d_samples'] = sum(1 for r in samples if not r[2] and r[3])
    out['ws_bit'] = hex(A.drv.rt(WS_FLAGS, 1)[0])
    return out


if __name__ == '__main__':
    path = ME / 'ending_ws_rt.json'
    log = json.loads(path.read_text()) if path.exists() else []
    r = main(int(sys.argv[1]), sys.argv[2] if len(sys.argv) > 2 else 'build')
    print(json.dumps({k: v for k, v in r.items() if k != 'samples'}))
    log.append(r)
    path.write_text(json.dumps(log, indent=1) + '\n', newline='\n')
