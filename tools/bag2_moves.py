"""Read-only BAG2 CE command audit and offline Move Studio generator.

Reads the existing candidate's packed files, never builds or edits a disc.
Exported edits are import plans, not blindly applicable file-offset patches.
"""
from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import struct

import bust2inv

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_SOURCE = ROOT / 'BAG2_build/candidate/files'
DEFAULT_OUT = ROOT / 'BAG2_build/generated/typeface'
NAMES = ['Heat', 'Strike', 'Comet', 'Tsutomu', 'Kelly', 'Shorty', 'Pander',
         'Kitty-N', 'Hiro', 'Bi-O', 'Capoeira', 'Robo-Z Gold', 'Columbo',
         'Sushi Boy', 'Chichi & Sally', 'Michael Doi', 'McLoad', 'Hustle Kong']
MODES = {'easy': 2, 'normal': 0, 'mix': 1}
BUTTONS = {'up': 0x1000, 'right': 0x2000, 'down': 0x4000, 'left': 0x8000,
           'circle': 0x20, 'cross': 0x40, 'triangle': 0x10, 'square': 0x80}
BASES = (0x801CC510, 0x801D3B64)
IDS = list(range(1, 43)) + list(range(50, 81))


def digest(data):
    return hashlib.sha256(data).hexdigest()


def hx(value):
    return f'0x{value:08X}'


def u32(data, offset):
    if offset < 0 or offset + 4 > len(data):
        raise ValueError(f'Pointer read outside component at {offset:#x}')
    return struct.unpack_from('<I', data, offset)[0]


def read_sequence(body, offset):
    """Bounded, terminating u16 reader; return masks in the player's input order."""
    values = []
    for i in range(17):
        at = offset + 2*i
        if at < 0 or at + 2 > len(body):
            raise ValueError('Command outside overlay')
        value = struct.unpack_from('<H', body, at)[0]
        if value == 0:
            if not values:
                raise ValueError('Empty command')
            return values[::-1], body[offset:at+2].hex()
        if value not in BUTTONS.values():
            raise ValueError(f'Unrecognized command mask {value:#x}')
        values.append(value)
    raise ValueError('Unterminated command or more than 16 inputs')


def encode(inputs):
    if not 1 <= len(inputs) <= 7 or any(i not in BUTTONS for i in inputs):
        raise ValueError('Use 1 to 7 supported inputs')
    return b''.join(struct.pack('<H', BUTTONS[i]) for i in reversed(inputs)) + b'\0\0'


def group(cid):
    if cid < 50:
        return 'turn'
    return 'single' if cid < 53 else 'pair' if cid < 65 else 'chain'


def extract(source=DEFAULT_SOURCE):
    source = Path(source)
    exe = (source / 'SLUS_011.59').read_bytes()
    archive = (source / 'BUST2.BIN').read_bytes()
    if exe[:8] != b'PS-X EXE' or archive[:4] != b'DF2_':
        raise ValueError('Expected CE executable and BUST2.BIN')
    ex = lambda a: a - 0x80010000 + 0x800
    toc = bust2inv.table(archive)
    if toc is None:
        raise ValueError('Invalid BUST2 archive')
    # CE relocates the three-costume overlay table to 8004A790. Verify the
    # reader actually references it rather than guessing from unused bytes.
    relocated = struct.unpack_from('<H', exe, ex(0x80033FA4))[0] == 0xA790
    overlay_table = 0x8004A790 if relocated else 0x80056778
    inverse = {v: k for k, v in BUTTONS.items()}
    cache = {}

    def overlay(entry):
        if entry not in cache:
            off, size = toc[entry]
            rows = []
            bust2inv.walk(archive[off:off+size], '', rows)
            found = [(p, b) for p, kind, _, b in rows if kind == 'DBI_']
            if len(found) != 1:
                raise ValueError(f'Entry {entry} must contain one code overlay')
            path, dbi = found[0]
            length = u32(dbi, 4)
            body = dbi[12:12+length]
            if len(body) != length:
                raise ValueError('Truncated DBI')
            cache[entry] = (path, body)
        return cache[entry]

    characters = []
    for cid, name in enumerate(NAMES + (['Frida'] if relocated else [])):
        game_id = cid if cid < 18 else 0
        costumes = [0, 1] if cid < 18 else [2]
        modes = {}
        for mode, cfg in MODES.items():
            moves = []
            for mid in IDS:
                variants = []
                for costume in costumes:
                    for side, base in enumerate(BASES):
                        ent_at = ex(overlay_table) + (costume*36 + side*18 + game_id)*2
                        entry = struct.unpack_from('<H', exe, ent_at)[0]
                        path, body = overlay(entry)
                        tb, first = (0x8004EDCC, 0) if mid < 50 else (0x8004F00C, 50)
                        exe_at = tb + game_id*32 + cfg*8 + side*4
                        table = u32(exe, ex(exe_at))
                        ptr_at = table + (mid-first)*4
                        pointer = u32(body, ptr_at-base)
                        masks, old = read_sequence(body, pointer-base)
                        variants.append({'costume': costume, 'side': side+1,
                            'inputs': [inverse[m] for m in masks],
                            'source': {'file': 'BUST2.BIN', 'entry': entry,
                                'child_path': path, 'overlay_base': hx(base),
                                'overlay_sha256': digest(body),
                                'exe_table_pointer_address': hx(exe_at),
                                'table_address': hx(table), 'pointer_address': hx(ptr_at),
                                'pointer_offset': ptr_at-base,
                                'sequence_address': hx(pointer), 'sequence_offset': pointer-base,
                                'expected_pointer_hex': struct.pack('<I', pointer).hex(),
                                'expected_sequence_hex': old}})
                moves.append({'id': mid, 'group': group(mid), 'variants': variants})
                if len({tuple(v['inputs']) for v in variants}) != 1:
                    raise ValueError(f'{name}/{mode}/{mid}: variants differ; extend the editor before merging them')
            modes[mode] = moves
        characters.append({'id': cid, 'game_id': game_id, 'name': name, 'modes': modes})
    doc = {'schema': 'bag2-move-catalog/v1',
        'source': {'label': 'Existing CE candidate packed files',
            'files': {name: {'path': str(source/name), 'sha256': digest(data), 'size': len(data)}
                      for name, data in [('SLUS_011.59', exe), ('BUST2.BIN', archive)]}},
        'encoding': {'byte_order': 'little', 'word_bits': 16,
            'stored_order': 'last-input-first', 'terminator': 0, 'buttons': BUTTONS,
            'mode_indices': MODES, 'max_edit_inputs': 7},
        'characters': characters}
    doc['catalog_id'] = digest(json.dumps(doc, sort_keys=True).encode())
    return doc


def build(source=DEFAULT_SOURCE, out=DEFAULT_OUT):
    out = Path(out)
    if out.resolve().is_relative_to((ROOT/'extracted').resolve()):
        raise ValueError('Outputs under extracted/ are prohibited')
    doc = extract(source)
    out.mkdir(parents=True, exist_ok=True)
    (out/'bag2_move_catalog.json').write_text(json.dumps(doc, indent=2), encoding='utf-8')
    template = (ROOT/'tools/move_studio/index.html').read_text(encoding='utf-8')
    core = (ROOT/'tools/move_studio/move_studio_core.js').read_text(encoding='utf-8')
    template = template.replace('<script src="move_studio_core.js"></script>', '<script>'+core+'</script>')
    (out/'BAG2_Move_Studio.html').write_text(template.replace('__MOVE_DATA__',
        json.dumps(doc, separators=(',', ':'))), encoding='utf-8')
    print(f'{len(doc["characters"])} characters, 3 modes, 73 moves per mode; wrote {out}')
    return doc


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--source', type=Path, default=DEFAULT_SOURCE)
    p.add_argument('--out', type=Path, default=DEFAULT_OUT)
    args = p.parse_args()
    build(args.source, args.out)
