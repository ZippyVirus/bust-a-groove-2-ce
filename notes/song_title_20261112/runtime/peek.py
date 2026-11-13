"""Read the song-title RAM areas from the running emulator."""
import json, sys
from pathlib import Path
OUT = Path(__file__).resolve().parent
sys.path.insert(0, str(OUT.parents[1]/'gaso_port'/'runtime'))
from drv import call, rt   # noqa

for a, n in ((0x8009F600, 48), (0x8009F800, 32), (0x8009F3C0, 64)):
    print(hex(a), rt(a, n).hex())
sym = json.loads((OUT.parents[2]/'BAG2_build/generated/timing_display/symbols.json').read_text())
for k in ('CE_SongTitle_Load', 'CE_IntroHud', 'CE_SongTitle', 'CE_SongTitle_Draw'):
    print(k, hex(sym[k]), rt(sym[k], 16).hex())
print('track', rt(0x8008A350, 2).hex(), 'stage', rt(0x8005FB56, 2).hex())
