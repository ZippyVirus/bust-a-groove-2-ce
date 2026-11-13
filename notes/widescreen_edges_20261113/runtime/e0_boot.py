"""E0: own DuckStation on 2348, reference candidate copy, WIDESCREEN on, Debug Stage Select slot N, P1 CPU 80."""
import os, sys
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2348/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE', 'C:/Bust a Groove 2 CE/BAG2_build/tests/ws-edges-ref')
from pathlib import Path
MY = Path(__file__).resolve().parent; HERE = MY
sys.path[:0] = [str(MY.parents[1]/'gaso_port/runtime'), str(MY.parents[1]/'integration_widescreen_20261101')]
import drv
from drv import *
SHOTS = MY/'shots'
FLAG = 0x8005495D
def ws_flag(): return bytes.fromhex(call('read_memory', address=hex(FLAG), size=1)['data'])[0]
def set_ws(on):
    v = ws_flag(); v = (v | 0x80) if on else (v & 0x7f)
    call('write_memory', address=hex(FLAG), data=f'{v:02x}')
def debug_stage_id(stage, obj=None, p1_cpu=80, p2_cpu=None):
    """debug_stage() but the ring is walked until the previewed stage id (80096F59) is `stage`."""
    options()
    for _ in range(4): tap('Down', .15)
    tap('Cross', .8); assert read(0x8009E58C, 1) == 3
    if p1_cpu is not None: cpu_level(0, p1_cpu)
    if p2_cpu is not None: cpu_level(1, p2_cpu)
    options_row(0); tap('Cross', 1); wait(0x8005E7B4, 13); time.sleep(1)
    if obj is not None: choose(obj)
    for _ in range(10):
        if read(0x80096CBC) == 3: break
        tap('Cross', .8)
    else: raise RuntimeError('debug picker did not reach the stage choice')
    for _ in range(25):
        if read(0x80096F59, 1) == stage: break
        tap('Right', .35)
    assert read(0x80096F59, 1) == stage, read(0x80096F59, 1)
    tap('Cross', .3)
def start(stage, ws=True, obj=None):
    boot()
    set_ws(ws)   # the option bit, set in RAM (the Options row does the same; see notes)
    debug_stage_id(stage, obj=obj)
if __name__ == '__main__':
    start(int(sys.argv[1]))
    print('state', state(), 'stage', read(0x8005FB56, 2))
