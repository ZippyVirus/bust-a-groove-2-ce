"""BAG1 Robo-Z character assets (roster id 38, "Robo-Z (1G)"), converted on BAG2 Robo-Z Gold's packages (BAG2 id 11).

NEW CE port tool (2026-11-13), Kitty-N (1G)'s recipe (tools/kittyn1_assets.py; shared contract: docs/PORTING_BAG1.md
s7a): BAG2 Robo-Z Gold's overlay/texture/sound packages are the frame, and everything that is BAG1 Robo-Z's replaces
them. Roster id 38 binds to slot 25 (P1) / 26 (P2), whose table rows copy BAG2 Robo-Z Gold's (template 11) apart from
his record's overrides. BAG2 Robo-Z Gold (id 11, costumes 0/1) keeps all of his rows. Original disc files are
read-only; products go to OUT. Decisions: notes/robo1_port/PLAN.md.

Sources: the **USA** BAG1 disc (extracted/BAG1_USA; P_ROBOA2/A4 are byte-identical across regions; the JP PLAYER1
copies are not extracted, and the character has no language content). PLAYER1E/P_ROBOA1.DFS (children 0-2 = BAG1 2D
art, never used; 3 DBI_; 4/5 model TIMs; 6 SFX SEDT 0x1B00..0x1B0A; 7 name calls 0x20B0/0x20F0/0x20B1),
PLAYER2/P_ROBOA2.DFS (model, 85 clips; no prop), PLAYER3E/P_ROBOA3.DFS (child 4 differs: costume 2's first model
TIM), PLAYER4/P_ROBOA4.DFS (costume 2 model geometry; clips identical).

BAG1 facts (SCUS_942.63, read 2026-11-13): BAG1 id 11 (file stem ROBO), actor scale 800558FC[11] = 128 (Heat 128),
winner voice 80054E3C[11] = 0x1B01, victim reaction 80054E78[11] = (200, 255), name calls 80059B78[11] = 0x20B0 /
0x20B1.

Differences from Kitty-N (1G):
- no prop: his model package is dfs([model, clips]) (registry `prop` 0). BAG2 Robo-Z Gold's own prop (model row 139
  child 2) is not carried;
- BAG2 Robo-Z Gold's texture package holds a third, small TIM (33x56, an effect texture of BAG2 Gold's overlay); it
  stays as it is, only the two 64x256 model TIMs are replaced (model_tims() keeps the 256-row TIMs);
- costume 2 changes only the first model TIM (BAG1 P_ROBOA3 child 4) and the geometry (P_ROBOA4);
- BAG1 has an 85th clip (84, 4 beats): the boss's rise on his stage (BAG1 8002445C requests motion 0x69 -> clip
  0x54 for the giant). It is not part of the frozen 84-clip ROLE/SLOT map; RISE_CLIP exports it for the stage;
- BAG1 SFX 0x1B00.. renumbered 0x2D00.. (Capoeira (1G) 0x2Cxx); winner voice 0x1B01 -> 0x2D01. One clip event asks
  for sound 0x4B05, which no bank holds (BAG1 plays nothing for it): dropped, as every unknown own id;
- BAG2 Robo-Z Gold's Fever row (28 = CharAnimBlock[11][0]) holds five 32-beat routines (FeverClipCount[11] 5): his two
  BAG1 32-beat routines fill them as 82, 83, 82, 83, 82, as Kitty-N (1G)'s;
- the HUD label is BAG2's own ROBO-Z lettering (hud_labels/c0_11_ROBO-Z.npy, the retail in-match label).
"""
import struct
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_frida_model as f

ROOT = Path(__file__).resolve().parents[1]
BAG1_USA = ROOT/'extracted/BAG1_USA'
OUT = ROOT/'BAG2_build/generated/robo1/assets'
ASSET_DIR = ROOT/'decomp/robo1/assets'
CODE = 'ROBO'                      # BAG1 file stem
BAG1_ID = 11                       # BAG1 character id (song, chart and table index)
SFX = {0x1B00+i: 0x2D00+i for i in range(16)}
WIN_VOICE = 0x1B01                 # BAG1 table 80054E3C[11]
HAND_CODES = None                  # keep every hand event (type 1) his BAG1 clips send (1, 3, 4, 6, 2100): his overlay reads them
FEVER_CLIPS = (82, 83)             # his 32-beat routines
FEVER_ORDER = 'ababa'              # BAG2 Robo-Z Gold's five Fever slots (row 28 holds five 32-beat clips)
# BAG2 Robo-Z Gold (id 11): archive rows (retail overlay/model row tables 80056778 / 80056850, costume 0 and 1),
# name-call sfx ids (LoadNameVoice 0x3070/0x3071) and Fever row (CharAnimBlock[7][0] = 23).
TEMPLATE = 11
TEX_ROWS = (103, 104)
ALT_TEX_ROWS = (175, 176)          # BAG2 Robo-Z Gold costume 2, P1 / P2 (80056778 + 36 entries)
MODEL_ROW = 139
FEVER_ROW = 28                     # CharAnimBlock[11][0] (retail 80056704: u16[18][2], [11] = (28, 46))
MODEL_BUFFER_ROW = 129             # BAG2 Heat's model row = the runtime model buffer
NAME_VOICE = 0x30B0
BAG1_NAME_CALLS = (0x20B0, 0x20B1)  # P_ROBOA1 child 7: P1 / P2 name calls
TIM_CHILDREN = (4, 5)              # P_ROBOA1 model TIMs, in BAG2 Robo-Z Gold's package order
LABEL_SLOTS = (1, 0)               # NameLabelRecords texture slot: his second model TIM, then the first
LABEL_W, LABEL_H = 75, 7           # ROBO-Z: the first word of the retail ROBO-Z GOLD label (c0_11_ROBO-Z.npy; asserted by hud_label())
BAG1_SCALE, BAG1_HEAT_SCALE = 128, 128   # 800558FC[11] / [0]
RISE_CLIP = 84                     # BAG1 clip 0x54: the giant's rise (stage 11, 1P boss)

ASSETS = {
    'model': ('robo1_model.c', 'robo1_model', 'model'),
    'alt_model': ('robo1_alt_model.c', 'robo1_alt_model', 'model'),
    'clips': ('robo1_clips.c', 'robo1_clips', 'clips'),
    'tim_main0': ('robo1_textures.c', 'robo1_tim_main0', 'tim'),
    'tim_main1': ('robo1_textures.c', 'robo1_tim_main1', 'tim'),
    'tim_costume2_0': ('robo1_textures.c', 'robo1_tim_costume2_0', 'tim'),
    'tim_costume2_1': ('robo1_textures.c', 'robo1_tim_costume2_1', 'tim'),
    'sfx_bank': ('robo1_sounds.c', 'robo1_sfx_bank', 'sedt'),
    'name_calls': ('robo1_sounds.c', 'robo1_name_calls', 'sedt'),
    'fever_a': ('robo1_fever.c', 'robo1_fever_clip_a', 'clip'),     # BAG1 clip 82
    'fever_b': ('robo1_fever.c', 'robo1_fever_clip_b', 'clip'),     # BAG1 clip 83
    'commands': ('robo1_commands.c', 'robo1_commands', 'commands'),
    'rise': ('robo1_rise.c', 'robo1_rise_clip', 'clip'),               # BAG1 clip 84 (RISE_CLIP)
}


def source(path):
    return f.kids((BAG1_USA/path).read_bytes())


def draw_param():
    """CharDrawParam: 85 scaled by BAG1's actor scale (Gas-O's rule; 85*144/128 = 95)."""
    return 85 * BAG1_SCALE // BAG1_HEAT_SCALE


def events(clip, own=True):
    """His sounds into 0x2Dxx, common ids kept; his hand codes kept; the attack events kept."""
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
        if typ == 1 and HAND_CODES is not None and val not in HAND_CODES:
            continue
        kept.append((typ, frame, val))
    data = b''.join(struct.pack('<3H', *e) for e in kept)
    b[start:p+2] = data+bytes(p+2-start-len(data))
    return bytes(b)


def clip_block():
    """The 101-slot BAG2 clip block: his BAG1 clips by role (frozen ROLE/SLOT map), his own result
    clips (bag1_animation_policy), BAG2 Robo-Z Gold's clips only in the donor slots BAG1 has no clip for,
    root height rescaled."""
    own, _ = f.anim.clip_list(source('PLAYER2/P_ROBOA2.DFS')[1])
    retail = f.kids(f.BAG2_BIN.read_bytes())
    donor, _ = f.anim.clip_list(f.kids(retail[MODEL_ROW])[1])
    assert len(own) == 85 and len(donor) == 101          # BAG1 clip 84 = the rise (RISE_CLIP), not role-mapped
    own = own[:84]
    for i in range(101):
        kind, j = f.ROLE[i]
        if i not in f.BEATS_FREE and kind == 'F':
            assert f.clip_beats(own[j]) == f.clip_beats(donor[i]), f'clip {i}: beat count differs'
    root = lambda c: np.array(f.anim.decode_clip(c)['tracks'][-1])[:, 1].mean()
    scale = root(own[0])/root(donor[0])
    ground = f.ground_rigs(source('PLAYER2/P_ROBOA2.DFS')[0], own[0], 'ROBO', MODEL_ROW)   # floor contact per key (2026-11-14)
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
    """BAG2's own in-match lettering, its ROBO-Z word only (retail pixels, hud_labels/c0_11_ROBO-Z.npy; the retail
    label adds GOLD, which is BAG2's character)."""
    word = np.load(f.ASSETS/'hud_labels'/'c0_11_ROBO-Z.npy')
    # The retail id-11 label reads ROBO-Z GOLD (7 x 132): ROBO-Z is columns 0..74, then an empty gap, GOLD from 77.
    assert word.shape == (LABEL_H, 132) and not word[:, LABEL_W:77].any() and word[:, LABEL_W - 1].any(), word.shape
    return word[:, :LABEL_W]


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
    models = (a['model'], a['alt_model'])
    for slot in LABEL_SLOTS:
        tims = [a[f'tim_main{slot}'], a[f'tim_costume2_{slot}']]
        pix = _tim_pixels(tims[0])
        for v in range(pix.shape[0]-LABEL_H, -1, -1):
            for u in range(0, pix.shape[1]-LABEL_W+1, 8):
                if label_area_free(tims, slot, (u, v, LABEL_W, LABEL_H), *models):
                    return slot, u, v
    raise ValueError('no free strip for the ROBO-Z label in his model TIMs')


def character_overlay(dbi, base):
    """BAG2 Robo-Z Gold's overlay with BAG1 Robo-Z's routines compiled from decomp/robo1/overlay
    (tools/robo1_overlay.py)."""
    import robo1_overlay
    return robo1_overlay.install(dbi, base)


def install_commands(dbi, side, table):
    """His dance commands (C asset robo1_commands.c, [mode][id] x 8 inputs) packed into BAG2 Robo-Z Gold's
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
    """BAG2 Robo-Z Gold's command lists {cfg: {id: masks}} (P1 overlay), the MIX/EASY fallbacks of modes()."""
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


def first_bank(sedt):
    """A single-bank SEDT of the first bank of a multi-bank one. BAG2 Robo-Z Gold's P2 name SEDT (row 104, last
    child) holds two banks that both answer sfx id 0x30B1; the game plays the first match in load order, so the
    second bank is never heard. name_bank() needs a single bank."""
    n = struct.unpack_from('<I', sedt, 4)[0]
    if n == 3:
        return sedt
    assert n % 3 == 0, n
    k = n // 3
    offs = struct.unpack_from(f'<{n}I', sedt, 8) + (len(sedt),)
    hdr = sedt[offs[0]:offs[1]]
    body = sedt[offs[k]:offs[k + 1]]
    tab = sedt[offs[2 * k]:offs[2 * k + 1]]
    head = 8 + 12
    return b'SEDT' + struct.pack('<4I', 3, head, head + len(hdr), head + len(hdr) + len(body)) + hdr + body + tab


def model_tims(ch):
    """Indices of the model TIMs in a texture package (the (960, 200) HUD TIM of P1's package excluded)."""
    return [i for i, c in enumerate(ch) if c[:4] == b'\x10\0\0\0'
            and struct.unpack_from('<4H', c, 12+struct.unpack_from('<I', c, 8)[0])[:2] != (960, 200)
            and struct.unpack_from('<4H', c, 12+struct.unpack_from('<I', c, 8)[0])[3] == 256]   # not Gold's 33x56 effect TIM


def character_entries():
    """His archive packages: BAG2 Robo-Z Gold's package frames around BAG1 Robo-Z's assets, compiled from the C sources
    in decomp/robo1/assets (tools/c_assets.py)."""
    a = build_assets()
    retail = f.kids(f.BAG2_BIN.read_bytes())
    result = {}
    for key in ('model', 'alt_model'):
        result[key] = f.dfs([a[key], a['clips']])
        # the runtime buffer is Heat's model row (docs/PORTING_BAG1.md s2: 340,816 B), not BAG2 Robo-Z Gold's row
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
        ch[-1] = f.name_bank(first_bank(ch[-1]), NAME_VOICE+side, a['name_calls'], BAG1_NAME_CALLS[side])
        result[f'tex{side+1}'] = f.dfs(ch)
        # Costume 2 (BAG1 PLAYER3E) replaces both model TIMs at the VRAM places of BAG2 Robo-Z Gold's costume-2
        # package (rows 175/176); the label goes into its slot again.
        alt = f.kids(retail[ALT_TEX_ROWS[side]])
        alt_frames = [alt[i] for i in model_tims(alt)]
        assert len(alt_frames) == 2, len(alt_frames)
        for k, (i, frame) in enumerate(zip(tims, alt_frames)):
            ch[i] = f.with_position(a[f'tim_costume2_{k}'], frame)
        ch[tims[slot]] = _paint_label(ch[tims[slot]], u, v, label)
        result[f'alt_tex{side+1}'] = f.dfs(ch)
    # Fever: his two 32-beat routines in BAG2 Robo-Z Gold's Fever set (row 28: clip set, common block).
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
