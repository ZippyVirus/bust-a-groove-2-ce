"""BAG1 Hiro character assets (roster id 35, "Hiro (1G)"), converted on BAG2 Hiro's packages (BAG2 id 8).

NEW CE port tool (2026-11-13), Shorty (1G)'s recipe (tools/shorty1_assets.py; shared contract:
docs/PORTING_BAG1.md s7a): BAG2 Hiro's overlay/texture/sound packages are the frame, and everything that is
BAG1 Hiro's replaces them. Roster id 35 binds to slot 25 (P1) / 26 (P2), whose table rows copy BAG2 Hiro's
(template 8) apart from his record's overrides. BAG2 Hiro (id 8, costumes 0/1) keeps all of his rows.
Original disc files are read-only; products go to OUT. Decisions: notes/hiro1_port/PLAN.md.

Sources: the **JPN** BAG1 disc (extracted/BAG1_JPN; user rule 2026-11-13: the character comes from the Japanese
version, which keeps his cigarette). PLAYER1/P_HIROA1.DFS (children 0-2 = BAG1 2D art, never used; 3 DBI_;
4/5/6 model TIMs; 7 SFX SEDT 0x1700..0x170C; 8 name calls 0x2080/0x20F0/0x2081), PLAYER2/P_HIROA2.DFS (model,
84 clips; no prop child), PLAYER3/P_HIROA3.DFS (children 4 and 6 differ: costume 2's first and third model TIMs),
PLAYER4/P_HIROA4.DFS (costume 2 model geometry; clips identical).

BAG1 facts (SCUS_942.63 = SLPS_012.32 for these tables, read 2026-11-13): BAG1 id 8 (file stem HIRO), actor
scale 800558FC[8] = 144 (Heat 128), winner voice 80054E3C[8] = 0x1705, victim reaction 80054E78[8] = (201, 2),
name calls 80059B78[8] = 0x2080 / 0x2081.

Differences from Shorty (1G):
- three model TIMs, as BAG2 Hiro's package (BAG2 Hiro descends from BAG1 Hiro); costume 2 changes the first and
  third TIM and the model geometry; all three are taken from PLAYER3 for costume 2 (the second is identical);
- no prop: BAG1 Hiro's model package has two children, so his record has no `prop` (class 0). BAG2 Hiro's
  package child 2 belongs to BAG2 Hiro's own code and is not carried;
- BAG1 SFX 0x1700.. (they collide with BAG2 Hiro's own 0x17xx bank) renumbered 0x2A00.. (Shorty 0x29xx);
  winner voice 0x1705 -> 0x2A05; the overlay's own Sfx_Play immediates are renumbered the same way
  (tools/hiro1_overlay.py);
- BAG2 Hiro's Fever row has four routine slots: his two 32-beat routines fill them as a, b, a, b;
- his clips send hand codes 1..6 and 1800/1801, and the attack event (type 0x10) at clip 63 frames 1 (value 0)
  and 60 (value 2): kept for his overlay;
- the HUD label is BAG2's own HIRO lettering (hud_labels/c0_08_HIRO.npy, the retail in-match label).
"""
import struct
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_frida_model as f

ROOT = Path(__file__).resolve().parents[1]
BAG1_JPN = ROOT/'extracted/BAG1_JPN'
OUT = ROOT/'BAG2_build/generated/hiro1/assets'
ASSET_DIR = ROOT/'decomp/hiro1/assets'
CODE = 'HIRO'                      # BAG1 file stem
BAG1_ID = 8                        # BAG1 character id (song, chart and table index)
SFX = {0x1700+i: 0x2A00+i for i in range(16)}
WIN_VOICE = 0x1705                 # BAG1 table 80054E3C[8]
HAND_CODES = {0, 1, 2, 3, 4, 5, 6, 101, 102, 103, 104, 105, 106, 1800, 1801}   # hiro1_overlay.HAND_CODES
FEVER_CLIPS = (82, 83)             # his 32-beat routines
FEVER_ORDER = 'abab'               # BAG2 Hiro's four Fever slots (row 21 holds four 32-beat clips)
# BAG2 Hiro (id 8): archive rows (retail overlay/model row tables 80056778 / 80056850, costume 0),
# name-call sfx ids (LoadNameVoice 0x3080/0x3081) and Fever row (CharAnimBlock[8][0] = 21).
TEMPLATE = 8
TEX_ROWS = (95, 96)
ALT_TEX_ROWS = (167, 168)          # BAG2 Hiro costume 2, P1 / P2 (hiro_jp.PAGES; 167 = 95 + 72)
MODEL_ROW = 131
FEVER_ROW = 21
MODEL_BUFFER_ROW = 129             # BAG2 Heat's model row = the runtime model buffer
NAME_VOICE = 0x3080
BAG1_NAME_CALLS = (0x2080, 0x2081)  # P_HIROA1 child 8: P1 / P2 name calls
TIM_CHILDREN = (4, 5, 6)           # P_HIROA1 model TIMs, in BAG2 Hiro's package order
LABEL_SLOTS = (1, 0, 2)            # NameLabelRecords texture slot: his second model TIM, then the first, the third
LABEL_W, LABEL_H = 53, 7           # the retail HIRO label (c0_08_HIRO.npy; asserted by hud_label())
BAG1_SCALE, BAG1_HEAT_SCALE = 144, 128   # 800558FC[8] / [0]

ASSETS = {
    'model': ('hiro1_model.c', 'hiro1_model', 'model'),
    'alt_model': ('hiro1_alt_model.c', 'hiro1_alt_model', 'model'),
    'clips': ('hiro1_clips.c', 'hiro1_clips', 'clips'),
    'tim_main0': ('hiro1_textures.c', 'hiro1_tim_main0', 'tim'),
    'tim_main1': ('hiro1_textures.c', 'hiro1_tim_main1', 'tim'),
    'tim_main2': ('hiro1_textures.c', 'hiro1_tim_main2', 'tim'),
    'tim_costume2_0': ('hiro1_textures.c', 'hiro1_tim_costume2_0', 'tim'),
    'tim_costume2_1': ('hiro1_textures.c', 'hiro1_tim_costume2_1', 'tim'),
    'tim_costume2_2': ('hiro1_textures.c', 'hiro1_tim_costume2_2', 'tim'),
    'sfx_bank': ('hiro1_sounds.c', 'hiro1_sfx_bank', 'sedt'),
    'name_calls': ('hiro1_sounds.c', 'hiro1_name_calls', 'sedt'),
    'fever_a': ('hiro1_fever.c', 'hiro1_fever_clip_a', 'clip'),     # BAG1 clip 82
    'fever_b': ('hiro1_fever.c', 'hiro1_fever_clip_b', 'clip'),     # BAG1 clip 83
    'commands': ('hiro1_commands.c', 'hiro1_commands', 'commands'),
}


def source(path):
    return f.kids((BAG1_JPN/path).read_bytes())


def draw_param():
    """CharDrawParam: 85 scaled by BAG1's actor scale (Gas-O's rule; 85*144/128 = 95)."""
    return 85 * BAG1_SCALE // BAG1_HEAT_SCALE


def events(clip, own=True):
    """His sounds into 0x2Axx, common ids kept; his hand codes kept; the attack events kept."""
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
    clips (bag1_animation_policy), BAG2 Hiro's clips only in the donor slots BAG1 has no clip for,
    root height rescaled."""
    own, _ = f.anim.clip_list(source('PLAYER2/P_HIROA2.DFS')[1])
    retail = f.kids(f.BAG2_BIN.read_bytes())
    donor, _ = f.anim.clip_list(f.kids(retail[MODEL_ROW])[1])
    assert len(own) == 84 and len(donor) == 101
    for i in range(101):
        kind, j = f.ROLE[i]
        if i not in f.BEATS_FREE and kind == 'F':
            assert f.clip_beats(own[j]) == f.clip_beats(donor[i]), f'clip {i}: beat count differs'
    root = lambda c: np.array(f.anim.decode_clip(c)['tracks'][-1])[:, 1].mean()
    scale = root(own[0])/root(donor[0])
    ground = f.ground_rigs(source('PLAYER2/P_HIROA2.DFS')[0], own[0], 'HIRO', MODEL_ROW)   # floor contact per key (2026-11-14)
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
    """BAG2's own in-match HIRO label (retail pixels, hud_labels/c0_08_HIRO.npy)."""
    word = np.load(f.ASSETS/'hud_labels'/'c0_08_HIRO.npy')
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
    """(slot, u, v): the first free LABEL_W x LABEL_H strip (bottom rows first, 8-pixel steps) in his
    model TIMs in LABEL_SLOTS order; both costumes' TIMs of that slot must be free there."""
    models = (a['model'], a['alt_model'])
    for slot in LABEL_SLOTS:
        tims = [a[f'tim_main{slot}'], a[f'tim_costume2_{slot}']]
        pix = _tim_pixels(tims[0])
        for v in range(pix.shape[0]-LABEL_H, -1, -1):
            for u in range(0, pix.shape[1]-LABEL_W+1, 8):
                if label_area_free(tims, slot, (u, v, LABEL_W, LABEL_H), *models):
                    return slot, u, v
    raise ValueError('no free strip for the HIRO label in his model TIMs')


def character_overlay(dbi, base):
    """BAG2 Hiro's overlay with BAG1 Hiro's routines compiled from decomp/hiro1/overlay
    (tools/hiro1_overlay.py)."""
    import hiro1_overlay
    return hiro1_overlay.install(dbi, base)


def install_commands(dbi, side, table):
    """His dance commands (C asset hiro1_commands.c, [mode][id] x 8 inputs) packed into BAG2 Hiro's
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
    """BAG2 Hiro's command lists {cfg: {id: masks}} (P1 overlay), the MIX/EASY fallbacks of modes()."""
    import bag1_commands
    retail = f.kids(f.BAG2_BIN.read_bytes())
    dbi = next(c for c in f.kids(retail[TEX_ROWS[0]]) if c[:4] == b'DBI_')
    return bag1_commands.read_lists(dbi[12:], 0x801CC510, TEMPLATE, 0)


def build_assets():
    import c_assets
    return c_assets.build_all(ASSET_DIR, ASSETS)


def label_record(a=None):
    """NameLabelRecords record {u, v, w, h, texture slot, 0} for roster id 34 (both costumes)."""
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
    """His archive packages: BAG2 Hiro's package frames around BAG1 Hiro's assets, compiled from
    the C sources in decomp/hiro1/assets (tools/c_assets.py)."""
    a = build_assets()
    retail = f.kids(f.BAG2_BIN.read_bytes())
    result = {}
    for key in ('model', 'alt_model'):
        result[key] = f.dfs([a[key], a['clips']])
        # the runtime buffer is Heat's model row (docs/PORTING_BAG1.md s2: 340,816 B), not BAG2 Hiro's row
        assert len(result[key]) <= len(retail[MODEL_BUFFER_ROW]), 'larger than the model buffer'
    record = label_record(a)
    u, v, _, _, slot = record[:5]
    label = hud_label()
    for side, entry in enumerate(TEX_ROWS):
        ch = f.kids(retail[entry])
        tims = model_tims(ch)
        assert len(tims) == 3, tims
        frames = [ch[i] for i in tims]
        for name, i, frame in zip(('tim_main0', 'tim_main1', 'tim_main2'), tims, frames):
            ch[i] = f.with_position(a[name], frame)
        ch[tims[slot]] = _paint_label(ch[tims[slot]], u, v, label)
        d = next(i for i, c in enumerate(ch) if c[:4] == b'DBI_')
        ch[d] = character_overlay(ch[d], (0x801CC510, 0x801D3B64)[side])
        ch[d] = install_commands(ch[d], side, a['commands'])
        ch[-2] = a['sfx_bank']
        ch[-1] = f.name_bank(ch[-1], NAME_VOICE+side, a['name_calls'], BAG1_NAME_CALLS[side])
        result[f'tex{side+1}'] = f.dfs(ch)
        # Costume 2 (BAG1 PLAYER3) replaces the model TIMs at the VRAM places of BAG2 Hiro's costume-2 package
        # (rows 167/168: its third TIM is 64x128 like BAG1's costume-2 one, not 32x96); the label goes into its
        # slot again.
        alt = f.kids(retail[ALT_TEX_ROWS[side]])
        alt_frames = [alt[i] for i in model_tims(alt)]
        assert len(alt_frames) == 3, len(alt_frames)
        for k, (i, frame) in enumerate(zip(tims, alt_frames)):
            ch[i] = f.with_position(a[f'tim_costume2_{k}'], frame)
        ch[tims[slot]] = _paint_label(ch[tims[slot]], u, v, label)
        result[f'alt_tex{side+1}'] = f.dfs(ch)
    # Fever: his two 32-beat routines in BAG2 Hiro's Fever set (row 21: clip set, common block).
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
