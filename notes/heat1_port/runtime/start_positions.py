"""Where both dancers really stand from the fly-in to the first beats, on a stage, task DuckStation 2351.

    python start_positions.py NAME RING_SLOT [P1_OBJECT]

Debug Stage Select with the cursor's opponent. Logs spawn +1524, permanent anchor +14B8, current +810,
actor scale +1514, the distance between the dancers, and the native clamp centre, per half second.
Read-only after the cold boot.
"""
import json, math, os, sys, time
from pathlib import Path
HERE1 = Path(__file__).resolve().parent
ROOT1 = HERE1.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2351/mcp'
os.environ['BAG2CE_CANDIDATE'] = os.environ.get('BAG2CE_CANDIDATE') or str(ROOT1 / 'BAG2_build/tests/heat1')
sys.path.insert(0, str(ROOT1 / 'notes/css_variants_20261101/runtime'))
from css import *  # noqa
import drv

NAME, SLOT = sys.argv[1], int(sys.argv[2])
OBJECT = int(sys.argv[3]) if len(sys.argv) > 3 else 0
OUT = HERE1 / 'positions'; OUT.mkdir(exist_ok=True)


def s(b, o):
    return int.from_bytes(b[o:o+4], 'little', signed=True)


def actor(a):
    head = rt(a + 4, 4)
    d = rt(a + 0x810, 12)
    e = rt(a + 0x14B8, 12)
    f = rt(a + 0x1514, 4)
    g = rt(a + 0x1524, 12)
    return dict(id=head[0], spawn=[s(g, 0), s(g, 8)], anchor=[s(e, 0), s(e, 8)], pos=[s(d, 0), s(d, 8)], scale=s(f, 0))


boot(speed=2)
drv.debug_stage(SLOT, OBJECT)
rows = []
t0 = time.monotonic()
shots = 0
while time.monotonic() - t0 < 42:
    if read(STATE) == 15:
        actors = [read(0x80060E30 + side*8) for side in (0, 1)]
        if all(a & 0x80000000 for a in actors):
            A, B = actor(actors[0]), actor(actors[1])
            rows.append(dict(t=round(time.monotonic()-t0, 1), beat=read(0x8005F7C0, 2, signed=True), a=A, b=B,
                             gap_anchor=B['anchor'][0]-A['anchor'][0], gap_pos=B['pos'][0]-A['pos'][0]))
            if shots < 3 and read(0x8005F7C0, 2, signed=True) >= shots*4:
                shot(f'{NAME}_{shots}', OUT); shots += 1
    time.sleep(.5)
result = dict(name=NAME, slot=SLOT, ids=[rows[0]['a']['id'], rows[0]['b']['id']] if rows else None,
              first=rows[0] if rows else None, last=rows[-1] if rows else None,
              min_gap_anchor=min(r['gap_anchor'] for r in rows) if rows else None,
              max_gap_anchor=max(r['gap_anchor'] for r in rows) if rows else None)
(OUT/f'{NAME}.json').write_text(json.dumps(dict(result=result, rows=rows), indent=1))
print(json.dumps(result)[:900])
