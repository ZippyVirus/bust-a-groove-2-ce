"""Append BAG1 Burger Dog's assets (roster id 32) to the regenerated archive.

NEW CE port tool (2026-11-05), Heat (BAG1)'s recipe (tools/build_heat1.py) for a roster character
(docs/PORTING_BAG1.md s7a): his packages are BAG2 Heat's (id 0) frames with BAG1 Burger Dog's model,
burger, clips, textures, sounds, commands and overlay routines (tools/bdog_assets.py; C sources in
decomp/bdog). His rows are file-only rows from 568 up (tools/bag1_ports.json `roster`), written with
archive_dir.put_row; his record (tools/roster.py, at link time) points the RAM directory's window rows
at them when he binds to a slot. He has no stage, song or stage preview of his own: BAG1 sends him to
Hamm's stage (BAG1 80032264, stage 13 -> 3), so his record names Hamm's added stage, row 49, XA track 27.
"""
import json
from pathlib import Path
import archive_dir as D
import build_frida_model as f
import bdog_assets as b
import port_registry as P

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT/'BAG2_build/generated/bdog'
NAME = 'Burger Dog'


def record():
    return next(p for p in P.ROSTER if p['name'] == NAME)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    path = ROOT/'BAG2_build/generated/frida_model/BUST2.BIN'
    data = bytearray(path.read_bytes())
    rows = record()['rows']
    if record()['name_label'] != list(b.label_record()) or record()['draw_param'] != b.draw_param():
        raise ValueError('bag1_ports.json name_label / draw_param differ from the assets (bdog_assets.label_record, draw_param)')
    new = b.character_entries()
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
    (OUT/'assets.json').write_text(json.dumps(dict(
        rows=rows, sizes={k: len(new[k]) for k in rows}, label=list(b.label_record()),
        draw_param=b.draw_param()), indent=2) + '\n')
    print(f'{NAME} assets appended at rows', sorted(rows.values()))


if __name__ == '__main__':
    main()
