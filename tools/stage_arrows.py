"""Stage-select arrows: draw them at their real 12x12 size again (fix, 2026-11-02).

StagePanel_DrawName (Character Select 80093AD0) passes the arrow quad's w/h from register s8,
which the compiler shared with the RANDOM ring-slot constant (retail: both 12). The Pinky/Gas-O
stage-ring edits (tools/pinky_studio.py / gaso_studio.py RANDOM_SITES, 80093AE0) raised RANDOM to
16, and Heat (BAG1)'s to 17 (tools/heat1_studio.py), so both arrows were drawn at that size and sampled
the neighbouring sheet art (the orange/grey bar beside each arrow and the stray dot below it).

The RANDOM immediate stays. The sin-table base in s1 (lui 0x8005 / addiu -0x800) is folded into
its two loads, which frees 80093BAC for `addiu s8, zero, 12`. That is after the RANDOM compare
(80093B04) and before the four w/h stores (80093BB0/B4, 80093C48/4C); s8 is not read otherwise.
Readable C: decomp/character_select/readable/character_select/select_stage.c StagePanel_DrawName.

    python tools/stage_arrows.py            # plan only (BAG2_build/generated/stage_arrows/plan.json)
    python tools/stage_arrows.py --offline  # write into this checkout's patches/ghidra/edits.json
    python tools/stage_arrows.py --apply    # import into canonical Studio (hold the Studio lock)
"""
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

ROOT = Path(__file__).resolve().parents[1]
WORK = ROOT / 'BAG2_build/generated/stage_arrows'
CS = 'Character Select'
EDITS = [
    (0x80093BAC, 0x2631F800, 0x241E000C, 'arrow w/h = 12 (s8), freed from addiu s1,s1,-0x800'),
    (0x80093C1C, 0x94440000, 0x9444F800, 'left-arrow pulse: lhu a0,-0x800(v0) (sin table 8004F800)'),
    (0x80093CAC, 0x94640000, 0x9464F800, 'right-arrow pulse: lhu a0,-0x800(v1) (sin table 8004F800)'),
    # The right arrow is drawn mirrored (PolyFT4_DrawScaledCentered 80095654 swaps the x
    # corners), so its pixels sample u+w .. u+1: the arrow's own column u is lost and the next
    # image's first column (u+12) shows as a stripe on its left edge (retail too; there the
    # texel was transparent). Pass u-1 for it. The two slots are the sign extension of
    # y = StagePreviewSprites[0].h (lhu) + 86, which is always a small positive value.
    (0x80093C80, 0x00021400, 0x2484FFFF, 'right arrow u - 1 (was sll v0,v0,16; v0 = h + 86 > 0)'),
    (0x80093C84, 0x00021403, 0x00000000, 'nop (was sra v0,v0,16)'),
]
GUARDS = [  # unchanged instructions this fix depends on
    (0x80093AE0, 0x241E0012, 'RANDOM slot 18 in s8 (compare at 80093B04; 17 before Strike (BAG1))'),
    (0x80093BA4, 0x3C118005, 'lui s1,0x8005 (sin table upper half)'),
    (0x80093BB0, 0xAFBE0020, 'sw s8,0x20(sp) left arrow w'),
    (0x80093BB4, 0xAFBE0024, 'sw s8,0x24(sp) left arrow h'),
    (0x80093C18, 0x00511021, 'addu v0,v0,s1'),
    (0x80093C48, 0xAFBE0020, 'sw s8,0x20(sp) right arrow w'),
    (0x80093C4C, 0xAFBE0024, 'sw s8,0x24(sp) right arrow h'),
    (0x80093C98, 0x00711821, 'addu v1,v1,s1'),
    (0x80093C58, 0x96620012, 'lhu v0,0x12(s3) (preview height, unsigned)'),
    (0x80093C60, 0x920400CE, 'lbu a0,0xce(s0) right arrow u'),
    (0x80093C7C, 0x24420056, 'addiu v0,v0,86'),
    (0x80093C9C, 0xAFA40014, 'sw a0,0x14(sp) (u argument)'),
]


def plan():
    from hamm_studio import Plan
    p = Plan()
    word = lambda a: struct.unpack('<I', p.get(CS, a, 4))[0]
    for a, want, why in GUARDS:
        if word(a) != want:
            raise ValueError(f'{a:08X} is {word(a):08X}, expected {want:08X} ({why}); reconcile first')
    for a, old, new, why in EDITS:
        if word(a) not in (old, new):
            raise ValueError(f'{a:08X} is {word(a):08X}, expected {old:08X} ({why})')
        p.put(CS, a, struct.pack('<I', new), why, True)
    WORK.mkdir(parents=True, exist_ok=True)
    (WORK / 'plan.json').write_text(json.dumps(p.changes, indent=2) + '\n')
    return p


if __name__ == '__main__':
    p = plan()
    print('Prepared', sum(map(len, p.changes.values())), 'guarded edits:', WORK / 'plan.json')
    if '--offline' in sys.argv:
        import widescreen
        widescreen.write_offline(p)
        print('wrote', ', '.join(p.changes) or 'nothing', 'into patches/ghidra/edits.json (this checkout only)')
    elif '--apply' in sys.argv:
        from hamm_studio import request
        for name, changes in p.changes.items():
            path = next(c['project_path'] for c in p.m['components'] if c['name'] == name)
            print(request('patch_bytes', project='BAG2CE_Studio', path=path,
                          changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))
            print(request('save_program', project='BAG2CE_Studio', path=path))
