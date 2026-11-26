"""BAG1 Columbo character assets (roster id 40, "Columbo (1G)"), converted on BAG2 Columbo's packages (BAG2 id 12).

NEW CE port tool (2026-11-25), Shorty (1G)'s recipe (tools/shorty1_assets.py; shared contract: docs/PORTING_BAG1.md
s7a): BAG2 Columbo's overlay/texture/sound packages are the frame, and everything that is BAG1 Columbo's replaces
them. Roster id 40 binds to slot 25 (P1) / 26 (P2), whose table rows copy BAG2 Columbo's (template 12) apart from
his record's overrides. BAG2 Columbo (id 12, costumes 0/1) keeps all of his rows. Original disc files are read-only;
products go to OUT.

Sources: the USA BAG1 disc (extracted/BAG1_USA; the character comes from the US version, as every 1G port).
PLAYER1E/P_PET_A1.DFS (children 0-2 = BAG1 2D art, never used; 3 DBI_; 4/5 model TIMs, byte-identical to BAG1
Shorty's P_SYOWA1 children 4/5: Columbo is textured from her sheets; 6 SFX SEDT 0x1C00..; 7 name calls 0x20C0/0x20C1),
PLAYER2/P_PET_A2.DFS (model = BAG1 Shorty's child 2, 84 clips; no prop), PLAYER3E/P_PET_A3.DFS (children 4 and 5
differ: costume 2's two model TIMs), PLAYER4/P_PET_A4.DFS (byte-identical to A2: costume 2 has no geometry of its own).
notes/columbo1_port/PLAN.md.

BAG1 facts (SCUS_942.63, read 2026-11-25, notes/columbo1_port/research/bag1_tables.py): BAG1 id 12 (file stem PET_),
actor scale 800558FC[12] = 34 (Heat 128), winner voice 80054E3C[12] = 0x1C03, victim reaction 80054E78[12] = (202, 1),
name calls 80059B78[12] = 0x20C0 / 0x20C1, floor offset -64 (bind 800309D0).

Differences from Shorty (1G):
- no prop and no companion: his model package is dfs([model, clips]); his record has prop 0 and no template branches;
- costume 2 changes both model TIMs only (the costume-2 model row carries the same model);
- BAG1 SFX 0x1C00.. (CE Frida owns 0x1Cxx) renumbered 0x0F00.. (Robo-Z (1G) 0x2Dxx); winner voice 0x1C03 -> 0x0F03;
  the overlay's landing sound 0x1C06 -> 0x0F06 (tools/columbo1_overlay.py);
- the donor clips (BAG2-only slots) are BAG2 Columbo's (row 149), mapped by his overlay (row 113);
- BAG2 Columbo's Fever row 18 has three routine slots: his two 32-beat routines fill them as a, b, a;
- his clips send hand codes 101..103 (blink, from his own overlay only) and the attack event 1 (clip 63);
- the HUD label is BAG2's own COLUMBO lettering (hud_labels/c0_12_COLUMBO.npy, the retail in-match label).
"""
import struct
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_frida_model as f

ROOT = Path(__file__).resolve().parents[1]
BAG1_USA = ROOT/'extracted/BAG1_USA'
OUT = ROOT/'BAG2_build/generated/columbo1/assets'
ASSET_DIR = ROOT/'decomp/columbo1/assets'
CODE = 'PET_'                      # BAG1 file stem
BAG1_ID = 12                       # BAG1 character id (command and table index)
SFX = {0x1C00+i: 0x0F00+i for i in range(16)}
WIN_VOICE = 0x1C03                 # BAG1 table 80054E3C[12]
HAND_CODES = {0, 101, 102, 103}    # his overlay's hand codes (BAG1 801DA828)
FEVER_CLIPS = (82, 83)             # his 32-beat routines
FEVER_ORDER = 'aba'                # BAG2 Columbo's three Fever slots (FeverClipCount[12] = 3)
# BAG2 Columbo (id 12): archive rows (retail overlay/model row tables 80056778 / 80056850, costume 0),
# name-call sfx ids (LoadNameVoice 0x30C0/0x30C1) and Fever row (CharAnimBlock[12][0] = 18).
TEMPLATE = 12
TEX_ROWS = (113, 114)
MODEL_ROW = 149
FEVER_ROW = 18
MODEL_BUFFER_ROW = 129             # BAG2 Heat's model row = the runtime model buffer
NAME_VOICE = 0x30C0
BAG1_NAME_CALLS = (0x20C0, 0x20C1)  # P_PET_A1 child 7: P1 / P2 name calls
LABEL_SLOTS = (1, 0)               # NameLabelRecords texture slot: his second model TIM, else the first
LABEL_W, LABEL_H = 112, 7          # the retail COLUMBO label (c0_12_COLUMBO.npy)
BAG1_SCALE, BAG1_HEAT_SCALE = 34, 128   # 800558FC[12] / [0]
BAG1_DRAW_OFFSET = -64             # BAG1 bind 800309D0: id 12

ASSETS = {
    'model': ('columbo1_model.c', 'columbo1_model', 'model'),
    'clips': ('columbo1_clips.c', 'columbo1_clips', 'clips'),
    'tim_main0': ('columbo1_textures.c', 'columbo1_tim_main0', 'tim'),
    'tim_main1': ('columbo1_textures.c', 'columbo1_tim_main1', 'tim'),
    'tim_costume2_0': ('columbo1_textures.c', 'columbo1_tim_costume2_0', 'tim'),
    'tim_costume2_1': ('columbo1_textures.c', 'columbo1_tim_costume2_1', 'tim'),
    'sfx_bank': ('columbo1_sounds.c', 'columbo1_sfx_bank', 'sedt'),
    'name_calls': ('columbo1_sounds.c', 'columbo1_name_calls', 'sedt'),
    'fever_a': ('columbo1_fever.c', 'columbo1_fever_clip_a', 'clip'),     # BAG1 clip 82
    'fever_b': ('columbo1_fever.c', 'columbo1_fever_clip_b', 'clip'),     # BAG1 clip 83
    'commands': ('columbo1_commands.c', 'columbo1_commands', 'commands'),
}


def source(path):
    return f.kids((BAG1_USA/path).read_bytes())


def draw_param():
    """CharDrawParam: 85 scaled by BAG1's actor scale (Gas-O's rule; 85*34/128 = 22; BAG2 Columbo's own is 26)."""
    return 85 * BAG1_SCALE // BAG1_HEAT_SCALE


def events(clip, own=True):
    """His sounds into 0x0Fxx, common ids kept; his hand codes kept; the attack events kept."""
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
    """The 101-slot BAG2 clip block: his BAG1 clips by role (frozen ROLE/SLOT map), his own result clips
    (bag1_animation_policy), BAG2 Columbo's clips only in the donor slots BAG1 has no clip for, root height
    rescaled and grounded per key (ground_rigs)."""
    own, _ = f.anim.clip_list(source('PLAYER2/P_PET_A2.DFS')[1])
    retail = f.kids(f.BAG2_BIN.read_bytes())
    donor, _ = f.anim.clip_list(f.kids(retail[MODEL_ROW])[1])
    assert len(own) == 84 and len(donor) == 101
    for i in range(101):
        kind, j = f.ROLE[i]
        if i not in f.BEATS_FREE and kind == 'F':
            assert f.clip_beats(own[j]) == f.clip_beats(donor[i]), f'clip {i}: beat count differs'
    root = lambda c: np.array(f.anim.decode_clip(c)['tracks'][-1])[:, 1].mean()
    scale = root(own[0])/root(donor[0])
    ground = f.ground_rigs(source('PLAYER2/P_PET_A2.DFS')[0], own[0], 'PET_', MODEL_ROW)   # floor contact per key (2026-11-14)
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
    """BAG2's own in-match COLUMBO label (retail pixels, hud_labels/c0_12_COLUMBO.npy)."""
    word = np.load(f.ASSETS/'hud_labels'/'c0_12_COLUMBO.npy')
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


# Texel areas his own code reads from his second model TIM (slot 1), besides the model's UVs: the candy sprite
# (64 x 26 texels at record 1's u, v + 0x38, shorty1_attack.c candy_sprite) and the blink frames (6 x 32 VRAM
# units = 24 x 32 texels from pixel x +0x2A, three frames, shorty1_face place 1) and their target in TIM 0.
CODE_AREAS = {1: ((0, 0x38, 64, 26), (0x2A*4, 0, 18*4, 32)), 0: ((0x31*4, 0x80, 6*4, 32),)}


def label_area_free(tims, slot, rect, *models):
    """The label rectangle holds no texel his model or his code uses: no UV of any polygon textured from that
    slot (his model), no code area (CODE_AREAS) and, NEW for Columbo, texels of BAG1 Shorty's body there are
    allowed (his TIMs are her sheets; nothing of his reads them). Every costume's TIM of the slot is checked."""
    u, v, w, h = rect
    if any(a < u+w and u < a+aw and b < v+h and v < b+bh for a, b, aw, bh in CODE_AREAS.get(slot, ())):
        return False
    return not any(u0 < u+w and u <= u1 and v0 < v+h and v <= v1 for u0, v0, u1, v1 in _uv_boxes(models, slot))


def label_place(a):
    """(slot, u, v): the first LABEL_W x LABEL_H strip (bottom rows first, 8-pixel steps) of his second model TIM,
    else his first, that neither his model nor his code reads."""
    models = (a['model'],)
    for slot in LABEL_SLOTS:
        pix = _tim_pixels(a[f'tim_main{slot}'])
        for v in range(pix.shape[0]-LABEL_H, -1, -1):
            for u in range(0, pix.shape[1]-LABEL_W+1, 8):
                if label_area_free(None, slot, (u, v, LABEL_W, LABEL_H), *models):
                    return slot, u, v
    raise ValueError('no free strip for the COLUMBO label in his model TIMs')


def character_overlay(dbi, base):
    """BAG2 Columbo's overlay with BAG1 Columbo's routines compiled from decomp/columbo1/overlay
    (tools/columbo1_overlay.py)."""
    import columbo1_overlay
    return columbo1_overlay.install(dbi, base)


def install_commands(dbi, side, table):
    """His dance commands (C asset columbo1_commands.c, [mode][id] x 8 inputs) packed into BAG2 Columbo's list
    region of this overlay copy (bag1_commands.repack)."""
    import bag1_commands
    cmds = {cfg: {} for cfg in range(3)}
    for e in range(3*81):
        entry = struct.unpack_from('<8H', table, 16*e)
        if entry[0]:
            cmds[e//81][e % 81] = list(entry[:entry.index(0)])
    body, _ = bag1_commands.repack(dbi[12:], (0x801CC510, 0x801D3B64)[side], TEMPLATE, side, cmds)
    return dbi[:12]+body


def template_commands():
    """BAG2 Columbo's command lists {cfg: {id: masks}} (P1 overlay), the MIX/EASY fallbacks of modes()."""
    import bag1_commands
    retail = f.kids(f.BAG2_BIN.read_bytes())
    dbi = next(c for c in f.kids(retail[TEX_ROWS[0]]) if c[:4] == b'DBI_')
    return bag1_commands.read_lists(dbi[12:], 0x801CC510, TEMPLATE, 0)


def build_assets():
    import c_assets
    return c_assets.build_all(ASSET_DIR, ASSETS)


def label_record(a=None):
    """NameLabelRecords record {u, v, w, h, texture slot, 0} for roster id 40 (both costumes)."""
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


def model_tims(ch):
    """Indices of the model TIMs in a texture package (the (960, 200) HUD TIM of P1's package excluded)."""
    return [i for i, c in enumerate(ch) if c[:4] == b'\x10\0\0\0'
            and struct.unpack_from('<4H', c, 12+struct.unpack_from('<I', c, 8)[0])[:2] != (960, 200)]


def character_entries():
    """His archive packages: BAG2 Columbo's package frames around BAG1 Columbo's assets, compiled from the C
    sources in decomp/columbo1/assets (tools/c_assets.py)."""
    a = build_assets()
    retail = f.kids(f.BAG2_BIN.read_bytes())
    result = {}
    package = f.dfs([a['model'], a['clips']])
    # the runtime buffer is Heat's model row (docs/PORTING_BAG1.md s2: 340,816 B)
    assert len(package) <= len(retail[MODEL_BUFFER_ROW]), 'larger than the model buffer'
    result['model'] = result['alt_model'] = package       # costume 2 has no geometry of its own (A4 == A2)
    record = label_record(a)
    u, v, _, _, slot = record[:5]
    label = hud_label()
    for side, entry in enumerate(TEX_ROWS):
        ch = f.kids(retail[entry])
        tims = model_tims(ch)
        assert len(tims) == 2, tims
        frames = [ch[i] for i in tims]
        for name, i, frame in zip(('tim_main0', 'tim_main1'), tims, frames):
            ch[i] = f.with_position(a[name], frame)
        ch[tims[slot]] = _paint_label(ch[tims[slot]], u, v, label)
        d = next(i for i, c in enumerate(ch) if c[:4] == b'DBI_')
        ch[d] = character_overlay(ch[d], (0x801CC510, 0x801D3B64)[side])
        ch[d] = install_commands(ch[d], side, a['commands'])
        ch[-2] = a['sfx_bank']
        ch[-1] = f.name_bank(ch[-1], NAME_VOICE+side, a['name_calls'], BAG1_NAME_CALLS[side])
        result[f'tex{side+1}'] = f.dfs(ch)
        # Costume 2 (BAG1 PLAYER3) replaces both model TIMs; the label goes into its slot again.
        for k, (i, frame) in enumerate(zip(tims, frames)):
            ch[i] = f.with_position(a[f'tim_costume2_{k}'], frame)
        ch[tims[slot]] = _paint_label(ch[tims[slot]], u, v, label)
        result[f'alt_tex{side+1}'] = f.dfs(ch)
    # Fever: his two 32-beat routines in BAG2 Columbo's Fever set (row 18: clip set, common block).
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
