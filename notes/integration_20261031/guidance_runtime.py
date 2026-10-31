"""Fresh combined-candidate checks, using the completed guidance harness."""
import hashlib
import json
from pathlib import Path
import sys
import time

ROOT = Path(__file__).resolve().parents[2]
OUT = Path(__file__).resolve().parent / 'guidance'
OUT.mkdir(exist_ok=True)
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'notes/four_beat_guidance_20261030/candidate'))
import runtime
import trace_play
runtime.OUT = OUT
trace_play.OUT = OUT

summaries = {}
with runtime.NativeMCP('http://127.0.0.1:2346/mcp') as client:
    h = runtime.Harness(client)
    for name, mode, kwargs in [
        ('normal', 0, {}), ('easy', 2, {}), ('mix', 1, {}),
        ('two_mixed', (0, 1), dict(two=True, stage_moves=('Right',))),
        ('practice', 0, dict(practice=True)),
        ('gaso_vs', (0, 2), dict(two=True, character_moves=('Down',)*5+('Right',))),
    ]:
        if len(sys.argv) > 1 and name not in sys.argv[1:]:
            continue
        h.cold_boot(mode, **kwargs)
        if name == 'gaso_vs':
            assert h.v(0x8005FB90, 1) == 22, 'Gas-O not selected'
        rows = h.capture(name, cycles=4 if kwargs.get('two') else 3)
        verified = h.verify(name)
        verified['actual_dancers'] = list(h.raw(runtime.linked(0x8005FB90), 8))
        sides = [0, 1] if kwargs.get('two') else [0]
        coverage = {}
        for side in sides:
            data = [row for row in rows if row['side'] == side]
            assert len(data) >= 20, (name, side, len(data))
            selected = mode[side] if isinstance(mode, tuple) else mode
            assert all(row['modes'][side] == selected for row in data)
            assert all(row['human'][side] == 1 for row in data)
            fills = [row['fill'] for row in data]
            if selected == 1:
                assert max(fills) == 0
            else:
                assert max(fills) > min(fills)
            coverage[side] = dict(samples=len(data), mode=selected, min_fill=min(fills), max_fill=max(fills))
        summaries[name] = dict(coverage=coverage, verified=verified)
        print(name, json.dumps(coverage), flush=True)
        if name == 'normal':
            trace_play.run('inputs', 0, [('just', 2), ('miss', None)], client=client)
            summaries['inputs'] = h.verify('inputs')
    h.call('set_speed', speed=1)
    h.call('continue')
    time.sleep(1)
    summaries['status'] = h.call('get_status', detail='full')
    (OUT / 'summary.json').write_text(json.dumps(summaries, indent=2) + '\n')
print('Combined guidance routes passed', flush=True)
