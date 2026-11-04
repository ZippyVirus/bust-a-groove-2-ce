"""Cold-boot Gas-O portrait check on this task's own DuckStation (MCP 2347), both players."""
import os, sys, json, struct, time
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
HERE = Path(os.environ.get('GASO_ART_OUTPUT',str(Path(__file__).resolve().parent)))
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2347/mcp')
sys.path.insert(0, str(ROOT/'notes/css_variants_20261101/runtime'))
sys.path.insert(0, str(ROOT/'tools'))
from css import *
import drv
import select_variants as sv
HERE = Path(os.environ.get('GASO_ART_OUTPUT',str(Path(__file__).resolve().parent)))
shots = HERE/'shots'; shots.mkdir(exist_ok=True)
GASO, HEAT = sv.gaso_portrait(), sv.heat_portrait()
results = []

def verify(name, side, tim=None, blank=False):
    time.sleep(.4)
    desc = rt(0x800A2900+48*side, 48)
    x, y, w, h = struct.unpack_from('<4h', desc, 32)
    clut = Path(call('read_vram_region', x=x, y=y, width=w, height=h, format='raw')['output_path']).read_bytes()
    if blank:
        assert clut == bytes(512), name
    elif tim:
        assert clut == tim[20:532], name+' clut'
        px, py = struct.unpack_from('<2h', desc, 40)
        pix = Path(call('read_vram_region', x=px, y=py, width=76, height=240, format='raw')['output_path']).read_bytes()
        assert pix == tim[544:], name+' pixels'
    else:
        assert any(clut), name
    results.append(dict(name=name, side=side, screenshot=str(shot(name, shots))))
    print('PASS', name, flush=True)

boot(speed=2)
print('mounted', call('get_disc_info')['media_path'], flush=True)
one_player()
choose(21); verify('gaso_01', 0, GASO)
tap('R1', .8); verify('gaso_02', 0, GASO)
choose(0); verify('heat_after_gaso', 0, HEAT)
choose(20); verify('pinky_blank_after_heat', 0, blank=True)
choose(21); verify('gaso_after_blank', 0, GASO)
choose(18); verify('frida_after_gaso', 0)
choose(21); verify('gaso_after_frida', 0, GASO)
boot(speed=2)
two_player()
choose(21, 0); choose(21, 1)
verify('two_p1_gaso', 0, GASO); verify('two_p2_gaso', 1, GASO)
choose(0, 1); verify('two_p2_heat', 1, HEAT); verify('two_p1_gaso_kept', 0, GASO)
choose(21, 1); verify('two_p2_gaso_back', 1, GASO)
call('set_speed', speed=1)
(HERE/'runtime_results.json').write_text(json.dumps(dict(endpoint=drv.URL, image=str(drv.CUE), checks=results), indent=2))
print('ALL PASS', len(results), flush=True)
