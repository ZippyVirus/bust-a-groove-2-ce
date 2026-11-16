"""BAG1 USA on the Robo-Z task DuckStation (2386): python b1r.py step...  (steps as kittyn1 b1nav.py, plus
r<ADDR>:<N> read RAM, bp<ADDR> set exec breakpoint, c continue, regs print registers, wbp wait for pause)"""
import os, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2386/mcp'
sys.path.insert(0, str(Path('C:/workspace/kittyn1-port-20261113/notes/gaso_port/runtime/bag1_jar')))
import b1
b1.CUE = Path('C:/Bust a Groove 2 CE/roms/Bust A Groove (USA)/Bust A Groove (USA).cue')
def run(steps):
    for k in steps:
        if k == 'boot': b1.boot()
        elif k[0] == 'w' and k[1:].replace('.', '').isdigit(): time.sleep(float(k[1:]))
        elif k.startswith('r') and ':' in k:
            a, n = k[1:].split(':'); print(k, b1.raw(int(a, 16), int(n, 0)).hex())
        elif k.startswith('bp') and k != 'bpclear': print(b1.call('breakpoint', action='add', address='0x'+k[2:], type='execute'))
        elif k == 'bpclear': b1.call('breakpoint', action='clear')
        elif k == 'c': b1.call('continue')
        elif k == 'regs': print(b1.call('read_registers'))
        elif k == 'st': print(b1.call('get_status'))
        elif k[0] == 's' and len(k) > 1 and k[1:2].isalnum() and not k.isupper(): print(b1.shot(k[1:], HERE/'shots'))
        else:
            key, _, slot = k.partition('@'); b1.tap(key, .5, slot=int(slot) if slot else 0)
if __name__ == '__main__': run(sys.argv[1:])
