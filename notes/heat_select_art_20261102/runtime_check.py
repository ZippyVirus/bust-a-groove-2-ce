"""Cold-boot portrait regression on this task's explicit MCP endpoint."""
import os
import sys
import json
import struct
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2347/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT/'BAG2_build/tests/heat-css'))
sys.path.insert(0, str(ROOT/'notes/css_variants_20261101/runtime'))
from css import *
import drv
HERE = Path(__file__).resolve().parent
results = []
shots = HERE/'shots'
shots.mkdir(exist_ok=True)

def verify(name, side, blank=False, heat=False):
    time.sleep(.3)
    desc = rt(0x800A2900+48*side, 48)
    x,y,w,h = struct.unpack_from('<4h', desc, 32)
    r = call('read_vram_region', x=x, y=y, width=w, height=h, format='raw')
    clut = Path(r['output_path']).read_bytes()
    if blank:
        assert clut == bytes(512), (name, sum(bool(v) for v in clut))
    elif heat:
        import select_variants
        expected = select_variants.heat_portrait()
        assert clut == expected[20:532], name
        px,py,pw,ph = struct.unpack_from('<4h', desc, 40)
        pixels = call('read_vram_region', x=px, y=py, width=76, height=240, format='raw')
        assert Path(pixels['output_path']).read_bytes() == expected[544:], name+' pixels/alignment'
    else:
        assert any(clut), name
    path = shot(name, shots)
    results.append(dict(name=name, side=side, blank=blank, heat=heat, screenshot=str(path)))
    print('PASS', name, flush=True)

if len(sys.argv) == 1:
    boot(speed=2)
    one_player()
    choose(0)
    verify('heat_01', 0, heat=True)
    for n in range(2,5):
        tap('R1', .8)
        verify('heat_0'+str(n), 0, heat=True)
    for obj,name in ((19,'hamm'),(20,'pinky'),(21,'gaso'),(18,'frida'),(22,'burger_dog')):
        choose(obj)
        verify(name, 0, blank=obj in (19,20,21))
        tap('R1', .8)
        verify(name+'_alt', 0, blank=obj in (19,20,21))

boot(speed=2)
two_player()
choose(0, 0)
choose(21, 1)
verify('two_heat', 0, heat=True)
verify('two_gaso', 1, blank=True)
for obj,name in ((19,'hamm'),(20,'pinky')):
    choose(obj, 1)
    verify('two_'+name, 1, blank=True)
choose(0, 1)
verify('two_heat_restored', 1, heat=True)
call('set_speed', speed=1)
(HERE/'runtime_results.json').write_text(json.dumps(dict(endpoint=drv.URL,image=str(drv.CUE),checks=results),indent=2))
print('ALL PASS',len(results),flush=True)
