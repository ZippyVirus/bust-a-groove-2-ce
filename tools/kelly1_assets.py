"""BAG1 Kelly character assets (roster id 33, "Kelly (1G)"), converted on BAG2 Kelly's packages (BAG2 id 4).

NEW CE port tool (2026-11-07), Strike (BAG1)'s recipe (tools/strike1_assets.py; shared contract:
docs/PORTING_BAG1.md) for a roster character (s7a, as tools/bdog_assets.py): BAG2 Kelly's overlay/texture/
sound packages are the frame, and everything that is BAG1 Kelly's replaces them. Roster id 33 binds to slot
25 (P1) / 26 (P2), whose table rows copy BAG2 Kelly's (template 4) apart from her record's overrides. BAG2
Kelly (id 4, costumes 0/1) keeps all of her rows. Original disc files are read-only; products go to OUT.

Sources: the USA BAG1 disc (extracted/BAG1_USA; the JP model, clips and second TIM are byte-identical, the
JP first model TIM differs). PLAYER1E/P_KERYA1.DFS (children 0-2 = BAG1 2D art, never used; 3 DBI_; 4/5
model TIMs; 6 SFX SEDT 0x1400..0x1408; 7 name calls 0x2040/0x20F0/0x2041), PLAYER2/P_KERYA2.DFS (model,
84 clips; no prop), PLAYER3E/P_KERYA3.DFS (only child 4 differs: costume 2's first model TIM),
PLAYER4/P_KERYA4.DFS (costume 2 model geometry; clips identical).

BAG1 facts (SCUS_942.63, read 2026-11-07): BAG1 id 4 (file stem KERY), actor scale 800558FC[4] = 131 (Heat
128), winner voice 80054E3C[4] = 0x1403, victim reaction 80054E78[4] = (201, 2) (pink hearts).

Differences from Strike (BAG1):
- BAG2 Kelly's package has three model TIMs; BAG1 Kelly fills the first two and the third (her bomb prop's)
  is kept as an empty image (no texel of BAG2 Kelly remains in what is uploaded), as Burger Dog's;
- her model package is dfs([model, clips]): no prop (her record leaves the slot's prop class at none);
- BAG1 SFX 0x1400..0x1408 (they collide with a native BAG2 bank) renumbered 0x2800..0x2808 (Burger Dog
  0x27xx); winner voice 0x1403 -> 0x2803;
- BAG2 Kelly's Fever row has four routine slots: her two 32-beat routines fill them as a, b, a, b;
- the HUD label is BAG2's own KELLY lettering (hud_labels/c0_04_KELLY.npy, the retail in-match label),
  copied into a free strip of one of her model TIMs with its own NameLabelRecords record.
"""
import struct
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_frida_model as f

ROOT = Path(__file__).resolve().parents[1]
BAG1_USA = ROOT/'extracted/BAG1_USA'
OUT = ROOT/'BAG2_build/generated/kelly1/assets'
ASSET_DIR = ROOT/'decomp/kelly1/assets'
CODE = 'KERY'                      # BAG1 file stem
BAG1_ID = 4                        # BAG1 character id (song, chart and table index)
SFX = {0x1400+i: 0x2800+i for i in range(16)}
WIN_VOICE = 0x1403                 # BAG1 table 80054E3C[4]
HAND_CODES = set(range(7))       # checked against her clips by kelly1_asset_export (tools/test_kelly1_port.py)
FEVER_CLIPS = (82, 83)             # her 32-beat routines
FEVER_ORDER = 'abab'               # BAG2 Kelly's four Fever slots
# BAG2 Kelly (id 1): archive rows (CharOverlayRows / CharModelRows, costume 0), name-call sfx ids
# (LoadNameVoice 0x3010/0x3011) and Fever row (CharAnimBlock[1][0] = 30).
TEMPLATE = 4
TEX_ROWS = (97, 98)
MODEL_ROW = 133
FEVER_ROW = 22
NAME_VOICE = 0x3040
BAG1_NAME_CALLS = (0x2040, 0x2041)  # P_KERYA1 child 7: P1 / P2 name calls (0x20F0 is "vs")
TIM_CHILDREN = (4, 5)              # P_KERYA1 model TIMs, in BAG2 Kelly's package order
LABEL_SLOTS = (1, 0)               # NameLabelRecords texture slot: her second model TIM, else the first
LABEL_W, LABEL_H = 72, 7           # the retail KELLY label (c0_04_KELLY.npy)
BAG1_SCALE, BAG1_HEAT_SCALE = 131, 128   # 800558FC[4] / [0]

ASSETS = {
    'model': ('kelly1_model.c', 'kelly1_model', 'model'),
    'alt_model': ('kelly1_alt_model.c', 'kelly1_alt_model', 'model'),
    'clips': ('kelly1_clips.c', 'kelly1_clips', 'clips'),
    'tim_main0': ('kelly1_textures.c', 'kelly1_tim_main0', 'tim'),
    'tim_main1': ('kelly1_textures.c', 'kelly1_tim_main1', 'tim'),
    'tim_costume2': ('kelly1_textures.c', 'kelly1_tim_costume2', 'tim'),
    'sfx_bank': ('kelly1_sounds.c', 'kelly1_sfx_bank', 'sedt'),
    'name_calls': ('kelly1_sounds.c', 'kelly1_name_calls', 'sedt'),
    'fever_a': ('kelly1_fever.c', 'kelly1_fever_clip_a', 'clip'),     # BAG1 clip 82
    'fever_b': ('kelly1_fever.c', 'kelly1_fever_clip_b', 'clip'),     # BAG1 clip 83
    'commands': ('kelly1_commands.c', 'kelly1_commands', 'commands'),
}


def source(path):
    return f.kids((BAG1_USA/path).read_bytes())


def draw_param():
    """CharDrawParam: 85 scaled by BAG1's actor scale (Gas-O's rule; 85*131/128 = 86)."""
    return 85 * BAG1_SCALE // BAG1_HEAT_SCALE


def events(clip, own=True):
    """Her sounds into 0x28xx, common ids kept; her hand codes kept; the attack events kept."""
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
    """The 101-slot BAG2 clip block: her BAG1 clips by role (frozen ROLE/SLOT map), her own result
    clips (bag1_animation_policy), BAG2 Kelly's clips only in the donor slots BAG1 has no clip for,
    root height rescaled."""
    own, _ = f.anim.clip_list(source('PLAYER2/P_KERYA2.DFS')[1])
    retail = f.kids(f.BAG2_BIN.read_bytes())
    donor, _ = f.anim.clip_list(f.kids(retail[MODEL_ROW])[1])
    assert len(own) == 84 and len(donor) == 101
    for i in range(101):
        kind, j = f.ROLE[i]
        if i not in f.BEATS_FREE and kind == 'F':
            assert f.clip_beats(own[j]) == f.clip_beats(donor[i]), f'clip {i}: beat count differs'
    root = lambda c: np.array(f.anim.decode_clip(c)['tracks'][-1])[:, 1].mean()
    scale = root(own[0])/root(donor[0])
    ground = f.ground_rigs(source('PLAYER2/P_KERYA2.DFS')[0], own[0], 'KERY', MODEL_ROW)   # floor contact per key (2026-11-14)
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
            c = f.donor_clip(donor[i], scale, ground)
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


def hud_label():
    """BAG2's own in-match KELLY label (retail pixels, hud_labels/c0_04_KELLY.npy)."""
    word = np.load(f.ASSETS/'hud_labels'/'c0_04_KELLY.npy')
    assert word.shape == (LABEL_H, LABEL_W), word.shape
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


def label_area_free(tims, slot, rect, *models):
    """The label rectangle holds no texel of any TIM drawn from that slot (both costumes) and no UV of
    any polygon textured from it."""
    u, v, w, h = rect
    if any(_tim_pixels(t)[v:v+h, u:u+w].any() for t in tims):
        return False
    return not any(u0 < u+w and u <= u1 and v0 < v+h and v <= v1 for u0, v0, u1, v1 in _uv_boxes(models, slot))


def label_place(a):
    """(slot, u, v): the first free LABEL_W x LABEL_H strip (bottom rows first, 8-pixel steps) in his
    second model TIM, else her first (whose costume-2 TIM must be free there too)."""
    models = (a['model'], a['alt_model'])
    for slot in LABEL_SLOTS:
        tims = [a['tim_main1']] if slot == 1 else [a['tim_main0'], a['tim_costume2']]
        pix = _tim_pixels(tims[0])
        for v in range(pix.shape[0]-LABEL_H, -1, -1):
            for u in range(0, pix.shape[1]-LABEL_W+1, 8):
                if label_area_free(tims, slot, (u, v, LABEL_W, LABEL_H), *models):
                    return slot, u, v
    raise ValueError('no free strip for the KELLY label in her model TIMs')


def character_overlay(dbi, base):
    """BAG2 Kelly's overlay with BAG1 Kelly's routines compiled from decomp/kelly1/overlay
    (tools/kelly1_overlay.py)."""
    import kelly1_overlay
    return kelly1_overlay.install(dbi, base)


def install_commands(dbi, side, table):
    """Her dance commands (C asset kelly1_commands.c, [mode][id] x 8 inputs) packed into BAG2 Kelly's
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
    """BAG2 Kelly's command lists {cfg: {id: masks}} (P1 overlay), the MIX/EASY fallbacks of modes()."""
    import bag1_commands
    retail = f.kids(f.BAG2_BIN.read_bytes())
    dbi = next(c for c in f.kids(retail[TEX_ROWS[0]]) if c[:4] == b'DBI_')
    return bag1_commands.read_lists(dbi[12:], 0x801CC510, TEMPLATE, 0)


def build_assets():
    import c_assets
    return c_assets.build_all(ASSET_DIR, ASSETS)


def label_record(a=None):
    """NameLabelRecords record {u, v, w, h, texture slot, 0} for roster id 33 (both costumes)."""
    a = a or build_assets()
    slot, u, v = label_place(a)
    return bytes((u, v, LABEL_W, LABEL_H, slot, 0))


def _paint_label(tim, u, v, label):
    tex = bytearray(tim); pix = 8+struct.unpack_from('<I', tex, 8)[0]+12
    w = struct.unpack_from('<H', tex, pix-4)[0]*2          # bytes per row (4bpp: 2 texels a byte)
    for y in range(LABEL_H):
        for x in range(LABEL_W):
            at, shift = pix+(v+y)*w+(u+x)//2, 4*((u+x) & 1)
            tex[at] = (tex[at] & ~(15 << shift) & 0xFF) | int(label[y, x]) << shift
    return bytes(tex)


def _blank(tim):
    """The same TIM (header, CLUT, VRAM position) with every texel 0 (bdog_assets._blank)."""
    t = bytearray(tim); cs = struct.unpack_from('<I', t, 8)[0]
    ps = struct.unpack_from('<I', t, 8+cs)[0]
    t[8+cs+12:8+cs+ps] = bytes(ps-12)
    return bytes(t)


def character_entries():
    """Her archive packages: BAG2 Kelly's package frames around BAG1 Kelly's assets, compiled from
    the C sources in decomp/kelly1/assets (tools/c_assets.py)."""
    a = build_assets()
    retail = f.kids(f.BAG2_BIN.read_bytes())
    result = {}
    for key in ('model', 'alt_model'):
        result[key] = f.dfs([a[key], a['clips']])
        assert len(result[key]) <= len(retail[MODEL_ROW]), 'larger than BAG2 Kelly\'s model buffer'
    record = label_record(a)
    u, v, _, _, slot = record[:5]
    label = hud_label()
    for side, entry in enumerate(TEX_ROWS):
        ch = f.kids(retail[entry])
        tims = [i for i, c in enumerate(ch) if c[:4] == b'\x10\0\0\0'
                and struct.unpack_from('<4H', c, 12+struct.unpack_from('<I', c, 8)[0])[:2] != (960, 200)]
        assert len(tims) == 3, tims
        for name, i in zip(('tim_main0', 'tim_main1'), tims):
            ch[i] = f.with_position(a[name], ch[i])
        ch[tims[2]] = _blank(ch[tims[2]])
        ch[tims[slot]] = _paint_label(ch[tims[slot]], u, v, label)
        d = next(i for i, c in enumerate(ch) if c[:4] == b'DBI_')
        ch[d] = character_overlay(ch[d], (0x801CC510, 0x801D3B64)[side])
        ch[d] = install_commands(ch[d], side, a['commands'])
        ch[-2] = a['sfx_bank']
        ch[-1] = f.name_bank(ch[-1], NAME_VOICE+side, a['name_calls'], BAG1_NAME_CALLS[side])
        result[f'tex{side+1}'] = f.dfs(ch)
        # Costume 2 (BAG1 PLAYER3) replaces only the first model TIM (label kept when it lives there).
        alt = f.with_position(a['tim_costume2'], ch[tims[0]])
        ch[tims[0]] = _paint_label(alt, u, v, label) if slot == 0 else alt
        result[f'alt_tex{side+1}'] = f.dfs(ch)
    # Fever: her two 32-beat routines in BAG2 Kelly's Fever set (row 22: clip set, common block).
    clipset, common = f.kids(retail[FEVER_ROW])
    kc, _ = f.anim.clip_list(clipset)
    n = len(FEVER_ORDER)
    fever = [a['fever_' + x] for x in FEVER_ORDER]+kc[n:]
    assert all(f.clip_beats(c) == 32 for c in fever[:n]) and all(len(c) <= 4 for c in fever[n:]), \
        [len(c) for c in kc]
    result['fever'] = f.dfs([b''.join(struct.pack('<I', len(c))+c for c in fever)+bytes(4), common])
    return result


if __name__ == '__main__':
    OUT.mkdir(parents=True, exist_ok=True)
    r = character_entries()
    for k, v in r.items():
        (OUT/f'{k}.dfs').write_bytes(v)
    print({k: len(v) for k, v in r.items()})
