"""Resume studio_arrows_import.py after cpu_level.py hit PROGRAM_BUSY while saving (Studio lock).

cpu_level.py had patched CE Options Menus and failed only on save; the saves and an export were done
by hand first. This checks that its whole plan is in the export, records its allocation as
cpu_level.py would have, then runs the remaining steps with an export after each.
"""
import json
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'notes/heat1_port'))
sys.path.insert(0, str(ROOT/'tools'))
from studio_arrows_import import export, run  # noqa: E402
from hamm_studio import Plan  # noqa: E402

WORK = ROOT/'BAG2_build/generated/cpu_level'


def main():
    p = Plan()
    plan = json.loads((WORK/'import_plan.json').read_text())
    missing = []
    for module, changes in plan.items():
        for c in changes:
            address = int(str(c['address']), 16) if isinstance(c['address'], str) else c['address']
            new = bytes.fromhex(c.get('bytes') or c.get('new'))
            if p.get(module, address, len(new)) != new:
                missing.append((module, hex(address), len(new)))
    if missing:
        raise SystemExit(f'cpu_level plan not fully applied: {missing}')
    print('cpu_level plan fully applied', flush=True)
    shutil.copyfile(WORK/'allocation.next.bin', WORK/'allocation.bin')
    run('tools/widescreen.py', 'menu', '--apply')
    export()
    run('tools/stage_arrows.py', '--apply')
    export()


if __name__ == '__main__':
    main()
