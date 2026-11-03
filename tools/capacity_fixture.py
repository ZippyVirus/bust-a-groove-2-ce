"""TEST ONLY (2026-11-02): add the throwaway character of tools/capacity_fixture.json to a test build.

It proves the roster path of notes/character_capacity/DESIGN.md: an id above 31, rows above the retail directory, a stage row past the
added-stage list's byte. Its bytes are copies of a registered port's rows, so anything that goes wrong is the capacity path, not new
assets. It is not registered, not selectable in a normal build, and ce_build.py only runs this when BAG2CE_PORT_FIXTURE is set.

    set BAG2CE_PORT_FIXTURE=tools/capacity_fixture.json
    set BAG2CE_SELECT_VARIANTS=tools/capacity_variants.json
    python tools/ce_build.py build --experiment community --out BAG2_build/tests/capacity_fixture
"""
import os
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import archive_dir as D
import port_registry as P

ROOT = Path(__file__).resolve().parents[1]
PATH = ROOT/'BAG2_build/generated/frida_model/BUST2.BIN'


def main():
    if not os.environ.get('BAG2CE_PORT_FIXTURE'):
        raise SystemExit('capacity_fixture.py is test-only: BAG2CE_PORT_FIXTURE is not set')
    data = bytearray(PATH.read_bytes())
    D.reserve(data)
    _, rows = D.read_header(data)
    for character in P.ROSTER:
        source = P.native(character['copy_of'])['rows']
        for key, row in character['rows'].items():
            offset, size = rows[source[key]]
            D.put_row(data, row, bytes(data[offset:offset + size]))
    PATH.write_bytes(data)
    print('capacity fixture rows:', {c['name']: c['rows'] for c in P.ROSTER})


if __name__ == '__main__':
    main()
