"""Song title on a stage picked by stage id (DEBUG > STAGE SELECT ring byte 80096F59), e.g. Hiro (1G) stage 22.
    python title_stage.py 22   -> prints the titles_rt-style record; shots in song_title runtime/shots"""
import json, sys
from pathlib import Path
RT = Path(__file__).resolve().parents[2] / 'song_title_20261112/runtime'
sys.path.insert(0, str(RT))
import titles_rt as T
import drv

STAGE = int(sys.argv[1])
_read, _tap = drv.read, drv.tap
slot_of = {}


def debug_stage(slot, obj=None, p1_cpu=None, p2_cpu=None):
    """drv.debug_stage, but the ring stops on stage id STAGE; the ring index found is recorded."""
    real = drv.read
    def read(a, *k, **kw):
        if a == 0x80096F56:      # make drv's slot test mean "stage id == STAGE"
            return slot if real(0x80096F59, 1) == STAGE else -1
        return real(a, *k, **kw)
    drv.read = read
    try:
        orig(slot, obj, p1_cpu, p2_cpu)
    finally:
        drv.read = real
    slot_of['index'] = real(0x80096F56, 1)


orig = drv.debug_stage
T.debug_stage = debug_stage
T.SONG = T.symbols_song()
T.EXP = T.expected()
r = T.slot_run(STAGE, tag=f'stage{STAGE}_')
r['ring_index'] = slot_of.get('index')
print(json.dumps(r))
