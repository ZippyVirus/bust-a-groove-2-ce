"""One-time exporter: write BAG1 Burger Dog's character assets as editable C source (decomp/bdog/assets).

NEW CE port tool (2026-11-05), the "first draft" step only, as tools/heat1_asset_export.py is for Heat
(BAG1) (generic C writers from tools/pinky_asset_export.py). After the first run the C files are the
source of truth: edit them and rebuild with tools/c_assets.py (bdog_assets.ASSETS); this exporter refuses
to overwrite existing C unless --force is given.

Files written:
  bdog_model.c      bdog_model       BAG2 model block (BAG1 P_SHOPA2 child 0, bag1conv layout)
  bdog_alt_model.c  bdog_alt_model   BAG2 model block (BAG1 P_SHOPA4 child 0, costume-2 geometry)
  bdog_prop.c       bdog_prop        BAG2 model block of the burger (BAG1 P_SHOPA2 child 2)
  bdog_clips.c      bdog_clips       101-slot BAG2 clip block (bdog_assets.clip_block, Hamm's donor)
  bdog_textures.c   bdog_tim_main0/1, bdog_tim_costume2
                                      model TIMs: P_SHOPA1 children 4, 5; P_SHOPA3 child 4
  bdog_sounds.c     bdog_sfx_bank    his SFX SEDT, ids 0x1Dxx -> 0x27xx (bdog_assets.sound_bank)
                    bdog_name_calls  BAG1 name-call SEDT reduced to his two calls (0x20D0, 0x20D1)
  bdog_fever.c      bdog_fever_clip_a, bdog_fever_clip_b   BAG1 clips 82, 83 after bdog_assets.events()
  bdog_commands.c   bdog_commands    [mode][id] dance commands (bag1_commands.modes(13, BAG2 Heat))

No BAG1 2D artwork (docs/PORTING_BAG1.md s0): P_SHOPA1 children 0-2 are never exported.

  python tools/bdog_asset_export.py [--force] [--check] [--only FILE ...]
"""
import argparse
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT/'tools'))
import pinky_asset_export as X
import bdog_assets as g

OUT_DIR = g.ASSET_DIR
FEVER_DISTINCT = {'fever_a': 82, 'fever_b': 83}
X.HEADER_NOTE = ('/* Generated once by tools/bdog_asset_export.py from the original discs; this file is now\n'
                 ' * the source of truth. Edit it here and rebuild (python tools/c_assets.py). Formats and\n'
                 ' * field meanings: bag2_assets.h (decomp/pinky/assets/include). */')


def clip_comments():
    from bag1_animation_policy import own_result
    f = g.f
    out = []
    for i in range(101):
        kind, j = f.ROLE[i]
        if f.SLOT[f.ROLE[i]] != i:
            out.append(f'BAG2 clip {i}: empty, aliased at run time to clip {f.SLOT[f.ROLE[i]]}')
        elif own_result(i) is not None:
            out.append(f'BAG2 clip {i}: BAG1 Burger Dog clip {own_result(i)} (result clip)')
        elif kind == 'F':
            out.append(f'BAG2 clip {i}: BAG1 Burger Dog clip {j}')
        else:
            out.append(f'BAG2 clip {i}: donor (archive row {f.DONOR_MODEL}) clip {j}, root height rescaled')
    return out


X.clip_comments = clip_comments


def sources():
    f = g.f
    bag = g.source('PLAYER1E/P_SHOPA1.DFS')
    package = g.source('PLAYER2/P_SHOPA2.DFS')
    alternate = g.source('PLAYER4/P_SHOPA4.DFS')
    third = g.source('PLAYER3E/P_SHOPA3.DFS')
    assert package[1:] == alternate[1:] and len(package) == 3, 'costume 2 shares the clips and the burger'
    assert [i for i in range(len(bag)) if bag[i] != third[i]] == [4], 'costume 2 changes model TIM 0 only'
    own, _ = f.anim.clip_list(package[1])
    return {
        'model': f.conv.convert(package[0]),
        'alt_model': f.conv.convert(alternate[0]),
        'prop': f.conv.convert(package[2]),
        'clips': g.clip_block(),
        'tim_main0': bag[4],
        'tim_main1': bag[5],
        'tim_costume2': third[4],
        'sfx_bank': g.sound_bank(bag[6]),
        'name_calls': X.prune_sedt(bag[7], g.BAG1_NAME_CALLS),
        **{k: g.events(own[j]) for k, j in FEVER_DISTINCT.items()},
        'commands': commands_bytes(),
    }


def commands():
    import bag1_commands
    return bag1_commands.modes(g.BAG1_ID, g.template_commands())


def commands_bytes():
    out = bytearray(3*81*16)
    for cfg, lists in commands().items():
        for cid, masks in lists.items():
            assert len(masks) <= 7
            struct.pack_into(f'<{len(masks)}H', out, 16*(81*cfg+cid), *masks)
    return bytes(out)


NAMES = {0x1000: 'UP', 0x2000: 'RIGHT', 0x4000: 'DOWN', 0x8000: 'LEFT',
         0x10: 'TRIANGLE', 0x20: 'CIRCLE', 0x40: 'CROSS', 0x80: 'SQUARE'}


def commands_c():
    lines = ["/* BAG1 Burger Dog's dance commands, BAG2 command modes NORMAL / MIX / EASY, indexed by command id.",
             ' *',
             " * BAG1 gives him Hamm's lists exactly (bag1_commands: BAG1 ids 13 and 3 have the same solo chains",
             " * 80056D10[13] and the shared both-dance tree 80056708).",
             " * NORMAL ids 1-42: BAG1's both-dance tree laid on BAG2's Just chain: a no-Just keeps BAG1's column",
             ' * (the easier successor), a Just moves one column harder (user decision 2026-10-28). NORMAL ids 50-80:',
             ' * his own BAG1 solo chains: singles = first steps, pairs = consecutive steps, fours = whole chains,',
             " * 77-80 = BAG1 finishers. MIX: his directions + BAG2 Heat's MIX final button for that id. EASY: his",
             " * directions, or BAG2 Heat's EASY list where the BAG1 command is a lone button. Ids 0, 43-49 are unused.",
             ' *',
             ' * Generated once by tools/bdog_asset_export.py (bag1_commands.modes(13, BAG2 Heat)) from the original',
             ' * discs; this file is now the source of truth. Each entry lists the inputs in the order the player',
             " * enters them, ended by 0 (at most 7). tools/bdog_assets.py packs them into BAG2 Heat's list region. */",
             '#include "bag2_assets.h"', '']
    lines += [f'#define {n:8} 0x{m:04X}' for m, n in NAMES.items()]
    lines += ['', 'typedef struct { u16 input[8]; } Bag2Command;', '', 'const Bag2Command bdog_commands[3][81] = {']
    for cfg, (label, lists) in enumerate(zip(('NORMAL', 'MIX', 'EASY'), commands().values())):
        lines.append(f'    [{cfg}] = {{   /* {label} */')
        for cid in sorted(lists):
            lines.append(f'        [{cid}] = {{{{ {", ".join(NAMES[m] for m in lists[cid])} }}}},')
        lines.append('    },')
    lines += ['};', '']
    return '\n'.join(lines)


def fever_c(clips):
    lines = ['/* BAG1 Burger Dog Fever Time routines: his BAG1 32-beat clips (P_SHOPA2.DFS child 1, clips 82 and 83)',
             ' * with bdog_assets.events() applied (sound ids 0x1Dxx -> 0x27xx). The Fever entry plays them as a,',
             " * b, a in place of BAG2 Heat's three Fever clips. Each object is one bare clip (no size word). */",
             X.HEADER_NOTE, '#include "bag2_assets.h"', '']
    for data, sym, tname, comment in clips:
        lines += X.single_clip_c(data, sym, tname, comment)
    return '\n'.join(lines)


def textures_c(tims):
    lines = ['/* BAG1 Burger Dog model textures (BAG1 3D model TIMs; BAG1 2D art is never exported here). */',
             X.HEADER_NOTE, '#include "bag2_assets.h"', '',
             '/* The build moves each TIM to the CLUT/pixel VRAM position of the TIM it replaces',
             " * (build_frida_model.with_position) and letters the B-DOG HUD label into tim_main1; the",
             " * positions below are BAG1's. */", '']
    for data, sym, tname, title in tims:
        lines += X.tim_c(data, sym, tname, title)
    return '\n'.join(lines)


def sounds_c(banks):
    lines = ['/* BAG1 Burger Dog sound banks (SEDT: pBAV v7 header + SPU ADPCM samples + SFX id table). */',
             X.HEADER_NOTE, '#include "bag2_assets.h"', '']
    for data, sym, tname, title in banks:
        lines += X.sedt_c(data, sym, tname, title)
    return '\n'.join(lines)


FILES = {
    'bdog_model.c': lambda s: X.model_c(s['model'], 'bdog_model', 'BdogModel',
                                        'BAG1 Burger Dog model: BAG1 PLAYER2/P_SHOPA2.DFS child 0 in the BAG2 layout (bag1conv).'),
    'bdog_alt_model.c': lambda s: X.model_c(s['alt_model'], 'bdog_alt_model', 'BdogAltModel',
                                            'BAG1 Burger Dog costume-2 model: BAG1 PLAYER4/P_SHOPA4.DFS child 0 in the BAG2 layout.'),
    'bdog_prop.c': lambda s: X.model_c(s['prop'], 'bdog_prop', 'BdogProp',
                                       'BAG1 Burger Dog prop (the burger): BAG1 PLAYER2/P_SHOPA2.DFS child 2 in the BAG2 layout.'),
    'bdog_clips.c': lambda s: X.clips_c(s['clips'], 'bdog_clips', 'BdogClip',
                                        'BAG1 Burger Dog clip block: 101 BAG2 clip slots (his BAG1 clips by role, Hamm\'s donor).'),
    'bdog_textures.c': lambda s: textures_c([
        (s['tim_main0'], 'bdog_tim_main0', 'BdogTimMain0', 'Model TIM 0: BAG1 PLAYER1E/P_SHOPA1.DFS child 4'),
        (s['tim_main1'], 'bdog_tim_main1', 'BdogTimMain1', 'Model TIM 1: BAG1 PLAYER1E/P_SHOPA1.DFS child 5'),
        (s['tim_costume2'], 'bdog_tim_costume2', 'BdogTimCostume2',
         'Costume 2 model TIM 0: BAG1 PLAYER3E/P_SHOPA3.DFS child 4')]),
    'bdog_sounds.c': lambda s: sounds_c([
        (s['sfx_bank'], 'bdog_sfx_bank', 'BdogSfxBank',
         'BAG1 Burger Dog SFX bank: BAG1 P_SHOPA1.DFS child 6, SFX ids 0x1Dxx renumbered to 0x27xx'),
        (s['name_calls'], 'bdog_name_calls', 'BdogNameCalls',
         'BAG1 Burger Dog name calls: BAG1 P_SHOPA1.DFS child 7 reduced to ids 0x20D0 / 0x20D1 (P1 / P2)')]),
    'bdog_fever.c': lambda s: fever_c([
        (s['fever_a'], 'bdog_fever_clip_a', 'BdogFeverClipA', 'Fever clip a: BAG1 Burger Dog clip 82 (played 1st and 3rd)'),
        (s['fever_b'], 'bdog_fever_clip_b', 'BdogFeverClipB', 'Fever clip b: BAG1 Burger Dog clip 83 (played 2nd)')]),
    'bdog_commands.c': lambda s: commands_c(),
}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--force', action='store_true', help='overwrite existing C files')
    ap.add_argument('--check', action='store_true', help='compile the written files and compare with the producers')
    ap.add_argument('--only', nargs='+', choices=sorted(FILES), metavar='FILE')
    args = ap.parse_args()
    selected = args.only or list(FILES)
    existing = [n for n in selected if (OUT_DIR/n).exists()]
    if existing and not args.force:
        raise SystemExit(f'Refusing to overwrite existing C (the C is the source of truth): {", ".join(existing)}.')
    s = sources()
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    for name in selected:
        text = FILES[name](s)
        (OUT_DIR/name).write_text(text, encoding='utf-8', newline='\n')
        print(f'{name}: {len(text.encode()):,} bytes of C')
    if args.check:
        import c_assets
        built = c_assets.build_all(OUT_DIR, {k: v for k, v in g.ASSETS.items() if v[0] in selected})
        bad = [k for k in built if built[k] != s[k]]
        print('round trip:', 'OK' if not bad else f'MISMATCH {bad}')
        if bad:
            raise SystemExit(1)


if __name__ == '__main__':
    main()
