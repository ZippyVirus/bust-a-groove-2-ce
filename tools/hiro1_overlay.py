"""Compile BAG1 Hiro's overlay routines (decomp/hiro1/overlay/*.c) into BAG2 Hiro's overlay.

NEW CE port tool (2026-11-13) for Hiro (1G), a roster character on BAG2 Hiro (template id 8). Shorty (1G)'s recipe
(tools/shorty1_overlay.py: a template with its own layout, everything BAG2 Hiro's code was is dead once his entries
are replaced, proved on the bytes and cleared; state as zero-initialised data inside the image; tail-call
wrappers). The source is the Japanese overlay (user rule: the character comes from the Japanese version), as Strike
(BAG1)'s (tools/strike1_overlay.py JP_BASES / JP_GLOBALS). His slot's per-[side][id] overlay table rows copy BAG2
Hiro's, so his routines live at BAG2 Hiro's entry points inside his own archive rows.

BAG2 Hiro's overlay (rows 95 / 96; costume-2 rows 167 / 168 hold byte-identical DBI_ children): 20664-byte body,
bss 385, bases 801CC510 / 801D3B64, the same layout on both sides:
  +0x0000..+0x0004  a word (0x11), kept (nothing reads it)
  +0x0004..+0x0058  the jump table of BAG2 Hiro's state machine (read only by his code at +0x168)
  +0x0058..+0x4378  code (the last `jr ra` of his Setup is +0x4370)
  +0x4378..+0x5070  his command lists and their pointer tables (CommandTableShort/Long rows of id 8):
                    kept, bag1_commands.repack refills them
  +0x5070..+0x50B8  data only his code reads (incl. a function-pointer table +0x5090.. into his code)
Placement (offsets in that body):
  ROUTINES  his six exe-table entries (HandlerA, BAG2 Hiro's cigarette routine, becomes a `jr ra`: BAG1 has none);
  EFFECT    hiro1_attack.c (code, constant data and its state as zero-initialised data that reloads with the
            overlay) and hiro1_overlay.c's helpers over +0x58..+0x3544;
  DEAD      +0x4..+0x4378 and +0x5070..+0x50B8: audit_dead_range() proves nothing outside it reaches it
            (sha256-guarded) and compile_side() returns both ranges whole (the rest zeros), so no BAG2 Hiro
            remnant is left for the global-data relink to analyse.
The DBI_ header is unchanged (no bss state). BAG2 makes no direct call into a Hiro overlay and BAG1 none into his:
no template branches (tools/roster_template_branches.py).

The rows are code rows outside the Studio manifest (native_tables.CODE_ROWS, from the registry's roster); the
relink leaves the ranges compile_side() returns as built (native_tables.linked_ranges), so this code links at
the relinked executable's addresses: relayout.linked() for globals, the native_tables.layout() home for
CharTexSlots. Evidence and the BAG1 analysis: notes/hiro1_port/OVERLAY.md.

    python tools/hiro1_overlay.py      # audit, compile both sides and print the sizes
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
import strike1_overlay

ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIR = ROOT/'decomp/hiro1/overlay'
SOURCES = ('hiro1_overlay', 'hiro1_attack')
EFFECT_OBJECTS = ('hiro1_attack',)
WORK = ROOT/'BAG2_build/generated/hiro1/overlay'
P1, P2 = BASES = (0x801CC510, 0x801D3B64)  # overlay body, P1 / P2
TEX_ROWS = (95, 96)                       # BAG2 Hiro costume 1
ALT_TEX_ROWS = (167, 168)                 # costume 2: byte-identical DBI_
BODY_SIZE = 20664                         # both sides
RETAIL_BSS = 385
WINDOW = 0x7654                           # 801CC510..801D3B64..801DB1B8 (stage at 801DB1B8)
# routine -> (offset in BAG2 Hiro's overlay body, room up to the next entry / the command lists, data sections)
ROUTINES = {
    'hiro1_node_map': (0x3544, 0x110, ('map',)),
    'hiro1_hand': (0x3654, 0x6D4, ()),
    'hiro1_attack': (0x3D28, 0x2AC, ()),
    'hiro1_handler_a': (0x3FD4, 0x20, ()),
    'hiro1_frame': (0x3FF4, 0xCC, ()),
    'hiro1_init': (0x40C0, 0x2B8, ()),
}
EFFECT = (0x58, 0x3544)
CODE = (0x58, 0x4378)                     # BAG2 Hiro's code (the last `jr ra` of his Setup is +0x4370)
COMMANDS = (0x4378, 0x5070)               # his command lists and pointer tables: kept
DEAD = ((0x4, 0x4378), (0x5070, BODY_SIZE))
# sha256 of BAG2 Hiro's retail bytes in DEAD (rows 95 / 96): the audited code is the code replaced.
DEAD_SHA256 = {P1: '0c7969aa0bea2781', P2: '35e42b238cfa4653'}
# Entry points the exe calls for his slot (template Hiro; tools/test_hiro1_overlay.py reads them from the retail
# tables at id 8).
LIVE_ENTRIES = {'Init': 0x3544, 'Event': 0x3654, 'HandlerC': 0x3D28, 'HandlerA': 0x3FD4,
                'HandlerB': 0x3FF4, 'Setup': 0x40C0}
ROLES = {'Init': 'hiro1_node_map', 'Event': 'hiro1_hand', 'HandlerC': 'hiro1_attack',
         'HandlerA': 'hiro1_handler_a', 'HandlerB': 'hiro1_frame', 'Setup': 'hiro1_init'}

# BAG1 overlay (JP, the source; the USA one is another compile of the same source) and its per-id tables
# ([side * 14 + id], Hiro = id 8): role -> (JP table, USA table)
BAG1_ID = 8
JP_BASES = strike1_overlay.JP_BASES       # (801D5888, 801D9340): SLPS 80010D28 / 80010D2C
USA_BASES = strike1_overlay.USA_BASES     # (801DA778, 801DDF94)
JP_BODY, JP_BSS = 7926, 494
USA_BODY, USA_BSS = 7502, 484
BAG1_TABLES = strike1_overlay.BAG1_TABLES
# BAG1 JP routine -> its USA twin (same calls, immediates and data; notes/hiro1_port/overlay/fdiff.py)
BAG1_ROUTINES = {
    'cards_reset': (0x801D58A0, 0x801DA790), 'attack_spawn': (0x801D58CC, 0x801DA7BC),
    'cards_update': (0x801D5970, 0x801DA840), 'card': (0x801D59F0, 0x801DA8A4),
    'node_map': (0x801D6458, 0x801DB2EC), 'hand': (0x801D6544, 0x801DB3E4),
    'attack': (0x801D6B58, 0x801DB958), 'blink': (0x801D6B78, 0x801DB978),
    'ember': (0x801D6CC4, 0x801DBA9C), 'frame': (0x801D6D68, 0x801DBB44),
    'init': (0x801D6E88, 0x801DBC28), 'smoke_place': (0x801D70D0, 0x801DBE68),
    'smoke': (0x801D71A4, 0x801DBF28), 'data': (0x801D773C, 0x801DC484),
}
# The card state machine's static jump table (JP 801D588C, five states; USA 801DA77C)
BAG1_STATIC_TABLES = {0x801D588C: (0x801D5A70, 0x801D5B8C, 0x801D5C74, 0x801D5E78, 0x801D5F34)}

# Resident executable functions the C calls: name -> (BAG2 address, BAG1 USA twin, evidence).
_PINKY = ('CompMatrix', 'SetRotMatrix', 'SetTransMatrix', 'RotTransPers4', 'RotMatrix', 'TransMatrix',
          'SetPolyFT4', 'SetSemiTrans', 'Rand', 'Sfx_Play')
FUNCTIONS = {
    **{name: P.FUNCTIONS[name] for name in _PINKY},
    **{name: heat1_overlay.FUNCTIONS[name] for name in ('RotTransPers', 'MoveImage')},
    'ApplyMatrixSV': strike1_overlay.FUNCTIONS['ApplyMatrixSV'],
    'RotTrans': (0x8004613C, 0x8004B50C, 'byte-identical, 10 words (JP 8004755C too)'),
    'SetPolyF4': (0x8004AE4C, 0x8004FAEC, 'byte-identical, 5 words (JP 80048D28 too)'),
    'SetPolyGT4': (0x8004AEAC, 0x8004FB4C, 'byte-identical, 5 words (JP 80048D64 too)'),
}
# BAG1 JP addresses of the functions the JP overlay calls (tools/test_hiro1_overlay.py checks the exact twins)
JP_FUNCTIONS = {
    'Sfx_Play': 0x8003224C, 'ApplyMatrixSV': 0x80046E8C, 'TransMatrix': 0x80046EEC, 'SetRotMatrix': 0x8004704C,
    'SetTransMatrix': 0x800470DC, 'RotTransPers': 0x800474CC, 'RotTrans': 0x8004755C, 'RotTransPers4': 0x800475BC,
    'RotMatrix': 0x80047ABC, 'SetSemiTrans': 0x80048C88, 'SetPolyF4': 0x80048D28, 'SetPolyFT4': 0x80048D3C,
    'SetPolyGT4': 0x80048D64, 'MoveImage': 0x80049ADC, 'Rand': 0x8004C758,
}
# Resident globals at their Studio (pre-relink) address: name -> (address, bytes, BAG1 USA twin).
GLOBALS = {
    **{name: P.GLOBALS[name] for name in ('g_frame_step', 'g_paused', 'g_screen_mat', 'g_ot', 'g_prim_next')},
    'g_sin': (0x8004F800, 5120 * 2, 0x80051B74),            # byte-identical, 5120 entries (cos at +0x400)
    'g_actor': P.GLOBALS['g_actor'],                         # NEW CE parry reflect: the parrier's head node
    **P.REFLECT_GLOBALS,
}
# BAG1 JP addresses of the same globals (read by the JP overlay)
JP_GLOBALS = {'g_frame_step': 0x80075F00, 'g_paused': 0x80086121, 'g_screen_mat': 0x8006F650,
              'g_ot': 0x80075EFC, 'g_prim_next': 0x80052A74, 'g_sin': 0x8004E114, 'g_tex_slots': 0x80053B6C}
TABLES = dict(P.TABLES)                   # g_tex_slots -> CharTexSlots[2][32]
FLAGS = P.FLAGS
# BAG1 sound id -> his renumbered bank (played by the C; hiro1_assets renumbers the bank and clips alike)
SFX = {0x1703: 0x2A03}
# Hand codes his overlay handles (BAG1 JP 801D6544): his clips send CLIP_HAND_CODES; 0 comes from init, 101..106
# from his blink.
HAND_CODES = {0, 1, 2, 3, 4, 5, 6, 101, 102, 103, 104, 105, 106, 1800, 1801}
CLIP_HAND_CODES = {1, 2, 3, 4, 5, 6, 1800, 1801}
ATTACK_EVENTS = {0, 2}                    # clip 63: 0 at frame 1 (card in hand), 2 at frame 60 (throw)
FEVER_CLIPS = (82, 83)                    # his two 32-beat routines
BAG1_SCALE = 144                          # 800558FC[8]
VICTIM = (201, 2)                         # 80054E78[8]: state 201, effect 2 (as BAG2 Hiro's own row)
WINNER_VOICE = 0x1705                     # 80054E3C[8]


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
    elf = WORK/f'hiro1_overlay_{base:08X}.elf'
    symbols = ''.join(f'{name} = 0x{address:08X};\n' for name, (address, _) in resident().items())
    sections = ''.join(
        f' .{name} 0x{base + off:08X} : {{ *(.text.{name}) __{name}_text_end = .; '
        f'*(.rodata.{name}) ' + ''.join(f'*(.rodata.{d}) ' for d in data) + '}\n'
        for name, (off, room, data) in ROUTINES.items())
    lo, hi = EFFECT
    effect = lambda kind: ' '.join(f'*{o}.o({kind})' for o in EFFECT_OBJECTS)
    sections += (f' .effect 0x{base + lo:08X} : {{ {effect(".text*")} *hiro1_overlay.o(.text*) '
                 '__effect_text_end = .; '
                 f'{effect(".rodata*")} {effect(".data*")} *hiro1_overlay.o(.rodata*) }}\n')
    script = WORK/'hiro1_overlay.ld'
    script.write_text(symbols + 'SECTIONS {\n' + sections +
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'hiro1_init', '--no-check-sections',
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
    and the rest zeros (no BAG2 Hiro code is left for the global-data relink to analyse)."""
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
    """Prove DEAD and the bss dead in BAG2 Hiro's overlay body once his entries are replaced: the bytes are BAG2
    Hiro's audited ones, every live entry lies in his code (it is replaced), and every j/jal, pointer word and lui
    pair into DEAD or into the bss comes from inside DEAD. Returns the reference counts; raises on anything
    else."""
    side_of(base)
    if len(body) != BODY_SIZE:
        raise ValueError(f'overlay body is {len(body)} bytes, BAG2 Hiro\'s is {BODY_SIZE}')
    digest = hashlib.sha256(dead_bytes(body)).hexdigest()[:16]
    if digest != DEAD_SHA256[base]:
        raise ValueError(f'{DEAD} is not BAG2 Hiro\'s audited code ({digest})')
    inside = lambda off, r: r[0] <= off < r[1]
    for name, off in LIVE_ENTRIES.items():
        if not inside(off, CODE):
            raise ValueError(f'entry {name} +{off:#x} is not in the code being replaced')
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
    """BAG2 Hiro's DBI_ (12-byte header + body) with BAG1 Hiro's routines in place."""
    size, bss = struct.unpack_from('<II', dbi, 4)
    if dbi[:4] != b'DBI_' or size != BODY_SIZE or bss != RETAIL_BSS:
        raise ValueError('not BAG2 Hiro\'s retail DBI_')
    body = bytearray(dbi[12:12 + size])
    audit_dead_range(bytes(body), base)
    for off, code in compile_side(base).items():
        body[off:off + len(code)] = code
    return dbi[:12] + bytes(body) + dbi[12 + size:]


def retail_dbi(row):
    """BAG2 Hiro's retail DBI_ (12-byte header + body) from archive row 95 / 96 (167 / 168)."""
    import build_frida_model as f
    retail = f.kids(f.BAG2_BIN.read_bytes())
    return next(c for c in f.kids(retail[row]) if c[:4] == b'DBI_')


if __name__ == '__main__':
    for row, base in zip(TEX_ROWS, BASES):
        dbi = retail_dbi(row)
        body = dbi[12:12 + BODY_SIZE]
        print(f'{base:08X} dead sha256', hashlib.sha256(dead_bytes(body)).hexdigest()[:16])
        print(f'{base:08X} dead-range audit', audit_dead_range(body, base))
        blocks, names = link_side(base)
        print(f'{base:08X}', {n: f'+{o:#x} {len(c)}/{r}' for n, (o, r, c, t) in blocks.items()})
