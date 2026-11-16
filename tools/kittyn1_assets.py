"""BAG1 Kitty-N character assets (roster id 36, "Kitty-N (1G)"), converted on BAG2 Kitty-N's packages (BAG2 id 7).

NEW CE port tool (2026-11-13), Hiro (1G)'s recipe (tools/hiro1_assets.py; shared contract: docs/PORTING_BAG1.md
s7a): BAG2 Kitty-N's overlay/texture/sound packages are the frame, and everything that is BAG1 Kitty-N's replaces
them. Roster id 36 binds to slot 25 (P1) / 26 (P2), whose table rows copy BAG2 Kitty-N's (template 7) apart from
her record's overrides. BAG2 Kitty-N (id 7, costumes 0/1) keeps all of her rows. Original disc files are read-only;
products go to OUT. Decisions: notes/kittyn1_port/PLAN.md.

Sources: the **USA** BAG1 disc (extracted/BAG1_USA; the regions' character files differ only in BAG1 2D art,
the overlay compiled against its own executable, and the BAG1 HUD name strip in model TIM 1, which is replaced by
BAG2's own label anyway: notes/kittyn1_port/research/model_tims.png). PLAYER1E/P_KITYA1.DFS (children 0-2 = BAG1 2D
art, never used; 3 DBI_; 4/5 model TIMs; 6 SFX SEDT 0x1900..0x1909; 7 name calls 0x2070/0x20F0/0x2071),
PLAYER2/P_KITYA2.DFS (model, 84 clips, prop child 2), PLAYER3E/P_KITYA3.DFS (children 4 and 5 differ: costume 2's
model TIMs), PLAYER4/P_KITYA4.DFS (costume 2 model geometry; clips and prop identical).

BAG1 facts (SCUS_942.63, read 2026-11-13): BAG1 id 7 (file stem KITY), actor scale 800558FC[7] = 121 (Heat 128),
winner voice 80054E3C[7] = 0x1905, victim reaction 80054E78[7] = (201, 2), name calls 80059B78[7] = 0x2070 / 0x2071.

Differences from Hiro (1G):
- two model TIMs (64x256 each), as BAG2 Kitty-N's package; costume 2 changes both TIMs and the model geometry;
- her model package is dfs([model, clips, prop]) as BAG1's: child 2 is her one-node prop, drawn by her overlay
  (registry `prop`);
- BAG1 SFX 0x1900.. renumbered 0x2B00.. (Hiro 0x2Axx); winner voice 0x1905 -> 0x2B05; the overlay's own Sfx_Play
  immediates are renumbered the same way (tools/kittyn1_overlay.py);
- BAG2 Kitty-N's Fever row has five routine slots: her two 32-beat routines fill them as a, b, a, b, a;
- her clips send hand codes 1..6 and the attack event (type 0x10) at clip 63 frame 76 (value 0): kept for her
  overlay;
- the HUD label is BAG2's own KITTY-N lettering (hud_labels/c0_07_KITTY-N.npy, the retail in-match label).
"""
import struct
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_frida_model as f

ROOT = Path(__file__).resolve().parents[1]
BAG1_USA = ROOT/'extracted/BAG1_USA'
OUT = ROOT/'BAG2_build/generated/kittyn1/assets'
ASSET_DIR = ROOT/'decomp/kittyn1/assets'
CODE = 'KITY'                      # BAG1 file stem
BAG1_ID = 7                        # BAG1 character id (song, chart and table index)
SFX = {0x1900+i: 0x2B00+i for i in range(16)}
WIN_VOICE = 0x1905                 # BAG1 table 80054E3C[7]
HAND_CODES = {0, 1, 2, 3, 4, 5, 6, 101, 102, 103, 104, 105, 106}   # kittyn1_overlay's hand codes (her clips send 1..6)
FEVER_CLIPS = (82, 83)             # her 32-beat routines
FEVER_ORDER = 'ababa'              # BAG2 Kitty-N's five Fever slots (row 23 holds five 32-beat clips)
# BAG2 Kitty-N (id 7): archive rows (retail overlay/model row tables 80056778 / 80056850, costume 0 and 1),
# name-call sfx ids (LoadNameVoice 0x3070/0x3071) and Fever row (CharAnimBlock[7][0] = 23).
TEMPLATE = 7
TEX_ROWS = (99, 100)
ALT_TEX_ROWS = (171, 172)          # BAG2 Kitty-N costume 2, P1 / P2 (80056778 + 36 entries)
MODEL_ROW = 135
FEVER_ROW = 23
MODEL_BUFFER_ROW = 129             # BAG2 Heat's model row = the runtime model buffer
NAME_VOICE = 0x3070
BAG1_NAME_CALLS = (0x2070, 0x2071)  # P_KITYA1 child 7: P1 / P2 name calls
TIM_CHILDREN = (4, 5)              # P_KITYA1 model TIMs, in BAG2 Kitty-N's package order
LABEL_SLOTS = (1, 0)               # NameLabelRecords texture slot: her second model TIM, then the first
LABEL_W, LABEL_H = 89, 7           # the retail KITTY-N label (c0_07_KITTY-N.npy; asserted by hud_label())
BAG1_SCALE, BAG1_HEAT_SCALE = 121, 128   # 800558FC[7] / [0]

ASSETS = {
    'model': ('kittyn1_model.c', 'kittyn1_model', 'model'),
    'alt_model': ('kittyn1_alt_model.c', 'kittyn1_alt_model', 'model'),
    'prop': ('kittyn1_prop.c', 'kittyn1_prop', 'model'),
    'clips': ('kittyn1_clips.c', 'kittyn1_clips', 'clips'),
    'tim_main0': ('kittyn1_textures.c', 'kittyn1_tim_main0', 'tim'),
    'tim_main1': ('kittyn1_textures.c', 'kittyn1_tim_main1', 'tim'),
    'tim_costume2_0': ('kittyn1_textures.c', 'kittyn1_tim_costume2_0', 'tim'),
    'tim_costume2_1': ('kittyn1_textures.c', 'kittyn1_tim_costume2_1', 'tim'),
    'sfx_bank': ('kittyn1_sounds.c', 'kittyn1_sfx_bank', 'sedt'),
    'name_calls': ('kittyn1_sounds.c', 'kittyn1_name_calls', 'sedt'),
    'fever_a': ('kittyn1_fever.c', 'kittyn1_fever_clip_a', 'clip'),     # BAG1 clip 82
    'fever_b': ('kittyn1_fever.c', 'kittyn1_fever_clip_b', 'clip'),     # BAG1 clip 83
    'commands': ('kittyn1_commands.c', 'kittyn1_commands', 'commands'),
}


def source(path):
    return f.kids((BAG1_USA/path).read_bytes())


def draw_param():
    """CharDrawParam: 85 scaled by BAG1's actor scale (Gas-O's rule; 85*144/128 = 95)."""
    return 85 * BAG1_SCALE // BAG1_HEAT_SCALE


def events(clip, own=True):
    """Her sounds into 0x2Bxx, common ids kept; her hand codes kept; the attack events kept."""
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
    clips (bag1_animation_policy), BAG2 Kitty-N's clips only in the donor slots BAG1 has no clip for,
    root height rescaled."""
    own, _ = f.anim.clip_list(source('PLAYER2/P_KITYA2.DFS')[1])
    retail = f.kids(f.BAG2_BIN.read_bytes())
    donor, _ = f.anim.clip_list(f.kids(retail[MODEL_ROW])[1])
    assert len(own) == 84 and len(donor) == 101
    for i in range(101):
        kind, j = f.ROLE[i]
        if i not in f.BEATS_FREE and kind == 'F':
            assert f.clip_beats(own[j]) == f.clip_beats(donor[i]), f'clip {i}: beat count differs'
    root = lambda c: np.array(f.anim.decode_clip(c)['tracks'][-1])[:, 1].mean()
    scale = root(own[0])/root(donor[0])
    ground = f.ground_rigs(source('PLAYER2/P_KITYA2.DFS')[0], own[0], 'KITY', MODEL_ROW)   # floor contact per key (2026-11-14)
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
    """BAG2's own in-match KITTY-N label (retail pixels, hud_labels/c0_07_KITTY-N.npy)."""
    word = np.load(f.ASSETS/'hud_labels'/'c0_07_KITTY-N.npy')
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
    any polygon textured from it (both costume models)."""
    u, v, w, h = rect
    if any(_tim_pixels(t)[v:v+h, u:u+w].any() for t in tims):
        return False
    return not any(u0 < u+w and u <= u1 and v0 < v+h and v <= v1 for u0, v0, u1, v1 in _uv_boxes(models, slot))


def label_place(a):
    """(slot, u, v): the first free LABEL_W x LABEL_H strip (bottom rows first, 8-pixel steps) in her
    model TIMs in LABEL_SLOTS order; both costumes' TIMs of that slot must be free there."""
    models = (a['model'], a['alt_model'], a['prop'])      # the prop is textured from her model TIMs too
    for slot in LABEL_SLOTS:
        tims = [a[f'tim_main{slot}'], a[f'tim_costume2_{slot}']]
        pix = _tim_pixels(tims[0])
        for v in range(pix.shape[0]-LABEL_H, -1, -1):
            for u in range(0, pix.shape[1]-LABEL_W+1, 8):
                if label_area_free(tims, slot, (u, v, LABEL_W, LABEL_H), *models):
                    return slot, u, v
    raise ValueError('no free strip for the KITTY-N label in her model TIMs')


def character_overlay(dbi, base):
    """BAG2 Kitty-N's overlay with BAG1 Kitty-N's routines compiled from decomp/kittyn1/overlay
    (tools/kittyn1_overlay.py)."""
    import kittyn1_overlay
    return kittyn1_overlay.install(dbi, base)


def install_commands(dbi, side, table):
    """Her dance commands (C asset kittyn1_commands.c, [mode][id] x 8 inputs) packed into BAG2 Kitty-N's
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
    """BAG2 Kitty-N's command lists {cfg: {id: masks}} (P1 overlay), the MIX/EASY fallbacks of modes()."""
    import bag1_commands
    retail = f.kids(f.BAG2_BIN.read_bytes())
    dbi = next(c for c in f.kids(retail[TEX_ROWS[0]]) if c[:4] == b'DBI_')
    return bag1_commands.read_lists(dbi[12:], 0x801CC510, TEMPLATE, 0)


def build_assets():
    import c_assets
    return c_assets.build_all(ASSET_DIR, ASSETS)


def label_record(a=None):
    """NameLabelRecords record {u, v, w, h, texture slot, 0} for roster id 36 (both costumes)."""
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
    """Her archive packages: BAG2 Kitty-N's package frames around BAG1 Kitty-N's assets, compiled from the C sources
    in decomp/kittyn1/assets (tools/c_assets.py)."""
    a = build_assets()
    retail = f.kids(f.BAG2_BIN.read_bytes())
    result = {}
    for key in ('model', 'alt_model'):
        result[key] = f.dfs([a[key], a['clips'], a['prop']])
        # the runtime buffer is Heat's model row (docs/PORTING_BAG1.md s2: 340,816 B), not BAG2 Kitty-N's row
        assert len(result[key]) <= len(retail[MODEL_BUFFER_ROW]), 'larger than the model buffer'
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
        # Costume 2 (BAG1 PLAYER3E) replaces both model TIMs at the VRAM places of BAG2 Kitty-N's costume-2
        # package (rows 171/172); the label goes into its slot again.
        alt = f.kids(retail[ALT_TEX_ROWS[side]])
        alt_frames = [alt[i] for i in model_tims(alt)]
        assert len(alt_frames) == 2, len(alt_frames)
        for k, (i, frame) in enumerate(zip(tims, alt_frames)):
            ch[i] = f.with_position(a[f'tim_costume2_{k}'], frame)
        ch[tims[slot]] = _paint_label(ch[tims[slot]], u, v, label)
        result[f'alt_tex{side+1}'] = f.dfs(ch)
    # Fever: her two 32-beat routines in BAG2 Kitty-N's Fever set (row 23: clip set, common block).
    clipset, common = f.kids(retail[FEVER_ROW])
    kc, _ = f.anim.clip_list(clipset)
    n = len(FEVER_ORDER)
    fever = [a['fever_' + x] for x in FEVER_ORDER] + kc[n:]
    assert len(kc) == n and all(f.clip_beats(c) == 32 for c in fever), [len(c) for c in kc]
    result['fever'] = f.dfs([b''.join(struct.pack('<I', len(c))+c for c in fever)+bytes(4), common])
    return result


if __name__ == '__main__':
    OUT.mkdir(parents=True, exist_ok=True)
    r = character_entries()
    for k, v in r.items():
        (OUT/f'{k}.dfs').write_bytes(v)
    print({k: len(v) for k, v in r.items()})
