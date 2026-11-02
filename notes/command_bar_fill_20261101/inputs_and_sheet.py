"""Genuine controller regression (JUST, then a miss) on a cold boot, then contact sheets of real captures."""
import json, shutil, sys
from pathlib import Path
from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
OUT = HERE / 'evidence'
sys.path[:0] = [str(HERE), str(ROOT / 'tools'), str(ROOT / 'notes/four_beat_guidance_20261030')]
import mcp_client, runtime
import fill_runtime  # noqa: F401  (sets runtime.IMAGE/OUT)

# trace_play checks its receipt at the earlier task's relative path. Give it this image's receipt
# in this worktree's ignored build folder; nothing outside the worktree is read or written.
legacy = ROOT / 'BAG2_build/tests/four-beat-guidance'
legacy.mkdir(parents=True, exist_ok=True)
shutil.copy2(ROOT / 'BAG2_build/tests/command-bar-fill-fix/BUILD.json', legacy / 'BUILD.json')
import trace_play
trace_play.OUT = OUT

if 'sheet' not in sys.argv:
    with mcp_client.NativeMCP() as c:
        h = runtime.Harness(c)
        h.cold_boot(0)
        trace_play.run('inputs', 0, [('just', 2), ('miss', None)], client=c)
        print('verified', h.verify('inputs')['verified_bytes'])
        h.call('set_speed', speed=1)
        h.call('continue')

rows = ['begin', 'seg1', 'between', 'beat2', 'seg2', 'beat3', 'seg3', 'bounce', 'hold']
for name, side in (('normal', 0), ('normal', 1), ('easy', 1), ('mix', 0), ('two_normal', 1), ('gaso_vs', 0)):
    found = [(k, OUT / f'{name}_side{side}_{k}.png') for k in rows]
    found = [f for f in found if f[1].exists()]
    ims = [Image.open(p).convert('RGB') for _, p in found]
    W, H = ims[0].size
    box = (0, int(H * .42), W, int(H * .58))
    sheet = Image.new('RGB', (W, (box[3] - box[1]) * len(ims)))
    for i, m in enumerate(ims):
        sheet.paste(m.crop(box), (0, i * (box[3] - box[1])))
    sheet.save(OUT / f'sheet_{name}_side{side}.png')
    print('sheet', name, side, [k for k, _ in found])
