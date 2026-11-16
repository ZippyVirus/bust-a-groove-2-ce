"""Comet's floor grid (overlay 801E3508): where its 400 cells land, sampled live (2026-11-15, second session).

    grid_survey.py <stage> <tag> <ws 0|1> [frames] [gap seconds]

At 801E363C (a row's points projected and coloured, before its cell loop) the scratchpad holds the row just projected
(s2), the previous row (s0) and the depth buffer the retail depth test reads (1F800150, fixed). Every row of a sampled
frame is read and the retail cell rules are replayed in Python: depth range, all-left, all-right, drawn; plus where the
drawn cells' four corners lie vertically (all above y 0, all at or below y 240). Output: grid_<tag>.json.
"""
import sys, json, struct
from ab import *

stage, tag, ws = int(sys.argv[1]), sys.argv[2], int(sys.argv[3])
frames = int(sys.argv[4]) if len(sys.argv) > 4 else 12
gap = float(sys.argv[5]) if len(sys.argv) > 5 else 4
ROW = 0x801E363C if stage == 2 else int(sys.argv[6], 16)

start(stage, ws=bool(ws)); call('set_speed', speed=1)
time.sleep(6)
out = []
for f in range(frames):
    time.sleep(gap)
    call('pause'); sync_pause()
    call('breakpoint', action='add', type='execute', address=hex(ROW))
    rows = []
    for r in range(20):
        call('continue'); wait_paused()
        reg = call('read_registers')
        g = lambda n: int(reg[n], 16) if isinstance(reg[n], str) else reg[n]
        sp = rt(0x1F800000, 0x250)
        rows.append(dict(s1=g('s1'), s0=g('s0'), s2=g('s2'), pad=sp.hex()))
    call('breakpoint', action='remove', type='execute', address=hex(ROW))
    call('continue')
    out.append(rows)
    print('frame', f, 'rows', len(rows), flush=True)
call('pause')


def word(pad, a):
    return struct.unpack_from('<I', pad, a - 0x1F800000)[0]


def xy(pad, a):
    x, y = struct.unpack_from('<hh', pad, a - 0x1F800000)
    return x, y


stats = dict(depth=0, left=0, right=0, drawn=0, drawn_above=0, drawn_below=0, rows_all_depth=0)
for fr in out:
    for row in fr:
        pad = bytes.fromhex(row['pad'])
        nd = 0
        for i in range(20):
            sz = word(pad, 0x1F800150 + 4 * i)
            if ((sz >> 2) - 0x60) & 0xFFFFFFFF >= 0x1000:
                stats['depth'] += 1; nd += 1; continue
            pts = [xy(pad, row['s2'] + 4 * i), xy(pad, row['s2'] + 4 * i + 4), xy(pad, row['s0'] + 4 * i), xy(pad, row['s0'] + 4 * i + 4)]
            xs = [p[0] for p in pts]; ys = [p[1] for p in pts]
            if all(x < 0 for x in xs): stats['left'] += 1; continue
            if all(x >= 0x200 for x in xs): stats['right'] += 1; continue
            stats['drawn'] += 1
            stats['drawn_above'] += all(y < 0 for y in ys)
            stats['drawn_below'] += all(y >= 240 for y in ys)
        stats['rows_all_depth'] += nd == 20
print(stats)
json.dump(dict(stats=stats, frames=out), open(MY / f'grid_{tag}.json', 'w'))
