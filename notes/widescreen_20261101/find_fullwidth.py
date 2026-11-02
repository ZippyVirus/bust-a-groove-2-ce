"""Break at Game_Main's PutDispEnv call (8001EAC8, before the widescreen HUD pass) for up to
N frames on the private emulator, walk the finished top ordering table and print primitives
whose x extent covers the whole 512-dot screen (fades/flashes). Usage: find_fullwidth.py N"""
import json
import struct
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools'))
from duckstation_http import NativeMCP  # noqa: E402

N = int(sys.argv[1])
OT_TOP = 0x80070314


def data(r):
    return json.loads(next(c['text'] for c in r['content'] if c['type'] == 'text'))


def sx(w):
    v = w & 0x7FF
    return v - 0x800 if v & 0x400 else v


with NativeMCP('http://127.0.0.1:2352/mcp', timeout=60) as m:
    bp = {'type': 'execute', 'address': '0x8001EAC8'}
    m.call('breakpoint', {'action': 'add', **bp})
    found = 0
    try:
        for f in range(N):
            while data(m.call('wait_for_pause', {})).get('status') == 'running':
                time.sleep(0.02)
            path = str(Path(__file__).resolve().parent / 'shots' / 'ram.bin')
            m.call('read_memory', {'address': '0x80000000', 'size': 0x200000, 'path': path})
            ram = Path(path).read_bytes()
            w = lambda a: struct.unpack_from('<I', ram, a & 0x1FFFFF)[0]
            tag = w(OT_TOP) + 12
            while True:
                n = w(tag) >> 24
                words = [w(tag + 4 + 4 * i) for i in range(n)]
                i = 0
                while i < n:
                    cmd = words[i] >> 24
                    xs, ln = [], 1
                    if 0x20 <= cmd < 0x40:
                        k, step = (4 if cmd & 8 else 3), 1 + ((cmd >> 2) & 1) + ((cmd >> 4) & 1)
                        xs = [sx(words[i + 1 + j * step]) for j in range(k) if i + 1 + j * step < n]
                        ln = 1 + k * step - ((cmd >> 4) & 1)
                    elif 0x60 <= cmd < 0x80:
                        tex = (cmd >> 2) & 1
                        ln = 2 + tex + (0 if cmd & 0x18 else 1)
                        if not cmd & 0x18 and i + 2 + tex < n:
                            x = sx(words[i + 1])
                            xs = [x, x + (words[i + 2 + tex] & 0x3FF)]
                    if xs and min(xs) <= 0 and max(xs) >= 511:
                        found += 1
                        print(f'frame {f} tag {tag:08X} cmd {cmd:02X} x {xs}',
                              ' '.join(f'{x:08X}' for x in words[i:i + ln]))
                    i += ln
                nxt = w(tag) & 0xFFFFFF
                if nxt == 0xFFFFFF:
                    break
                tag = nxt | 0x80000000
            m.call('continue', {})
            if found >= 6:
                break
    finally:
        m.call('breakpoint', {'action': 'remove', **bp})
        m.call('continue', {})
print('found', found)
