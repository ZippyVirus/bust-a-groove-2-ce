"""Sample screenshots from the private emulator at an emulation speed.
Usage: python sample.py PREFIX COUNT FRAMES_BETWEEN [SPEED]"""
import json
import shutil
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools'))
from duckstation_http import NativeMCP  # noqa: E402

prefix, count, gap = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
speed = float(sys.argv[4]) if len(sys.argv) > 4 else 1
shots = Path(__file__).resolve().parent / 'shots'
shots.mkdir(exist_ok=True)
with NativeMCP('http://127.0.0.1:2352/mcp', timeout=60) as m:
    m.call('set_speed', {'speed': speed})
    try:
        for i in range(count):
            time.sleep(gap / 60 / speed)
            r = json.loads(next(c['text'] for c in m.call('take_screenshot', {})['content'] if c['type'] == 'text'))
            time.sleep(0.3)
            shutil.copy(r['path'], shots / f'{prefix}_{i:02d}.png')
    finally:
        m.call('set_speed', {'speed': 1})
print('done')
