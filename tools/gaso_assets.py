"""BAG1 Gas-O character assets (native id 22), converted on Bi-O's packages (BAG2 id 9).

Same recipe as pinky_assets.py (shared contract: docs/PORTING_BAG1.md), on Bi-O's base by user
request (2026-10-29): Bi-O's overlay/texture/sound packages are the frame, and everything that
is his is replaced (user rule: no remnants of Bi-O). Native id 22 copies Bi-O's per-character
tables (tools/native_tables.py) and overrides what is Gas-O's.
Original disc files are read-only; products go to OUT.

Differences from Pinky:
- a prop model: P_GAS_A2 child 2 (BAG1 prop pointer 80069380/88) is converted with bag1conv and
  replaces Bi-O's third child (his detachable head), so the package is dfs([model, clips, prop]);
- costume 2 changes one TIM (P_GAS_A3 child 4) AND the model geometry (P_GAS_A4 child 0), as Hamm;
- BAG1 character SFX 0x1800..0x180A (0x18xx is a native BAG2 bank) become 0x2400..0x240A; native
  banks use 0x10xx..0x22xx and Pinky 0x23xx;
- his clips carry hand codes 0x76C..0x76E (1900..1902), which drive his gas effect in the
  overlay; events() keeps them with the ordinary 0..6 codes. The attack clip (BAG1 63) has one
  type-0x10 event, value 1 at frame 20;
- the HUD label GAS-O is lettered from BAG2 HUD glyphs (G built from COMET's C) into a free
  area of his own second model TIM, with its own NameLabelRecords record (Bi-O's 45-pixel
  record is too narrow for 65 pixels).
"""
import json
import struct
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_frida_model as f

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT/'BAG2_build/generated/gaso/assets'
ASSET_DIR = ROOT/'decomp/gaso/assets'
CODE = 'GAS_'                      # BAG1 file stem
BAG1_ID = 9                        # BAG1 character id (song, chart and table index)
SFX = {0x1800+i: 0x2400+i for i in range(16)}
WIN_VOICE = 0x1804                 # BAG1 table 80054E3C[9]
HAND_CODES = set(range(7)) | {0x76C, 0x76D, 0x76E}
FEVER_CLIPS = (82, 83, 82)         # his 32-beat routines, as Frida/Hamm/Pinky
# Bi-O (BAG2 id 9): archive rows (exe CharOverlayRows / CharModelRows, costume 0),
# name-call sfx ids (LoadNameVoice 0x3090/0x3091) and Fever row (CharAnimBlock[9][0]).
TEMPLATE = 9
TEX_ROWS = (87, 88)
MODEL_ROW = 123
FEVER_ROW = 15
NAME_VOICE = 0x3090
BAG1_NAME_CALLS = (0x2090, 0x2091)  # P_GAS_A1 child 7: P1 / P2 name calls (0x20F0 is "vs")
# HUD name label: [u, v, w, h, texture slot, 0] in his second model TIM (slot 1). Bi-O's record
# is (32, 112, 45, 7, 1, 0); GAS-O is 65 pixels wide, so the label takes a free strip at the
# bottom of his TIM (checked free of texels and of every model UV by label_area_free()).
LABEL = (0, 248, 65, 7, 1, 0)

# asset name -> (file, symbol, validator kind), compiled by tools/c_assets.py
ASSETS = {
    'model': ('gaso_model.c', 'gaso_model', 'model'),
    'alt_model': ('gaso_alt_model.c', 'gaso_alt_model', 'model'),
    'prop': ('gaso_prop.c', 'gaso_prop', 'model'),
    'clips': ('gaso_clips.c', 'gaso_clips', 'clips'),
    'tim_main0': ('gaso_textures.c', 'gaso_tim_main0', 'tim'),
    'tim_main1': ('gaso_textures.c', 'gaso_tim_main1', 'tim'),
    'tim_costume2': ('gaso_textures.c', 'gaso_tim_costume2', 'tim'),
    'sfx_bank': ('gaso_sounds.c', 'gaso_sfx_bank', 'sedt'),
    'name_calls': ('gaso_sounds.c', 'gaso_name_calls', 'sedt'),
    'fever_a': ('gaso_fever.c', 'gaso_fever_clip_a', 'clip'),     # BAG1 clip 82
    'fever_b': ('gaso_fever.c', 'gaso_fever_clip_b', 'clip'),     # BAG1 clip 83
    'commands': ('gaso_commands.c', 'gaso_commands', 'commands'),
}


def source(path):
    return f.kids((f.BAG1/path).read_bytes())


def events(clip, own=True):
    """His sounds into 0x24xx, common ids kept; hand codes 0-6 and 0x76C-0x76E kept; the attack
    event (type 0x10) kept."""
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
    """The 101-slot BAG2 clip block: his BAG1 clips by role (frozen ROLE/SLOT map), his own
    result clips (bag1_animation_policy), Bi-O's clips only in the donor slots BAG1 has no clip
    for, root height rescaled."""
    own, _ = f.anim.clip_list(source('PLAYER2/P_GAS_A2.DFS')[1])
    retail = f.kids(f.BAG2_BIN.read_bytes())
    donor, _ = f.anim.clip_list(f.kids(retail[MODEL_ROW])[1])
    assert len(own) == 84 and len(donor) == 101
    for i in range(101):
        kind, j = f.ROLE[i]
        if i not in f.BEATS_FREE and kind == 'F':
            assert f.clip_beats(own[j]) == f.clip_beats(donor[i]), f'clip {i}: beat count differs'
    root = lambda c: np.array(f.anim.decode_clip(c)['tracks'][-1])[:, 1].mean()
    scale = root(own[0])/root(donor[0])
    ground = f.ground_rigs(source('PLAYER2/P_GAS_A2.DFS')[0], own[0], 'GAS_', MODEL_ROW)   # floor contact per key (2026-11-14)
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


def _glyph(rows):
    return np.array([[0 if c == '.' else 9 if c == '9' else 10+int(c) for c in r] for r in rows], np.uint8)


# G is not in any native HUD name: COMET's C (identical pixels apart from the right side) with
# the lower arm rising to the middle and a short inward bar, in the same outline/shade codes.
G_GLYPH = _glyph(['..999900000999.', '.92245555555439', '92455399990110.', '9355499..935559',
                  '924553999935559', '.92245555555439', '..999900000999.'])


def hud_label():
    """GAS-O in the in-match HUD font from stock glyphs: G (built from COMET's C), A from PANDER,
    S from STRIKE, -O from BI-O."""
    folder = f.ASSETS/'hud_labels'
    pa, st, bi = (np.load(folder/f'{n}.npy') for n in ('c0_06_PANDER', 'c0_01_STRIKE', 'c0_09_BI-O'))

    def crop(a):
        cols = [i for i in range(a.shape[1]) if a[:, i].any()]
        return a[:, cols[0]:cols[-1]+1]
    parts = [G_GLYPH, crop(pa[:, 16:32]), crop(st[:, 0:14]), crop(bi[:, 22:30]), crop(bi[:, 29:45])]
    word = parts[0]
    for p in parts[1:]:
        word = np.concatenate([word[:, :-1], np.maximum(word[:, -1:], p[:, :1]), p[:, 1:]], axis=1)
    assert word.shape == (7, LABEL[2]), word.shape
    return word


def _tim_pixels(tim):
    cs = struct.unpack_from('<I', tim, 8)[0]
    ps, x, y, w, h = struct.unpack_from('<I4H', tim, 8+cs)
    raw = np.frombuffer(tim[8+cs+12:8+cs+ps], np.uint8).reshape(h, w*2)
    pix = np.zeros((h, w*4), np.uint8); pix[:, 0::2] = raw & 15; pix[:, 1::2] = raw >> 4
    return pix


def label_area_free(tim, *models):
    """The label rectangle holds no texel of his TIM and no UV of any polygon textured from slot 1."""
    u, v, w, h = LABEL[:4]
    if _tim_pixels(tim)[v:v+h, u:u+w].any():
        return False
    import bag2model
    from bag2gltf import PT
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
                    if r[t['flags']] & 31 != 1:
                        continue
                    us = [r[c['uv']] for c in t['corners']]; vs = [r[c['uv']+1] for c in t['corners']]
                    if min(us) < u+w and u <= max(us) and min(vs) < v+h and v <= max(vs):
                        return False
    return True


def character_overlay(dbi, base):
    """Bi-O's overlay with Gas-O's routines compiled from decomp/gaso/overlay (tools/gaso_overlay.py)."""
    import gaso_overlay
    return gaso_overlay.install(dbi, base)


def install_commands(dbi, side, table):
    """His dance commands (C asset gaso_commands.c, [mode][id] x 8 inputs) packed into Bi-O's list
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
    """Bi-O's command lists {cfg: {id: masks}} (P1 overlay), the MIX/EASY fallbacks of modes()."""
    import bag1_commands
    retail = f.kids(f.BAG2_BIN.read_bytes())
    dbi = next(c for c in f.kids(retail[TEX_ROWS[0]]) if c[:4] == b'DBI_')
    return bag1_commands.read_lists(dbi[12:], 0x801CC510, TEMPLATE, 0)


def build_assets():
    import c_assets
    return c_assets.build_all(ASSET_DIR, ASSETS)


def character_entries():
    """His archive packages: Bi-O's package frames around Gas-O's assets, compiled from the C
    sources in decomp/gaso/assets (tools/c_assets.py)."""
    a = build_assets()
    retail = f.kids(f.BAG2_BIN.read_bytes())
    result = {}
    for key in ('model', 'alt_model'):
        result[key] = f.dfs([a[key], a['clips'], a['prop']])
        assert len(result[key]) <= len(retail[129]), 'larger than the largest retail model buffer'
    assert label_area_free(a['tim_main1'], a['model'], a['alt_model'])
    label = hud_label()
    u, v, w = LABEL[:3]
    for side, entry in enumerate(TEX_ROWS):
        ch = f.kids(retail[entry])
        tims = [i for i, c in enumerate(ch) if c[:4] == b'\x10\0\0\0'
                and struct.unpack_from('<4H', c, 12+struct.unpack_from('<I', c, 8)[0])[:2] != (960, 200)]
        assert len(tims) == 2
        for name, i in zip(('tim_main0', 'tim_main1'), tims):
            ch[i] = f.with_position(a[name], ch[i])
        tex = bytearray(ch[tims[1]]); pix = 8+struct.unpack_from('<I', tex, 8)[0]+12
        for y in range(7):
            for x in range(w):
                at, shift = pix+((v+y)*256+u+x)//2, 4*((u+x) & 1)
                tex[at] = (tex[at] & ~(15 << shift) & 0xFF) | int(label[y, x]) << shift
        ch[tims[1]] = bytes(tex)
        d = next(i for i, c in enumerate(ch) if c[:4] == b'DBI_')
        ch[d] = character_overlay(ch[d], (0x801CC510, 0x801D3B64)[side])
        ch[d] = install_commands(ch[d], side, a['commands'])
        ch[-2] = a['sfx_bank']
        ch[-1] = f.name_bank(ch[-1], NAME_VOICE+side, a['name_calls'], BAG1_NAME_CALLS[side])
        result[f'tex{side+1}'] = f.dfs(ch)
        # Costume 2 (BAG1 PLAYER3E) replaces only the first model TIM.
        ch[tims[0]] = f.with_position(a['tim_costume2'], ch[tims[0]])
        result[f'alt_tex{side+1}'] = f.dfs(ch)
    # Fever: his two 32-beat routines in Bi-O's Fever set (row 15: clip set, common block).
    # Bi-O's set has three routines and two empty stubs (as Heat's); the stubs stay.
    clipset, common = f.kids(retail[FEVER_ROW])
    kc, _ = f.anim.clip_list(clipset)
    fever = [a['fever_a'], a['fever_b'], a['fever_a']]+kc[3:]
    assert len(kc) == 5 and all(f.clip_beats(c) == 32 for c in fever[:3]) and all(len(c) <= 4 for c in fever[3:])
    result['fever'] = f.dfs([b''.join(struct.pack('<I', len(c))+c for c in fever)+bytes(4), common])
    return result


if __name__ == '__main__':
    OUT.mkdir(parents=True, exist_ok=True)
    r = character_entries()
    for k, v in r.items():
        (OUT/f'{k}.dfs').write_bytes(v)
    print({k: len(v) for k, v in r.items()})
