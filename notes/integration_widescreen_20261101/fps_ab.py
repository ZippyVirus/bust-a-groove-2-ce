"""WIDESCREEN frame-time A/B inside one running match (shared client 2346, on the candidate).

Alternates the setting bit (RAM only, test use; g_Save+0x91 bit 7 at 8005495D) every WINDOW
vblanks and records the game's own frame timers (see tools/frame_profile.py on a553de4):
cpu = frame start -> end of the game-state function, which includes CE_WsPutDispEnv's HUD pass.
An execute breakpoint that is never hit forces DuckStation's debug interpreter, which charges
I-cache misses (closer to hardware than the recompiler). The original bit is restored.
Usage: python fps_ab.py WINDOW ROUNDS out.json
"""
import json
import statistics
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools'))
from duckstation_http import NativeMCP  # noqa: E402

URL = 'http://127.0.0.1:2346/mcp'
SHIFT = 0x14A0
CPU_END, VBLANKS, FRAME = 0x8005E6A8 + SHIFT, 0x8005E6BC + SHIFT, 0x8005E6C4 + SHIFT
FLAGS = 0x8005495D
BUDGET = 141_500
DUMMY = '0x80010000'


def data(r):
    return json.loads(next(c['text'] for c in r['content'] if c['type'] == 'text'))


def read(m, a, n):
    return bytes.fromhex(data(m.call('read_memory', {'address': hex(a), 'size': n}))['data'])


window, rounds, out = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3]
samples = {'off': [], 'on': []}
with NativeMCP(URL, timeout=60) as m:
    orig = read(m, FLAGS, 1)[0]
    m.call('breakpoint', {'action': 'add', 'type': 'execute', 'address': DUMMY})
    try:
        for r in range(rounds):
            for mode in ('off', 'on'):
                v = (orig & 0x7F) | (0x80 if mode == 'on' else 0)
                m.call('write_memory', {'address': hex(FLAGS), 'data': f'{v:02x}'})
                last = None
                for _ in range(window):
                    m.call('frame_step', {})
                    b = read(m, CPU_END, FRAME + 4 - CPU_END)
                    frame = struct.unpack_from('<i', b, FRAME - CPU_END)[0]
                    if frame != last and last is not None:
                        samples[mode].append(dict(
                            cpu=struct.unpack_from('<i', b, 0)[0],
                            vblanks=struct.unpack_from('<i', b, VBLANKS - CPU_END)[0]))
                    last = frame
    finally:
        m.call('write_memory', {'address': hex(FLAGS), 'data': f'{orig:02x}'})
        m.call('breakpoint', {'action': 'remove', 'type': 'execute', 'address': DUMMY})
        m.call('continue', {})

report = {}
for mode, rows in samples.items():
    cpu = [r['cpu'] for r in rows if 0 < r['cpu'] < 10 * BUDGET]
    slow = sum(1 for r in rows if r['vblanks'] >= 3)
    report[mode] = dict(frames=len(rows), cpu_mean=round(statistics.mean(cpu)),
                        cpu_p95=sorted(cpu)[int(len(cpu) * 0.95)], cpu_max=max(cpu),
                        over_budget=sum(1 for c in cpu if c > BUDGET), slow_frames=slow,
                        slow_pct=round(100 * slow / max(1, len(rows)), 1))
Path(out).write_text(json.dumps(dict(window=window, rounds=rounds, report=report, samples=samples), indent=1))
print(json.dumps(report, indent=1))
