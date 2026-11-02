"""Recheck both completed features on the combined candidate on private port 2351, test image."""
import importlib.util
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[2]
OUT = Path(__file__).resolve().parent / 'guidance'
OUT.mkdir(exist_ok=True)
sys.path[:0] = [str(Path(__file__).resolve().parent), str(ROOT/'tools'), str(ROOT/'notes/four_beat_guidance_20261030/candidate')]
import mcp_client
import runtime

def load(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    mod = importlib.util.module_from_spec(spec)
    sys.modules[name] = mod
    spec.loader.exec_module(mod)
    return mod

fill = load('combined_fill', ROOT/'notes/command_bar_fill_20261101/fill_runtime.py')
trace = load('combined_trace', ROOT/'notes/four_beat_guidance_20261030/trace_play.py')
fill.OUT = runtime.OUT = trace.OUT = OUT
runtime.IMAGE = ROOT/'BAG2_build/tests/integration-flash'
summary = {}
with mcp_client.NativeMCP('http://127.0.0.1:2351/mcp') as client:
    h = runtime.Harness(client)
    for name in sys.argv[1:] or list(fill.ROUTES):
        mode, kw = fill.ROUTES[name]
        h.cold_boot(mode, **kw)
        rows, shots = fill.capture(h, name, cycles=4 if kw.get('two') else 3)
        verified = h.verify(name)
        coverage = fill.summarize(rows, mode) if name != 'practice' else {'samples':len(rows)}
        if kw.get('two'):
            assert all(coverage[side]['human_flag'] == 1 for side in (0,1)), coverage
        summary[name] = dict(coverage=coverage, build=verified['build'], verified_bytes=verified['verified_bytes'], shots=shots)
        if name == 'normal':
            inputs = trace.run('inputs', 0, [('just',2),('miss',None)], client=client, image=runtime.IMAGE)
            assert inputs[0]['after']['score'] > inputs[0]['before']['score'], inputs
            assert inputs[1]['after']['score'] == inputs[0]['after']['score'], inputs
            summary['inputs'] = inputs
        (OUT/'summary.json').write_text(json.dumps(summary,indent=2)+'\n')
        print('PASS', name, json.dumps(summary[name]), flush=True)
    h.call('set_speed',speed=1)
    h.call('continue')
