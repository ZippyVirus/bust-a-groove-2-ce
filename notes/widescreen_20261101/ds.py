"""Drive this task's private DuckStation (port 2352 by default; BAG2_build/tests/widescreen/runtime).

    python ds.py boot                 cold-boot the widescreen test image
    python ds.py shot NAME            screenshot -> notes/widescreen_20261101/shots/NAME.png
    python ds.py keys "Start:20 -:60 Cross:20 ..."   button:frames steps ('-' = none), waits for the end
    python ds.py read ADDR SIZE       hex dump
    python ds.py status
Never points at 2346 (the shared candidate client).
"""
import json
import shutil
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
from duckstation_http import NativeMCP  # noqa: E402

URL = 'http://127.0.0.1:2352/mcp'
IMAGE = ROOT / 'BAG2_build/tests/widescreen/image/BAG2CE_USA.cue'
SHOTS = Path(__file__).resolve().parent / 'shots'


def text(result):
    return next(c['text'] for c in result['content'] if c['type'] == 'text')


def main(argv):
    cmd = argv[0]
    with NativeMCP(URL, timeout=60) as m:
        if cmd == 'boot':
            print(text(m.call('boot_game', {'path': str(IMAGE)})))
        elif cmd == 'status':
            print(text(m.call('get_status', {})))
        elif cmd == 'shot':
            r = json.loads(text(m.call('take_screenshot', {})))
            SHOTS.mkdir(exist_ok=True)
            dst = SHOTS / f'{argv[1]}.png'
            for _ in range(20):
                try:
                    shutil.copy(r['path'], dst)
                    break
                except OSError:
                    time.sleep(0.2)
            print(dst)
        elif cmd == 'keys':
            seq, total = [], 0
            for step in argv[1].split():
                b, n = step.split(':')
                seq.append({'buttons': [] if b == '-' else b.split('+'), 'duration_frames': int(n)})
                total += int(n)
            print(text(m.call('input_sequence', {'slot': 0, 'sequence': seq})))
            time.sleep(total / 60 + 0.5)
        elif cmd == 'read':
            print(text(m.call('read_memory', {'address': argv[1], 'size': int(argv[2])})))
        elif cmd == 'write':
            print(text(m.call('write_memory', {'address': argv[1], 'data': argv[2]})))
        elif cmd == 'call':                       # call TOOL '{"json": "arguments"}'
            print(text(m.call(argv[1], json.loads(argv[2]) if len(argv) > 2 else {})))


if __name__ == '__main__':
    main(sys.argv[1:])
