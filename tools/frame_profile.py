"""Record BAG2's own per-frame CPU/GPU timers through DuckStation MCP, one sample per vblank.

The main loop (exe Game_Main 0x8001E840, USA) already times every frame with root counter 2
(sysclock/8 = 4,233,600 ticks/s; one 30 fps frame = 2 vblanks = about 141,500 ticks):

  retail addr  meaning
  0x8005E68C   frame start (after VSync() and Timer_Reset)
  0x8005E6A8   frame start -> end of the game-state function (CPU work done)
  0x8005E6AC   frame start -> DrawSync callback (GPU finished last frame's ordering table)
  0x8005E6B0   game-state function alone
  0x8005E6BC   vblanks this frame took (g_FrameStep source: 2 = 30 fps, 3 = 20 fps)
  0x8005E6C4   frame counter
  0x8005E6CC   VSync() argument (2 = 30 fps cap)

CE builds relink these globals, so the base is read from the running code: the VSync argument load
at 0x8001EA30 (lw a0, imm(a2), a2 = 0x80060000) gives the shift.

--accurate adds an execute breakpoint that is never hit (0x80010000, the exe header area).
DuckStation then runs the CPU through its debug interpreter, which charges instruction-cache misses;
the default recompiler does not, so it under-reports CPU time. Neither is real hardware.

usage: python tools/frame_profile.py VBLANKS out.csv [--accurate]
       python tools/frame_profile.py --summary a.csv [b.csv ...]
"""
import collections
import csv
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from duckstation_http import NativeMCP

BUDGET = 141_500  # timer ticks in two NTSC vblanks
FIELDS = {'start': 0x8005E68C, 'cpu_end': 0x8005E6A8, 'gpu': 0x8005E6AC, 'state': 0x8005E6B0,
          'vblanks': 0x8005E6BC, 'frame': 0x8005E6C4, 'vsync_arg': 0x8005E6CC}
DUMMY_BP = '0x80010000'


def result(r):
    return json.loads(r['content'][0]['text'])


def read(m, addr, size):
    return bytes.fromhex(result(m.call('read_memory', {'address': hex(addr), 'size': size}))['data'])


def shift(m):
    word = struct.unpack('<I', read(m, 0x8001EA30, 4))[0]
    if word >> 16 != 0x8CC4:  # lw a0, imm(a2)
        raise SystemExit(f'unexpected instruction {word:08x} at 0x8001EA30; not a USA-based build?')
    imm = struct.unpack('<h', struct.pack('<H', word & 0xFFFF))[0]
    return 0x80060000 + imm - FIELDS['vsync_arg']


def record(vblanks, out, accurate):
    rows = []
    import os                                  # 2026-11-20: honour DUCKSTATION_MCP_URL like the runtime drivers
    with NativeMCP(os.environ.get('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2346/mcp'), timeout=60) as m:
        d = shift(m)
        lo = FIELDS['start'] + d
        size = FIELDS['vsync_arg'] + d + 4 - lo
        if accurate:
            m.call('breakpoint', {'action': 'add', 'type': 'execute', 'address': DUMMY_BP})
        try:
            for step in range(vblanks):
                m.call('frame_step')
                b = read(m, lo, size)
                rows.append({'step': step, **{k: struct.unpack_from('<i', b, a + d - lo)[0]
                                               for k, a in FIELDS.items()}})
        finally:
            if accurate:
                m.call('breakpoint', {'action': 'remove', 'type': 'execute', 'address': DUMMY_BP})
            m.call('continue')
    with open(out, 'w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]))
        w.writeheader()
        w.writerows(rows)
    print(f'globals shift {d:+#x}; {len(rows)} vblanks -> {out}')


def summary(path):
    by = collections.OrderedDict()
    for row in csv.DictReader(open(path)):
        by[row['frame']] = row  # last sample of each game frame holds its finished timings
    frames = list(by.values())[1:-1]
    lengths = collections.Counter(int(r['vblanks']) for r in frames)
    print(f'{path}: {len(frames)} frames, vblanks per frame {dict(sorted(lengths.items()))}')
    for k in ('state', 'cpu_end', 'gpu'):
        v = sorted(int(r[k]) for r in frames)
        print(f'  {k:8s} avg {sum(v) // len(v):7d}  p90 {v[len(v) * 9 // 10]:7d}  max {v[-1]:7d}'
              f'  ({100 * v[-1] // BUDGET}% of {BUDGET})')


if __name__ == '__main__':
    if sys.argv[1] == '--summary':
        for p in sys.argv[2:]:
            summary(p)
    else:
        record(int(sys.argv[1]), sys.argv[2], '--accurate' in sys.argv)
        summary(sys.argv[2])
