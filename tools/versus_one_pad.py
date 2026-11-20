"""VERSUS with one controller (user, 2026-11-19): the title menu always offers VS. NEW CE guarded edit.

    python tools/versus_one_pad.py              # show the plan
    python tools/versus_one_pad.py --offline    # write it into this checkout's patches/ghidra/edits.json
    python tools/versus_one_pad.py --apply      # patch and save the live Studio (Title and Options)

Retail (Title and Options overlay, the title's pad check ending at 80098BF4, read 2026-11-19): every frame the title sets
its VS flag 80191CC0 = 1 only when both controllers report status 0 and a digital (type 4) or analog (type 7) pad in
g_PadStatus (800606FC), else 0; the menu reads the flag (80098..: 800989D8, 80099420, 80099C20, 80099CF4, 80099D8C,
80099E58, 80099EDC, 8009A648; only this overlay uses it) to grey out and refuse VS.

    80098B7C  lhu a0, g_PadStatus[0]
    80098B84  andi v0, a0, 0xFF
    80098B88  bnez v0, 80098BE0          -> b 80098BD0: the flag is always 1
    ...       (pad 1 type 4/7, pad 2 status 0 and type 4/7)
    80098BD0  flag = 1; j 80098BE8
    80098BE0  flag = 0

With controller 2 missing, the select makes P2 the CPU and lets controller 1 steer it
(decomp/character_select/readable/character_select/versus_cpu.c). Controller 1 itself is not required by the check any
more either: the title is driven by controller 1 anyway.
"""
import hashlib
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(Path(__file__).resolve().parent))
RECEIPT = ROOT / 'decomp/options/versus_one_pad.json'
TITLE = 'Title and Options'
SITE, RETAIL, NEW = 0x80098B88, 0x14400015, 0x10000011     # bnez v0, 80098BE0 -> beq zero, zero, 80098BD0


def plan(p):
    cur = struct.unpack('<I', p.get(TITLE, SITE, 4))[0]
    if cur not in (RETAIL, NEW):
        raise ValueError(f'{TITLE} {SITE:08X}: {cur:08X} is neither retail nor this edit; reconcile it')
    p.put(TITLE, SITE, struct.pack('<I', NEW), 'VERSUS with one controller: the title VS flag is always set', True)
    src = Path(__file__).read_bytes().replace(b'\r\n', b'\n')
    return dict(schema=1, source='tools/versus_one_pad.py', source_sha256=hashlib.sha256(src).hexdigest(),
                address=f'{SITE:08X}', old=f'{RETAIL:08X}', new=f'{NEW:08X}')


if __name__ == '__main__':
    import hamm_studio as hs
    p = hs.Plan()
    receipt = plan(p)
    print('pending:', {k: len(v) for k, v in p.changes.items()} or 'none (already applied)')
    if '--offline' in sys.argv:
        import widescreen
        widescreen.write_offline(p)
    elif '--apply' in sys.argv and p.changes:
        from hamm_studio import request
        for name, changes in p.changes.items():
            path = next(c['project_path'] for c in p.m['components'] if c['name'] == name)
            print(request('patch_bytes', project='BAG2CE_Studio', path=path,
                          changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))
            print(request('save_program', project='BAG2CE_Studio', path=path))
    if '--offline' in sys.argv or '--apply' in sys.argv:
        RECEIPT.write_text(json.dumps(receipt, indent=1) + '\n', encoding='utf-8', newline='\n')
        print('receipt:', RECEIPT.relative_to(ROOT))
