"""Song-title intro HUD runtime check (own emulator; see ../HANDOFF.md).

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2347/mcp
    set BAG2CE_CANDIDATE=<worktree>/BAG2_build/tests/song-title
    python st_rt.py debug [slot]      # DEBUG > STAGE SELECT, P1 CPU 80, log + shots of the intro
"""
import json, sys, time
from pathlib import Path
OUT = Path(__file__).resolve().parent
sys.path.insert(0, str(OUT.parents[1]/'gaso_port'/'runtime'))
from drv import *          # noqa

SONG = 0x800958F0          # CE_SongTitle: s16 timer, u8 alpha
STAGE_ID, GAME_TYPE, BEAT, SINCE, XA, LEFT = 0x8005FB56, 0x8005E6A4, 0x8005F7C0, 0x8005FB5E, 0x8008A354, 0x8005FB48


def sample():
    t = raw(SONG, 4)
    return dict(timer=int.from_bytes(t[:2], 'little', signed=True), alpha=t[2],
                xa=read(XA, 4, True), beat=read(BEAT, 2, True), since=read(SINCE, 2, True),
                left=read(LEFT, 2, True), stage=read(STAGE_ID, 2, True), gtype=read(GAME_TYPE, 2))


def watch(tag, seconds=40, shots=(1, 20, 40, 64, 70, 76, 90)):
    """Poll the intro; screenshot when the timer passes each mark and when the fade starts."""
    out, taken, faded, end = [], set(), False, time.monotonic() + seconds
    while time.monotonic() < end:
        s = sample(); s['t'] = round(time.monotonic(), 2); out.append(s)
        for m in shots:
            if s['timer'] >= m and m not in taken and s['alpha']:
                taken.add(m); s['shot'] = str(shot(f'{tag}_t{m:03d}', OUT))
        if out[-2:-1] and out[-2]['alpha'] == 128 and s['alpha'] < 128 and not faded:
            faded = True; s['shot'] = str(shot(f'{tag}_fade', OUT))
        if faded and s['alpha'] == 0:
            s['shot'] = str(shot(f'{tag}_after', OUT)); break
        time.sleep(.05)
    (OUT/f'{tag}.json').write_text(json.dumps(out, indent=1))
    return out


if __name__ == '__main__':
    cmd = sys.argv[1]
    if cmd == 'debug':
        slot = int(sys.argv[2]) if len(sys.argv) > 2 else 0
        boot(speed=1)
        debug_stage(slot, p1_cpu=80)
        r = watch(f'debug_slot{slot}')
        print(json.dumps(r[0]), json.dumps(r[-1]), len(r))
    elif cmd == 'hold':
        # Pause once the note has settled, dump VRAM + GPU display state, then resume.
        slot, mark = int(sys.argv[2]), int(sys.argv[3])
        boot(speed=1)
        debug_stage(slot, p1_cpu=80)
        for _ in range(2000):
            s = sample()
            if s['timer'] >= mark and s['alpha']:
                break
            time.sleep(.02)
        call('pause')
        s = sample(); print(json.dumps(s))
        tag = f'hold_slot{slot}_t{mark}'
        call('dump_vram', path=str(OUT/f'{tag}_vram.png'), format='png')
        call('dump_vram', path=str(OUT/f'{tag}_vram.bin'), format='bin')
        print(json.dumps(call('get_gpu_state', aspect='all'))[:1500])
        shot(f'{tag}_screen', OUT)
        call('continue')
