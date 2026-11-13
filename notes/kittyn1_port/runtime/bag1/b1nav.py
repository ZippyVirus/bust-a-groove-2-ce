"""BAG1 USA on the Kitty-N task DuckStation (2382), for the stage comparison (2026-11-13): python b1nav.py [boot] step...
A step is KEY, KEY@2 (pad slot 2), w<seconds> or s<name> (screenshot shots/<name>.png). Reuses the Gas-O BAG1 driver
(notes/gaso_port/runtime/bag1_jar/b1.py). Real pad input, no RAM writes."""
import os, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2382/mcp'
sys.path.insert(0, str(HERE.parents[2] / 'gaso_port/runtime/bag1_jar'))
import b1
b1.CUE = HERE.parents[3] / 'roms/Bust A Groove (USA)/Bust A Groove (USA).cue'
(HERE / 'shots').mkdir(exist_ok=True)
for k in sys.argv[1:]:
    if k == 'boot':
        b1.boot()
    elif k[0] == 'w' and k[1:].replace('.', '').isdigit():
        time.sleep(float(k[1:]))
    elif k[0] == 's' and len(k) > 1 and k[1:2].isalnum() and not k.isupper():
        print(b1.shot(k[1:], HERE / 'shots'))
    else:
        key, _, slot = k.partition('@')
        b1.tap(key, .5, slot=int(slot) if slot else 0)
