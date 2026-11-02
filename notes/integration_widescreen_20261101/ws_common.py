"""WIDESCREEN ON checks on the candidate, shared client 2346. Real controller input; nothing is saved to the card."""
import json, sys, time
from pathlib import Path
from PIL import Image
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[1]; OUT = HERE/'ws'; OUT.mkdir(exist_ok=True)
sys.path.insert(0, str(ROOT/'notes/gaso_port/runtime'))
import drv
from drv import *  # noqa
FLAG = 0x8005495D
def flag(): return bytes.fromhex(call('read_memory', address=hex(FLAG), size=1)['data'])[0]
def snap(name):
    """Screenshot, plus a copy stretched to 16:9 as the player's screen would show it."""
    p = OUT/f'{name}.png'; call('take_screenshot', path=str(p))
    for _ in range(40):
        try:
            im = Image.open(p).convert('RGB'); break
        except OSError: time.sleep(.1)
    W, H = im.size; a = H*4//3
    # The capture has window bars around the console's 4:3 picture; keep the picture, then stretch it as a 16:9 TV would.
    im.crop(((W-a)//2, 0, (W+a)//2, H)).resize((H*16//9, H)).save(OUT/f'{name}_16x9.png'); return p
def turn_on():
    """Title -> Options -> TWEAKS -> WIDESCREEN -> ON, real input. Leaves the cursor on the Options main page."""
    drv.options(); drv.options_row(3); drv.tap('Cross', 1.0)
    assert drv.read(0x8009E58C, 1) == 1, 'not on TWEAKS'
    drv.options_row(3); snap('10_tweaks_off'); drv.tap('Cross', .8); snap('11_popup')
    drv.tap('Down', .3); snap('12_popup_on'); drv.tap('Cross', .6); snap('13_tweaks_on')
    v = flag(); assert v & 0x80, hex(v)
    drv.tap('Triangle', 1.0)
    return v
def sheet(names, out, cols=2, w=480):
    ims = [Image.open(OUT/f'{n}_16x9.png') for n in names]; h = ims[0].size[1]*w//ims[0].size[0]; rows = (len(ims)+cols-1)//cols
    s = Image.new('RGB', (cols*w, rows*h))
    for i, m in enumerate(ims): s.paste(m.resize((w, h)), ((i % cols)*w, (i//cols)*h))
    s.save(OUT/f'{out}.png')
