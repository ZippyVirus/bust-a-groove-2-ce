"""Frida asset backend for the 'community' build profile.

Current layout: green costume textures/code 34/36, shared model 37,
portraits 38/39, select art 40, stage 41, Fever 42, stage UI 43,
BAG1 blue costume textures/code 44/45. Existing executable/selector changes
are maintained in the Ghidra Studio export, not generated here.

Historical prototype design (step 2 of notes/FRIDA_PORT_RESEARCH.md):

Opt-in only: `python tools/ce_build.py build --experiment frida_model`. A candidate built with it cannot be
published. Only Heat's MAIN costume changes (P1 and P2 copies); his second costume stays Heat.

Writes BAG2_build/generated/frida_model/BUST2.BIN (the USA archive with four entries rebuilt in place, each
padded to its original size, so the DF2_ table of contents is unchanged):
  129 / 130  model + dances (P1 / P2): DFS_ [Frida's model converted by bag1conv.py, her clips in BAG2 order].
             BAG1 and BAG2 clip indices do not mean the same moves. ROLE gives, for each of BAG2 Heat's 101
             indices, the Frida clip with the same role (runtime logs of clip requests in both games, see
             notes/FRIDA_PORT_RESEARCH.md 9). Each Frida clip sits physically at the first BAG2 index that uses
             it; the node-map function then copies pointers for every other index (ALIAS pairs) in the tables the
             set-up builds before calling it (char+0x824 clip pointers, +0x828 u16 frames, +0x82C event pointers;
             exe 0x80030B20-0x80030B6C, map call 0x80030C50). Sources are first occurrences, which keep their own
             clip, so the in-place copy never reads an overwritten entry.
             Events: type 2 (sound; BAG1 ids 0-34 / 0x11xx do not fit Heat's bank) are removed; type 0x10
             (attack) values become 0, the only value Heat's own clips use.
  93 / 94    textures + code overlay (P1 / P2): Heat's DFS_ with Frida's two model TIMs instead of Heat's first
             two (the third, unused by her model, stays). Her TIM headers get Heat's pixel/CLUT positions: the
             loader honours them, and her BAG1 (512,0) overwrote a stage texture in the first runtime test. Sound banks stay Heat's. The overlay is Heat's with
             four functions rewritten (same offsets in both copies; body loads at 0x801CC510 / 0x801D3B64):
               +0x2DE0 node map (exe table 0x80054964): copies Frida's lists to char+0x7CC (slot -> track),
                       char+0x7EA (root-3 list) and +0x80A..+0x80D (12, 8, 7, 5), from BAG1 0x801DB698;
                       first applies the ALIAS pairs (see above).
               +0x2FDC hand handler (0x800565DC): codes 0 (both defaults), 1-3 (node 16 child = 17/21/23),
                       4-6 (node 19 child = 20/22/24), 1200 (node 19 child = 25); anything else is ignored.
               +0x3C80 init (0x800549FC): copies the 0x2C-byte transform of 17 -> 21, 23 and 20 -> 22, 24, 25,
                       then runs handler code 0 (BAG1 init 0x801DBF84).
               +0x3B88 per-frame hook T_b (0x80052D78): tail-jumps to +0x624, Heat's attack-projectile update/draw
                       (his hair/hand fire and their node indices are skipped).
Nodes: pointer at char+0x28, 0xB0 bytes each, child link at +0x98 (Confirmed, notes/FRIDA_PORT_RESEARCH.md 4).
Attack: BAG2 clip 74 <- her BAG1 attack clip 63; effect = her BAG1 painted wolf (tools/frida_fx.py, which also
replaces T_b and the attack wrapper +0x38D4).
Announcer: her name SEDT (last child of entries 34 / 36) carries BAG1's "Frida" call (name_bank).
Sounds: her BAG1 SFX bank with ids renumbered (FRIDA_SFX); her clips keep their sound events (fix_events).
Not ported: hair physics, blink.
"""
from pathlib import Path
import importlib.util
import json
import struct
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from build_debug_menu import Assembler  # noqa: E402


def _load(name):
    spec = importlib.util.spec_from_file_location(name, ROOT / 'tools' / f'{name}.py')
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m); return m


conv = _load('bag1conv')
anim = _load('bag2anim')

BAG2_BIN = ROOT / 'extracted/USA/BUST2.BIN'
BAG1 = ROOT / 'extracted/BAG1_USA'
OUT_BIN = ROOT / 'BAG2_build/generated/frida_model/BUST2.BIN'
MAPS = ROOT / 'notes/frida_port_research/overlays/bag1_maps.json'

MODEL_ENTRIES = (129, 130)                       # Heat main costume, P1 / P2 (exe table 0x80056850)
TEX_ENTRIES = {93: 0x801CC510, 94: 0x801D3B64}   # Heat main costume overlay+textures, P1 / P2 (0x80056778)
HEAT_CLIPS = 101
OFF_MAP, OFF_EVT, OFF_INIT, OFF_TB = 0x2DE0, 0x2FDC, 0x3C80, 0x3B88
OFF_FX = 0x624                # Heat's attack-projectile update/draw (slots +0x4E70, armed by the attack at +0x18C)
# original bytes at each rewritten function start (Heat P1 overlay), checked before writing
ORIG = {OFF_MAP: '27bdfff0', OFF_EVT: '27bdffd8', OFF_INIT: '27bdffe8', OFF_TB: '3c028007'}
LIMIT = {OFF_MAP: 508, OFF_EVT: 2296, OFF_INIT: 0xF0, OFF_TB: 8}
# Overlay routines code() rewrites: offsets in the base character's overlay body and their room.
HEAT_LAYOUT = dict(map=OFF_MAP, evt=OFF_EVT, init=OFF_INIT, tb=OFF_TB, fx=OFF_FX, limit=LIMIT)
NODE = 0xB0
MAP_CODE = 0xD0               # bytes reserved for the map function's code; tables follow


def _spread(dst, src):
    """Map the BAG2 index range dst onto the BAG1 index range src, keeping order (level groups)."""
    return {d: src[round(i * (len(src) - 1) / max(1, len(dst) - 1))] for i, d in enumerate(dst)}


def role_map():
    """BAG2 Heat clip index -> Frida (BAG1) clip index, by role. Roles from runtime clip-request logs
    (BAG2 exe 0x8002B004 -> char+0x154C; BAG1 SCUS 0x80031D7C -> char+0x43F0), demo and 1P matches:
      BAG2: 0 basic step; per-measure moves rise by level 5/6 -> 10/11 -> 18-21 -> 26 -> 35/36; finishers
            51-53, 56; both-dance sections (chart type 3) 61, 62; after a miss 67, 74, 76, 79, 80; pre-song
            stance 71 (with 70), intro dances 72/73; state table 0x80052C64 states 0-2 -> 86/88/90; song end
            71 then winner 94 / loser 99.
      BAG1: 0 basic step (a miss keeps it); level groups 1-2, 3-6, 7-12, 13-20, 21-29, 30-40, 41-43; break
            solos 55/56/58 (group 54-59); pre-song stance 60, intro dance 62; state table 0x800558F4 states
            0-2 -> 72/74/76; song end 60 then winner 79 / loser 80.
    BAG2 level-group bounds beyond the observed first clips are assumed (2-9, 10-17, 18-25, 26-34, 35-45).
    Indices with no observed role get the basic step (0), BAG1's own fallback."""
    m = {i: 0 for i in range(HEAT_CLIPS)}
    m.update(_spread(range(2, 10), range(1, 7)))      # BAG2 L1   <- BAG1 L1+L2
    m.update(_spread(range(10, 18), range(7, 13)))    # BAG2 L2   <- BAG1 L3
    m.update(_spread(range(18, 26), range(13, 21)))   # BAG2 L3   <- BAG1 L4
    m.update(_spread(range(26, 35), range(21, 30)))   # BAG2 L4   <- BAG1 L5
    m.update(_spread(range(35, 46), range(30, 44)))   # BAG2 L5   <- BAG1 L6+L7
    m.update(_spread(range(46, 54), range(44, 51)))   # long finishers <- BAG1 long moves 44-50
    m.update({54: 51, 55: 52, 56: 53})                # short group after them
    # both-dance moves are 8 beats: BAG1's 8-beat break solos 54-56. Her 16-beat solos 57-59 played twice as fast
    # here (the request fits the clip to the slot's 8-beat duration, 0x8002ABA8 arg 5), see BEATS_FREE below.
    m.update(dict(zip(range(57, 63), [54, 55, 56, 54, 55, 56])))
    m.update({63: 57, 64: 58, 65: 59, 66: 59})        # very long (~250 frames) <- BAG1 long solos
    m.update({69: 60, 70: 60, 71: 60, 72: 62, 73: 62})  # pre-song stance / intro dances
    m.update(dict(zip(range(85, 91), range(71, 77))))   # states 0-2 (86/88/90 = BAG1 72/74/76)
    m.update({94: 79, 99: 80})                        # win / lose
    m = {i: ('F', f) for i, f in m.items()}
    # Roles BAG1 has no clip for (reactions after a miss/attack, the clips around the win screen, ...):
    # borrow the BAG2 clip of the same index from Kitty-N, a female dancer from both games. Track numbers
    # mean the same joints in every BAG2 dancer and in Frida (hips 0, spine 1, legs 2-7, chest 8,
    # shoulders 9/10, neck 11, head 12, arms 13-15 / 16-18; checked against both skeletons), so her clips
    # play on Frida unchanged except for the root height (donor_clip).
    for i in DONOR_FILL:
        m[i] = ('K', i)
    # Attack: BAG2 plays clip 74 (Heat's fires its type-0x10 event at frame 38); BAG1 Frida's attack is her clip 63
    # (prop out at frame 1, 0x10 events at frames 45 and 95; fix_events keeps the first one only).
    m[74] = ('F', 63)
    return m


DONOR_MODEL = 135             # Kitty-N main costume, model + clips (exe table 0x80056850, id 7)
DONOR_FILL = [67, 68, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 91, 92, 93, 95, 96, 98, 100]
ROLE = role_map()
SLOT = {}                     # clip key -> physical index (its first BAG2 index)
for i in range(HEAT_CLIPS):
    SLOT.setdefault(ROLE[i], i)
ALIAS = [(i, SLOT[ROLE[i]]) for i in range(HEAT_CLIPS) if SLOT[ROLE[i]] != i]


def kids(b):
    n = struct.unpack_from('<I', b, 4)[0]
    return [b[o:o + s] for o, s in struct.iter_unpack('<II', b[8:8 + 8 * n])]


def dfs(children, size=None):
    """DFS_ archive of children (4-byte aligned), zero-padded to size (None: exact, rounded up to 4)."""
    head = 8 + 8 * len(children)
    out, table, p = bytearray(), [], head
    for c in children:
        p = (p + 3) & ~3
        table.append((p, len(c))); p += len(c)
    out = bytearray(b'DFS_' + struct.pack('<I', len(children)) + b''.join(struct.pack('<II', *t) for t in table))
    for (o, _), c in zip(table, children):
        out.extend(bytes(o - len(out))); out.extend(c)
    if size is None:
        size = (len(out) + 3) & ~3
    assert len(out) <= size, f'DFS {len(out)} > slot {size}'
    return bytes(out) + bytes(size - len(out))


# Sound ids. A type-2 clip event's value goes straight to the SFX player (exe 0x8002ABA8 -> 0x8002D230): ids
# < 0x100 are the common bank (BAG1 JOCYUS_E.DFS child 0 / BAG2 BUST2.BIN #1 child 0), 0xNNxx the character's
# own bank (BAG2 Heat 0x10xx; BAG1 Frida 0x11xx, P_FRIEA1.DFS child 6).
# 2026-11-24: 0x2Exx (was 0x1Cxx, native Columbo's (id 12) range: the shared Fever block row 33 plays every native's
# 0xNN00/0xNN01 and Columbo's 0x1C04/0x1C05 for whichever bank has them, so Frida answered 0x1C05; opposite Columbo the
# earlier bank answered both). The Main 8002D868 remap moves Heat's 0x1000..0x1007 by +0x1E00 to match.
FRIDA_SFX = {0x1100: 0x2E00, 0x1101: 0x2E01, 0x1102: 0x2E02, 0x1103: 0x2E03,
             0x1104: 0x2E07,     # separate from Heat: native lookup returns the first matching ID
             0x1105: 0x2E05, 0x1106: 0x2E06}
# Common ids: 0x00-0x0F are the same sounds in both games (same sample sizes, pitches and volumes); BAG1 0x1F =
# BAG2 0x10 (identical 1680-byte sample, pitch, volume) and BAG1 0x22 = the 0x00-0x04 sample at pitch 82 = 0x02.
COMMON_SFX = {**{i: i for i in range(0x10)}, 0x1F: 0x10, 0x22: 0x02}


def fix_events(clip, bag1=True):
    """Sound (type 2) events: BAG1 ids mapped through FRIDA_SFX / COMMON_SFX (bag1=True), or for a BAG2 donor clip
    only its common ids (< 0x100) kept; others are dropped. Keep only the first type-0x10 (attack) event with
    value 0 (BAG2 fires the attack once per clip; Heat's uses value 0). The list keeps its place, the tail is
    zeroed."""
    clip = bytearray(clip)
    off = struct.unpack_from('<I', clip, 0)[0]
    if len(clip) < 8 or off == 0 or off + 4 > len(clip):
        return bytes(clip)
    r = off + struct.unpack_from('<I', clip, off)[0]
    n = struct.unpack_from('<H', clip, r + 2)[0]
    p = start = r + 4 + 2 * n
    events = []
    while struct.unpack_from('<H', clip, p)[0]:
        events.append(list(struct.unpack_from('<3H', clip, p))); p += 6
    def sfx(v):
        return {**FRIDA_SFX, **COMMON_SFX}.get(v) if bag1 else (v if v < 0x100 else None)
    kept = [[t, f, 0 if t == 0x10 else sfx(v) if t == 2 else v] for t, f, v in events]
    kept = [e for e in kept if e[2] is not None]
    attacks = [e for e in kept if e[0] == 0x10]
    kept = [e for e in kept if e[0] != 0x10 or e is attacks[0]]
    body = b''.join(struct.pack('<3H', *e) for e in kept)
    clip[start:p + 2] = body + bytes(p + 2 - start - len(body))
    return bytes(clip)


def _enc_root(deltas):
    out = bytearray()
    for d in deltas:
        if -128 < d < 128:
            out.append(d & 0xFF)
        else:
            assert -32768 <= d < 32768
            out += bytes([0x80]) + struct.pack('>h', d)
    return bytes(out)


def ground_rigs(bag1_model, bag1_step, code, donor_row, variant=0):
    """(target, donor) clip_ground.Rig pair for donor_clip(ground=...) (NEW CE, 2026-11-14).
    bag1_model: the port's BAG1 model block (child 0 of its PLAYER2 DFS), converted here with bag1conv; bag1_step:
    its own basic step (BAG1 clip 0), whose median lowest vertex is the port's floor level in model units (BAG1's
    dancers do not all stand at 0: Strike -1,928, Burger Dog +3,724 with his -80 bind offset); code: its BAG1 file
    code (P_KAPOA2 -> 'KAPO'), whose slot -> track map BAG1's overlay writes (bag1_maps.json, the same bytes each
    port's overlay copies to char+0x7CC); donor_row: the retail BAG2 model row the donor clips come from, mapped by
    its own overlay (row - 36, tools/bag2ovlmap.py, as bag2gltf.build_anims), floor level from its clip 0."""
    import clip_ground
    import bag2gltf
    target_map = json.loads(MAPS.read_text())[code][str(variant)]['roots12']
    retail = kids(BAG2_BIN.read_bytes())
    dbi = next(c for c in kids(retail[donor_row - 36]) if c[:4] == b'DBI_')
    donor_map = bag2gltf.OV.find_maps(dbi[12:], 0x801CC510)[variant]
    target = clip_ground.Rig(conv.convert(bag1_model), target_map)
    donor = clip_ground.Rig(kids(retail[donor_row])[0], donor_map)
    target.floor = clip_ground.floor_level(target, bag1_step)
    donor.floor = clip_ground.floor_level(donor, anim.clip_list(kids(retail[donor_row])[1])[0][0])
    return target, donor


def _ground_offsets(clip, root_vals, scale, ground):
    """Per-key root Y corrections (root value units) that put the port's lowest posed vertex as far above its own
    floor level as the donor's lowest vertex is above the donor's, scaled to the port (NEW CE, 2026-11-14, user
    report: Capoeira (1G) floated in his miss reactions). Scaling the root by the standing hip ratio alone grounds
    only poses whose legs keep the donor's proportions: in the reaction clips (crouches, stumbles, falls) the BAG1
    legs reach a different height; Capoeira floated by about 3,600 model units (some 14 % of the hip height), others
    floated or sank by hundreds to thousands. Following the donor's lowest vertex keeps jumps and lying poses at the
    donor's height above the floor and lands contacts on it."""
    import clip_ground
    target, donor = ground
    d = anim.decode_clip(clip)
    tracks = d['tracks']
    keys = len(root_vals[1])
    scaled = dict(tracks)
    scaled[-1] = [[root_vals[c][min(k, keys - 1)] for c in range(3)] for k in range(keys)]
    out = []
    for k in range(keys):
        want = target.floor + scale * (donor.pose_min_y(tracks, k) - donor.floor)
        have = target.pose_min_y(scaled, k)
        out.append(round((want - have) / (clip_ground.ROOT_UNIT / 2)))   # translation = (v >> 1) x ROOT_UNIT
    return out


def donor_clip(clip, scale, ground=None):
    """Kitty-N clip -> Frida: root x/y/z (the first three streams) scaled to her hip height and re-encoded
    (s8 deltas, or 0x80 + big-endian s16); the event-list offset word at clip+off moves with them. Events are
    filtered as for her own clips (fix_events) and only hand codes 1-6 are kept.
    ground: (target, donor) rigs from ground_rigs(): root Y also follows the donor's floor contact per key
    (_ground_offsets). Without it the clip is the 2026-10 hip-ratio version."""
    off = struct.unpack_from('<I', clip, 0)[0]
    p = off + 4
    chans = []
    for c in range(3):
        size, start = struct.unpack_from('<Hh', clip, p)
        deltas, end = anim.decode_stream(clip, p + 4, p + size, True)
        assert end == p + size
        vals = [start]
        for d in deltas:
            vals.append(vals[-1] + d)
        chans.append([round(v * scale) for v in vals])
        p += size
    if ground is not None:
        fix = _ground_offsets(clip, chans, scale, ground)
        chans[1] = [v + fix[min(k, len(fix) - 1)] for k, v in enumerate(chans[1])]
    streams = bytearray()
    for vals in chans:
        body = _enc_root([b - a for a, b in zip(vals, vals[1:])])
        streams += struct.pack('<Hh', 4 + len(body), vals[0]) + body
    grow = len(streams) - (p - (off + 4))
    out = bytearray(clip[:off + 4]) + streams + clip[p:]
    ev = struct.unpack_from('<I', out, off)[0]
    struct.pack_into('<I', out, off, ev + grow)
    out = bytearray(fix_events(bytes(out), bag1=False))
    r = off + struct.unpack_from('<I', out, off)[0]
    q = start = r + 4 + 2 * struct.unpack_from('<H', out, r + 2)[0]
    events = []
    while struct.unpack_from('<H', out, q)[0]:
        events.append(struct.unpack_from('<3H', out, q)); q += 6
    kept = [e for e in events if e[0] != 1 or 1 <= e[2] <= 6]
    body = b''.join(struct.pack('<3H', *e) for e in kept)
    out[start:q + 2] = body + bytes(q + 2 - start - len(body))
    if len(out) % 4:
        out += bytes(4 - len(out) % 4)
    return bytes(out)


def clip_beats(clip):
    """Beat count of a clip (u16 after the event-block header). The clip request (exe 0x8002ABA8) gets a duration
    in ticks from its caller (1 measure for a 4-beat move, 2 for an 8-beat one) and spreads the clip over it, so a
    clip with more beats than its slot plays faster. None for an empty clip."""
    if len(clip) < 8 or struct.unpack_from('<I', clip, 0)[0] == 0:
        return None
    off = struct.unpack_from('<I', clip, 0)[0]
    return struct.unpack_from('<H', clip, off + struct.unpack_from('<I', clip, off)[0] + 2)[0]


# BAG2 indices whose clip need not match Heat's beat count: 1/97 (Heat has empty clips there) and the 2-beat
# pre-song stance 69/70 (BAG1 has no 2-beat clip; it is played free-running like 71, not observed fitted).
BEATS_FREE = {1, 97, 69, 70}


def clip_block():
    """Clips in BAG2 index order: index i holds ROLE[i] when it is that clip's first use, else an empty clip
    (first word 0) that the node-map function aliases at run time."""
    own, _ = anim.clip_list(kids((BAG1 / 'PLAYER2/P_FRIEA2.DFS').read_bytes())[1])
    T = kids(BAG2_BIN.read_bytes())
    donor, _ = anim.clip_list(kids(T[DONOR_MODEL])[1])
    heat, _ = anim.clip_list(kids(T[MODEL_ENTRIES[0]])[1])
    assert len(own) == 84 and len(donor) == HEAT_CLIPS
    for i in range(HEAT_CLIPS):
        src, n = ROLE[i]
        if i not in BEATS_FREE:
            assert clip_beats((own if src == 'F' else donor)[n]) == clip_beats(heat[i]), f'clip {i}: beat count differs'
    ry = lambda c: [k[1] for k in anim.decode_clip(c)['tracks'][-1]]
    scale = (sum(ry(own[0])) / len(ry(own[0]))) / (sum(ry(donor[0])) / len(ry(donor[0])))   # basic step hips
    ground = ground_rigs(kids((BAG1 / 'PLAYER2/P_FRIEA2.DFS').read_bytes())[0], own[0], 'FRIE', DONOR_MODEL)
    out = bytearray()
    for i in range(HEAT_CLIPS):
        src, n = ROLE[i]
        from bag1_animation_policy import own_result
        result = own_result(i)
        if SLOT[ROLE[i]] != i:
            c = bytes(4)
        elif result is not None:
            c = fix_events(own[result])
        elif src == 'F':
            c = fix_events(own[n])
        else:
            assert len(donor[n]) > 8, f'Kitty-N clip {n} is empty'
            c = donor_clip(donor[n], scale, ground)
        out += struct.pack('<I', len(c)) + c
    return bytes(out + struct.pack('<I', 0))


def code(base, maps=None, links=None, copies=None, layout=None):
    L = layout or HEAT_LAYOUT
    maps = maps or json.loads(MAPS.read_text())['FRIE']['0']
    map_table = bytes(maps['roots12']) + bytes(maps['root3']) + bytes([12, 8, 7, 5])
    assert len(map_table) == 64
    links = links if links is not None else [(0, 16, 17), (0, 19, 20), (1, 16, 17), (2, 16, 21), (3, 16, 23),
             (4, 19, 20), (5, 19, 22), (6, 19, 24), (1200, 19, 25)]
    evt_table = b''.join(struct.pack('<3H', c, f * NODE, t * NODE) for c, f, t in links) + struct.pack('<3H', 0xFFFF, 0, 0)
    copies = copies if copies is not None else [(17, 21), (17, 23), (20, 22), (20, 24), (20, 25)]
    init_table = b''.join(struct.pack('<2H', s * NODE, d * NODE) for s, d in copies) + bytes(4)

    out = {}
    pairs = b''.join(bytes(p) for p in ALIAS) + bytes([0xFF])
    a = Assembler(base + L["map"])
    a.add(f'''
        lw t0, 0x824(a0)
        lw t1, 0x828(a0)
        lw t2, 0x82c(a0)
        la t3, {base + L["map"] + MAP_CODE + 64}
        addiu v1, zero, 0xff
    aloop:
        lbu t4, 0(t3)
        lbu t5, 1(t3)
        beq t4, v1, adone
        addiu t3, t3, 2
        sll t6, t5, 2
        addu t7, t0, t6
        lw t8, 0(t7)
        addu t7, t2, t6
        lw t7, 0(t7)
        sll t9, t4, 2
        addu t6, t0, t9
        sw t8, 0(t6)
        addu t6, t2, t9
        sw t7, 0(t6)
        sll t6, t5, 1
        addu t6, t1, t6
        lhu t8, 0(t6)
        sll t9, t4, 1
        addu t9, t1, t9
        beq zero, zero, aloop
        sh t8, 0(t9)
    adone:
        la t0, {base + L["map"] + MAP_CODE}
        addiu t1, a0, 0x7cc
        addiu t2, zero, 60
    mloop:
        lbu t3, 0(t0)
        addiu t0, t0, 1
        addiu t2, t2, -1
        sb t3, 0(t1)
        bne t2, zero, mloop
        addiu t1, t1, 1
        lbu t3, 0(t0)
        lbu t4, 1(t0)
        lbu t5, 2(t0)
        lbu t6, 3(t0)
        sb t3, 0x80a(a0)
        sb t4, 0x80b(a0)
        sb t5, 0x80c(a0)
        jr ra
        sb t6, 0x80d(a0)
    ''')
    c = a.finish(); assert len(c) <= MAP_CODE
    out[L["map"]] = c + bytes(MAP_CODE - len(c)) + map_table + pairs

    a = Assembler(base + L["evt"])
    a.add(f'''
        lw t0, 0x28(a0)
        la t3, {base + L["evt"] + 0x60}
        ori t7, zero, 0xffff
    eloop:
        lhu t4, 0(t3)
        lhu t5, 2(t3)
        lhu t6, 4(t3)
        beq t4, a1, ehit
        addiu t3, t3, 6
        bne t4, t7, eloop
        nop
        jr ra
        nop
    ehit:
        addu t5, t0, t5
        addu t6, t0, t6
        beq zero, zero, eloop
        sw t6, 0x98(t5)
    ''')
    c = a.finish(); assert len(c) <= 0x60
    out[L["evt"]] = c + bytes(0x60 - len(c)) + evt_table

    a = Assembler(base + L["init"])
    a.add(f'''
        lw t0, 0x28(a0)
        la t3, {base + L["init"] + 0x60}
    iloop:
        lhu t4, 0(t3)
        lhu t5, 2(t3)
        addiu t3, t3, 4
        beq t4, zero, idone
        addu t4, t0, t4
        addu t5, t0, t5
        addiu t6, zero, 11
    cloop:
        lw t7, 0(t4)
        addiu t4, t4, 4
        addiu t6, t6, -1
        sw t7, 0(t5)
        bne t6, zero, cloop
        addiu t5, t5, 4
        beq zero, zero, iloop
        nop
    idone:
        j {base + L["evt"]}
        addiu a1, zero, 0
    ''')
    c = a.finish(); assert len(c) <= 0x60
    out[L["init"]] = c + bytes(0x60 - len(c)) + init_table

    a = Assembler(base + L['tb'])
    if L['fx'] is None:                         # no overlay attack effect yet: return at once
        a.add('jr ra\nnop')
    else:                                       # attack projectiles only (Heat's hook also runs his hair/hand fire)
        a.add(f'j {base + L["fx"]}\nnop')
    out[L['tb']] = a.finish()
    for off in L.get('stubs', ()):              # base-character routines that must not run
        out[off] = struct.pack('<2I', 0x03E00008, 0)
    for off, blob in out.items():
        assert len(blob) <= L['limit'][off], hex(off)
    return out


def with_position(tim, like):
    """tim with the CLUT and pixel VRAM x/y of TIM `like` (same depth, both with a CLUT block)."""
    tim, like = bytearray(tim), bytes(like)
    assert struct.unpack_from('<I', tim, 4)[0] == struct.unpack_from('<I', like, 4)[0] in (8, 9)
    tim[12:16] = like[12:16]                                   # CLUT x, y
    p, q = 8 + struct.unpack_from('<I', tim, 8)[0], 8 + struct.unpack_from('<I', like, 8)[0]
    tim[p + 4:p + 8] = like[q + 4:q + 8]                       # pixel x, y
    return bytes(tim)


COMMANDS = ROOT / 'notes/frida_port_research/commands'
CMD_POOL = (OFF_EVT + 0x60 + 0x40, 0x38D4)   # rest of Heat's old hand handler (free after the rewrite above)
CMD_TABLES = (0x8004EDCC, 0x8004F00C)        # exe: [char][cfg][slot] -> overlay table (ids 1-42 / 50-80)


def frida_commands(tree=False):
    """{cfg: {id: [pad masks, input order]}} for BAG2's three command modes, from the BAG1 conversion
    (notes/FRIDA_MOVES.md): cfg 0 (NORMAL, O/X) = the proposal as is; cfg 1 (MIX, adds Tri/Sq) = her directions
    + Heat's MIX final button for that id; cfg 2 (EASY, directions only) = her directions, or Heat's EASY list
    when the BAG1 command is a lone button.
    The generator output (Studio baseline) stays the proposal. tree=True gives the shipped NORMAL lists, which
    are Ghidra edits of the four Frida character programs (tools/frida_tree_commands.py computes them)."""
    prop = json.loads((COMMANDS / 'frida_bag2_mapping_proposal.json').read_text(encoding='utf-8'))['cfg0']
    heat = json.loads((COMMANDS / 'heat_bag2_commands.json').read_text(encoding='utf-8'))['cfg']
    out = {0: {}, 1: {}, 2: {}}
    for k, v in prop.items():
        masks = [int(x, 16) for x in v['bag2_raw'].split()][:-1][::-1]      # stored last-first -> input order
        dirs, final = masks[:-1], masks[-1]
        out[0][int(k)] = masks
        h1 = [int(x, 16) for x in heat['1']['cmds'][k]['raw']][::-1]
        out[1][int(k)] = dirs + [h1[-1]]
        out[2][int(k)] = dirs or [int(x, 16) for x in heat['2']['cmds'][k]['raw']][::-1]
    if tree:
        out[0].update(bag1_tree_commands())     # NORMAL ids 1-42: BAG1's branching tree (user, 2026-10-28)
    return out


# Cmd_BothTurnPairTable (Game Flow 8009EC98, [id][2] bytes): next id after a judged command,
# column 0 after a Just, column 1 otherwise; 0 = chain end. Start ids by score tier: 8004ED8C.
BOTH_TURN_PAIRS = bytes.fromhex(
    '0000 0202 0703 0404 0000 0606 0d07 0808 0f09 0a0a 0000 0c0c 130d 0e0e 150f 1010'
    '0000 1212 1913 1414 1b15 1616 0000 1818 1f19 1a1a 211b 1c1c 231d 1e1e 0000 2020'
    '2521 2222 2723 2424 0000 2626 2927 2828 0000 2a2a 0000')
TIER_STARTS = (1, 5, 11, 17, 23)
BAG1_MASK = {'U': 0x1000, 'R': 0x2000, 'D': 0x4000, 'L': 0x8000, 'O': 0x20, 'X': 0x40}


def bag2_command_grid():
    """{id: (tier, position)} for BAG2 ids 1-42. Within a tier a non-Just steps to the next position;
    a Just steps to the next position one tier up. Verified against BOTH_TURN_PAIRS."""
    pos = {}
    for t, first in enumerate(TIER_STARTS):
        pos[first] = (t, 0)
    for cid in range(1, 43):                                 # ids increase along every edge
        if cid not in pos:
            continue
        t, p = pos[cid]
        just, plain = BOTH_TURN_PAIRS[2 * cid], BOTH_TURN_PAIRS[2 * cid + 1]
        if plain:
            assert pos.setdefault(plain, (t, p + 1)) == (t, p + 1), (cid, plain)
        if just and just != plain:
            assert pos.setdefault(just, (t + 1, p + 1)) == (t + 1, p + 1), (cid, just)
    assert sorted(pos) == list(range(1, 43)), sorted(set(range(1, 43)) - set(pos))
    return pos


def bag1_tree_commands():
    """NORMAL-mode ids 1-42 from BAG1's both-dance tree (moves table 80056708: row = step, column =
    difficulty; after a move the next row offers the same column or one harder, gated by the gauge).
    BAG2 id (tier t, position p) takes BAG1's move at row p, column t: the no-Just path (same tier)
    gets the easier same-column move and a Just (tier + 1) the harder next-column move, the user's
    'top row = no Just, bottom row = Just' (2026-10-28). BAG1 row r has columns 0..min(r, 6), so
    the first steps of the high tiers clamp to the hardest move that row has."""
    tree = json.loads((COMMANDS / 'frida_bag1_commands.json').read_text(encoding='utf-8'))
    moves = tree['normal_sections_shared_by_all_characters']['moves_table_80056708'].values()
    cell = {(m['step_row'], m['difficulty_col']): [BAG1_MASK[x] for x in m['ascii'].split()] for m in moves}
    out = {}
    for cid, (t, p) in bag2_command_grid().items():
        out[cid] = cell[(p, min(t, p, 6))]
    return out


def install_commands(body, base, slot, tree=False):
    """Write Frida's command lists into the free pool and point this overlay copy's per-mode tables at them."""
    exe = BAG2_EXE.read_bytes()
    lists = {}                                  # encoded list -> overlay offset (identical lists shared)
    pool, end = CMD_POOL
    for cfg, cmds in frida_commands(tree).items():
        for tbl, first in zip(CMD_TABLES, (0, 50)):
            t = struct.unpack_from('<I', exe, tbl - 0x80010000 + 0x800 + cfg * 8 + slot * 4)[0]
            for cid, masks in cmds.items():
                if (cid >= 50) != (first == 50):
                    continue
                enc = b''.join(struct.pack('<H', m) for m in masks[::-1]) + bytes(2)   # last input first, 0 end
                if enc not in lists:
                    assert pool + len(enc) <= end, 'command pool full'
                    body[pool:pool + len(enc)] = enc; lists[enc] = pool; pool += len(enc)
                    pool = (pool + 3) & ~3
                at = t - base + (cid - first) * 4
                old = struct.unpack_from('<I', body, at)[0]
                assert base <= old < base + len(body), f'cfg {cfg} id {cid}: table slot holds {old:#x}'
                struct.pack_into('<I', body, at, base + lists[enc])
    return pool - CMD_POOL[0]


BAG2_EXE = ROOT / 'extracted/USA/SLUS_011.59'


def patch_overlay(dbi, base):
    body = bytearray(dbi[12:])
    for off, blob in code(base).items():
        assert body[off:off + 4][::-1].hex() == ORIG[off], f'overlay +{off:#x}: unexpected original code'
        body[off:off + len(blob)] = blob
    import frida_fx                    # her BAG1 attack effect over Heat's projectile code; T_b -> fx_frame
    fx, _ = frida_fx.build(base)
    for off, blob in fx.items():
        assert off == OFF_TB or bytes(dbi[12 + off:16 + off])[::-1].hex() == frida_fx.ORIG[off], f'fx +{off:#x}'
        body[off:off + len(blob)] = blob
    used = install_commands(body, base, 0 if base == 0x801CC510 else 1)
    print(f'  overlay {base:#x}: commands use {used} of {CMD_POOL[1] - CMD_POOL[0]} pool bytes')
    return dbi[:12] + bytes(body)


ASSETS = ROOT / 'BAG2_build/generated/frida_assets'       # made by tools/frida_assets/*.py (from the discs)
# TOC rows reused for Frida's own data (appended to the archive). Their old contents are byte-identical copies of
# entry 33 (extra animation blocks, exe table 0x80056704); build_frida_slot.py points those references at 33.
FRIDA_ENTRIES = {'tex1': 34, 'tex2': 36, 'model': 37, 'vs1': 38, 'vs2': 39, 'select': 40, 'stage': 41, 'fever': 42, 'stage_ui': 43,
                 'alt_tex1': 44, 'alt_tex2': 45}
HEAT_VS = (61, 62)            # Heat's loading-screen entries P1 / P2 (exe table 0x80056990)


def paste_label(tim, u=56, v=168):
    """FRIDA HUD name label (hud_labels/FRIDA.npy, HUD CLUT row indices) into a 4-bit TIM at (u, v), where
    overlay #4 table 0x8009EB20 has Heat's label record {56, 168, w, 7, slot 1}."""
    import numpy as np
    lab = np.load(ASSETS / 'hud_labels/FRIDA.npy')
    b = bytearray(tim)
    pos = 8 + struct.unpack_from('<I', b, 8)[0]
    w = struct.unpack_from('<H', b, pos + 8)[0]; px = pos + 12
    for r in range(lab.shape[0]):
        for c in range(lab.shape[1]):
            x = u + c; o = px + (v + r) * w * 2 + x // 2; val = int(lab[r, c])
            b[o] = (b[o] & 0xF0) | val if x % 2 == 0 else (b[o] & 0x0F) | (val << 4)
    return bytes(b), lab.shape[1]


def _sedt_bank(b):
    """Single-bank SEDT -> (VAB header, VAB body, SFX table {sfx id: program})."""
    assert b[:4] == b'SEDT' and struct.unpack_from('<I', b, 4)[0] == 3
    h, body, tab = struct.unpack_from('<3I', b, 8)
    cnt = struct.unpack_from('<I', b, tab)[0]
    ids = {struct.unpack_from('<H', b, tab + 4 + 8 * j)[0]: j for j in range(cnt)}
    return bytearray(b[h:body]), b[body:tab], b[tab:], ids


def _vab_tones(hdr, prog):
    ps = struct.unpack_from('<H', hdr, 0x12)[0]
    return [0x820 + 32 * (16 * prog + t) for t in range(16)
            if struct.unpack_from('<h', hdr, 0x820 + 32 * (16 * prog + t) + 0x16)[0] > 0][:hdr[0x20 + 16 * prog]], ps


def _vab_vags(hdr, body):
    ps, vs = struct.unpack_from('<HH', hdr, 0x12)[0], struct.unpack_from('<H', hdr, 0x16)[0]
    sizes = [8 * struct.unpack_from('<H', hdr, 0x820 + 512 * ps + 2 * i)[0] for i in range(1, vs + 1)]
    out, p = [], 0
    for s in sizes:
        out.append(body[p:p + s]); p += s
    return out


def name_bank(bag2_sedt, bag2_id, bag1_sedt, bag1_id):
    """Announcer name call: BAG2's name SEDT (child after the character SFX bank in the overlay+texture DFS;
    sfx ids 0x3n00 / 0x3n01 from exe table 0x80056B2C) with the sample of `bag2_id` replaced by BAG1's sample for
    `bag1_id` (BAG1 exe table 0x80059B78, Frida 0x2020 / 0x2021). Both are pBAV v7 + SPU ADPCM; the tone keeps
    BAG1's volume / center note / fine tune so the pitch matches. Other programs (the "vs" call) stay BAG2's."""
    assert struct.unpack_from('<I', bag2_sedt, 8)[0] == 20, 'name SEDT header not at +20'
    hdr, body, tab, ids = _sedt_bank(bag2_sedt)
    h1, b1, _, ids1 = _sedt_bank(bag1_sedt)
    t1 = _vab_tones(h1, ids1[bag1_id])[0][0]
    src_vag = struct.unpack_from('<h', h1, t1 + 0x16)[0]
    vag = _vab_vags(h1, b1)[src_vag - 1]
    tones, ps = _vab_tones(hdr, ids[bag2_id])
    vags = _vab_vags(hdr, body)
    for t in tones:
        k = struct.unpack_from('<h', hdr, t + 0x16)[0]
        vags[k - 1] = vag
        hdr[t + 2], hdr[t + 4], hdr[t + 5] = h1[t1 + 2], h1[t1 + 4], h1[t1 + 5]   # vol, center, shift
        struct.pack_into('<H', hdr, 0x820 + 512 * ps + 2 * k, len(vag) // 8)
    new_body = b''.join(vags)
    struct.pack_into('<I', hdr, 12, struct.unpack_from('<I', hdr, 12)[0] + len(new_body) - len(body))
    head = 8 + 12
    return b'SEDT' + struct.pack('<4I', 3, head, head + len(hdr), head + len(hdr) + len(new_body)) + hdr + new_body + tab


def frida_sfx_bank(bag1_sedt):
    """Her character SFX bank = BAG1 P_FRIEA1.DFS child 6 (pBAV v7 like BAG2's, 7 programs) with its SFX-table ids
    renumbered by FRIDA_SFX into her unique 0x2Exx range, replacing Heat's bank (the child before the name SEDT) in her
    entries 34 / 36. Sample data 47312 B vs Heat's 78896."""
    b = bytearray(bag1_sedt)
    tab = struct.unpack_from('<I', b, 16)[0]
    for j in range(struct.unpack_from('<I', b, tab)[0]):
        at = tab + 4 + 8 * j
        struct.pack_into('<H', b, at, FRIDA_SFX[struct.unpack_from('<H', b, at)[0]])
    return bytes(b)


HEAT_FEVER = 20               # Heat's Fever Time clips (exe table 0x80056704[0][0]); build_frida_slot.fever_patch
FEVER_CLIPS = (82, 83, 82)    # her BAG1 32-beat routines (503 / 642 frames), like Heat's three 32-beat Fever clips


def fever_entry():
    """Her Fever Time entry (TOC row FRIDA_ENTRIES['fever']): Heat's layout, DFS [clip list, shared block]. The
    loader (exe 0x800313EC) appends the clip list after her 101 clips. Heat's three Fever clips become her BAG1
    32-beat routines with their sound events mapped to her bank (fix_events); his two stub clips and the second
    child (byte-identical in every dancer's Fever entry) stay."""
    T = kids(BAG2_BIN.read_bytes())
    heat, block = kids(T[HEAT_FEVER])
    heat_clips, _ = anim.clip_list(heat)
    assert [clip_beats(c) for c in heat_clips] == [32, 32, 32, None, None]
    assert all(kids(T[e])[1] == block for e in (15, 18, 31)), 'Fever block is not shared'
    own, _ = anim.clip_list(kids((BAG1 / 'PLAYER2/P_FRIEA2.DFS').read_bytes())[1])
    clips = [fix_events(own[n]) for n in FEVER_CLIPS] + heat_clips[3:]
    assert all(clip_beats(c) == 32 for c in clips[:3])
    return dfs([b''.join(struct.pack('<I', len(c)) + c for c in clips) + struct.pack('<I', 0), block])


def ensure_assets():
    import subprocess
    if (ASSETS / 'hud_labels/FRIDA.npy').exists() and (ASSETS / 'frida_out/vs_portrait_from_select.tim').exists():
        return
    ASSETS.mkdir(parents=True, exist_ok=True)
    for script in ('hudlabels', 'compose_frida', 'frida_candidates'):
        subprocess.run([sys.executable, str(ROOT / 'tools/frida_assets' / f'{script}.py')], cwd=ASSETS, check=True,
                       stdout=subprocess.DEVNULL)


def main():
    ensure_assets()
    b = bytearray(BAG2_BIN.read_bytes())
    n = struct.unpack_from('<I', b, 4)[0]
    toc = list(struct.iter_unpack('<II', b[8:8 + 8 * n]))
    import build_stage_select
    common_ui = kids(bytes(b[toc[93][0]:sum(toc[93])]))[0]
    map_ui = build_stage_select.map_icon(common_ui)
    # Shared HUD/map sheet occurs in each regular P1 texture entry. Preserve
    # every existing cell, CLUT and archive offset while filling its spare cell.
    for e in range(93, 123, 2):
        eo, es = toc[e]
        co, cs = struct.unpack_from('<II', b, eo+8)
        assert bytes(b[eo+co:eo+co+cs]) == common_ui
        b[eo+co:eo+co+cs] = map_ui
    model = conv.convert(kids((BAG1 / 'PLAYER2/P_FRIEA2.DFS').read_bytes())[0])
    clips = clip_block()
    f_tims = [k for k in kids((BAG1 / 'PLAYER1E/P_FRIEA1.DFS').read_bytes()) if k[:4] == b'\x10\0\0\0'][3:5]
    assert [struct.unpack_from('<4H', t, 8 + struct.unpack_from('<I', t, 8)[0] + 4)[2:] for t in f_tims] == [(64, 256)] * 2
    bag1_names = kids((BAG1 / 'PLAYER1E/P_FRIEA1.DFS').read_bytes())[7]     # announcer "Frida" (0x2020 / 0x2021)
    bag1_sfx = kids((BAG1 / 'PLAYER1E/P_FRIEA1.DFS').read_bytes())[6]       # her SFX 0x1100-0x1106
    new = {}
    assert len(dfs([model, clips])) <= toc[MODEL_ENTRIES[0]][1], 'larger than the model buffer Heat uses'
    new['model'] = dfs([model, clips])
    for key, e in (('tex1', 93), ('tex2', 94)):
        off, size = toc[e]
        ch = kids(bytes(b[off:off + size]))
        tims = [i for i, k in enumerate(ch) if k[:4] == b'\x10\0\0\0' and struct.unpack_from('<4H', k, 8 + struct.unpack_from('<I', k, 8)[0] + 4)[:2] != (960, 200)]
        t0, t1 = (with_position(f, ch[t]) for f, t in zip(f_tims, tims[:2]))
        t1, label_w = paste_label(t1)
        ch[tims[0]], ch[tims[1]] = t0, t1
        d = [i for i, k in enumerate(ch) if k[:4] == b'DBI_'][0]
        ch[d] = patch_overlay(ch[d], TEX_ENTRIES[e])
        side = 0 if key == 'tex1' else 1
        ch[-1] = name_bank(ch[-1], 0x3000 + side, bag1_names, 0x2020 + side)
        assert _sedt_bank(ch[-2])[3].keys() >= {0x1000, 0x1007}, 'not the character SFX bank'
        ch[-2] = frida_sfx_bank(bag1_sfx)                                        # her BAG1 sounds, unique IDs
        new[key] = dfs(ch)
    # BAG1's PLAYER3E is the second costume; A/B denotes player side.
    # Only her first model TIM differs. Keep the shared code, voice, HUD and
    # second texture identical so either costume has the same behavior.
    alt = kids((BAG1 / 'PLAYER3E/P_FRIEA3.DFS').read_bytes())[4]
    for side in (1, 2):
        ch = kids(new[f'tex{side}'])
        model_tims = [i for i, k in enumerate(ch) if k[:4] == b'\x10\0\0\0'
                      and struct.unpack_from('<4H', k, 8 + struct.unpack_from('<I', k, 8)[0] + 4)[:2] != (960, 200)]
        ch[model_tims[0]] = with_position(alt, ch[model_tims[0]])
        new[f'alt_tex{side}'] = dfs(ch)
    name = (ASSETS / 'frida_out/vs_name_bag1label_x1_5.tim').read_bytes()
    portrait = (ASSETS / 'frida_out/vs_portrait_from_select.tim').read_bytes()
    for key, e in (('vs1', HEAT_VS[0]), ('vs2', HEAT_VS[1])):
        off, size = toc[e]
        ch = kids(bytes(b[off:off + size]))
        ch[-2] = with_position(portrait, ch[-2])
        ch[-1] = with_position(name, ch[-1])
        new[key] = dfs(ch)
    import build_frida_select_art
    new['select'] = build_frida_select_art.select_blob()     # select-screen big art + FRIDA label (TOC row 40)
    import build_frida_stage
    new['stage'] = build_frida_stage.stage_entry()[0]           # her BAG1 stage (TOC row 41)
    new['fever'] = fever_entry()                                 # her Fever Time clips (TOC row 42)
    import build_stage_select
    new['stage_ui'] = build_stage_select.package()
    end = (len(b) + 0x7FF) & ~0x7FF
    for key, data in new.items():
        e = FRIDA_ENTRIES[key]
        b.extend(bytes(end - len(b)))
        struct.pack_into('<II', b, 8 + 8 * e, end, len(data))
        b.extend(data)
        end = (len(b) + 0x7FF) & ~0x7FF
    b.extend(bytes(end - len(b)))
    OUT_BIN.parent.mkdir(parents=True, exist_ok=True)
    OUT_BIN.write_bytes(b)
    print(f'Frida model {len(model)} B, clips {len(clips)} B ({len(SLOT)} clips, {len(DONOR_FILL)} from Kitty-N, '
          f'{len(ALIAS)} aliased indices); HUD label {label_w}x7; new entries '
          + ', '.join(f'{k} #{FRIDA_ENTRIES[k]} {len(v)} B' for k, v in new.items()) + f' -> {OUT_BIN} ({len(b)} B)')


if __name__ == '__main__':
    main()
