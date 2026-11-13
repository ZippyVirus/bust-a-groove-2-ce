"""Compile BAG1 Kitty-N's overlay routines (decomp/kittyn1/overlay/*.c) into BAG2 Kitty-N's overlay.

NEW CE port tool (2026-11-13) for Kitty-N (1G), a roster character on BAG2 Kitty-N (template id 7). Hiro (1G)'s
recipe (tools/hiro1_overlay.py: a template with its own layout, everything BAG2 Kitty-N's code was is dead once her
entries are replaced, proved on the bytes and cleared; state as zero-initialised data inside the image; tail-call
wrappers) plus Kelly (1G)'s pose entry (tools/kelly1_overlay.py: the executable's id-7 pose branch calls the
overlay directly, `template_branches`). The source is the USA overlay (PLAN.md: the character comes from the USA
disc). Her slot's per-[side][id] overlay table rows copy BAG2 Kitty-N's, so her routines live at BAG2 Kitty-N's entry
points inside her own archive rows.

BAG2 Kitty-N's overlay (rows 99 / 100; costume-2 rows 171 / 172 hold byte-identical DBI_ children) is the first
template whose two sides differ: P1 25556 bytes (base 801CC510), P2 16340 (801D3B64), bss 972. P1 has three blocks
P2 lacks (+0x8..+0x28 a state table, +0x1EC..+0xA00 and +0x3B20..+0x56E8 code; notes/kittyn1_port/OVERLAY.md s1);
every entry the executable uses is at P2 offset + 0x838 on P1:
  +0x0000             a word (P1 0x10, P2 0x23), kept (nothing reads it)
  +0x0004..CODE_END   code and the data only that code reads (incl. the 1/sqrt table and the state table)
  CODE_END..body end  her command lists and their pointer tables (CommandTableShort/Long rows of id 7, P1 from
                      +0x56F4, P2 from +0x32F4): kept, bag1_commands.repack refills them
Placement (offsets in that body, per side):
  ROUTINES  her six exe-table entries (HandlerA, BAG2 Kitty-N's `jr ra`, stays a `jr ra`: BAG1 has none) and the
            executable's direct id-7 pose call (8002C248 / 8002C280); the pose block also holds kittyn1_hair.c
            (her ponytail spring, its 1/sqrt table and state);
  EFFECT    kittyn1_attack.c (code, constant data and its state as zero-initialised data that reloads with the
            overlay) and kittyn1_overlay.c's helpers over +0x4..pose entry;
  DEAD      +0x4..CODE_END: audit_dead_range() proves nothing outside it reaches it (sha256-guarded) and
            compile_side() returns it whole (the rest zeros), so no BAG2 Kitty-N remnant is left for the global-data
            relink to analyse.
The DBI_ header is unchanged (no bss state).

The rows are code rows outside the Studio manifest (native_tables.CODE_ROWS, from the registry's roster); the
relink leaves the ranges compile_side() returns as built (native_tables.linked_ranges), so this code links at
the relinked executable's addresses: relayout.linked() for globals, the native_tables.layout() home for
CharTexSlots. Evidence and the BAG1 analysis: notes/kittyn1_port/OVERLAY.md.

    python tools/kittyn1_overlay.py      # audit, compile both sides and print the sizes
"""
import hashlib
import struct
import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from ce_c_functions import toolchain
import gaso_overlay
import heat1_overlay
import pinky_overlay as P
import shorty1_overlay
import strike1_overlay

ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIR = ROOT/'decomp/kittyn1/overlay'
SOURCES = ('kittyn1_overlay', 'kittyn1_attack', 'kittyn1_hair')
EFFECT_OBJECTS = ('kittyn1_attack',)
WORK = ROOT/'BAG2_build/generated/kittyn1/overlay'
P1, P2 = BASES = (0x801CC510, 0x801D3B64)  # overlay body, P1 / P2
TEX_ROWS = (99, 100)                      # BAG2 Kitty-N costume 1
ALT_TEX_ROWS = (171, 172)                 # costume 2: byte-identical DBI_
BODY_SIZES = {P1: 25556, P2: 16340}
RETAIL_BSS = 972
WINDOW = 0x7654                           # 801CC510..801D3B64..801DB1B8 (stage at 801DB1B8)
P1_SHIFT = 0x838                          # every entry: P1 offset = P2 offset + 0x838
# Entry points the exe calls for her slot (template Kitty-N; tools/test_kittyn1_overlay.py reads them from the
# retail tables at id 7 and from the pose branch 8002C20C), P2 offsets.
P2_ENTRIES = {'Pose': 0x9EC, 'Init': 0x2574, 'Event': 0x269C, 'HandlerC': 0x2DA8, 'HandlerA': 0x3054,
              'HandlerB': 0x305C, 'Setup': 0x314C}
CODE_END = {P1: 0x56F4, P2: 0x32F4}       # her command data starts here (bag1_commands.repack's lowest range)
ROLES = {'Pose': 'kittyn1_pose', 'Init': 'kittyn1_node_map', 'Event': 'kittyn1_hand', 'HandlerC': 'kittyn1_attack',
         'HandlerA': 'kittyn1_handler_a', 'HandlerB': 'kittyn1_frame', 'Setup': 'kittyn1_init'}
TABLE_ROLES = ('Init', 'Event', 'HandlerC', 'HandlerA', 'HandlerB', 'Setup')
DIRECT_SITES = {0x8002C248: P1, 0x8002C280: P2}   # the id-7 pose branch's calls (tp.EXE_DIRECT_CALLS, gate 7)
DATA_SECTIONS = {'kittyn1_node_map': ('map',)}
# Extra input sections linked into a routine's block after the routine itself (P2's effect room +0x4..+0x9EC is
# 2536 bytes, too small for all of kittyn1_attack.c; the pose block (7048 bytes) and the hand block (1804) have
# room): the ponytail spring with its table and state, and the boomerang's flight and draws, go with the pose; the
# face frames and blink with the hand handler. Everything else goes in the effect block.
BLOCK_EXTRA = {
    'kittyn1_pose': ('*kittyn1_hair.o(.text*)', '*kittyn1_attack.o(.text.boomerang_update*)',
                     '*kittyn1_attack.o(.text.glow*)', '*kittyn1_attack.o(.text.boomerang_draw*)',
                     '*kittyn1_attack.o(.text.boomerang_reflect*)'),
    'kittyn1_hand': ('*kittyn1_attack.o(.text.kittyn1_face*)', '*kittyn1_attack.o(.text.kittyn1_blink*)',
                     '*kittyn1_attack.o(.text.kittyn1_set_hand*)'),
}
BLOCK_EXTRA_DATA = {'kittyn1_pose': ('*kittyn1_hair.o(.rodata*)', '*kittyn1_hair.o(.data*)')}
# sha256 of BAG2 Kitty-N's retail bytes in DEAD (rows 99 / 100): the audited code is the code replaced.
DEAD_SHA256 = {P1: '3e809545d5f296e8', P2: '59dbd1112581bd50'}


def entries(base):
    """{role: offset} of the overlay loaded at base."""
    side_of(base)
    shift = P1_SHIFT if base == P1 else 0
    return {role: off + shift for role, off in P2_ENTRIES.items()}


def dead(base):
    return ((0x4, CODE_END[base]),)


def routines(base):
    """{routine: (offset, room up to the next entry / the command lists, data sections)} of the overlay at base."""
    e = sorted((off, role) for role, off in entries(base).items())
    out = {}
    for k, (off, role) in enumerate(e):
        end = e[k + 1][0] if k + 1 < len(e) else CODE_END[base]
        name = ROLES[role]
        out[name] = (off, end - off, DATA_SECTIONS.get(name, ()))
    return out


def effect(base):
    """The effect block: +0x4 up to the pose entry."""
    return (0x4, entries(base)['Pose'])


# BAG1 overlay (USA, the source) and its per-id tables (SCUS_942.63, [side * 14 + id], Kitty-N = id 7)
BAG1_ID = 7
USA_BASES = (0x801DA778, 0x801DDF94)
USA_BODY, USA_BSS = 8156, 524
BAG1_TABLES = {'node_map': 0x80057EC4, 'hand': 0x800593B4, 'attack': 0x80059424, 'frame': 0x80055924,
               'init': 0x80057F34}
BAG1_ROUTINES = {
    'rsqrt_table': 0x801DA77C, 'hand_table': 0x801DA8FC, 'prop_scale': 0x801DAAA8, 'identity': 0x801DAAB8,
    'ortho_y': 0x801DAAD8, 'normalize': 0x801DABE8, 'tip': 0x801DACBC, 'hair_segment': 0x801DADCC,
    'pose_node': 0x801DB0E8, 'pose': 0x801DB2FC, 'node_map': 0x801DB554, 'hand': 0x801DB65C,
    'attack': 0x801DBA84, 'update': 0x801DBCB0, 'draw': 0x801DBF90, 'glow': 0x801DC098, 'blink': 0x801DC3C0,
    'frame': 0x801DC4E4, 'init': 0x801DC5C0, 'glow_offset': 0x801DC744, 'frame_table': 0x801DC74C,
}
# Reached only through BAG1's static call table (801DC74C, indexed by the pause flag) or the executable's direct
# calls (BAG1 80031040: id 7, P1 / P2).
BAG1_STATIC_TABLES = {0x801DC74C: (0x801DBCB0, 0x801DBF90)}
BAG1_DIRECT = {0x80031208: 0x801DB2FC, 0x80031230: 0x801DEB18}

# Resident executable functions the C calls: name -> (BAG2 address, BAG1 USA twin, evidence).
_PINKY = ('CompMatrix', 'SetSemiTrans', 'Rand')
FUNCTIONS = {
    **{name: P.FUNCTIONS[name] for name in _PINKY},
    **{name: heat1_overlay.FUNCTIONS[name] for name in ('RotTransPers', 'MoveImage')},
    **{name: shorty1_overlay.FUNCTIONS[name] for name in ('VectorNormal', 'ratan2', 'TransposeMatrix')},
    'ApplyMatrixSV': strike1_overlay.FUNCTIONS['ApplyMatrixSV'],
    'RotMatrix': (0x800465CC, 0x8004BCEC, 'masked-identical, 163 of 163 words (hamm_burger.c, bdog_overlay)'),
    'SquareRoot0': (0x800452DC, 0x8004A48C, 'masked-identical, 31 of 31 words (its table address)'),
    'rcos': (0x8004509C, 0x80049EEC, 'masked-identical, 40 of 40 words (the sin table address)'),
    'rsin': (0x80044FCC, 0x80049E1C, 'masked-identical, 15 of 15 words (its helper call)'),
    'SetPolyG3': (0x8004AE0C, 0x8004FAAC, 'byte-identical, 5 words (len 6, code 0x30)'),
    'GetTPage': (0x8004ACFC, 0x8004F96C, 'byte-identical, 15 words'),
    'SetDrawTPage': (0x8004AF6C, 0x8004FBEC, 'byte-identical, 11 words'),
    'PropMatrices': (0x80013430, 0x80016988, 'hamm_burger.c / bdog_overlay: prop matrices (runtime-tested)'),
    'PropDraw': (0x80029D84, 0x8002DC18, 'hamm_burger.c / bdog_overlay: prop draw (runtime-tested)'),
    'Copy32Bytes': (0x8001F0C8, 0x8001E0A8, 'bdog_overlay (BAG1 copies the matrix with 8001E0A8)'),
    'SetColorMat': (0x80045FAC, None, 'bdog_overlay: BAG2 prop draw set-up (BAG2 Kitty-N 801D5A8C)'),
    'SetBackColor': (0x8004603C, None, 'bdog_overlay: BAG2 prop draw set-up (BAG2 Kitty-N 801D5AA8)'),
    'Pose_BlendMatrix': (0x80012140, 0x80015718, 'kelly1_overlay: the blend 80012AE0 and BAG1 801DB2FC call'),
    'LoadAverage12': (0x800479DC, 0x8004A7CC, 'kelly1_overlay: the same calls in 80012AE0 and BAG1 801DB2FC'),
}
# Resident globals at their Studio (pre-relink) address: name -> (address, bytes, BAG1 USA twin).
GLOBALS = {
    **{name: P.GLOBALS[name] for name in ('g_frame_step', 'g_paused', 'g_screen_mat', 'g_ot', 'g_prim_next',
                                         'g_actor')},
    'g_sin': (0x8004F800, 5120 * 2, 0x80051B74),            # byte-identical, 5120 entries (cos at +0x400)
    'g_prop': (0x80060E20, 16, 0x80069380),                  # [side][0]: loaders BAG2 80031324/30, BAG1 80039924/2C
    'g_pose_actor': (0x80060E24, 4, 0x80069384),             # the id-7 pose branch's dancer (8002C20C / 800311DC)
    'g_light': (0x80060CB8, 4, None),                         # light matrix pointer of the prop draw (bdog_overlay)
    **P.REFLECT_GLOBALS,
}
TABLES = dict(P.TABLES)                   # g_tex_slots -> CharTexSlots[2][32]
FLAGS = P.FLAGS
# Her overlay plays no sound (no Sfx_Play call in BAG1 801DA778..801DC754); every sound of hers is a clip event
# (0x1900..0x1909 but 0x1905, the winner voice), renumbered 0x19xx -> 0x2Bxx by the asset side.
SFX = {}
# Hand codes her overlay handles (BAG1 801DB65C); her clips send CLIP_HAND_CODES; 0 comes from init, 101..106
# from her blink.
HAND_CODES = {0, 1, 2, 3, 4, 5, 6, 101, 102, 103, 104, 105, 106}
CLIP_HAND_CODES = {1, 2, 3, 4, 5, 6}
ATTACK_EVENTS = {0}                       # clip 63, frame 76, type 0x10 (BAG1 801DBA84 ignores the value)
ATTACK_CLIP_FRAME = (63, 76)
FEVER_CLIPS = (82, 83)                    # her two 32-beat routines
BAG1_SCALE = 121                          # 800558FC[7]
VICTIM = (201, 2)                         # 80054E78[7]: state 201, effect 2 (hearts)
WINNER_VOICE = 0x1905                     # 80054E3C[7]
HAIR_VISITS = range(5, 11)                # BAG1 801DB1E4..: visits 5..10 -> segments 0..5 (nodes 5..10 under 4..9)


def resident():
    """{symbol: (runtime address, size or None)} for every resident symbol the C may use."""
    import relayout
    import native_tables
    out = {name: (address, None) for name, (address, _, _) in FUNCTIONS.items()}
    for name, (address, size, _) in GLOBALS.items():
        out[name] = (relayout.linked(address), size)
    native_tables.layout()
    for name, table in TABLES.items():
        t = next(t for t in native_tables.TABLES if t.name == table)
        if t.module != 'Main Executable' or t.elem != 4 or t.new_dims != (2, native_tables.CAPACITY) \
                or native_tables.CAPACITY != 32:
            raise ValueError(f'{table}: the C declares {name}[2][32] of pointers')
        out[name] = (t.new, t.new_size)
    return out


def side_of(base):
    if base not in BASES:
        raise ValueError(f'{base:08X} is not a character overlay base')
    return BASES.index(base)


def hazards(code, address):
    """MIPS-I load-delay and HI/LO hazards in code (tools/test_pinky_overlay.py checks)."""
    import test_pinky_overlay as tp
    return tp.load_delay_hazards(code, address) + tp.hilo_hazards(code, address)


def in_dead(off, base):
    return any(a <= off < b for a, b in dead(base))


def link_side(base):
    """Compile and link for the overlay loaded at base.

    Returns (blocks, symbols): blocks {name: (offset, room, bytes, text bytes)}, symbols {name: address}.
    Raises on any block that does not fit, overlaps another, lies outside DEAD, or has an R3000 load-delay /
    HI-LO hazard in its code."""
    side_of(base)
    tools = toolchain()
    tool = lambda name: str(tools['gcc']).replace('gcc.exe', name + '.exe')
    WORK.mkdir(parents=True, exist_ok=True)
    objects = []
    for name in SOURCES:
        obj = WORK/f'{name}.o'
        subprocess.run([str(tools['gcc']), *FLAGS, '-I', str(SOURCE_DIR), '-c', str(SOURCE_DIR/f'{name}.c'),
                        '-o', str(obj)], check=True)
        objects.append(str(obj))
    elf = WORK/f'kittyn1_overlay_{base:08X}.elf'
    symbols = ''.join(f'{name} = 0x{address:08X};\n' for name, (address, _) in resident().items())
    blocks_spec = routines(base)
    sections = ''.join(
        f' .{name} 0x{base + off:08X} : {{ *(.text.{name}) ' + ''.join(f'{p} ' for p in BLOCK_EXTRA.get(name, ()))
        + f'__{name}_text_end = .; *(.rodata.{name}) ' + ''.join(f'*(.rodata.{d}) ' for d in data)
        + ''.join(f'{p} ' for p in BLOCK_EXTRA_DATA.get(name, ())) + '}\n'
        for name, (off, room, data) in blocks_spec.items())
    lo, hi = effect(base)
    eff = lambda kind: ' '.join(f'*{o}.o({kind})' for o in EFFECT_OBJECTS)
    sections += (f' .effect 0x{base + lo:08X} : {{ {eff(".text*")} *kittyn1_overlay.o(.text*) '
                 '__effect_text_end = .; '
                 f'{eff(".rodata*")} {eff(".data*")} *kittyn1_overlay.o(.rodata*) *kittyn1_overlay.o(.data*) }}\n')
    script = WORK/'kittyn1_overlay.ld'
    script.write_text(symbols + 'SECTIONS {\n' + sections +
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'kittyn1_init', '--no-check-sections',
                    *objects, '-o', str(elf)], check=True)
    leftover = subprocess.run([tool('objdump'), '-h', str(elf)], check=True, capture_output=True,
                              text=True).stdout
    for kind in ('.text', '.data', '.bss', '.sbss', '.rodata', '.scommon', '.sdata'):
        if f' {kind} ' in leftover or f' {kind}.' in leftover:
            raise ValueError(f'unplaced section {kind} in {elf.name}')
    names = {}
    for line in subprocess.run([tool('nm'), str(elf)], check=True, capture_output=True,
                               text=True).stdout.splitlines():
        parts = line.split()
        if len(parts) == 3:
            names[parts[2]] = int(parts[0], 16) & 0xFFFFFFFF
    blocks = {}
    for name, (off, room) in [*((n, (o, r)) for n, (o, r, _) in blocks_spec.items()), ('effect', (lo, hi - lo))]:
        blob = WORK/f'{name}_{base:08X}.bin'
        subprocess.run([tool('objcopy'), '-O', 'binary', '-j', '.' + name, str(elf), str(blob)], check=True)
        code = blob.read_bytes()
        if not code or len(code) > room:
            raise ValueError(f'{name}: {len(code)} bytes for {room} bytes of room')
        text = names[f'__{name}_text_end'] - (base + off)
        if not 0 < text <= len(code) or text % 4:
            raise ValueError(f'{name}: text end outside its block')
        bad = hazards(code[:text], base + off)
        if bad:
            raise ValueError(f'{name}: R3000 load-delay / HI-LO hazards at {bad}')
        blocks[name] = (off, room, code, text)
    spans = sorted((off, off + len(code), name) for name, (off, room, code, text) in blocks.items())
    for (a0, a1, an), (b0, b1, bn) in zip(spans, spans[1:]):
        if a1 > b0:
            raise ValueError(f'{an} overlaps {bn}')
    for a0, a1, an in spans:
        if not any(a <= a0 and a1 <= b for a, b in dead(base)):
            raise ValueError(f'{an} lies outside the dead range it replaces')
    return blocks, names


def compile_side(base):
    """{offset in the overlay body: bytes} for the overlay loaded at base: the DEAD range, the blocks placed and
    the rest zeros (no BAG2 Kitty-N code is left for the global-data relink to analyse)."""
    out = {}
    for a, b in dead(base):
        out[a] = bytearray(b - a)
    for off, room, code, text in link_side(base)[0].values():
        a = next(a for a, b in dead(base) if a <= off < b)
        out[a][off - a:off - a + len(code)] = code
    return {a: bytes(b) for a, b in sorted(out.items())}


def references(body, base, end=None):
    """[(referrer offset, target offset)]: every j/jal target, pointer word and lui-pair address in the body
    that lands in [base, end) (default: the whole window). As gaso_overlay.references."""
    return gaso_overlay.references(body, base, end if end is not None else base + WINDOW)


def dead_bytes(body, base):
    return b''.join(body[a:b] for a, b in dead(base))


def audit_dead_range(body, base):
    """Prove DEAD and the bss dead in BAG2 Kitty-N's overlay body once her entries are replaced: the bytes are
    BAG2 Kitty-N's audited ones, every live entry (tables and the pose branch) lies in her code (it is replaced),
    and every j/jal, pointer word and lui pair into DEAD or into the bss comes from inside DEAD. Returns the
    reference counts; raises on anything else."""
    side_of(base)
    if len(body) != BODY_SIZES[base]:
        raise ValueError(f'overlay body is {len(body)} bytes, BAG2 Kitty-N\'s is {BODY_SIZES[base]}')
    digest = hashlib.sha256(dead_bytes(body, base)).hexdigest()[:16]
    if digest != DEAD_SHA256[base]:
        raise ValueError(f'{dead(base)} is not BAG2 Kitty-N\'s audited code ({digest})')
    for name, off in entries(base).items():
        if not in_dead(off, base):
            raise ValueError(f'entry {name} +{off:#x} is not in the code being replaced')
    bss = (len(body), WINDOW)
    inside = lambda off, r: r[0] <= off < r[1]
    counts = {'inside': 0, 'bss': 0}
    for at, target in references(body, base):
        if not (in_dead(target, base) or inside(target, bss)):
            continue
        if not in_dead(at, base):
            raise ValueError(f'+{at:#x} references +{target:#x} (dead code or bss) from live bytes')
        counts['bss' if inside(target, bss) else 'inside'] += 1
    return counts


def install(dbi, base):
    """BAG2 Kitty-N's DBI_ (12-byte header + body) of the side at base with BAG1 Kitty-N's routines in place."""
    size, bss = struct.unpack_from('<II', dbi, 4)
    if dbi[:4] != b'DBI_' or size != BODY_SIZES[base] or bss != RETAIL_BSS:
        raise ValueError('not BAG2 Kitty-N\'s retail DBI_ of this side')
    body = bytearray(dbi[12:12 + size])
    audit_dead_range(bytes(body), base)
    for off, code in compile_side(base).items():
        body[off:off + len(code)] = code
    return dbi[:12] + bytes(body) + dbi[12 + size:]


def retail_dbi(row):
    """BAG2 Kitty-N's retail DBI_ (12-byte header + body) from archive row 99 / 100 (171 / 172)."""
    import build_frida_model as f
    retail = f.kids(f.BAG2_BIN.read_bytes())
    return next(c for c in f.kids(retail[row]) if c[:4] == b'DBI_')


if __name__ == '__main__':
    for row, base in zip(TEX_ROWS, BASES):
        dbi = retail_dbi(row)
        body = dbi[12:12 + BODY_SIZES[base]]
        print(f'{base:08X} dead sha256', hashlib.sha256(dead_bytes(body, base)).hexdigest()[:16])
        print(f'{base:08X} dead-range audit', audit_dead_range(body, base))
        blocks, names = link_side(base)
        print(f'{base:08X}', {n: f'+{o:#x} {len(c)}/{r}' for n, (o, r, c, t) in blocks.items()})
