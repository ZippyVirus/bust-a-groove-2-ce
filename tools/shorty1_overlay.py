"""Compile BAG1 Shorty's overlay routines (decomp/shorty1/overlay/*.c) into BAG2 Shorty's overlay.

NEW CE port tool (2026-11-09) for Shorty (1G), a roster character on BAG2 Shorty (template id 5). Strike (BAG1)'s
recipe for a template with its own layout (tools/strike1_overlay.py: everything BAG2 Shorty's code was is dead
once her entries are replaced, proved on the bytes and cleared), Kelly (1G)'s for the rest (state as zero-
initialised data inside the image, tail-call wrappers). Her slot's per-[side][id] overlay table rows copy BAG2
Shorty's, so her routines live at BAG2 Shorty's entry points inside her own archive rows.

BAG2 Shorty's overlay (rows 105 / 106; costume-2 rows 177 / 178 hold byte-identical DBI_ children): 21212-byte
body, bss 656, bases 801CC510 / 801D3B64, the same layout on both sides:
  +0x0000..+0x0184  a word and libgte's 1/sqrt table (the same 384 bytes start BAG1 Shorty's overlay);
                    kept (nothing outside the dead code reads it; shorty1_hair.c carries its own copy)
  +0x0184..+0x4658  code; +0x4658..+0x4674 data only that code reads
  +0x4674..+0x52DC  her command lists and their pointer tables (CommandTableShort/Long rows of id 5):
                    kept, bag1_commands.repack refills them
Placement (offsets in that body):
  ROUTINES  her six exe-table entries (HandlerA +0x4408, BAG2 Shorty's `jr ra`, stays), the executable's
            direct id-5 call +0x396C (her hair, 8002C1EC) and two `jr ra` stubs at the direct id-12 calls
            +0x282C / +0x4410 (Columbo, a second actor nobody creates for her);
  EFFECT    shorty1_attack.c (code, constant data and its state, zero-initialised data that reloads with the
            overlay) and shorty1_overlay.c's helpers over +0x184..+0x2624; shorty1_hair.c's code goes into the
            hair block (+0x396C, the room of BAG2 Shorty's own hair routine), its table and state here;
  DEAD      +0x184..+0x4408 and +0x4410..+0x4674: audit_dead_range() proves nothing outside it reaches it
            (sha256-guarded) and install() clears it before placing the blocks.
The DBI_ header is unchanged (no bss state).

The rows are code rows outside the Studio manifest (native_tables.CODE_ROWS, from the registry's roster); the
relink leaves the ranges compile_side() returns as built (native_tables.linked_ranges), so this code links at
the relinked executable's addresses: relayout.linked() for globals, the native_tables.layout() home for
CharTexSlots. Evidence and the BAG1 analysis: notes/shorty1_port/OVERLAY.md.

    python tools/shorty1_overlay.py      # audit, compile both sides and print the sizes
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

ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIR = ROOT/'decomp/shorty1/overlay'
SOURCES = ('shorty1_overlay', 'shorty1_attack', 'shorty1_hair')
EFFECT_OBJECTS = ('shorty1_attack',)
WORK = ROOT/'BAG2_build/generated/shorty1/overlay'
P1, P2 = BASES = (0x801CC510, 0x801D3B64)  # overlay body, P1 / P2
TEX_ROWS = (105, 106)                     # BAG2 Shorty costume 1
ALT_TEX_ROWS = (177, 178)                 # costume 2: byte-identical DBI_
BODY_SIZE = 21212                         # both sides
RETAIL_BSS = 656
WINDOW = 0x7654                           # 801CC510..801D3B64..801DB1B8 (stage at 801DB1B8)
# routine -> (offset in BAG2 Shorty's overlay body, room up to the next kept block, data sections)
ROUTINES = {
    'shorty1_node_map': (0x2624, 0x208, ('map',)),
    'shorty1_columbo_map': (0x282C, 0xB4, ()),
    'shorty1_hand': (0x28E0, 0x8B8, ()),
    'shorty1_attack': (0x3198, 0x7D4, ()),
    'shorty1_hair_spring': (0x396C, 0xA9C, ()),
    'shorty1_columbo_pose': (0x4410, 0x20, ()),
    'shorty1_frame': (0x4430, 0x154, ()),
    'shorty1_init': (0x4584, 0xF0, ()),
}
# Objects whose code goes with a routine's block (the hair spring's helpers fill the room of BAG2 Shorty's own
# hair routine); their constant data and state go in the effect block.
ROUTINE_OBJECTS = {'shorty1_hair_spring': 'shorty1_hair'}
EFFECT = (0x184, 0x2624)
CODE = (0x184, 0x4658)                    # BAG2 Shorty's code (the last `jr ra` of her Setup is +0x4650)
DEAD = ((0x184, 0x4408), (0x4410, 0x4674))
# sha256 of BAG2 Shorty's retail bytes in DEAD (rows 105 / 106): the audited code is the code replaced.
DEAD_SHA256 = {P1: 'f8a3451d700f72b1', P2: 'b273310634428594'}
HANDLER_A = (0x4408, 0x4410)              # BAG2 Shorty's `jr ra; nop`, kept
# Entry points the exe calls for her slot (template Shorty; tools/test_shorty1_overlay.py reads them from the
# retail tables at id 5) and the executable's direct calls into this overlay (8002C1EC for id 5 on side 0;
# 800308D8 / 8002C0D4 for an id-12 actor on side 0).
LIVE_ENTRIES = {'Init': 0x2624, 'Event': 0x28E0, 'HandlerC': 0x3198, 'HandlerA': 0x4408,
                'HandlerB': 0x4430, 'Setup': 0x4584}
DIRECT_ENTRIES = {'hair (id 5)': 0x396C, 'Columbo node map (id 12)': 0x282C, 'Columbo pose (id 12)': 0x4410}
ROLES = {'Init': 'shorty1_node_map', 'Event': 'shorty1_hand', 'HandlerC': 'shorty1_attack',
         'HandlerB': 'shorty1_frame', 'Setup': 'shorty1_init'}
DIRECT_ROLES = {'hair (id 5)': 'shorty1_hair_spring', 'Columbo node map (id 12)': 'shorty1_columbo_map',
                'Columbo pose (id 12)': 'shorty1_columbo_pose'}
# Executable bytes it reads inside the windows (Capoeira, id 10 only: test_strike1_overlay); here they land in
# the hair block, which only her overlay copy holds.
CAPOEIRA_READS = (0x3EA7, 0x3EA8)

# BAG1 overlay (USA, the source) and its per-id tables (SCUS_942.63, [side * 14 + id], Shorty = id 5)
BAG1_ID = 5
USA_BASES = (0x801DA778, 0x801DDF94)
BAG1_TABLES = {'node_map': 0x80057EC4, 'hand': 0x800593B4, 'attack': 0x80059424, 'frame': 0x80055924,
               'init': 0x80057F34}
BAG1_ROUTINES = {
    'node_map': 0x801DA8FC, 'hand': 0x801DAA9C, 'columbo_release': 0x801DAED0, 'attack': 0x801DB00C,
    'wave_draw_paused': 0x801DB16C, 'vector_set': 0x801DB21C, 'candy_spawn': 0x801DB22C,
    'wave_update': 0x801DB3E4, 'candy_fall': 0x801DB614, 'candy_bounce': 0x801DBA10, 'candy_next': 0x801DBD88,
    'candy_draw': 0x801DBE44, 'candy_fade': 0x801DBF7C, 'blink_a': 0x801DC0F0, 'blink_b': 0x801DC1F4,
    'ortho_y': 0x801DC2F8, 'normalize': 0x801DC408, 'tip_a': 0x801DC4DC, 'tip_b': 0x801DC5E8,
    'hair_spring': 0x801DC6F4, 'frame': 0x801DCFA8, 'init': 0x801DD2C0,
}
# Reached only through BAG1's static call tables (801DD4E0/4EC/4F4/4FC) or the executable's direct calls.
BAG1_STATIC_TABLES = {0x801DD4E0: (0x801DBE44, 0x801DBF7C), 0x801DD4EC: (0x801DB614, 0x801DBA10),
                      0x801DD4F4: (0x801DBE44, 0x801DBF7C), 0x801DD4FC: (0x801DB3E4, 0x801DB16C)}
BAG1_DIRECT = {0x80031194: 0x801DC6F4,    # id 5, side 0: the pigtail spring
               0x800392B8: 0x801DA9F0}    # id 12 (Columbo), side 0: his node map (not ported)

# Resident executable functions the C calls: name -> (BAG2 address, BAG1 twin, evidence).
_PINKY = ('CompMatrix', 'SetRotMatrix', 'SetTransMatrix', 'SetPolyFT4', 'SetSemiTrans', 'Rand', 'Sfx_Play',
          'Sfx_PlayOnVoice')
FUNCTIONS = {
    **{name: P.FUNCTIONS[name] for name in _PINKY},
    **{name: heat1_overlay.FUNCTIONS[name] for name in ('RotTransPers', 'MoveImage')},
    'VectorNormal': (0x8004540C, 0x8004A5BC, 'masked-identical (12 of 12 words; strike1_overlay)'),
    'ratan2': (0x8004765C, 0x8004C45C, 'identical apart from its table addresses (88 of 93 words)'),
    'Dot3': (0x80035C48, 0x80019D0C, 'byte-identical (GTE MVMVA row 3)'),
    'TransposeMatrix': (0x800462FC, 0x8004BA1C, 'byte-identical'),
    'OrthoFromZ': (0x800478BC, 0x8004A0A8, 'identical apart from its internal calls (71 of 71 words masked)'),
}
# Resident globals at their Studio (pre-relink) address: name -> (address, bytes, BAG1 twin).
GLOBALS = {
    **{name: P.GLOBALS[name] for name in ('g_frame_step', 'g_paused', 'g_actor', 'g_screen_mat', 'g_ot',
                                         'g_prim_next', 'g_voices')},
    'g_sin': (0x8004F800, 5120 * 2, 0x80051B74),            # byte-identical, 5120 entries (cos at +0x400)
    'g_sfx_pan': (0x80080676, 2, 0x8008760E),               # clip-event pan: BAG2 8002AE3C, BAG1 80031C70
    'g_game_type': (0x8005E6A4, 2, 0x80061560),             # 4 = no Columbo jump: BAG2 801CE8E4, BAG1 801DAEE0
    **P.REFLECT_GLOBALS,
}
TABLES = dict(P.TABLES)                   # g_tex_slots -> CharTexSlots[2][32]
FLAGS = P.FLAGS
# BAG1 sound id -> her renumbered bank (played by the C; shorty1_assets renumbers the bank and clips alike)
SFX = {0x1504: 0x2904, 0x1507: 0x2907}
# Hand codes her overlay handles (BAG1 801DAA9C); her clips send only 1500 (clip 44). 0x10000/0x10001 come
# from the overlay itself and cannot be clip events (16-bit).
HAND_CODES = {0, 101, 102, 103, 107, 108, 109, 1500}
ATTACK_EVENTS = {1}                       # clip 63, frame 1, type 0x10 (BAG1 801DB00C ignores the value)
BAG1_SCALE = 122                          # 800558FC[5]
VICTIM = (202, 1)                         # 80054E78[5]: state 202, effect 1 (chicks)
WINNER_VOICE = 0x1506                     # 80054E3C[5]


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


def in_dead(off):
    return any(a <= off < b for a, b in DEAD)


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
    elf = WORK/f'shorty1_overlay_{base:08X}.elf'
    symbols = ''.join(f'{name} = 0x{address:08X};\n' for name, (address, _) in resident().items())
    def owned(name, kind):
        obj = ROUTINE_OBJECTS.get(name)
        return f'*{obj}.o({kind}*) ' if obj else ''
    sections = ''.join(
        f' .{name} 0x{base + off:08X} : {{ *(.text.{name}) {owned(name, ".text")}__{name}_text_end = .; '
        f'*(.rodata.{name}) ' + ''.join(f'*(.rodata.{d}) ' for d in data) + '}\n'
        for name, (off, room, data) in ROUTINES.items())
    lo, hi = EFFECT
    effect = lambda kind: ' '.join(f'*{o}.o({kind})' for o in EFFECT_OBJECTS)
    sections += (f' .effect 0x{base + lo:08X} : {{ {effect(".text*")} *shorty1_overlay.o(.text*) '
                 '__effect_text_end = .; '
                 f'{effect(".rodata*")} {effect(".data*")} *shorty1_overlay.o(.rodata*) '
                 + ''.join(f'*{o}.o(.rodata*) *{o}.o(.data*) ' for o in ROUTINE_OBJECTS.values()) + '}\n')
    script = WORK/'shorty1_overlay.ld'
    script.write_text(symbols + 'SECTIONS {\n' + sections +
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'shorty1_init', '--no-check-sections',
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
    for name, (off, room) in [*((n, (o, r)) for n, (o, r, _) in ROUTINES.items()), ('effect', (lo, hi - lo))]:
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
        if not any(a <= a0 and a1 <= b for a, b in DEAD):
            raise ValueError(f'{an} lies outside the dead range it replaces')
    return blocks, names


def compile_side(base):
    """{offset in the overlay body: bytes} for the overlay loaded at base: every DEAD range, the blocks placed
    and the rest zeros (no BAG2 Shorty code is left for the global-data relink to analyse; Kelly (1G)'s lesson).
    HandlerA (+0x4408) is outside every range and stays."""
    out = {}
    for a, b in DEAD:
        out[a] = bytearray(b - a)
    for off, room, code, text in link_side(base)[0].values():
        a = next(a for a, b in DEAD if a <= off < b)
        out[a][off - a:off - a + len(code)] = code
    return {a: bytes(b) for a, b in sorted(out.items())}


def references(body, base, end=None):
    """[(referrer offset, target offset)]: every j/jal target, pointer word and lui-pair address in the body
    that lands in [base, end) (default: the whole window). As gaso_overlay.references."""
    return gaso_overlay.references(body, base, end if end is not None else base + WINDOW)


def dead_bytes(body):
    return b''.join(body[a:b] for a, b in DEAD)


def audit_dead_range(body, base):
    """Prove DEAD and the bss dead in BAG2 Shorty's overlay body once her entries are replaced: the bytes are
    BAG2 Shorty's audited ones, every live and direct entry lies in her code (it is replaced or stubbed), and
    every j/jal, pointer word and lui pair into DEAD or into the bss comes from inside DEAD. Returns the
    reference counts; raises on anything else."""
    side_of(base)
    if len(body) != BODY_SIZE:
        raise ValueError(f'overlay body is {len(body)} bytes, BAG2 Shorty\'s is {BODY_SIZE}')
    digest = hashlib.sha256(dead_bytes(body)).hexdigest()[:16]
    if digest != DEAD_SHA256[base]:
        raise ValueError(f'{DEAD} is not BAG2 Shorty\'s audited code ({digest})')
    inside = lambda off, r: r[0] <= off < r[1]
    for name, off in {**LIVE_ENTRIES, **DIRECT_ENTRIES}.items():
        if not inside(off, CODE):
            raise ValueError(f'entry {name} +{off:#x} is not in the code being replaced')
    if body[HANDLER_A[0]:HANDLER_A[1]] != struct.pack('<II', 0x03E00008, 0):
        raise ValueError('HandlerA is not BAG2 Shorty\'s `jr ra`')
    bss = (len(body), WINDOW)
    counts = {'inside': 0, 'bss': 0}
    for at, target in references(body, base):
        if not (in_dead(target) or inside(target, bss)):
            continue
        if not in_dead(at):
            raise ValueError(f'+{at:#x} references +{target:#x} (dead code or bss) from live bytes')
        counts['bss' if inside(target, bss) else 'inside'] += 1
    return counts


def install(dbi, base):
    """BAG2 Shorty's DBI_ (12-byte header + body) with BAG1 Shorty's routines in place."""
    size, bss = struct.unpack_from('<II', dbi, 4)
    if dbi[:4] != b'DBI_' or size != BODY_SIZE or bss != RETAIL_BSS:
        raise ValueError('not BAG2 Shorty\'s retail DBI_')
    body = bytearray(dbi[12:12 + size])
    audit_dead_range(bytes(body), base)
    for off, code in compile_side(base).items():
        body[off:off + len(code)] = code
    return dbi[:12] + bytes(body) + dbi[12 + size:]


def retail_dbi(row):
    """BAG2 Shorty's retail DBI_ (12-byte header + body) from archive row 105 / 106 (177 / 178)."""
    import build_frida_model as f
    retail = f.kids(f.BAG2_BIN.read_bytes())
    return next(c for c in f.kids(retail[row]) if c[:4] == b'DBI_')


if __name__ == '__main__':
    for row, base in zip(TEX_ROWS, BASES):
        dbi = retail_dbi(row)
        print(f'{base:08X} dead-range audit', audit_dead_range(dbi[12:12 + BODY_SIZE], base))
        blocks, names = link_side(base)
        print(f'{base:08X}', {n: f'+{o:#x} {len(c)}/{r}' for n, (o, r, c, t) in blocks.items()})
