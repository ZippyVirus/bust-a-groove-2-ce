"""Cold-boot runtime check on the task-owned emulator (port 2372) and test image.
CSS glyphs before a match, in-game hints/burst, quit to title, CSS glyphs after.
RAM writes: only the documented P1-as-CPU switch (g_GameType 0, CPU level 80),
restored to 1P before pausing to quit. No save states."""
import json, os, struct, sys, time
from pathlib import Path
W = Path(__file__).resolve().parents[3]
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2372/mcp'
os.environ['BAG2CE_CANDIDATE'] = 'C:/Bust a Groove 2 CE/BAG2_build/tests/css-glyph-persist-20261105'
sys.path.insert(0, str(W/'notes/css_variants_20261101/runtime'))
sys.path.insert(0, str(W/'tools'))
from css import *          # noqa  boot, one_player, choose, tap, read, raw, rt, write, shot, wait, call
import drv, select_caption as C
OUT = Path(__file__).resolve().parent
sym = json.loads((W/'decomp/timing_display/imported.json').read_text())['symbols']
FEED, HINTS = sym['CE_TimingState'], sym['CE_ActionHints']
report = dict(endpoint=drv.URL, cue=str(drv.CUE), checks=[])

def log(name, **k):
    report['checks'].append(dict(name=name, **k)); print(name, k, flush=True)

def vram(x, y, w, h):
    r = call('read_vram_region', x=x, y=y, width=w, height=h, format='raw')
    return Path(r['output_path']).read_bytes()

def expected_cell():
    out = bytearray()
    a, b = C.glyphs()
    for row in range(C.HEIGHT):
        px = [int(v) for v in a[row]] + [int(v) for v in b[row]]   # plain ints: uint8 << 8 overflows
        for i in range(0, 16, 4):
            out += struct.pack('<H', px[i] | px[i+1] << 4 | px[i+2] << 8 | px[i+3] << 12)
    return bytes(out)
CELL = expected_cell()

def check_cell(name):
    got = vram(896 + C.COLON_U//4, C.GLYPH_V, 4, C.HEIGHT)
    log(name, glyph_cell_intact=got == CELL)
    assert got == CELL, name
    return got

def wait_for(cond, seconds, step=.03):
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        if cond(): return True
        time.sleep(step)
    return False

# 1. cold boot, 1P character select
boot(speed=4); call('set_speed', speed=1); one_player(); time.sleep(1)
choose(0); tap('R1', .6)                              # Heat variant 2: counter + ALT
check_cell('css_before_match'); shot('css_before_match', OUT)
font_before = vram(896, 0, 64, 240)

# 2. campaign match: P1 plays as CPU 80 once commands start
tap('Cross', .6); tap('Cross', 1.5)
wait(0x8005E7B4, 15, 60)
call('set_speed', speed=4)
assert wait_for(lambda: read(0x8005E7BC) == 3 and read(0x8005FC06, 1) == 1, 90), 'no gameplay'
write(0x8005E6A4, bytes((0, 0))); write(0x8005FB51, bytes((80,)))
call('set_speed', speed=1)
font_game = vram(896, 0, 64, 240)
check_cell('in_match_after_gameplay_load')
changed = [(x, y) for y in range(240) for x in range(64)
           if font_before[(y*64+x)*2:(y*64+x)*2+2] != font_game[(y*64+x)*2:(y*64+x)*2+2]]
if changed:
    xs = [c[0] for c in changed]; ys = [c[1] for c in changed]
    log('font_page_words_overwritten_by_gameplay', count=len(changed),
        bbox=[896+min(xs), min(ys), 896+max(xs), max(ys)])

def capture(name, cond, seconds, settle=0):
    ok = wait_for(cond, seconds, .01)
    if ok:
        time.sleep(settle)   # the display trails the state by a few frames
        call('pause'); shot(name, OUT)
        f = rt(FEED, 8); h = rt(HINTS, 6)
        log(name, captured=True, award_age=f[6], award_kind=f[7], hint_word=h[3], dodge=h[4], word_fade=h[5])
        call('continue')
    else:
        log(name, captured=False)
    return ok

capture('attack_hint', lambda: (lambda h: h[3] == 6 and h[5] == 128)(rt(HINTS, 6)), 60)
capture('just_burst', lambda: (lambda f: f[7] == 3 and 22 <= f[6] <= 30)(rt(FEED, 8)), 90)
capture('dodge_parry', lambda: (lambda h: h[3] == 8 and h[4] == 128 and h[5] == 128)(rt(HINTS, 6)), 200, .15)

# 3. quit to title, back to character select
write(0x8005E6A4, bytes((1, 0)))
time.sleep(.5); tap('Start', 1.5); tap('Down', .8); tap('Cross', 2)
if read(0x8005E7B4) not in (6, 7): tap('Cross', 2)   # the menu can miss the first press
assert wait_for(lambda: read(0x8005E7B4) in (6, 7), 30), 'no title'
time.sleep(1); one_player(); time.sleep(1)
choose(0); tap('R1', .6)
check_cell('css_after_match'); shot('css_after_match', OUT)
call('pause')
(OUT/'runtime.json').write_text(json.dumps(report, indent=2) + '\n')
print('PASS', flush=True)
