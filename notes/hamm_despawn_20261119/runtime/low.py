"""Reach the low end-of-song camera on Hamm's stage (eye below the floor at beats ~176-182, eye.py run a) and save
it in slot 8; then shots every <step> frames.  low.py <tag> [beat=175] [shots=24] [step=8]"""
import sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused, sync_pause
from eye import eye, vis

def run(tag, beat=175, n=24, step=8, fresh=True):
    if fresh:
        start(14, ws=False); call('set_speed', speed=3)
        while read(0x8005F7C0, 2) < beat: time.sleep(.1)
        sync_pause(); call('save_state', slot=8)
    else:
        call('load_state', slot=int(__import__('os').environ.get('SLOT', '8')))
    out = []
    for k in range(n):
        for _ in range(step):
            call('frame_step'); wait_paused()
        e, f = eye()
        p = shot(f'{tag}_{k:02d}', MY / 'shots')
        out.append((k, [round(x) for x in e], [round(x, 2) for x in f], vis()))
        print(out[-1], flush=True)
    return out

if __name__ == '__main__':
    a = sys.argv[1:]
    run(a[0], int(a[1]) if len(a) > 1 else 175, int(a[2]) if len(a) > 2 else 24, int(a[3]) if len(a) > 3 else 8)
