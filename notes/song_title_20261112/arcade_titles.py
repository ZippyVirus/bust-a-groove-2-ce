"""Research: the arcade game's stage-select song-title strips (bam2 mask ROMs, read-only).
Lists every TIM whose VRAM image sits in rows 380..420 right of x 512 (the note TIM is at 640,413,
the song names right above it at 640,399 per the first scan), and renders each with its CLUT rows.

    python arcade_titles.py <out_dir>
"""
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import arcade_tims as A


def main(out):
    out = Path(out); out.mkdir(parents=True, exist_ok=True)
    banked = b''.join((A.ROMS / f'mtr-bam-a{i:02d}.u{22 + i}').read_bytes() for i in range(1, 11))
    found = []
    A.scan(banked, 'banked', found)
    for name in ('u19', 'u20'):
        A.scan((A.ROMS / name).read_bytes(), name, found)
    seen, rows = set(), []
    for label, at, h, t in found:
        x, y = t['pos']; ph, pw = t['px'].shape
        if not (370 <= y <= 430 and x >= 512) or h in seen:
            continue
        seen.add(h)
        name = f"{label.replace('/', '_').replace('+', '_')}_{at:07X}"
        rows.append(f"{name} bpp={t['bpp']} {pw}x{ph} pos={t['pos']} clut={t['cpos']} rows={0 if t['cluts'] is None else len(t['cluts'])}")
        A.render(t, 0).save(out / f'{name}.png')
    (out / 'index.txt').write_text('\n'.join(rows) + '\n')
    print(len(rows)); print('\n'.join(rows[:80]))


if __name__ == '__main__':
    main(sys.argv[1])
