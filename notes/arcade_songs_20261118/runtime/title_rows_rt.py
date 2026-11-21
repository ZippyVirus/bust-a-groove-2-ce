"""Where the intro title's letters sit on screen (2026-11-19; user: Dragon Breaker sat too low in its box). NEW CE driver.

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2491/mcp & set BAG2CE_CANDIDATE=<build> & python title_rows_rt.py
Cold boots, Debug Stage Select on Heat's stage, both sides CPU; each of Heat's songs forced by its weight byte (THE HEAT IS
ON 0, Dragon Breaker 209, the Korean 218). A burst of screenshots per song; in each, the cyan title ink (R < 90, G and B
> 140) in the title area gives its first and last screen line, converted to game lines (the shot shows lines 8..231). Results
in title_rows_rt.json, screenshots in shots/.
"""
import json, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME))
import arcade_rt as A
from arcade_rt import read, shot, boot
import numpy as np
from PIL import Image

SONGS = {'heat_is_on': (16, 0), 'dragon_breaker': (17, 209), 'korean': (35, 218)}   # slot forced, track


def ink_lines(path):
    for _ in range(20):                                 # the emulator writes the file asynchronously
        if path.exists() and path.stat().st_size:
            break
        time.sleep(.2)
    time.sleep(.2)
    img = np.asarray(Image.open(path).convert('RGB')).astype(int)
    lit = np.flatnonzero(img.sum(axis=(1, 2)) > 0)
    if len(lit) < 100:
        return None
    top, bottom = lit[0], lit[-1]                       # the game picture's rows (black borders outside)
    scale = (bottom - top + 1) / 224                    # the shot shows 224 lines (NTSC overscan crop): line 8 is its top
    top -= int(8 * scale)
    w = img.shape[1]
    area = img[top:top + int(48 * scale), w // 2:]
    cyan = (area[:, :, 0] < 90) & (area[:, :, 1] > 140) & (area[:, :, 2] > 140)
    rows = np.flatnonzero(cyan.sum(axis=1) >= 3)
    if not len(rows):
        return None
    return round(rows[0] / scale, 1), round(rows[-1] / scale, 1), int(cyan.sum())


def case(name):
    slot, track = SONGS[name]
    boot(speed=3)
    A.start_match(0, {s: 0x80 | (100 if s == slot else 0) for s in (16, 17, 35)})
    got = A.song_started()
    best = None
    for i in range(14):
        p = ME / 'shots' / f'rows_{name}_{i}.png'
        p.unlink(missing_ok=True)
        shot(f'rows_{name}_{i}', ME / 'shots')
        r = ink_lines(p)
        if r and (best is None or r[2] > best[2]):
            best = r
        time.sleep(.4)
    return dict(case=name, image=str(A.drv.CUE), track=got, want=track, ink_top=best and best[0],
                ink_bottom=best and best[1], ink_pixels=best and best[2])


if __name__ == '__main__':
    path = ME / 'title_rows_rt.json'
    log = json.loads(path.read_text()) if path.exists() else []
    for n in sys.argv[1:] or list(SONGS):
        r = case(n)
        print(json.dumps(r), flush=True)
        log.append(r)
        path.write_text(json.dumps(log, indent=1) + '\n', newline='\n')
