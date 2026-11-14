"""One-time exporter: write BAG1 Capoeira's character assets as editable C source (decomp/capoeira1/assets).

NEW CE port tool (2026-11-13), the "first draft" step only, as tools/hiro1_asset_export.py is for Hiro (1G)
(generic C writers from tools/pinky_asset_export.py). Sources: the USA BAG1 disc (extracted/BAG1_USA). After the
first run the C files are the source of truth: edit them and rebuild with tools/c_assets.py
(capoeira1_assets.ASSETS); this exporter refuses to overwrite existing C unless --force is given.

Files written:
  capoeira1_model.c      capoeira1_model       BAG2 model block (BAG1 P_KAPOA2 child 0, bag1conv layout)
  capoeira1_alt_model.c  capoeira1_alt_model   BAG2 model block (BAG1 P_KAPOA4 child 0, costume-2 geometry)
  (the second alien, child 2 of each package, is byte-identical to child 0 and reuses the same model block)
  capoeira1_clips.c      capoeira1_clips       101-slot BAG2 clip block (capoeira1_assets.clip_block, BAG2 Capoeira donors)
  capoeira1_textures.c   capoeira1_tim_main0/1, capoeira1_tim_costume2_0/1
                                          model TIMs: P_KAPOA1 children 4, 5; P_KAPOA3 children 4, 5
  capoeira1_sounds.c     capoeira1_sfx_bank    his SFX SEDT, ids 0x1Axx -> 0x2Cxx (capoeira1_assets.sound_bank)
                       capoeira1_name_calls  BAG1 name-call SEDT reduced to his two calls (0x20A0, 0x20A1)
  capoeira1_fever.c      capoeira1_fever_clip_a, capoeira1_fever_clip_b   BAG1 clips 82, 83 after capoeira1_assets.events()
  capoeira1_commands.c   capoeira1_commands    [mode][id] dance commands (bag1_commands.modes(10, BAG2 Capoeira, counterpart=True))

No BAG1 2D artwork (docs/PORTING_BAG1.md s0): P_KAPOA1 children 0-2 are never exported.

  python tools/capoeira1_asset_export.py [--force] [--check] [--only FILE ...]
"""
import argparse
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT/'tools'))
import pinky_asset_export as X
import capoeira1_assets as g

OUT_DIR = g.ASSET_DIR
FEVER_DISTINCT = {'fever_a': 82, 'fever_b': 83}
X.HEADER_NOTE = ('/* Generated once by tools/capoeira1_asset_export.py from the original discs; this file is now\n'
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
            out.append(f'BAG2 clip {i}: BAG1 Capoeira clip {own_result(i)} (result clip)')
        elif kind == 'F':
            out.append(f'BAG2 clip {i}: BAG1 Capoeira clip {j}')
        else:
            out.append(f'BAG2 clip {i}: BAG2 Capoeira (archive row {g.MODEL_ROW}) clip {i}, root height rescaled')
    return out


X.clip_comments = clip_comments


def sources():
    f = g.f
    bag = g.source('PLAYER1E/P_KAPOA1.DFS')
    package = g.source('PLAYER2/P_KAPOA2.DFS')
    alternate = g.source('PLAYER4/P_KAPOA4.DFS')
    third = g.source('PLAYER3E/P_KAPOA3.DFS')
    assert package[1] == alternate[1] and len(package) == len(alternate) == 3, 'costume 2 shares the clips'
    assert package[2] == package[0] and alternate[2] == alternate[0], 'child 2 (second alien) = child 0'
    assert [i for i in range(len(bag)) if bag[i] != third[i]] == [5], 'costume 2 changes model TIM 1 only'
    assert len(bag) == 8, 'P_KAPOA1: 2D art 0-2, DBI_ 3, model TIMs 4/5, SFX 6, name calls 7'
    own, _ = f.anim.clip_list(package[1])
    return {
        'model': f.conv.convert(package[0]),
        'alt_model': f.conv.convert(alternate[0]),
        'clips': g.clip_block(),
        'tim_main0': bag[4],
        'tim_main1': bag[5],
        'tim_costume2_0': third[4],
        'tim_costume2_1': third[5],
        'sfx_bank': g.sound_bank(bag[6]),
        'name_calls': X.prune_sedt(bag[7], g.BAG1_NAME_CALLS),
        **{k: g.events(own[j]) for k, j in FEVER_DISTINCT.items()},
        'commands': commands_bytes(),
    }


def commands():
    import bag1_commands
    return bag1_commands.modes(g.BAG1_ID, g.template_commands(), counterpart=True)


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
    lines = ["/* BAG1 Capoeira's dance commands, BAG2 command modes NORMAL / MIX / EASY, indexed by command id.",
             ' *',
             " * NORMAL ids 1-42: BAG1's both-dance tree (moves table 80056708, shared by every BAG1 dancer) laid on",
             " * BAG2's Just chain: a no-Just keeps BAG1's column (the easier successor), a Just moves one column",
             ' * harder (user decision 2026-10-28). NORMAL ids 50-80: his own BAG1 solo chains (table 80056D10[10]):',
             ' * singles = first steps, pairs = consecutive steps, fours = whole chains, 77-80 = BAG1 finishers.',
             " * MIX: none here, on purpose. A 1st Groove variant inherits BAG2 Capoeira's own MIX lists: the packer",
             ' * keeps every list this table leaves empty (bag1_commands.modes(counterpart=True), user request',
             " * 2026-11-11). EASY: his directions, or BAG2 Capoeira's EASY list where the BAG1 command is a lone",
             ' * button. Ids 0, 43-49 are unused.',
             ' *',
             ' * Generated once by tools/capoeira1_asset_export.py (bag1_commands.modes(10, BAG2 Capoeira, counterpart=True)) from the original',
             ' * discs; this file is now the source of truth. Each entry lists the inputs in the order the player',
             " * enters them, ended by 0 (at most 7). tools/capoeira1_assets.py packs them into BAG2 Capoeira's list region. */",
             '#include "bag2_assets.h"', '']
    lines += [f'#define {n:8} 0x{m:04X}' for m, n in NAMES.items()]
    lines += ['', 'typedef struct { u16 input[8]; } Bag2Command;', '', 'const Bag2Command capoeira1_commands[3][81] = {']
    for cfg, (label, lists) in enumerate(zip(('NORMAL', 'MIX', 'EASY'), commands().values())):
        lines.append(f'    [{cfg}] = {{   /* {label} */')
        if not lists:
            lines.append(f"        /* inherited: BAG2 Capoeira's own {label} lists stay in the overlay */")
        for cid in sorted(lists):
            lines.append(f'        [{cid}] = {{{{ {", ".join(NAMES[m] for m in lists[cid])} }}}},')
        lines.append('    },')
    lines += ['};', '']
    return '\n'.join(lines)


def fever_c(clips):
    lines = ['/* BAG1 Capoeira Fever Time routines: his BAG1 32-beat clips (USA P_KAPOA2.DFS child 1, clips 82 and 83)',
             ' * with capoeira1_assets.events() applied (sound ids 0x1Axx -> 0x2Cxx). The Fever entry plays them as a,',
             " * b, a, b, a, b, a, b in place of BAG2 Capoeira's eight Fever clips. Each object is one bare clip (no size word). */",
             X.HEADER_NOTE, '#include "bag2_assets.h"', '']
    for data, sym, tname, comment in clips:
        lines += X.single_clip_c(data, sym, tname, comment)
    return '\n'.join(lines)


def textures_c(tims):
    lines = ['/* BAG1 Capoeira model textures (BAG1 3D model TIMs; BAG1 2D art is never exported here). */',
             X.HEADER_NOTE, '#include "bag2_assets.h"', '',
             '/* The build moves each TIM to the CLUT/pixel VRAM position of the TIM it replaces',
             " * (build_frida_model.with_position) and copies BAG2's CAPOEIRA HUD label into one of them; the",
             " * positions below are BAG1's. TIM 1 is the region-specific one (USA here). */", '']
    for data, sym, tname, title in tims:
        lines += X.tim_c(data, sym, tname, title)
    return '\n'.join(lines)


def sounds_c(banks):
    lines = ['/* BAG1 Capoeira sound banks (SEDT: pBAV v7 header + SPU ADPCM samples + SFX id table). */',
             X.HEADER_NOTE, '#include "bag2_assets.h"', '']
    for data, sym, tname, title in banks:
        lines += X.sedt_c(data, sym, tname, title)
    return '\n'.join(lines)


FILES = {
    'capoeira1_model.c': lambda s: X.model_c(s['model'], 'capoeira1_model', 'Capoeira1Model',
                                         'BAG1 Capoeira model (USA): BAG1 PLAYER2/P_KAPOA2.DFS child 0 in the BAG2 layout (bag1conv).'),
    'capoeira1_alt_model.c': lambda s: X.model_c(s['alt_model'], 'capoeira1_alt_model', 'Capoeira1AltModel',
                                             'BAG1 Capoeira costume-2 model (USA): BAG1 PLAYER4/P_KAPOA4.DFS child 0 in the BAG2 layout.'),
    'capoeira1_clips.c': lambda s: X.clips_c(s['clips'], 'capoeira1_clips', 'Capoeira1Clip',
                                         'BAG1 Capoeira clip block: 101 BAG2 clip slots (his BAG1 clips by role, BAG2 Capoeira donors).'),
    'capoeira1_textures.c': lambda s: textures_c([
        (s['tim_main0'], 'capoeira1_tim_main0', 'Capoeira1TimMain0', 'Model TIM 0: BAG1 USA PLAYER1E/P_KAPOA1.DFS child 4'),
        (s['tim_main1'], 'capoeira1_tim_main1', 'Capoeira1TimMain1', 'Model TIM 1: BAG1 USA PLAYER1E/P_KAPOA1.DFS child 5'),
        (s['tim_costume2_0'], 'capoeira1_tim_costume2_0', 'Capoeira1TimCostume2_0',
         'Costume 2 model TIM 0: BAG1 USA PLAYER3E/P_KAPOA3.DFS child 4'),
        (s['tim_costume2_1'], 'capoeira1_tim_costume2_1', 'Capoeira1TimCostume2_1',
         'Costume 2 model TIM 1: BAG1 USA PLAYER3E/P_KAPOA3.DFS child 5')]),
    'capoeira1_sounds.c': lambda s: sounds_c([
        (s['sfx_bank'], 'capoeira1_sfx_bank', 'Capoeira1SfxBank',
         'BAG1 Capoeira SFX bank: BAG1 USA P_KAPOA1.DFS child 6, SFX ids 0x1Axx renumbered to 0x2Cxx'),
        (s['name_calls'], 'capoeira1_name_calls', 'Capoeira1NameCalls',
         'BAG1 Capoeira name calls: BAG1 USA P_KAPOA1.DFS child 7 reduced to ids 0x20A0 / 0x20A1 (P1 / P2)')]),
    'capoeira1_fever.c': lambda s: fever_c([
        (s['fever_a'], 'capoeira1_fever_clip_a', 'Capoeira1FeverClipA', 'Fever clip a: BAG1 Capoeira clip 82 (odd slots)'),
        (s['fever_b'], 'capoeira1_fever_clip_b', 'Capoeira1FeverClipB', 'Fever clip b: BAG1 Capoeira clip 83 (even slots)')]),
    'capoeira1_commands.c': lambda s: commands_c(),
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
