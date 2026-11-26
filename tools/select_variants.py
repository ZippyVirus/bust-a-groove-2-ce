"""Character-select variants: resolve the registry and build the select variant package.

    python tools/select_variants.py            # resolve + compile; print the registry summary

The package (decomp/character_select/readable/select_variants/select_variants.c, NEW CE C) is
compiled with the PSn00bSDK GCC at VARIANT_PACKAGE_ADDR and appended to the select extras row
(archive row 212: Gas-O's stage preview and name label, loaded to 800C7800 by Gaso_SelectSetup in
every CharacterSelect_Init) by tools/build_gaso.py through attach(). Two enabled Studio C hooks
enter it (CE_Pool_SelectUpdate and NameLabel_Draw; see select_variants.h).

Registry: tools/select_variants.json, or the file named by BAG2CE_SELECT_VARIANTS (test fixtures
only; a fixture package is refused for the candidate output unless BAG2CE_SELECT_VARIANTS is set
explicitly). A variant is offered only when every 'requires' entry holds for this build:
  component:NAME          a Studio component of that name exists (BAG2 costume packages)
  port:NAME[/costume=N]   a finished port in tools/bag1_ports.json (with that costume)
  rows:TABLE.KEY          tools/native_tables.py TABLE has KEY (native-id costume rows)
Unavailable variants are dropped and reported, never mapped onto another character.

Stage origins: the registry's 'stages' list marks stage ids whose game is 'bag1' (same 'requires'
rules). Stage ids not listed are BAG2 stages. Origin metadata, not ids in code, decides every
label (2026-11-02), by one rule for characters and stages: the 1st Groove label marks only a BAG1
version of something BAG2 also has (a bag1 variant in a family with a bag2 variant; a bag1 stage
with a 'counterpart' BAG2 stage id), never BAG1-only characters or their stages.
"""
import argparse
import json
import os
import struct
import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))

ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIR = ROOT / 'decomp/character_select/readable/select_variants'
REGISTRY = ROOT / 'tools/select_variants.json'
LABEL_TIM = ROOT / 'tools/assets/select/first_groove.tim'
LABEL_JSON = ROOT / 'tools/assets/select/first_groove.json'
WORK = ROOT / 'BAG2_build/generated/select_variants'
PACKAGE_ADDR = 0x800CB200          # select_variants.h VARIANT_PACKAGE_ADDR
ROW_BASE = 0x800C7800              # row 212 load address (gaso_select.c PREVIEW)
ROW_LIMIT = 0x800F8CF8             # end of the row's load budget (decompressed entry 13)
PACKAGE_OFFSET = PACKAGE_ADDR - ROW_BASE
HEAT_PORTRAIT = 0x800D0000        # supplied 152x227 art in the fixed 152x240 TIM slot
HEAT1_PREVIEW = 0x800CD000         # select_variants.h: Heat (BAG1) stage preview TIM after the package
STRIKE1_PREVIEW = 0x800DA000       # Strike (BAG1) stage preview TIM after the Heat portrait (2026-11-02)
KELLY1_PREVIEW = 0x800E7000        # Kelly (BAG1) stage preview TIM after the Gas-O portrait (ends 800E60A0; 2026-11-07)
SHORTY1_PREVIEW = 0x800EA000       # Shorty (BAG1) stage preview TIM after Kelly's (ends 800E9DB8; 2026-11-09)
HIRO1_PREVIEW = 0x800ED000         # Hiro (BAG1) stage preview TIM after Shorty's (ends 800ECDB8; 2026-11-13)
KITTYN1_PREVIEW = 0x800F0000       # Kitty-N (BAG1) stage preview TIM after Hiro's (ends 800EFDB8; 2026-11-13)
CAPOEIRA1_PREVIEW = 0x800F3000     # Capoeira (BAG1) stage preview TIM after Kitty-N's (ends 800F2DB8; 2026-11-13)
ROBO1_PREVIEW = 0x800F5E00         # Robo-Z (BAG1) stage preview TIM after Capoeira (BAG1)'s 800F3000 (ends 800F5DB8); ends 800F8BB8 < ROW_LIMIT
FIRST_GROOVE_PIXELS = 0x800D9100   # 1st Groove texels (1056 B) in the gap after the Heat portrait (ends 800D90A0)
NAME_IMAGE_PIXELS = 0x800D9520     # name image texels (164x28 4bpp, 2296 B) after the 1st Groove texels (NEW CE 2026-11-16)
                                   # (moved out of the package 2026-11-15: the package had no room for name crops)
# NEW CE 2026-11-21 (the RANDOM cell and the portrait marks outgrew the package's room before HEAT1_PREVIEW): two more
# pieces of the same link, functions in sections .text.ext1 / .text.ext2. ext1 is the 584 bytes after Heat (BAG1)'s
# preview (ends 800CFDB8), which held the package's runtime CLUT buffer until then (select_soundtrack.PORTRAIT_CLUT, moved
# out of the row); ext2 is the tail after Gas-O's select label (gaso_select: the label block, its rect and 88 x 34 bytes, ends 800CB178); ext3 is the
# RAM of rows 1..12 of Heat's portrait TIM, which are blank (index 0, the art is bottom-aligned): the upload sends row 0
# for all 13 blank rows (select_variants.c upload_portrait, HEAT_BLANK), so only row 0 of them is in the row.
HEAT_BLANK = 13                    # select_variants.c HEAT_BLANK: 240 - 227
HEAT_KEEP = 0x220 + 152            # the TIM's header, CLUT and pixel row 0
EXT_SECTIONS = {'.ext1': (0x800CFDB8, 0x800D0000), '.ext2': (0x800CB178, PACKAGE_ADDR),
                '.ext3': (HEAT_PORTRAIT + HEAT_KEEP, HEAT_PORTRAIT + 0x220 + HEAT_BLANK * 152),
                # NEW CE 2026-11-25 (the pool editor's split icons): the SOUNDTRACK package's unused tail before Kelly
                # (BAG1)'s preview (select_soundtrack.PACKAGE_LIMIT moved down to its start)
                '.ext4': (0x800E6F48, 0x800E7000),
                # and the tail of SOUNDTRACK gap b after Shorty (BAG1)'s preview (select_soundtrack.GAPS['b'] shortened)
                '.ext5': (0x800ECFA0, 0x800ED000)}
EXT_PARTS = []                     # [(address, bytes)] of the last compile_package, for attach()
GASO_PORTRAIT = 0x800DD000         # supplied Gas-O art, top-aligned in the fixed 152x240 TIM slot (2026-11-03)
GASO_CROP_LEFT, GASO_CROP_BOTTOM = 66, 540   # source pixels: the portrait window ends at the upper leg
# Named stage previews stored in this row: registry name -> (address, registered port, builder module)
NAMED_PREVIEWS = {'HEAT1_PREVIEW': (HEAT1_PREVIEW, 'Heat (BAG1)', 'build_heat1'),
                  'STRIKE1_PREVIEW': (STRIKE1_PREVIEW, 'Strike (BAG1)', 'build_strike1'),
                  'KELLY1_PREVIEW': (KELLY1_PREVIEW, 'Kelly (BAG1)', 'build_kelly1'),
                  'SHORTY1_PREVIEW': (SHORTY1_PREVIEW, 'Shorty (BAG1)', 'build_shorty1'),
                  'HIRO1_PREVIEW': (HIRO1_PREVIEW, 'Hiro (BAG1)', 'build_hiro1'),
                  'KITTYN1_PREVIEW': (KITTYN1_PREVIEW, 'Kitty-N (BAG1)', 'build_kittyn1'),
                  'CAPOEIRA1_PREVIEW': (CAPOEIRA1_PREVIEW, 'Capoeira (BAG1)', 'build_capoeira1'),
                  'ROBO1_PREVIEW': (ROBO1_PREVIEW, 'Robo-Z (BAG1)', 'build_robo1')}
MAGIC = 0x53560000
OBJECTS = 24
STAGE_IDS = 32                     # select_variants.c STAGE_IDS (stage_flags entries)
NUMBER_SOURCE = 7                  # select_variants.c NUMBER_SOURCE (font palette row)
FLAG_FIRST_GROOVE, FLAG_TEMP, FLAG_SWAP_RB = 1, 2, 4
FLAG_NAME_IMAGE = 8                # select_variants.h VARIANT_NAME_IMAGE (NEW CE 2026-11-16)
NAME_IMAGES = ("robo_z",)          # registry "name_image" values: name_image_robo_z()
NAME_IMAGE_SIZE = (164, 28)        # select_variants.c NAME_IMAGE_W / NAME_IMAGE_H
FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0',
         '-Os', '-std=c11', '-ffreestanding', '-fno-builtin', '-fno-common', '-fno-stack-protector',
         '-fno-unwind-tables', '-fno-asynchronous-unwind-tables', '-Wall', '-Werror']
# Main Executable routines (code is never moved by the relink) and the routine in Character Select.
ROUTINES = dict(LoadImage=0x80048234, LoadImage2=0x8004A6A4, Font_DrawText=0x8001F970,
                Font_TextWidth=0x8001FD40, Sfx_Play=0x8002D230, VSync=0x8004010C,
                PolyFT4_DrawRect=0x80095830,
                rand=0x8004B5DC, Profile_FormatText=0x80093D90,   # NEW CE 2026-11-21: the RANDOM cell
                Portrait_Upload=0x80092100)                      # NEW CE 2026-11-22: VERSUS P2 (versus_p2)
# Studio addresses of Main Executable globals; the package uses their relinked addresses.
GLOBALS = dict(LINKED_PAD=0x8005FD60, LINKED_PLAYER_CHARACTER=0x8005FB90,
               LINKED_FONT_TABLES=0x8005F7A8, LINKED_FONT_SHEETS=0x80052048,
               LINKED_FONT_OT_TOP=0x8006EE74,
               LINKED_PLAYER_COSTUME=0x8005FB58, LINKED_ORDERING_TABLE=0x8006EE88,
               LINKED_GAME_TYPE=0x8005E6A4, LINKED_CHALLENGER=0x8005FB71, LINKED_CE_MARKER=0x8002ED48,
               LINKED_ACTIVE_SIDE=0x8005FBB8,
               LINKED_SIN_TABLE=0x8004F800, LINKED_POOL_ENTRIES=0x8005E9A8, LINKED_SELECT_OBJECTS=0x8005EEC0,
               LINKED_VERSUS_CPU=0x8001F7DE)   # NEW CE 2026-11-22: select_variants.h VERSUS_CPU (versus_p2)


def registry_path():
    env = os.environ.get('BAG2CE_SELECT_VARIANTS')
    return (ROOT / env) if env else REGISTRY


def load_registry(path=None):
    path = Path(path or registry_path())
    doc = json.loads(path.read_text(encoding='utf-8'))
    if doc.get('base'):
        base = json.loads((ROOT / doc['base']).read_text(encoding='utf-8'))
        families = {f['object']: f for f in base['families']}
        for f in doc.get('override', []):
            families[f['object']] = f
        doc = dict(doc, families=[families[k] for k in sorted(families)])
    return path, doc


def build_facts():
    """What this build actually contains: Studio components, finished ports, native-id rows."""
    import ce_ghidra
    import native_tables
    manifest = json.loads(ce_ghidra.MANIFEST.read_text())
    ports = json.loads((ROOT / 'tools/bag1_ports.json').read_text())['ports']
    return dict(components={c['name'] for c in manifest['components']},
                ports={p['name']: p for p in ports},
                rows={'PINKY_ROWS': native_tables.PINKY_ROWS, 'GASO_ROWS': native_tables.GASO_ROWS})


def requirement(req, facts):
    """(ok, port record or None, reason)."""
    kind, _, arg = req.partition(':')
    if kind == 'component':
        return arg in facts['components'], None, f'Studio component {arg!r}'
    if kind == 'port':
        name, _, cond = arg.partition('/')
        port = facts['ports'].get(name)
        if port is None:
            return False, None, f'port {name!r} not registered in tools/bag1_ports.json'
        if cond:
            key, _, value = cond.partition('=')
            if key != 'costume' or int(value) not in port.get('costumes', []):
                return False, port, f'port {name!r} has no {cond}'
        return True, port, f'port {name!r}'
    if kind == 'rows':
        table, _, key = arg.partition('.')
        rows = facts['rows'].get(table, {})
        return key in rows, None, f'native rows {arg}'
    raise ValueError(f'unknown requirement {req!r}')


def resolve(doc, facts):
    """Families/variants that exist in this build, plus the dropped ones with reasons."""
    families, variants, dropped = [], [], []
    by_object = {f['object']: f for f in doc['families']}
    if sorted(by_object) != list(range(OBJECTS)):
        raise ValueError('the registry needs exactly one family per select object 0..23')
    for obj in range(OBJECTS):
        fam = by_object[obj]
        first = len(variants)
        for n, v in enumerate(fam['variants']):
            reasons, port = [], None
            for req in v.get('requires', []):
                ok, p, why = requirement(req, facts)
                port = port or p
                if not ok:
                    reasons.append(why)
            if reasons:
                dropped.append(dict(object=obj, family=fam['name'], variant=n, game=v.get('game'), why=reasons))
                continue
            identity = v.get('identity', -1)
            if identity == 'port':
                if port is None or 'char_id' not in port:
                    raise ValueError(f"{fam['name']} variant {n}: identity 'port' needs a native-id port")
                identity = port['char_id']
            if identity == -1 and v['costume'] > 1 and obj < 18:
                raise ValueError(f"{fam['name']} variant {n}: BAG2 characters have costumes 0/1 only")
            flags = 0                            # FIRST_GROOVE: set below (counterpart rule)
            if v.get('temp_portrait'):
                if not doc.get('fixture'):
                    raise ValueError('temporary portraits are allowed in test fixtures only')
                flags |= FLAG_TEMP | (FLAG_SWAP_RB if v['temp_portrait'] == 'swap_rb' else 0)
            crop = (v.get('name_rows', 0), v.get('name_width', 0))       # NEW CE 2026-11-15: name crops
            if not (0 <= crop[0] < 256 and 0 <= crop[1] < 256):
                raise ValueError(f"{fam['name']} variant {n}: name_rows / name_width are bytes")
            if 'name_image' in v:                                        # NEW CE 2026-11-16: name images
                if v['name_image'] not in NAME_IMAGES or any(crop):
                    raise ValueError(f"{fam['name']} variant {n}: name_image must be one of {NAME_IMAGES}, "
                                     'without name_rows / name_width')
                flags |= FLAG_NAME_IMAGE
                crop = (NAME_IMAGE_SIZE[1], 0)       # NameLabel_Draw places a name of the image's height
            variants.append(dict(costume=v['costume'], identity=identity, portrait=v.get('portrait', obj),
                                 flags=flags, family=fam['name'], game=v.get('game'), name_crop=crop))
        # 1st Groove label (user rule 2026-11-02): only a BAG1 version of a character BAG2 also has, i.e. a
        # bag1 variant in a family that offers a bag2 variant in this build (Heat 03/04). BAG1-only
        # characters (Frida, Hamm, Pinky, Gas-O, Burger Dog) show their name alone.
        if any(x['game'] == 'bag2' for x in variants[first:]):
            for x in variants[first:]:
                if x['game'] == 'bag1':
                    x['flags'] |= FLAG_FIRST_GROOVE
        families.append(dict(object=obj, name=fam['name'], first=first, count=len(variants) - first))
    if len(variants) > 255:
        raise ValueError('the variant table index is a byte')
    return families, variants, dropped


def resolve_stages(doc, facts):
    """stage_flags[STAGE_IDS] from the registry's stage origins, plus the dropped entries."""
    flags, previews, dropped, seen = [0] * STAGE_IDS, [0] * STAGE_IDS, [], set()
    for entry in doc.get('stages', []):
        sid = entry['stage']
        if not 0 <= sid < STAGE_IDS or sid in seen:
            raise ValueError(f'stage origin {sid}: out of range or listed twice')
        seen.add(sid)
        if entry.get('game') not in ('bag1', 'bag2'):
            raise ValueError(f'stage {sid}: game must be bag1 or bag2')
        reasons = [why for ok, _, why in (requirement(r, facts) for r in entry.get('requires', [])) if not ok]
        if reasons:
            dropped.append(dict(stage=sid, name=entry.get('name'), why=reasons))
            continue
        # 1st Groove over the preview (user rule 2026-11-02): only a BAG1 stage whose character also has
        # a BAG2 stage ('counterpart': that stage id), e.g. Heat (BAG1) 17 -> Heat 0.
        if entry['game'] == 'bag1' and 'counterpart' in entry:
            if not 0 <= entry['counterpart'] < STAGE_IDS or entry['counterpart'] == sid:
                raise ValueError(f'stage {sid}: bad counterpart')
            flags[sid] = FLAG_FIRST_GROOVE
        if 'preview' in entry:
            name = entry['preview']
            previews[sid] = NAMED_PREVIEWS[name][0] if name in NAMED_PREVIEWS else int(name, 16)
    return (flags, previews), dropped


def label_texture():
    tim = LABEL_TIM.read_bytes()
    meta = json.loads(LABEL_JSON.read_text())
    tag, flag = struct.unpack_from('<II', tim)
    _, x, y, w, h = struct.unpack_from('<I4H', tim, 8)
    if (tag, flag, x, y, w, h) != (16, 0, 960, 376, 33, 16) or len(tim) != 20 + 66 * 16:
        raise ValueError('first_groove.tim must be the Lettering Studio First Groove preset: '
                         '132x16 4bpp, no CLUT, VRAM (960,376)')
    if (meta.get('preset'), meta.get('text'), meta.get('width'), meta.get('height')) != ('first-groove', '1st Groove', 132, 16):
        raise ValueError('first_groove.json does not record the First Groove preset export')
    return tim[20:]


# BAG2's ROBO-Z GOLD name (object 11's rectangle: label sheet 2, u 0, v 112, 164x50) inside BUST2.BIN entry 77
# (the label sheet's pixel block, 82-byte rows). Retail bytes, checked by hash.
ROBO_NAME_ENTRY, ROBO_NAME_OFFSET = 77, 0x2E0A0
ROBO_NAME_SHA256 = '1168f858cd6d3ca9b894a556a3e04bd769d45fd6dd8f63d9d568a3d13716f1c8'


def name_image_robo_z():
    """NEW CE 2026-11-16: ROBO-Z without GOLD, 164x28 4bpp in the name sheet's palette (indices 1..5 outline,
    6..15 fill). The 2026-11-15 crop (top 25 rows) cut ROBO-Z's bottom outline, because GOLD's outline merges with it.
    Here the fill of each line is a separate 8-connected component (ROBO-Z: rows 3..23, GOLD: rows 22..42); GOLD's
    fill is dropped and every outline texel is given to the nearer line. Where GOLD's fill is near (<= 5.5 px), the
    kept outline follows ROBO-Z's own measured edge profile (5 up to 2.2 px from the fill, then 4, 3, 2, 1 to 4.3 px)."""
    import hashlib
    import math
    data = (ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
    off, size = struct.unpack_from('<II', data, 8 + 8 * ROBO_NAME_ENTRY)
    src = data[off + ROBO_NAME_OFFSET:off + ROBO_NAME_OFFSET + 82 * 50]
    if ROBO_NAME_OFFSET + 82 * 50 > size or hashlib.sha256(src).hexdigest() != ROBO_NAME_SHA256:
        raise ValueError('BUST2.BIN entry 77 does not hold the retail ROBO-Z GOLD name where expected')
    W, H = 164, 50
    px = [[src[y * 82 + x // 2] >> 4 if x & 1 else src[y * 82 + x // 2] & 15 for x in range(W)] for y in range(H)]
    fill = {(x, y) for y in range(H) for x in range(W) if px[y][x] >= 6}
    comp, top, bottom = {}, [], []
    for start in sorted(fill, key=lambda p: (p[1], p[0])):
        if start in comp:
            continue
        members, stack = [start], [start]
        comp[start] = True
        while stack:
            x, y = stack.pop()
            for q in ((x + dx, y + dy) for dx in (-1, 0, 1) for dy in (-1, 0, 1)):
                if q in fill and q not in comp:
                    comp[q] = True
                    members.append(q)
                    stack.append(q)
        (top if max(p[1] for p in members) <= 24 else bottom).extend(members)
    if len(top) + len(bottom) != len(fill) or not top or not bottom or max(p[1] for p in top) > 23:
        raise ValueError('ROBO-Z GOLD: the two lines are not separate fill components')

    def near(p, pts):
        return min(math.hypot(p[0] - q[0], p[1] - q[1]) for q in pts if abs(p[0] - q[0]) < 12 and abs(p[1] - q[1]) < 12) \
            if any(abs(p[0] - q[0]) < 12 and abs(p[1] - q[1]) < 12 for q in pts) else 99.0

    def edge(d):
        for limit, value in ((2.2, 5), (2.8, 4), (3.3, 3), (3.8, 2), (4.3, 1)):
            if d <= limit:
                return value
        return 0
    top_set = set(top)
    rows = NAME_IMAGE_SIZE[1]
    out = [[0] * W for _ in range(rows)]
    for y in range(H):
        for x in range(W):
            v = px[y][x]
            if not v:
                continue
            if (x, y) in fill:
                value = v if (x, y) in top_set else 0
            else:
                dt, db = near((x, y), top), near((x, y), bottom)
                if db > 5.5:
                    value = v if dt <= db else 0
                else:
                    value = min(v, edge(dt)) if dt <= db + 1.5 else 0
            if value:
                if y >= rows:
                    raise ValueError(f'ROBO-Z name image: ink at row {y} beyond {rows} rows')
                out[y][x] = value
    return bytes(out[y][2 * i] | out[y][2 * i + 1] << 4 for y in range(rows) for i in range(W // 2))


def font_palette_row(row):
    """Row `row` of the font TIM CLUT (BUST2.BIN entry 0, child 0, CLUT at (896,240), 16x16)."""
    data = (ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
    off, size = struct.unpack_from('<II', data, 8)
    entry = data[off:off + size]
    assert entry[:4] == b'DFS_'
    child = struct.unpack_from('<I', entry, 8)[0]
    tim = entry[child:]
    tag, flag = struct.unpack_from('<II', tim)
    _, cx, cy, cw, ch = struct.unpack_from('<I4H', tim, 8)
    if (tag, flag & 8, cx, cy, cw, ch) != (16, 8, 896, 240, 16, 16):
        raise ValueError('font TIM CLUT is not where Font_DrawText expects it')
    return struct.unpack_from('<16H', tim, 20 + row * 32)


def pool_split(families, variants):
    """[24]: per select object, the rival-pool entry index of its family's 1st Groove variant when the family also
    offers its BAG2 self (a variant without an identity), else -1. NEW CE 2026-11-25 (pool editor split icons)."""
    import port_registry
    routes = [route for _, route in port_registry.POOL_ENTRIES]
    out = []
    for f in families:
        mine = variants[f['first']:f['first'] + f['count']]
        own = any(v['identity'] < 0 for v in mine)
        entry = next((routes.index(v['identity']) for v in mine if v['identity'] in routes), -1)
        out.append(entry if own else -1)
    return out


def registry_c(families, variants, stage_flags=None):
    out = ['/* GENERATED by tools/select_variants.py from the variant registry: do not edit. */',
           '#include "select_variants.h"', '']
    out.append('const SelectFamily variant_families[24] = {')
    out += [f'    {{ {f["first"]}, {f["count"]} }},   /* {f["object"]:2} {f["name"]} */' for f in families]
    out.append('};')
    out.append(f'const SelectVariant variant_table[{max(len(variants), 1)}] = {{')
    out += [f'    {{ {v["costume"]}, {v["identity"]}, {v["portrait"]}, 0x{v["flags"]:02X} }},   /* {v["family"]} ({v["game"]}) */'
            for v in variants] or ['    { 0, -1, 0, 0 },']
    out.append('};')
    out.append('/* Name crops (registry "name_rows" / "name_width"; 0 = the family rectangle), by variant. */')
    out.append(f'const unsigned char variant_name_crop[{max(len(variants), 1)}][2] = {{')
    out += [f'    {{ {v.get("name_crop", (0, 0))[0]}, {v.get("name_crop", (0, 0))[1]} }},   /* {v["family"]} ({v["game"]}) */'
            for v in variants] or ['    { 0, 0 },']
    out.append('};')
    out.append('/* Pool editor split icons (NEW CE 2026-11-25): the pool entry (tools/bag1_ports.json pool_entries index) of a')
    out.append(' * family 1st Groove variant when the family also offers its BAG2 self, else -1 (select_variants.c pool_icons). */')
    out.append('const signed char pool_split[24] = { ' + ', '.join(str(k) for k in pool_split(families, variants)) + ' };')
    stage_flags, previews = stage_flags or ([0] * STAGE_IDS, [0] * STAGE_IDS)
    out.append('/* Stage origins (registry "stages"): VARIANT_FIRST_GROOVE = a BAG1 stage. */')
    out.append(f'const unsigned char stage_flags[{STAGE_IDS}] = {{ ' + ', '.join(str(f) for f in stage_flags) + ' };')
    out.append('/* Added stages: preview TIM address (registry "preview"), 0 = native stage table. */')
    out.append(f'const unsigned int stage_previews[{STAGE_IDS}] = {{ ' + ', '.join(f'0x{a:08X}' for a in previews) + ' };')
    # the 1st Groove texels live in the row at FIRST_GROOVE_PIXELS (attach), not in the package. The font CLUT row
    # number_source_row (font_palette_row(NUMBER_SOURCE)) was dropped from the package on 2026-11-18: no code read it,
    # and its 32 bytes went to the SOUNDTRACK screen's hooks.
    return '\n'.join(out) + '\n'


def compile_package(families, variants, stage_flags=None):
    import relayout
    from ce_c_functions import toolchain
    tools = toolchain()
    tool = lambda name: str(tools['gcc']).replace('gcc.exe', name + '.exe')
    WORK.mkdir(parents=True, exist_ok=True)
    (WORK / 'registry.c').write_text(registry_c(families, variants, stage_flags), encoding='utf-8')
    defines = [f'-D{k}=0x{relayout.linked(v):08X}u' for k, v in GLOBALS.items()]
    defines.append(f'-DFIRST_GROOVE_PIXELS_ADDR=0x{FIRST_GROOVE_PIXELS:08X}u')
    defines.append(f'-DNAME_IMAGE_PIXELS_ADDR=0x{NAME_IMAGE_PIXELS:08X}u')
    import select_soundtrack                              # NEW CE 2026-11-18: the fixture CLUT buffer moved out
    defines.append(f'-DPORTRAIT_CLUT_ADDR=0x{select_soundtrack.PORTRAIT_CLUT:08X}u')
    import soundtrack_pick, soundtrack_songs              # NEW CE 2026-11-23: the last VERSUS choices in the save tail
    defines.append(f'-DVS_LAST_ADDR=0x{soundtrack_pick.song_ram() + 4 + soundtrack_songs.VS_LAST_AT:08X}u')
    objects = []
    for src in (SOURCE_DIR / 'select_variants.c', WORK / 'registry.c'):
        obj = WORK / (src.stem + '.o')
        subprocess.run([str(tools['gcc']), *FLAGS, *defines, '-I', str(SOURCE_DIR), '-c', str(src), '-o', str(obj)],
                       check=True)
        objects.append(str(obj))
    script = WORK / 'select_variants.ld'
    script.write_text(''.join(f'{k} = 0x{v:08X};\n' for k, v in ROUTINES.items()) +
                      'SECTIONS {\n' +
                      ''.join(f' {name} 0x{lo:08X} : {{ *(.text{name}*) }}\n' for name, (lo, _) in EXT_SECTIONS.items()) +
                      f' .text 0x{PACKAGE_ADDR:08X} : {{ KEEP(*(.header)) *(.text*) *(.rodata*) *(.data*) }}\n'
                      ' .bss : { *(.bss*) *(.sbss*) *(COMMON) }\n'
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    elf = WORK / 'select_variants.elf'
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'variant_package', *objects, '-o', str(elf)], check=True)
    code = WORK / 'select_variants.text.bin'
    subprocess.run([tool('objcopy'), '-O', 'binary', '-j', '.text', str(elf), str(code)], check=True)
    syms = subprocess.run([tool('nm'), str(elf)], check=True, capture_output=True, text=True).stdout
    sym = {line.split()[2]: int(line.split()[0], 16) & 0xFFFFFFFF for line in syms.splitlines() if len(line.split()) == 3}
    if sym.get('variant_package') != PACKAGE_ADDR:
        raise ValueError('the package header must be the first object')
    head = subprocess.run([tool('objdump'), '-h', str(elf)], check=True, capture_output=True, text=True).stdout
    bss = [l.split() for l in head.splitlines() if ' .bss ' in l]
    bss_end = int(bss[0][3], 16) + int(bss[0][2], 16) if bss else 0
    blob = code.read_bytes()
    EXT_PARTS.clear()
    for name, (lo, hi) in EXT_SECTIONS.items():
        part = WORK / f'select_variants{name}.bin'
        subprocess.run([tool('objcopy'), '-O', 'binary', '-j', name, str(elf), str(part)], check=True)
        data = part.read_bytes() if part.exists() else b''
        if lo + len(data) > hi:
            raise ValueError(f'select variants section {name}: {len(data)} bytes, room {hi - lo} at 0x{lo:08X}')
        EXT_PARTS.append((lo, data))
    total = max(len(blob), bss_end - PACKAGE_ADDR)
    blob += bytes(total - len(blob))                      # .bss is zero on the disc
    if PACKAGE_ADDR + len(blob) > HEAT1_PREVIEW:
        raise ValueError('the package runs into the Heat (BAG1) stage preview (select_variants.h HEAT1_PREVIEW)')
    if struct.unpack_from('<I', blob)[0] != MAGIC:
        raise ValueError('package magic missing')
    dis = subprocess.run([tool('objdump'), '-d', str(elf)], check=True, capture_output=True, text=True).stdout
    (WORK / 'select_variants.dis.txt').write_text(dis)
    return blob, sym


def build(write=True):
    """write=False (tests): leave package.bin, the record test_gaso_port compares row 212 with."""
    path, doc = load_registry()
    facts = build_facts()
    families, variants, dropped = resolve(doc, facts)
    stage_flags, stages_dropped = resolve_stages(doc, facts)
    blob, sym = compile_package(families, variants, stage_flags)
    report = dict(registry=str(path.relative_to(ROOT)), fixture=bool(doc.get('fixture')),
                  package=dict(address=f'0x{PACKAGE_ADDR:08X}', size=len(blob)),
                  counts={f['name']: f['count'] for f in families}, dropped=dropped,
                  bag1_stages=[i for i, f in enumerate(stage_flags[0]) if f], stages_dropped=stages_dropped,
                  globals={k: f'0x{__import__("relayout").linked(v):08X}' for k, v in GLOBALS.items()})
    if not write:
        return blob, report
    (WORK / 'package.bin').write_bytes(blob)
    (WORK / 'registry.json').write_text(json.dumps(dict(report, families=families, variants=variants), indent=1) + '\n')
    return blob, report


def attach(row):
    """The select extras row with the package at PACKAGE_OFFSET (row 212, tools/build_gaso.py)."""
    if len(row) > PACKAGE_OFFSET:
        raise ValueError(f'row 212 is {len(row)} bytes; the variant package starts at +0x{PACKAGE_OFFSET:X}')
    blob, report = build()
    print(f"select variants: {report['registry']} ({'FIXTURE' if report['fixture'] else 'release'}), "
          f"{len(blob)} bytes at 0x{PACKAGE_ADDR:08X}; dropped {len(report['dropped'])} unavailable variants")
    for address, data in EXT_PARTS:                       # ext2, between Gas-O's label and the package
        if address < PACKAGE_ADDR and data:
            if ROW_BASE + len(row) > address:
                raise ValueError(f'row 212 runs into select variants section at {address:08X}')
            row = row + bytes(address - ROW_BASE - len(row)) + data
    row = row + bytes(PACKAGE_OFFSET - len(row)) + blob
    parts = [(address, named_preview(name)) for name, (address, _, _) in NAMED_PREVIEWS.items()]
    heat = heat_portrait()
    if any(heat[0x220:0x220 + HEAT_BLANK * 152]):
        raise ValueError(f'Heat portrait: the top {HEAT_BLANK} rows must be blank (index 0); section ext3 uses rows 1..')
    parts.append((HEAT_PORTRAIT, heat[:HEAT_KEEP]))
    parts.append((HEAT_PORTRAIT + 0x220 + HEAT_BLANK * 152, heat[0x220 + HEAT_BLANK * 152:]))
    parts.append((GASO_PORTRAIT, gaso_portrait()))
    parts.append((FIRST_GROOVE_PIXELS, label_texture()))
    parts.append((NAME_IMAGE_PIXELS, name_image_robo_z()))
    parts += [(address, data) for address, data in EXT_PARTS if address > PACKAGE_ADDR]   # ext1 (ext2: before the package)
    import select_soundtrack                              # the SOUNDTRACK screen (CE marker 5), NEW CE 2026-11-18
    parts += select_soundtrack.attach_parts()
    for address, data in sorted(parts):
        if not data:
            continue
        if ROW_BASE + len(row) > address:
            raise ValueError(f'row 212 parts overlap before {address:08X}')
        row += bytes(address - ROW_BASE - len(row)) + data
    if ROW_BASE + len(row) > ROW_LIMIT:
        raise ValueError('the select extras row exceeds its load budget')
    return row


def heat_portrait():
    """Keep the supplied texels at their authored size, bottom-aligned in the retail slot."""
    from PIL import Image
    from hamm_assets import rgba_tim
    source = Image.open(ROOT / 'tools/assets/heat/select_art.png').convert('RGBA')
    if source.size != (152, 227):
        raise ValueError('Expected the supplied 152x227 Heat image')
    canvas = Image.new('RGBA', (152, 240))
    canvas.paste(source, (0, 240 - source.height))
    tim = rgba_tim(canvas, 1, (512, 0), (512, 240))
    assert len(tim) == 0x90A0
    return tim


def gaso_portrait_image():
    """The supplied square-pixel art at select-screen proportions: top-aligned, cropped at the upper leg, mirrored.

    The select screen is 512x240 at 4:3, so a texel is 5/8 as wide as tall (frida_assets.select_art).
    Source rows 0-539 fill the slot height (user request 2026-11-03), which leaves room for only 213.75 source
    columns: the window keeps the whole gas mask, so the backpack's far side and the outer glove run off the slot."""
    from PIL import Image
    source = Image.open(ROOT / 'tools/assets/gaso/select_art.png').convert('RGBA')
    if source.size != (324, 835):
        raise ValueError('Expected the supplied 324x835 Gas-O image')
    width = 152 * (GASO_CROP_BOTTOM / 240) * 5 / 8
    box = (GASO_CROP_LEFT, 0, GASO_CROP_LEFT + width, GASO_CROP_BOTTOM)
    # Premultiplied so transparent pixels do not bleed into the ink lines.
    scaled = source.convert('RGBa').resize((152, 240), Image.LANCZOS, box=box).convert('RGBA')
    # Mirrored by user request (2026-11-03): the asset faces right, the portrait faces left.
    return scaled.transpose(Image.FLIP_LEFT_RIGHT)


def gaso_portrait():
    from hamm_assets import rgba_tim
    tim = rgba_tim(gaso_portrait_image(), 1, (512, 0), (512, 240))
    assert len(tim) == 0x90A0
    return tim


def named_preview(name):
    """A port's stage preview TIM for NAMED_PREVIEWS[name], when the port is registered (else b'')."""
    _, port, module = NAMED_PREVIEWS[name]
    ports = json.loads((ROOT / 'tools/bag1_ports.json').read_text())['ports']
    if not any(p['name'] == port for p in ports):
        return b''
    import importlib
    return importlib.import_module(module).preview_tim()


def heat1_preview():
    """Heat (BAG1)'s stage preview TIM for HEAT1_PREVIEW, when his port is registered (else b'')."""
    return named_preview('HEAT1_PREVIEW')


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.parse_args()
    blob, report = build()
    print(json.dumps({k: report[k] for k in ('registry', 'fixture', 'package', 'counts')}, indent=1))
    for d in report['dropped']:
        print('unavailable:', d['family'], 'variant', d['variant'] + 1, d['game'], '-', '; '.join(d['why']))


if __name__ == '__main__':
    main()
