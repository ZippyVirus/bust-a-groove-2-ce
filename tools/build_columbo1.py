"""Append BAG1 Columbo's assets (roster id 40, "Columbo (1G)") to the regenerated archive.

NEW CE port tool (2026-11-25), Burger Dog's recipe (tools/build_bdog.py) for a roster character on another port's
stage (docs/PORTING_BAG1.md s7a): his packages are BAG2 Columbo's (id 12) frames with BAG1 Columbo's model, clips,
textures, sounds, commands and overlay routines (tools/columbo1_assets.py; C sources in decomp/columbo1 and the
shared candy attack decomp/shorty1/overlay/shorty1_attack.c). His rows are file-only rows from 568 up
(tools/bag1_ports.json `roster`: 640..646), written with archive_dir.put_row; his record (tools/roster.py, at link
time) points the RAM directory's window rows at them when he binds to a slot. He has no stage, song or stage preview
of his own: BAG1 sends him to Shorty's stage (BAG1 80032264, stage 12 -> 5), so his record names Shorty (BAG1)'s
stage 21 (row 599, track 200; the SOUNDTRACK group SHORTY (1G) picks 200 or 203).
"""
import json
from pathlib import Path
import archive_dir as D
import columbo1_assets as c
import port_registry as P

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT/'BAG2_build/generated/columbo1'
NAME = 'Columbo (BAG1)'


def record():
    return next(p for p in P.ROSTER if p['name'] == NAME)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    path = ROOT/'BAG2_build/generated/frida_model/BUST2.BIN'
    data = bytearray(path.read_bytes())
    rec = record()
    rows = rec['rows']
    if rec['name_label'] != list(c.label_record()) or rec['draw_param'] != c.draw_param() \
            or rec['bag1_draw_offset'] != c.BAG1_DRAW_OFFSET or rec['template'] != c.TEMPLATE:
        raise ValueError('bag1_ports.json name_label / draw_param / bag1_draw_offset / template differ from the assets '
                         '(columbo1_assets)')
    if rec['winner_voice'] != c.SFX[c.WIN_VOICE]:
        raise ValueError('bag1_ports.json winner_voice is not the renumbered BAG1 0x1C03')
    new = c.character_entries()
    if set(new) != set(rows):
        raise ValueError(f'assets {sorted(new)} != registry rows {sorted(rows)}')
    D.reserve(data)
    _, have = D.read_header(data)
    for key, row in rows.items():
        if row < D.RAM_ROWS:
            raise ValueError(f'{key}: a roster character\'s rows start at {D.RAM_ROWS}')
        if row < len(have) and have[row][1]:
            raise ValueError(f'{key}: row {row} is already used')
        D.put_row(data, row, new[key])
    path.write_bytes(data)
    (OUT/'assets.json').write_bytes((json.dumps(dict(
        rows=rows, sizes={k: len(new[k]) for k in rows}, label=list(c.label_record()),
        draw_param=c.draw_param()), indent=2) + '\n').encode())
    print(f'{NAME} assets appended at rows', sorted(rows.values()))


if __name__ == '__main__':
    main()
