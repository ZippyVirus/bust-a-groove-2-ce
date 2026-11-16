"""BAG1 Burger Dog character assets (roster id 32), converted on BAG2 Heat's packages (BAG2 id 0).

NEW CE port tool (2026-11-05). Heat (BAG1)'s recipe (tools/heat1_assets.py, shared contract:
docs/PORTING_BAG1.md): BAG2 Heat's overlay/texture/sound packages are the frame, and everything that is
Burger Dog's replaces them. He is a roster character (docs/PORTING_BAG1.md s7a): roster id 32 binds to
slot 25 (P1) / 26 (P2), whose table rows copy BAG2 Heat's (template 0) apart from his record's
overrides. Original disc files are read-only; products go to OUT.

Sources (BAG1 USA, BAG1 id 13 "B-DOG", file stem SHOP): PLAYER1E/P_SHOPA1.DFS (children 0-2 = BAG1 2D
art, never used; 3 DBI_; 4/5 model TIMs; 6 SFX SEDT 0x1D00..0x1D09; 7 name calls 0x20D0/0x20F0/0x20D1),
PLAYER2/P_SHOPA2.DFS (model, 84 clips, prop = the burger, byte-identical to Hamm's child 2),
PLAYER3E/P_SHOPA3.DFS (only child 4 differs: costume 2's first model TIM), PLAYER4/P_SHOPA4.DFS
(costume 2 model geometry; clips and prop identical).

BAG1 facts (SCUS_942.63, read 2026-11-05): actor scale 800558FC[13] = 88 (Heat 128), winner voice
80054E3C[13] = 0x1D05, victim reaction 80054E78[13] = (202, 1) as Hamm's; commands and solo chains
(bag1_commands) equal Hamm's (BAG1 id 3); stage 13 -> 3 (80032264, 80021358): he dances on Hamm's
stage to Hamm's song, so he has no stage or song of his own.

Differences from Heat (BAG1):
- two model TIMs (children 4, 5) like Hamm; BAG2 Heat's third TIM is kept as an empty image (no texel
  of BAG2 Heat remains in what is uploaded), as his model has no slot-2 polygon;
- the prop: the model package is dfs([model, clips, burger]) like Hamm's (BAG2's prop loader reads
  child 2; tools/roster.py gives his slot the one-prop class);
- BAG1 SFX 0x1D00..0x1D09 equal CE Hamm's renumbered bank (0x1Dxx): renumbered 0x2700..0x270F
  (Strike (BAG1) 0x26xx); winner voice 0x1D05 -> 0x2705;
- his clips carry hand codes 0x514/0x515 only (the hot-dog sprite off/on, clip 62; no hand swaps, his
  hand handler has no codes 1..6: notes/bdog_port/OVERLAY_DIFF.md) and the attack clip (BAG1 63) has two
  type-0x10 events, 1 = take the burger out, 2 = throw it (as Hamm's);
- the reaction slots BAG1 has no clip for use Hamm's donor (build_frida_model.DONOR_MODEL, the
  root-normalised Kitty-N set Frida and Hamm use), never BAG2 Heat's gestures;
- the HUD label B-DOG (user decision 2026-11-05: BAG1's own in-game string) is lettered from BAG2's
  HUD name glyphs: B, - and O from BI-O, D from McLOAD, G as Gas-O's (built from COMET's C).
"""
import struct
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_frida_model as f

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT/'BAG2_build/generated/bdog/assets'
ASSET_DIR = ROOT/'decomp/bdog/assets'
CODE = 'SHOP'                      # BAG1 file stem
BAG1_ID = 13                       # BAG1 character id ("B-DOG")
SFX = {0x1D00+i: 0x2700+i for i in range(16)}
WIN_VOICE = 0x1D05                 # BAG1 table 80054E3C[13]
HAND_CODES = {0x514, 0x515}        # the only type-1 values his clips carry: hot-dog sprite off / on (clip 62)
FEVER_CLIPS = (82, 83, 82)         # his 32-beat routines, as every BAG1 port
BAG1_SCALE, BAG1_HEAT_SCALE = 88, 128   # 800558FC[13] / [0]
# BAG2 Heat (id 0): archive rows (CharOverlayRows / CharModelRows, costume 0), name-call sfx ids
# (LoadNameVoice 0x3000/0x3001) and Fever row (CharAnimBlock[0][0] = 20).
TEMPLATE = 0
TEX_ROWS = (93, 94)
MODEL_ROW = 129
FEVER_ROW = 20
NAME_VOICE = 0x3000
BAG1_NAME_CALLS = (0x20D0, 0x20D1)  # P_SHOPA1 child 7: P1 / P2 name calls (0x20F0 is "vs")
TIM_CHILDREN = (4, 5)              # P_SHOPA1 model TIMs, in BAG2 Heat's package order
LABEL_SLOT = 1                     # NameLabelRecords texture slot: his second model TIM
LABEL_H = 7                        # the in-match HUD font's height

ASSETS = {
    'model': ('bdog_model.c', 'bdog_model', 'model'),
    'alt_model': ('bdog_alt_model.c', 'bdog_alt_model', 'model'),
    'prop': ('bdog_prop.c', 'bdog_prop', 'model'),
    'clips': ('bdog_clips.c', 'bdog_clips', 'clips'),
    'tim_main0': ('bdog_textures.c', 'bdog_tim_main0', 'tim'),
    'tim_main1': ('bdog_textures.c', 'bdog_tim_main1', 'tim'),
    'tim_costume2': ('bdog_textures.c', 'bdog_tim_costume2', 'tim'),
    'sfx_bank': ('bdog_sounds.c', 'bdog_sfx_bank', 'sedt'),
    'name_calls': ('bdog_sounds.c', 'bdog_name_calls', 'sedt'),
    'fever_a': ('bdog_fever.c', 'bdog_fever_clip_a', 'clip'),     # BAG1 clip 82
    'fever_b': ('bdog_fever.c', 'bdog_fever_clip_b', 'clip'),     # BAG1 clip 83
    'commands': ('bdog_commands.c', 'bdog_commands', 'commands'),
}


def source(path):
    return f.kids((f.BAG1/path).read_bytes())


def draw_param():
    """CharDrawParam: BAG2 Heat's 85 scaled by BAG1's actor scale (Gas-O's rule, 85*116/128 = 77)."""
    return 85 * BAG1_SCALE // BAG1_HEAT_SCALE


def events(clip, own=True):
    """His sounds into 0x27xx, common ids kept; hand codes 0x514/0x515 kept; both attack events kept."""
    if len(clip) < 8:
        return clip
    b = bytearray(clip); o = struct.unpack_from('<I', b)[0]
    if not o:
        return clip
    r = o+struct.unpack_from('<I', b, o)[0]; p = r+4+2*struct.unpack_from('<H', b, r+2)[0]; start = p
    kept = []
    while struct.unpack_from('<H', b, p)[0]:
        typ, frame, val = struct.unpack_from('<3H', b, p); p += 6
        if typ == 2:
            val = ({**f.COMMON_SFX, **SFX}.get(val) if own else (val if val < 0x100 else None))
            if val is None:
                continue
        if typ == 1 and val not in HAND_CODES:
            continue
        kept.append((typ, frame, val))
    data = b''.join(struct.pack('<3H', *e) for e in kept)
    b[start:p+2] = data+bytes(p+2-start-len(data))
    return bytes(b)


def clip_block():
    """The 101-slot BAG2 clip block: his BAG1 clips by role (frozen ROLE/SLOT map), his own result
    clips (bag1_animation_policy), Hamm's root-normalised donor only in the slots BAG1 has no clip
    for, root height rescaled."""
    own, _ = f.anim.clip_list(source('PLAYER2/P_SHOPA2.DFS')[1])
    donor, _ = f.anim.clip_list(f.kids(f.kids(f.BAG2_BIN.read_bytes())[f.DONOR_MODEL])[1])
    assert len(own) == 84 and len(donor) == 101
    root = lambda c: np.array(f.anim.decode_clip(c)['tracks'][-1])[:, 1].mean()
    scale = root(own[0])/root(donor[0])
    ground = f.ground_rigs(source('PLAYER2/P_SHOPA2.DFS')[0], own[0], 'SHOP', f.DONOR_MODEL)   # floor contact per key (2026-11-14)
    from bag1_animation_policy import own_result
    out = bytearray()
    for i in range(101):
        kind, j = f.ROLE[i]
        if f.SLOT[f.ROLE[i]] != i:
            c = bytes(4)
        elif own_result(i) is not None:
            c = events(own[own_result(i)])
        elif kind == 'F':
            c = events(own[j])
        else:
            c = f.donor_clip(donor[j], scale, ground)
        out += struct.pack('<I', len(c))+c
    return bytes(out)+bytes(4)


def sound_bank(blob):
    b = bytearray(blob); n = struct.unpack_from('<I', b, 4)[0]; k = n//3
    for table in struct.unpack_from(f'<{n}I', b, 8)[2*k:]:
        for i in range(struct.unpack_from('<I', b, table)[0]):
            at = table+4+i*8; v = struct.unpack_from('<H', b, at)[0]
            assert v in SFX, hex(v)
            struct.pack_into('<H', b, at, SFX[v])
    return bytes(b)


def _crop(a):
    cols = [i for i in range(a.shape[1]) if a[:, i].any()]
    return a[:, cols[0]:cols[-1]+1]


def hud_label():
    """B-DOG in the in-match HUD font from stock glyphs (no BAG1 2D art): B, - and O from BI-O,
    D from McLOAD, G as Gas-O's label builds it from COMET's C. Glyphs overlap by their one-pixel
    outline, as in the retail labels and Gas-O's."""
    import gaso_assets
    folder = f.ASSETS/'hud_labels'
    bi, mc = (np.load(folder/f'{n}.npy') for n in ('c0_09_BI-O', 'c0_16_McLOAD'))
    parts = [_crop(bi[:, 0:15]), _crop(bi[:, 22:30]), _crop(mc[:, 77:93]), _crop(bi[:, 29:45]),
             gaso_assets.G_GLYPH]
    word = parts[0]
    for p in parts[1:]:
        word = np.concatenate([word[:, :-1], np.maximum(word[:, -1:], p[:, :1]), p[:, 1:]], axis=1)
    assert word.shape[0] == LABEL_H, word.shape
    return word


def _tim_pixels(tim):
    cs = struct.unpack_from('<I', tim, 8)[0]
    ps, x, y, w, h = struct.unpack_from('<I4H', tim, 8+cs)
    raw = np.frombuffer(tim[8+cs+12:8+cs+ps], np.uint8).reshape(h, w*2)
    pix = np.zeros((h, w*4), np.uint8); pix[:, 0::2] = raw & 15; pix[:, 1::2] = raw >> 4
    return pix


def _uv_boxes(models, slot):
    import bag2model
    from bag2gltf import PT
    boxes = []
    for model in models:
        nodes, _, _ = bag2model.parse_model(model)
        for nd in nodes:
            m = nd.get('mesh')
            if not m or m['type'] != 1:
                continue
            for k, recs in m['prims'].items():
                t = PT[k]
                if not t['textured']:
                    continue
                for r in recs:
                    if r[t['flags']] & 31 != slot:
                        continue
                    us = [r[c['uv']] for c in t['corners']]; vs = [r[c['uv']+1] for c in t['corners']]
                    boxes.append((min(us), min(vs), max(us), max(vs)))
    return boxes


def label_area_free(tim, rect, *models):
    """The label rectangle holds no texel of his TIM and no UV of any polygon textured from its slot."""
    u, v, w, h = rect
    if _tim_pixels(tim)[v:v+h, u:u+w].any():
        return False
    return not any(u0 < u+w and u <= u1 and v0 < v+h and v <= v1 for u0, v0, u1, v1 in _uv_boxes(models, LABEL_SLOT))


def label_rect(tim, width, *models):
    """First free width x LABEL_H strip (bottom rows first, as Gas-O's), scanning 8-pixel steps."""
    pix = _tim_pixels(tim)
    for v in range(pix.shape[0]-LABEL_H, -1, -1):
        for u in range(0, pix.shape[1]-width+1, 8):
            if label_area_free(tim, (u, v, width, LABEL_H), *models):
                return u, v
    raise ValueError('no free strip for the B-DOG label in his second model TIM')


def character_overlay(dbi, base):
    """BAG2 Heat's overlay with Burger Dog's BAG1 routines compiled from decomp/bdog/overlay
    (tools/bdog_overlay.py)."""
    import bdog_overlay
    return bdog_overlay.install(dbi, base)


def install_commands(dbi, side, table):
    """His dance commands (C asset bdog_commands.c, [mode][id] x 8 inputs) packed into BAG2 Heat's
    list region of this overlay copy (bag1_commands.repack)."""
    import bag1_commands
    cmds = {cfg: {} for cfg in range(3)}
    for e in range(3*81):
        entry = struct.unpack_from('<8H', table, 16*e)
        if entry[0]:
            cmds[e//81][e % 81] = list(entry[:entry.index(0)])
    body, _ = bag1_commands.repack(dbi[12:], (0x801CC510, 0x801D3B64)[side], TEMPLATE, side, cmds)
    return dbi[:12]+body


def template_commands():
    """BAG2 Heat's command lists {cfg: {id: masks}} (P1 overlay), the MIX/EASY fallbacks of modes()."""
    import bag1_commands
    retail = f.kids(f.BAG2_BIN.read_bytes())
    dbi = next(c for c in f.kids(retail[TEX_ROWS[0]]) if c[:4] == b'DBI_')
    return bag1_commands.read_lists(dbi[12:], 0x801CC510, TEMPLATE, 0)


def build_assets():
    import c_assets
    return c_assets.build_all(ASSET_DIR, ASSETS)


def label_record(a=None):
    """NameLabelRecords record {u, v, w, h, texture slot, 0} for his slot (both costumes)."""
    a = a or build_assets()
    w = hud_label().shape[1]
    u, v = label_rect(a['tim_main1'], w, a['model'], a['alt_model'])
    return bytes((u, v, w, LABEL_H, LABEL_SLOT, 0))


def _blank(tim):
    """The same TIM (header, CLUT, VRAM position) with every texel 0."""
    t = bytearray(tim); cs = struct.unpack_from('<I', t, 8)[0]
    ps = struct.unpack_from('<I', t, 8+cs)[0]
    t[8+cs+12:8+cs+ps] = bytes(ps-12)
    return bytes(t)


def character_entries():
    """His archive packages: BAG2 Heat's package frames around BAG1 Burger Dog's assets, compiled
    from the C sources in decomp/bdog/assets (tools/c_assets.py)."""
    a = build_assets()
    retail = f.kids(f.BAG2_BIN.read_bytes())
    result = {}
    for key in ('model', 'alt_model'):
        result[key] = f.dfs([a[key], a['clips'], a['prop']])
        assert len(result[key]) <= len(retail[MODEL_ROW]), 'larger than BAG2 Heat\'s model buffer'
    record = label_record(a)
    u, v, w = record[:3]
    label = hud_label()
    for side, entry in enumerate(TEX_ROWS):
        ch = f.kids(retail[entry])
        tims = [i for i, c in enumerate(ch) if c[:4] == b'\x10\0\0\0'
                and struct.unpack_from('<4H', c, 12+struct.unpack_from('<I', c, 8)[0])[:2] != (960, 200)]
        assert len(tims) == 3, tims
        for name, i in zip(('tim_main0', 'tim_main1'), tims):
            ch[i] = f.with_position(a[name], ch[i])
        ch[tims[2]] = _blank(ch[tims[2]])
        tex = bytearray(ch[tims[LABEL_SLOT]]); pix = 8+struct.unpack_from('<I', tex, 8)[0]+12
        for y in range(LABEL_H):
            for x in range(w):
                at, shift = pix+((v+y)*256+u+x)//2, 4*((u+x) & 1)
                tex[at] = (tex[at] & ~(15 << shift) & 0xFF) | int(label[y, x]) << shift
        ch[tims[LABEL_SLOT]] = bytes(tex)
        d = next(i for i, c in enumerate(ch) if c[:4] == b'DBI_')
        ch[d] = character_overlay(ch[d], (0x801CC510, 0x801D3B64)[side])
        ch[d] = install_commands(ch[d], side, a['commands'])
        ch[-2] = a['sfx_bank']
        ch[-1] = f.name_bank(ch[-1], NAME_VOICE+side, a['name_calls'], BAG1_NAME_CALLS[side])
        result[f'tex{side+1}'] = f.dfs(ch)
        # Costume 2 (BAG1 PLAYER3E) replaces only the first model TIM.
        ch[tims[0]] = f.with_position(a['tim_costume2'], ch[tims[0]])
        result[f'alt_tex{side+1}'] = f.dfs(ch)
    # Fever: his two 32-beat routines in BAG2 Heat's Fever set (row 20: clip set, common block).
    clipset, common = f.kids(retail[FEVER_ROW])
    kc, _ = f.anim.clip_list(clipset)
    fever = [a['fever_a'], a['fever_b'], a['fever_a']]+kc[3:]
    assert all(f.clip_beats(c) == 32 for c in fever[:3]) and all(len(c) <= 4 for c in fever[3:]), \
        [len(c) for c in kc]
    result['fever'] = f.dfs([b''.join(struct.pack('<I', len(c))+c for c in fever)+bytes(4), common])
    return result


if __name__ == '__main__':
    OUT.mkdir(parents=True, exist_ok=True)
    r = character_entries()
    for k, v in r.items():
        (OUT/f'{k}.dfs').write_bytes(v)
    print({k: len(v) for k, v in r.items()})
