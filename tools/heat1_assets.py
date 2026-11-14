"""BAG1 Heat character assets (native id 23), converted on BAG2 Heat's packages (BAG2 id 0).

NEW CE port tool (2026-11-02). Same recipe as gaso_assets.py / pinky_assets.py (shared contract:
docs/PORTING_BAG1.md): BAG2 Heat's overlay/texture/sound packages are the frame, and everything
that is BAG1 Heat's replaces them (no BAG2 Heat remnants in what runs). Native id 23 copies BAG2
Heat's per-character tables (tools/native_tables.py) and overrides what differs. BAG2 Heat (id 0,
costumes 0/1) is untouched: id 23 has its own archive rows (native_tables.HEAT1_ROWS).
Original disc files are read-only; products go to OUT.

Sources (BAG1 USA): PLAYER1E/P_HEATA1.DFS (children 0-2 = BAG1 2D art, never used; 3 DBI_;
4/5/6 model TIMs; 7 SFX SEDT 0x1000..0x1007; 8 name calls 0x2000/0x20F0/0x2001),
PLAYER2/P_HEATA2.DFS (model, 84 clips; no prop), PLAYER3E/P_HEATA3.DFS (only child 4 differs:
costume 2's first model TIM), PLAYER4/P_HEATA4.DFS (costume 2 model geometry; clips identical).

Differences from Gas-O:
- three model TIMs (BAG2 Heat's package also has three), mapped in order;
- no prop: the model package is dfs([model, clips]) like BAG2 Heat's row 129;
- BAG1 SFX 0x1000..0x1007 collide with a native BAG2 bank (0x10xx): renumbered 0x2500..0x2507
  (Pinky 0x23xx, Gas-O 0x24xx); winner voice BAG1 0x1004 (80054E3C[0]) -> 0x2504;
- his clips carry only hand codes 1..6 (and 0); the attack clip (BAG1 63) has one type-0x10 event,
  value 1 at frame 1;
- the HUD label is BAG2's own HEAT lettering (hud_labels/c0_00_HEAT.npy, the retail in-match
  label), copied into a free strip of his second model TIM with its own NameLabelRecords record.
"""
import struct
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_frida_model as f

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT/'BAG2_build/generated/heat1/assets'
ASSET_DIR = ROOT/'decomp/heat1/assets'
CODE = 'HEAT'                      # BAG1 file stem
BAG1_ID = 0                        # BAG1 character id (song, chart and table index)
SFX = {0x1000+i: 0x2500+i for i in range(16)}
WIN_VOICE = 0x1004                 # BAG1 table 80054E3C[0]
HAND_CODES = set(range(7))
FEVER_CLIPS = (82, 83, 82)         # his 32-beat routines, as Frida/Hamm/Pinky/Gas-O
# BAG2 Heat (id 0): archive rows (CharOverlayRows / CharModelRows, costume 0), name-call sfx ids
# (LoadNameVoice 0x3000/0x3001) and Fever row (CharAnimBlock[0][0] = 20).
TEMPLATE = 0
TEX_ROWS = (93, 94)
MODEL_ROW = 129
FEVER_ROW = 20
NAME_VOICE = 0x3000
BAG1_NAME_CALLS = (0x2000, 0x2001)  # P_HEATA1 child 8: P1 / P2 name calls (0x20F0 is "vs")
TIM_CHILDREN = (4, 5, 6)           # P_HEATA1 model TIMs, in BAG2 Heat's package order
LABEL_SLOT = 1                     # NameLabelRecords texture slot: his second model TIM
LABEL_W, LABEL_H = 62, 7           # the retail HEAT label (c0_00_HEAT.npy)

ASSETS = {
    'model': ('heat1_model.c', 'heat1_model', 'model'),
    'alt_model': ('heat1_alt_model.c', 'heat1_alt_model', 'model'),
    'clips': ('heat1_clips.c', 'heat1_clips', 'clips'),
    'tim_main0': ('heat1_textures.c', 'heat1_tim_main0', 'tim'),
    'tim_main1': ('heat1_textures.c', 'heat1_tim_main1', 'tim'),
    'tim_main2': ('heat1_textures.c', 'heat1_tim_main2', 'tim'),
    'tim_costume2': ('heat1_textures.c', 'heat1_tim_costume2', 'tim'),
    'sfx_bank': ('heat1_sounds.c', 'heat1_sfx_bank', 'sedt'),
    'name_calls': ('heat1_sounds.c', 'heat1_name_calls', 'sedt'),
    'fever_a': ('heat1_fever.c', 'heat1_fever_clip_a', 'clip'),     # BAG1 clip 82
    'fever_b': ('heat1_fever.c', 'heat1_fever_clip_b', 'clip'),     # BAG1 clip 83
    'commands': ('heat1_commands.c', 'heat1_commands', 'commands'),
}


def source(path):
    return f.kids((f.BAG1/path).read_bytes())


def events(clip, own=True):
    """His sounds into 0x25xx, common ids kept; hand codes 0-6 kept; the attack event kept."""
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
    clips (bag1_animation_policy), BAG2 Heat's clips only in the donor slots BAG1 has no clip for,
    root height rescaled."""
    own, _ = f.anim.clip_list(source('PLAYER2/P_HEATA2.DFS')[1])
    retail = f.kids(f.BAG2_BIN.read_bytes())
    donor, _ = f.anim.clip_list(f.kids(retail[MODEL_ROW])[1])
    assert len(own) == 84 and len(donor) == 101
    for i in range(101):
        kind, j = f.ROLE[i]
        if i not in f.BEATS_FREE and kind == 'F':
            assert f.clip_beats(own[j]) == f.clip_beats(donor[i]), f'clip {i}: beat count differs'
    root = lambda c: np.array(f.anim.decode_clip(c)['tracks'][-1])[:, 1].mean()
    scale = root(own[0])/root(donor[0])
    ground = f.ground_rigs(source('PLAYER2/P_HEATA2.DFS')[0], own[0], 'HEAT', MODEL_ROW)   # floor contact per key (2026-11-14)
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
    """BAG2's own in-match HEAT label (retail pixels, hud_labels/c0_00_HEAT.npy)."""
    word = np.load(f.ASSETS/'hud_labels'/'c0_00_HEAT.npy')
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


def label_area_free(tim, rect, *models):
    """The label rectangle holds no texel of his TIM and no UV of any polygon textured from its slot."""
    u, v, w, h = rect
    if _tim_pixels(tim)[v:v+h, u:u+w].any():
        return False
    return not any(u0 < u+w and u <= u1 and v0 < v+h and v <= v1 for u0, v0, u1, v1 in _uv_boxes(models, LABEL_SLOT))


def label_rect(tim, *models):
    """First free LABEL_W x LABEL_H strip (bottom rows first, as Gas-O's), scanning 8-pixel steps."""
    pix = _tim_pixels(tim)
    for v in range(pix.shape[0]-LABEL_H, -1, -1):
        for u in range(0, pix.shape[1]-LABEL_W+1, 8):
            if label_area_free(tim, (u, v, LABEL_W, LABEL_H), *models):
                return u, v
    raise ValueError('no free strip for the HEAT label in his second model TIM')


def character_overlay(dbi, base):
    """BAG2 Heat's overlay with BAG1 Heat's routines compiled from decomp/heat1/overlay (tools/heat1_overlay.py)."""
    import heat1_overlay
    return heat1_overlay.install(dbi, base)


def install_commands(dbi, side, table):
    """His dance commands (C asset heat1_commands.c, [mode][id] x 8 inputs) packed into BAG2 Heat's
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
    """NameLabelRecords record {u, v, w, h, texture slot, 0} for id 23 (both costumes)."""
    a = a or build_assets()
    u, v = label_rect(a['tim_main1'], a['model'], a['alt_model'])
    return bytes((u, v, LABEL_W, LABEL_H, LABEL_SLOT, 0))


def character_entries():
    """His archive packages: BAG2 Heat's package frames around BAG1 Heat's assets, compiled from the
    C sources in decomp/heat1/assets (tools/c_assets.py)."""
    a = build_assets()
    retail = f.kids(f.BAG2_BIN.read_bytes())
    result = {}
    for key in ('model', 'alt_model'):
        result[key] = f.dfs([a[key], a['clips']])
        assert len(result[key]) <= len(retail[MODEL_ROW]), 'larger than BAG2 Heat\'s model buffer'
    record = label_record(a)
    u, v, w = record[:3]
    label = hud_label()
    for side, entry in enumerate(TEX_ROWS):
        ch = f.kids(retail[entry])
        tims = [i for i, c in enumerate(ch) if c[:4] == b'\x10\0\0\0'
                and struct.unpack_from('<4H', c, 12+struct.unpack_from('<I', c, 8)[0])[:2] != (960, 200)]
        assert len(tims) == 3, tims
        for name, i in zip(('tim_main0', 'tim_main1', 'tim_main2'), tims):
            ch[i] = f.with_position(a[name], ch[i])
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
