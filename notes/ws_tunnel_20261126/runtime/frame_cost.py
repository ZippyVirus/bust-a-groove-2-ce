"""Per-frame cost from the game's own timers in trace_tunnel.py RAM dumps (CE images; 2026-11-26).

The main loop times every frame with root counter 2 (tools/frame_profile.py: 4,233,600 ticks/s, two vblanks =
141,500 ticks). Each A dump (taken at 8002F278, emulation paused) holds the previous frame's values:
  cpu_end 8005E6A8 (frame start -> end of the game-state function), gpu 8005E6AC (-> DrawSync callback),
  vblanks 8005E6BC; CE relinks them by +0x14A0 (tools/relayout.py). A replay run makes frame N the same scene on two
images, so the columns compare frame by frame.

    python frame_cost.py <tag> [<tag> ...]      (tags under notes/vanilla_stage_render_20261125/runtime/out)
"""
import struct, sys
from pathlib import Path
OUT = Path(__file__).resolve().parents[2] / 'vanilla_stage_render_20261125/runtime/out'
SHIFT = 0x14A0
FIELDS = dict(cpu=0x8005E6A8, gpu=0x8005E6AC, vblanks=0x8005E6BC, frame=0x8005E6C4)


def read(tag, series='A'):
    rows = {}
    for p in sorted((OUT / tag / series).glob('f*_A.ram')):
        if 'F_' in p.name:
            continue
        d = p.read_bytes()
        n = int(p.name[1:5])
        rows[n] = {k: struct.unpack_from('<I', d, (a + SHIFT) & 0x1FFFFF)[0] for k, a in FIELDS.items()}
    return rows


if __name__ == '__main__':
    tags = sys.argv[1:]
    data = {t: read(t) for t in tags}
    frames = sorted(set.intersection(*(set(v) for v in data.values())))
    print('frame  ' + '  '.join(f'{t:>28s}' for t in tags))
    for n in frames:
        print(f'{n:5d}  ' + '  '.join(f"cpu {data[t][n]['cpu']:6d} gpu {data[t][n]['gpu']:6d} vb {data[t][n]['vblanks']}"
                                     for t in tags))
    for t in tags:
        c = [data[t][n]['cpu'] for n in frames]
        print(f'{t}: mean cpu {sum(c) / len(c):.0f} ticks ({100 * sum(c) / len(c) / 141500:.1f} % of 30 fps), '
              f'max {max(c)}, frames over 2 vblanks {sum(data[t][n]["vblanks"] > 2 for n in frames)}')
