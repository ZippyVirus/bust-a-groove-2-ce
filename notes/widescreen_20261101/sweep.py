"""Stage sweep on the private emulator (2352): from the Options main page, DEBUG > STAGE SELECT,
Heat vs Comet (P1 CPU level set beforehand so the match plays itself), stage = RIGHTS steps
right of HEAT. Samples frames at 4x into shots/stage_<name>_NN.png and a contact sheet.
Usage: python sweep.py NAME RIGHTS [NAME RIGHTS ...]
"""
import json
import shutil
import sys
import time
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools'))
from duckstation_http import NativeMCP  # noqa: E402

SHOTS = Path(__file__).resolve().parent / 'shots'
SHOTS.mkdir(exist_ok=True)
SAMPLES, GAP = 10, 800           # frames between samples (game frames at 60 Hz)


def text(r):
    return next(c['text'] for c in r['content'] if c['type'] == 'text')


def keys(m, spec):
    seq, total = [], 0
    for step in spec.split():
        b, n = step.split(':')
        seq.append({'buttons': [] if b == '-' else [b], 'duration_frames': int(n)})
        total += int(n)
    m.call('input_sequence', {'slot': 0, 'sequence': seq})
    time.sleep(total / 60 + 0.4)


def shot(m, name):
    r = json.loads(text(m.call('take_screenshot', {})))
    time.sleep(0.3)
    dst = SHOTS / f'{name}.png'
    shutil.copy(r['path'], dst)
    return dst


def make_sheet(name, files):
    """2 x 4 sheet; tiles keep the capture's aspect (the emulator window can be resized)."""
    ims = [Image.open(f) for f in files]
    w, h = 400, round(400 * ims[0].height / ims[0].width)
    sheet = Image.new('RGB', (2 * w, 4 * h))
    for i, im in enumerate(ims):
        sheet.paste(im.resize((w, h)), ((i % 2) * w, (i // 2) * h))
    sheet.save(SHOTS / f'sheet_{name}.png')


def stage(m, name, rights):
    shot(m, f'stage_{name}_pre')
    if rights >= 0:
        keys(m, 'Down:10 -:15 Down:10 -:15 Down:10 -:15 Down:10 -:40 Cross:15 -:240 Cross:15 -:420 '
                'Cross:15 -:200 Cross:15 -:200 Cross:15 -:200 Cross:15 -:300 '
                + 'Right:10 -:40 ' * rights + '-:30')
    else:                                       # already on the stage picker: move only
        keys(m, 'Right:10 -:40 ' * -rights + '-:30')
    shot(m, f'stage_{name}_pick')
    keys(m, 'Cross:15 -:30')
    m.call('set_speed', {'speed': 4})
    files = []
    try:
        for i in range(SAMPLES):
            time.sleep(GAP / 60 / 4)
            files.append(shot(m, f'stage_{name}_{i:02d}'))
        time.sleep(max(0, 12000 - SAMPLES * GAP) / 60 / 4)                 # rest of the song, results, back to Options
    finally:
        m.call('set_speed', {'speed': 1})
    time.sleep(3)
    make_sheet(name, files[1:9])
    print(name, 'done')


with NativeMCP('http://127.0.0.1:2352/mcp', timeout=60) as mcp:
    args = sys.argv[1:]
    if args and args[0].startswith('--samples='):
        SAMPLES, GAP = map(int, args.pop(0)[10:].split(','))
    for k in range(0, len(args), 2):
        stage(mcp, args[k], int(args[k + 1]))
