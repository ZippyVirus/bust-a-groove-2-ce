"""Boot a real Comet's-stage match on the candidate, then alternate WIDESCREEN inside it with fps_ab.py."""
import json, subprocess, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[1]; OUT = HERE/'ws'
sys.path[:0] = [str(ROOT/'tools'), str(ROOT/'notes/four_beat_guidance_20261030/candidate')]
import mcp_client, runtime
runtime.OUT = OUT; runtime.IMAGE = ROOT/'BAG2_build/candidate'
with mcp_client.NativeMCP('http://127.0.0.1:2346/mcp') as c:
    h = runtime.Harness(c)
    for attempt in range(9):
        fallback = attempt == 8
        if fallback: h.cold_boot((0, 0), two=True, stage_moves=('Right',))
        else: h.cold_boot(0)
        if h.state()['stage'] == 2 or fallback: break
    h.call('continue'); end = time.monotonic()+50
    while not h.v(0x8005FC06, 1):
        assert time.monotonic() < end; time.sleep(.05)
    time.sleep(3); h.call('pause'); st = h.state(); print('stage', st['stage'], 'attempt', attempt, 'route', '2P idle' if fallback else '1P vs CPU', flush=True); assert st['stage'] == 2, st['stage']
rc = subprocess.run([sys.executable, str(HERE/'fps_ab.py'), sys.argv[1], sys.argv[2], str(OUT/'fps_ab.json')], cwd=ROOT).returncode
sys.exit(rc)
