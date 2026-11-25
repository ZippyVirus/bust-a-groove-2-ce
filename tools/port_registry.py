"""The port registry: every character's identity data, in one place (tools/bag1_ports.json).

NEW CE tool (2026-11-02, notes/character_capacity/DESIGN.md). native_tables, added_stages and the
relink read this instead of per-port constants, so a new character is a registry record plus its
assets. `ports` is what the mandatory gate checks; `native_ids` and `added_stages` are the data
the build derives tables from.

BAG2CE_PORT_FIXTURE names a JSON file whose records are appended for a test build
(tools/capacity_fixture.json). A fixture is never registered in `ports`, so it can never satisfy a
select variant's `requires` or reach the gate's port list by accident.
"""
import json
import os
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PATH = ROOT / 'tools/bag1_ports.json'
# Module bases of a character's code rows. P1 rows keep a TIM before the DBI_ (child 1), P2 rows do not.
P1_BASE, P2_BASE, STAGE_BASE = 0x801CC510, 0x801D3B64, 0x801DB1B8


def _load():
    doc = json.loads(PATH.read_text())
    fixture = os.environ.get('BAG2CE_PORT_FIXTURE')
    if fixture:
        extra = json.loads((ROOT / fixture).read_text())
        doc['native_ids'] = doc['native_ids'] + extra.get('native_ids', [])
        doc['roster'] = doc.get('roster', []) + extra.get('roster', [])
        doc['added_stages'] = doc['added_stages'] + extra.get('added_stages', [])
        doc['pool_entries'] = doc['pool_entries'] + extra.get('pool_entries', [])
        if 'stage_ring' in extra:
            doc['stage_ring'] = extra['stage_ring']
    return doc


DOC = _load()
NATIVE = DOC['native_ids']
ROSTER = DOC.get('roster', [])
ADDED_STAGES = DOC['added_stages']
POOL_ENTRIES = DOC['pool_entries']     # [family object, route value] of each rival pool entry, bit 23 + index (24 + index until 2026-11-25)
STAGE_RING = DOC['stage_ring']
GATED_PORTS = DOC['ports']


def native(name):
    return next(p for p in NATIVE if p['name'] == name)


def by_id(character):
    return next((p for p in NATIVE if p['id'] == character), None)


def characters():
    """Every character with its own rows: fixed ids, then roster characters."""
    return NATIVE + ROSTER


def row_table():
    """row -> the row with the same retail bytes, for every reused row."""
    return {int(a): t for p in characters() for a, t in p.get('twins', {}).items()}


def code_rows():
    """(module name, load address, row, DBI_ child) of each character's code rows."""
    out = []
    for p in characters():
        if p.get('studio_rows'):             # Frida, Hamm (2026-11-18): their code rows are Studio components
            continue
        r, n = p['rows'], p['name']
        out += [(f'{n} - P1', P1_BASE, r['tex1'], 1), (f'{n} - P2', P2_BASE, r['tex2'], 0),
                (f'{n} - Alt - P1', P1_BASE, r['alt_tex1'], 1), (f'{n} - Alt - P2', P2_BASE, r['alt_tex2'], 0)]
        if 'stage' in r:                     # a character on another port's stage (stage.shared) has no stage row
            out += [(f'{n} - Stage', STAGE_BASE, r['stage'], 0)]
    return tuple(out)


def overlay_module(module_name):
    """The overlay tool that owns a CODE_ROWS module, by its character's name."""
    for p in characters():
        if module_name.startswith(p['name'] + ' - '):
            return p['overlay']
    raise ValueError(f'{module_name}: no registered character')


def stage_row(entry):
    """Archive row of an added-stage entry: stated, or its character's stage row."""
    if 'row' in entry:
        return entry['row']
    return next(p for p in characters() if p['name'] == entry['port'])['rows']['stage']


def added_stage(port):
    return next(e for e in ADDED_STAGES if e['port'] == port)
