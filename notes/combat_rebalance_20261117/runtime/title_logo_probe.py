"""Title screen: the re-imported COMMUNITY EDITION strip (NEW CE 2026-11-26, tools/build_title_logo.py smooth_art()).
Cold boot of the harness disc; a screenshot every second for up to 40 s while the title comes up (no input), until
the title state (g_GameState 8005E7B4 = 1 or 2) has shown for 4 s. Writes title_logo_<n>.png and title_logo.json.

    python title_logo_probe.py
"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
drv = T.drv
out = dict(disc=T.ENV['disc'], shots=[])
try:
    drv.boot(speed=1)
    t0 = time.monotonic()
    while time.monotonic() - t0 < 40:
        st = drv.read(0x8005E7B4)
        p = drv.shot(f'title_logo_{len(out["shots"]):02d}', HERE)
        out['shots'].append(dict(t=round(time.monotonic() - t0, 1), state=st, file=Path(p).name))
        print(out['shots'][-1], flush=True)
        time.sleep(1)
finally:
    (HERE / 'title_logo.json').write_text(json.dumps(out, indent=1))
