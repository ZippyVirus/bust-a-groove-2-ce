"""Frame-stepped capture of one reflect, for effects too brief for the timed screenshots of reflect_rt.py (Strike
(1G)'s return tracer is drawn for three frames). Same match setup and steering as reflect_rt.py; an execute
breakpoint on the port's reflect routine (P1 overlay, linked address from its overlay tool) pauses the game on the
judgement frame of the counter, then the game is stepped one frame at a time for FRAMES frames with a screenshot
every STEP frames and the port's shot/pair state logged. Writes runtime/<tag>_frames.json and shots.

    python frame_capture.py "Strike (BAG1)" [frames] [step]
"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
PORT = sys.argv[1]
FRAMES = int(sys.argv[2]) if len(sys.argv) > 2 else 110
STEP = int(sys.argv[3]) if len(sys.argv) > 3 else 2
sys.argv = [sys.argv[0], PORT, '1']
import reflect_rt as T                # noqa: E402  (match setup, steering, sample, save)
sys.path.insert(0, str(T.ROOT1 / 'tools'))

ENTRY = {'Strike (BAG1)': ('strike1_overlay', 'shot_return')}


def main():
    mod, sym = ENTRY[PORT]
    O = __import__(mod)
    entry = O.link_side(0x801CC510)[1][sym]
    T.start_match()
    T.T0 = time.monotonic()
    T.call('breakpoint', action='clear')
    T.call('breakpoint', action='add', type='execute', address=hex(entry))
    frames, hit = [], False
    end = time.monotonic() + 400
    while time.monotonic() < end and T.read(T.STATE) in (15, 19):
        st = T.call('get_status')
        if st.get('state') == 'paused':
            regs = T.call('read_registers')
            if int(regs['pc'], 16) == entry:
                hit = True
                break
            T.call('continue')
        T.write(T.MATCH_SIDE + 0x30, bytes([255])); T.write(T.MATCH_SIDE + 0x32 + 0x30, bytes([255]))
        if T.rt(T.ATTACK_ROLL, 4) == T.ATTACK_ROLL_WORD:
            T.call('write_memory', address=hex(T.ATTACK_ROLL), data='00000000')
        side = T.raw(T.MATCH_SIDE, 0x64)
        if side[0x1B] < 2:
            T.write(T.MATCH_SIDE + 0x1B, bytes([2]))
        if side[0x32 + 0x1B]:
            T.write(T.MATCH_SIDE + 0x32 + 0x1B, bytes([0]))
        time.sleep(.05)
    T.call('breakpoint', action='clear')
    if hit:
        for i in range(FRAMES):
            T.call('frame_step'); T.call('wait_for_pause')
            x = T.sample()
            rec = dict(frame=i + 1, sample=x)
            if i % STEP == 0:
                rec['file'] = T.save(f'frame_{i + 1:03d}')
            frames.append(rec)
        T.call('continue')
    out = dict(port=PORT, entry=f'{entry:08X}', breakpoint_hit=hit, frames=frames)
    (T.OUT / f'{T.TAG}_frames.json').write_text(json.dumps(out, indent=1) + '\n')
    print('breakpoint hit' if hit else 'no reflect seen', len(frames), 'frames')


if __name__ == '__main__':
    main()
