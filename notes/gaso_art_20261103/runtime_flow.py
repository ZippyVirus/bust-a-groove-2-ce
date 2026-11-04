"""After select: ordinary 1P campaign load as Gas-O, and the VS stage-select portrait reload (MCP 2347)."""
import os, sys, json, struct, time
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2347/mcp')
sys.path.insert(0, str(ROOT/'notes/css_variants_20261101/runtime'))
sys.path.insert(0, str(ROOT/'tools'))
from css import *
import select_variants as sv
HERE = Path(__file__).resolve().parent
shots = HERE/'shots'; G = sv.gaso_portrait(); log = []
def vram_ok(side):
    d = rt(0x800A2900+48*side, 48); x, y, w, h = struct.unpack_from('<4h', d, 32); px, py = struct.unpack_from('<2h', d, 40)
    c = Path(call('read_vram_region', x=x, y=y, width=w, height=h, format='raw')['output_path']).read_bytes()
    p = Path(call('read_vram_region', x=px, y=py, width=76, height=240, format='raw')['output_path']).read_bytes()
    return c == G[20:532] and p == G[544:]
def note(name, **kw):
    e = dict(name=name, state=read(STATE), packed=hex(read(PACKED, 2)), shot=str(shot(name, shots)), **kw); log.append(e); print(e, flush=True)
boot(speed=2)
one_player(); choose(21); tap('Cross', 1.2); tap('Cross', 1.5); note('1p_decided')
seen = []
for i in range(5):
    v = read(STATE)
    if not seen or seen[-1] != v:
        seen.append(v); time.sleep(1.5); note(f'1p_state_{len(seen)}_{v}')
    if i % 5 == 4: tap('Cross', .3)
    time.sleep(1)
time.sleep(4); note('1p_final', states=seen)
boot(speed=2)
two_player(); choose(21, 0); choose(21, 1); time.sleep(.5); note('vs_select', p1=vram_ok(0), p2=vram_ok(1))
tap('Cross', 1); tap('Cross', 1)
note('vs_p1_decided', p1=vram_ok(0))
call('set_speed', speed=1)
(HERE/'runtime_flow.json').write_text(json.dumps(log, indent=1))

# VS: P1 is decided above; finish both sides into stage select, where the native screen reloads portraits.
tap('Cross', 1, slot=1); tap('Cross', 1.5, slot=1); time.sleep(2)
note('vs_stage_select', p1=vram_ok(0), p2=vram_ok(1))
(HERE/'runtime_flow.json').write_text(json.dumps(log, indent=1))
