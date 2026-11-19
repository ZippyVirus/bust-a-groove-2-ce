"""Runtime helpers for the SOUNDTRACK matrix (own DuckStation, real pad input, cold boots only; no save states).

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2471/mcp
    set BAG2CE_CANDIDATE=<build folder>
    python -c "import st; ..."   (from this folder) or the case scripts beside it

Addresses are Studio/retail ones; drv.read relinks them through the build's executable. Package fields are read at
their runtime addresses (row 212, not relinked).
"""
import json, subprocess, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
ROOT = ME.parents[2]
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
sys.path.insert(0, str(ROOT / 'tools'))
from drv import *          # noqa: F401,F403
import drv

STATE, MARKER, SUBMENU, MAIN_ROW, SOUND_ROW = 0x8005E7B4, 0x8002ED48, 0x80191AB8, 0x80191AD5, 0x80191AD6
XA = 0x8008A350
SONG_RAM = 0x80061DA0          # linked (runtime) address: [0] merge, [1] key+1, [2] chosen, [4] marker, [5+slot]
PKG = 0x800E60C0               # SoundtrackPackage: magic, frame, offered, card, open
SHOTS = ME / 'shots'


def package_symbols():
    """{name: address} of the select package build (BAG2_build/generated/select_soundtrack/select_soundtrack.elf)."""
    from ce_c_functions import toolchain
    nm = str(toolchain()['gcc']).replace('gcc.exe', 'nm.exe')
    elf = ROOT / 'BAG2_build/generated/select_soundtrack/select_soundtrack.elf'
    out = subprocess.run([nm, str(elf)], capture_output=True, text=True, check=True).stdout
    return {p[2]: int(p[0], 16) & 0xFFFFFFFF for p in (l.split() for l in out.splitlines()) if len(p) == 3}


SYM = package_symbols()
ST = SYM.get('st')
FIELDS = ['ui', 't', 'list', 'inited', 'saved', 'bar_t', 'start_t', 'repeat', 'hold', 'focus', 'preview', 'pos',
          'marquee', 'marquee_wait', 'value']


def st_state():
    b = rt(ST, 4 * len(FIELDS))
    vals = [int.from_bytes(b[4 * i:4 * i + 4], 'little', signed=True) for i in range(len(FIELDS))]
    return dict(zip(FIELDS, vals))


def card():
    return rt(PKG + 12, 2)


def song_ram():
    return rt(SONG_RAM, 56)


def snap(name):
    SHOTS.mkdir(exist_ok=True)
    return shot(name, SHOTS)


def to_sound_options(main_row):
    """From the title: Options, main row `main_row` (SOUND OPTION), Cross."""
    options()
    options_row(main_row)
    tap('Cross', 1.2)
    assert read(SUBMENU, 1) == 1, read(SUBMENU, 1)


def sound_row(n):
    for _ in range(8):
        if read(SOUND_ROW, 1) == n:
            return
        tap('Down', .25)
    raise RuntimeError(('sound row', n, read(SOUND_ROW, 1)))


def open_soundtrack():
    sound_row(2)
    tap('Cross', .2)
    wait(STATE, 13, 30)
    time.sleep(2)
    assert read(MARKER, 1) == 5, read(MARKER, 1)


def log(results, name, **kv):
    results[name] = kv
    print(name, json.dumps(kv))
