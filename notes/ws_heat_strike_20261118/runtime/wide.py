"""What lies beyond the widescreen picture: the same moment with an even wider camera (2026-11-18, read-only).

    wide.py <stage> <tag> [samples=10] [gap=5] [kmult=1]

Per sample (state saved in Game_Main after VSync), 6 frames each:
  ws     as built, WIDESCREEN on (g_ViewAspectX 0x1334, x scale 1.2); g_StageCullScale[kind] x kmult
  wide   g_ViewAspectX 0x0CCD (x scale 0.8: the widescreen picture is the middle 2/3), every stage object in front of
         the camera admitted and CE_MeshBoxCull answering "draw"
shots/<tag>_<k>_ws.png / _wide.png; sheet: widesheet.py.
"""
import struct, sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused, sync_pause
from diag import REJECTS, BOX_AT, BOX_DRAW

stage, tag = int(sys.argv[1]), sys.argv[2]
samples = int(sys.argv[3]) if len(sys.argv) > 3 else 10
gap = float(sys.argv[4]) if len(sys.argv) > 4 else 5
kmult = float(sys.argv[5]) if len(sys.argv) > 5 else 1
SHOTS = MY / 'shots'; SHOTS.mkdir(exist_ok=True)
ASPECT = 0x800527D4          # runtime address (CE_WsCullFlag reads it there)
ASPECT_STORE = 0x80056674    # CE_WsPutDispEnv: sh t7,g_ViewAspectX (rewritten every frame); nop for the wide arm
TABLE = 0x80052E1C


def frames(path):
    for _ in range(6):
        call('frame_step'); wait_paused()
    call('take_screenshot', path=str(path))


start(stage, ws=True)
call('set_speed', speed=1)
time.sleep(3)
kind = rt(int.from_bytes(raw(0x8008A2C8, 4), 'little'), 1)[0]
K0 = read(TABLE + 4 * kind)
orig = {a: raw(a, 4) for a in REJECTS}
box_orig = rt(BOX_AT, 8)
asp = rt(ASPECT, 2)
print('kind', kind, 'aspect', asp.hex(), flush=True)
for k in range(samples):
    time.sleep(gap)
    sync_pause()
    call('save_state', slot=9)
    call('load_state', slot=9)
    write(TABLE + 4 * kind, struct.pack('<I', int(K0 * kmult)))
    frames(SHOTS / f'{tag}_{k}_ws.png')
    call('load_state', slot=9)
    for a in REJECTS:
        call('write_memory', address=hex(a), data='00000000')
    call('write_memory', address=hex(BOX_AT), data=BOX_DRAW.hex())
    assert rt(ASPECT_STORE, 4).hex() == 'd4272fa5'
    call('write_memory', address=hex(ASPECT_STORE), data='00000000')
    call('write_memory', address=hex(ASPECT), data='cd0c')
    frames(SHOTS / f'{tag}_{k}_wide.png')
    for a in REJECTS:
        call('write_memory', address=hex(a), data=orig[a].hex())
    call('write_memory', address=hex(BOX_AT), data=box_orig.hex())
    call('write_memory', address=hex(ASPECT_STORE), data='d4272fa5')
    call('write_memory', address=hex(ASPECT), data=asp.hex())
    write(TABLE + 4 * kind, struct.pack('<I', K0))
    call('load_state', slot=9)
    print(k, read(0x8005F7C0, 2), flush=True)
    call('continue')
