"""Tiny step driver: python step.py name cmd [cmd ...]; cmds: tap:Button[:side], wait:sec, boot, title, rd:addr:n,
save:slot, load:slot, vram:x:y:w:h:name.  Takes a screenshot <name>.png at the end."""
import os, sys, time
from pathlib import Path
OUT = Path(__file__).resolve().parent / os.environ.get('STEP_OUT', 'tv')
OUT.mkdir(exist_ok=True)
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2511/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE', r'C:\Bust a Groove 2 CE\BAG2_build\candidate')
sys.path.insert(0, r'C:\Bust a Groove 2 CE\.claude\worktrees\interesting-driscoll-d84118\notes\gaso_port\runtime')
import drv

name = sys.argv[1]
for c in sys.argv[2:]:
    p = c.split(':')
    if p[0] == 'tap':
        drv.tap(p[1], .5, int(p[2]) if len(p) > 2 else 0)
    elif p[0] == 'wait':
        time.sleep(float(p[1]))
    elif p[0] == 'boot':
        drv.boot(speed=2)
    elif p[0] == 'options':
        drv.options()
    elif p[0] == 'choose':
        drv.choose(int(p[1]), int(p[2]) if len(p) > 2 else 0)
    elif p[0] == 'title':
        for _ in range(8):
            if drv.state() == 7:
                break
            drv.tap('Triangle', 1)
    elif p[0] == 'row':
        drv.options_row(int(p[1]))
    elif p[0] == 'rd':
        print(p[1], drv.raw(int(p[1], 16), int(p[2])).hex(), flush=True)
    elif p[0] == 'wr':
        drv.write(int(p[1], 16), bytes.fromhex(p[2]))
    elif p[0] == 'state':
        print('state', drv.state(), flush=True)
    elif p[0] == 'save':
        print(drv.call('save_state', slot=int(p[1])), flush=True)
    elif p[0] == 'load':
        print(drv.call('load_state', slot=int(p[1])), flush=True)
    elif p[0] == 'vram':
        x, y, w, h = map(int, p[1:5])
        print(drv.call('read_vram_region', x=x, y=y, width=w, height=h, format='png',
                       output_path=str(OUT / f'{p[5]}.png')), flush=True)
    elif p[0] == 'tool':
        print(drv.call(p[1]), flush=True)
print(drv.shot(name, OUT), flush=True) if name != "-" else None
