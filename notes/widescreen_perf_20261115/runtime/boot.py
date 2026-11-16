"""Task emulators, Debug Stage Select by stage id, P1 CPU 80.
  A (default): MCP 2420, portable C:/workspace/ds_ws_perf_20261115
  B (env WSPERF_B=1): MCP 2421, portable C:/workspace/ds_ws_perf_b_20261115, so a test image can run beside an audit
Image: env BAG2CE_CANDIDATE (default the reference copy of the 2026-11-15 candidate)."""
import os, sys, time
PORT, DS = (2421, 'C:/workspace/ds_ws_perf_b_20261115') if os.environ.get('WSPERF_B') else (2420, 'C:/workspace/ds_ws_perf_20261115')
os.environ['DUCKSTATION_MCP_URL'] = f'http://127.0.0.1:{PORT}/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE', 'C:/Bust a Groove 2 CE/BAG2_build/tests/ws-perf-ref')
from pathlib import Path
MY = Path(__file__).resolve().parent
sys.path[:0] = [str(MY.parents[1]/'gaso_port/runtime')]
import drv
from drv import *
FLAG = 0x8005495D          # expanded save +0x91 (linked address), bit 7 = WIDESCREEN


def ensure_emulator():
    """The task emulator died once between runs (2026-11-15, during shutdown/boot); relaunch it when its port is closed."""
    import socket, subprocess
    try:
        socket.create_connection(('127.0.0.1', PORT), timeout=1).close(); return
    except OSError:
        pass
    exe = DS + '/duckstation-qt-x64-ReleaseLTCG.exe'
    subprocess.Popen([exe], cwd=DS, creationflags=0x00000008 | 0x00000200)
    for _ in range(60):
        time.sleep(.5)
        try:
            socket.create_connection(('127.0.0.1', PORT), timeout=1).close(); break
        except OSError:
            pass
    else:
        raise RuntimeError('emulator did not start')
    time.sleep(3); drv._session.clear()


def set_ws(on):
    v = rt(FLAG, 1)[0]
    v = (v | 0x80) if on else (v & 0x7f)
    call('write_memory', address=hex(FLAG), data=f'{v:02x}')


def debug_stage_id(stage, obj=None, p1_cpu=80, p2_cpu=None):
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
    for _ in range(30):
        if read(0x80096F59, 1) == stage: break
        tap('Right', .35)
    assert read(0x80096F59, 1) == stage, read(0x80096F59, 1)
    tap('Cross', .3)


def start(stage, ws=True, obj=None, p2_cpu=None):
    ensure_emulator()
    boot()
    set_ws(ws)
    debug_stage_id(stage, obj=obj, p2_cpu=p2_cpu)
    call('set_speed', speed=2); call('continue')
    while not read(0x8005FC06, 1): time.sleep(.3)      # match running
    set_ws(ws)
