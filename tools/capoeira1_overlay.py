"""Compile BAG1 Capoeira's overlay routines (decomp/capoeira1/overlay/*.c) into BAG2 Capoeira's overlay.

NEW CE port tool (2026-11-13) for Capoeira (1G), a roster character on BAG2 Capoeira (template id 10). Kitty-N
(1G)'s recipe (tools/kittyn1_overlay.py: everything BAG2 Capoeira's code was is dead once his entries are
replaced, proved on the bytes and cleared; state as zero-initialised data inside the image; tail-call wrappers).
The source is the USA overlay (PLAN.md: the character comes from the USA disc). His slot's per-[side][id] overlay
table rows copy BAG2 Capoeira's, so his routines live at BAG2 Capoeira's entry points inside his own archive rows.

BAG2 Capoeira's overlay (rows 89 / 90; costume-2 rows 161 / 162 hold byte-identical DBI_ children): both sides
14756 bytes, bss 1285, one layout (P2 = P1 relinked by 0x7654), bases 801CC510 / 801D3B64:
  +0x0000             a word (P1 0x13, P2 0x26), kept (nothing reads it)
  +0x0004..CODE_END   code and the data only that code reads
  CODE_END..body end  his command lists and their pointer tables (CommandTableShort/Long rows of id 10, from
                      +0x2D94): kept, bag1_commands.repack refills them
  bss +0x39A4..+0x3EA9; the executable reads +0x3EA7 / +0x3EA8 (the arms' hand nodes, raw id 10's pair code,
                      Main 80028E64..80028F28): the C writes them through capoeira1_pair_hands.
Placement: his six exe-table entries at BAG2 Capoeira's addresses (wrappers), capoeira1_beam.c and the helpers
in the effect block +0x4..Init. DEAD = +0x4..CODE_END: audit_dead_range() proves nothing outside it reaches it
(sha256-guarded) and compile_side() returns it whole (the rest zeros). The DBI_ header is unchanged.

The rows are code rows outside the Studio manifest (native_tables.CODE_ROWS, from the registry's roster); the
relink leaves the ranges compile_side() returns as built (native_tables.linked_ranges), so this code links at
the relinked executable's addresses: relayout.linked() for globals. Evidence: notes/capoeira1_port/OVERLAY.md.

    python tools/capoeira1_overlay.py      # audit, compile both sides and print the sizes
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
SOURCE_DIR = ROOT/'decomp/capoeira1/overlay'
SOURCES = ('capoeira1_overlay', 'capoeira1_beam', 'capoeira1_pair')
EFFECT_OBJECTS = ('capoeira1_beam', 'capoeira1_pair')
WORK = ROOT/'BAG2_build/generated/capoeira1/overlay'
P1, P2 = BASES = (0x801CC510, 0x801D3B64)  # overlay body, P1 / P2
TEX_ROWS = (89, 90)                       # BAG2 Capoeira costume 1
ALT_TEX_ROWS = (161, 162)                 # costume 2: byte-identical DBI_
BODY_SIZE = 14756
RETAIL_BSS = 1285
WINDOW = 0x7654                           # 801CC510..801D3B64..801DB1B8 (stage at 801DB1B8)
PAIR_HANDS = 0x3EA7                       # bss bytes the exe's raw-id-10 pair code reads (arm A, arm B)
# Entry points the exe calls for his slot (template Capoeira; tools/test_capoeira1_overlay.py reads them from the
# retail tables at id 10), the same offset on both sides.
ENTRIES = {'Init': 0x283C, 'Event': 0x294C, 'HandlerC': 0x2B54, 'HandlerA': 0x2B7C, 'HandlerB': 0x2B9C,
           'Setup': 0x2BBC}
CODE_END = 0x2D94                         # his command data starts here (bag1_commands.repack's lowest range)
ROLES = {'Init': 'capoeira1_node_map', 'Event': 'capoeira1_hand', 'HandlerC': 'capoeira1_attack',
         'HandlerA': 'capoeira1_handler_a', 'HandlerB': 'capoeira1_frame', 'Setup': 'capoeira1_init'}
DATA_SECTIONS = {'capoeira1_node_map': ('map',)}
# sha256 of BAG2 Capoeira's retail bytes in DEAD (rows 89 / 90): the audited code is the code replaced.
DEAD_SHA256 = {P1: '842f4a786b94ab07', P2: '90c451114ad93bcf'}


def entries(base):
    """{role: offset} of the overlay loaded at base."""
    side_of(base)
    return dict(ENTRIES)


def dead(base):
    return ((0x4, CODE_END),)


def routines(base):
    """{routine: (offset, room up to the next entry / the command lists, data sections)} of the overlay at base."""
    e = sorted((off, role) for role, off in entries(base).items())
    out = {}
    for k, (off, role) in enumerate(e):
        end = e[k + 1][0] if k + 1 < len(e) else CODE_END
        name = ROLES[role]
        out[name] = (off, end - off, DATA_SECTIONS.get(name, ()))
    return out


def effect(base):
    """The effect block: +0x4 up to the first entry (Init)."""
    return (0x4, min(entries(base).values()))


# BAG1 overlay (USA, the source) and its per-id tables (SCUS_942.63, [side * 14 + id], Capoeira = id 10)
BAG1_ID = 10
USA_BASES = (0x801DA778, 0x801DDF94)
USA_BODY = 2660                           # DBI_ child 2672 bytes = 12-byte header + body
BAG1_TABLES = {'node_map': 0x80057EC4, 'hand': 0x800593B4, 'attack': 0x80059424, 'frame': 0x80055924,
               'init': 0x80057F34}
BAG1_ROUTINES = {
    'hand_table': 0x801DA77C, 'reset': 0x801DA798, 'spawn': 0x801DA7C0, 'update': 0x801DA818,
    'node_map': 0x801DAE68, 'hand': 0x801DAF60, 'attack': 0x801DB030, 'frame': 0x801DB050, 'init': 0x801DB070,
    'beams': 0x801DB1DC, 'pair_hands': 0x801DB230,
}
BAG1_PAIR_HANDS_EXE = (0x800306F0, 0x80030744)   # BAG1 exe reads 801DB230/1 (P1) and 801DEA4C/D (P2) for id 10
BAG2_PAIR_HANDS_EXE = (0x80028E64, 0x80028F28)   # BAG2 exe reads +0x3EA7 / +0x3EA8 per side for raw id 10

# Resident executable functions the C calls: name -> (BAG2 address, BAG1 USA twin, evidence).
FUNCTIONS = {
    **{name: P.FUNCTIONS[name] for name in ('CompMatrix', 'SetRotMatrix', 'SetTransMatrix', 'Sfx_Play')},
    'RotTransPers': heat1_overlay.FUNCTIONS['RotTransPers'],
    'SetDrawMove': (0x8004AF9C, 0x8004FC1C, 'masked-identical, 24 of 24 words (called by BAG2 stage row 234)'),
    'SetDrawTPage': (0x8004AF6C, 0x8004FBEC, 'byte-identical, 11 words'),
    # the companion (capoeira1_pair.c): BAG1's id-10 companion code in its executable 8003055C..80030778
    'RotMatrixY': (0x80046C8C, 0x8004C11C, 'masked-identical, 102 words (BAG2 Capoeira 801D3xxx calls it too)'),
    'Copy32Bytes': (0x8001F0C8, 0x8001E0A8, 'masked-identical, 18 words (both companion copies use it)'),
    'NodeScreenMatrices': (0x80027AB0, 0x80030030, 'masked-identical, 24 words (BAG2 pair draw 80028F60)'),
    'DrawNodes': (0x80029D4C, 0x8002DC18, 'masked-identical, 14 words (BAG2 pair draw 80028F94)'),
    'SetColorMat': (0x80045FAC, 0x8004B05C, 'masked-identical, 12 words'),
    'SetBackColor': (0x8004603C, 0x8004B1FC, 'masked-identical, 8 words'),
    'DrawShadow': (0x8002BBB8, None, 'BAG2 pair draw 80029050 / main draw 8002C6DC (BAG1 drew no companion shadow)'),
}
# BAG1 / BAG2 executable sites the companion code reproduces or relies on (tools/test_capoeira1_overlay.py)
BAG1_PAIR = {'offset': 0x800303B0, 'turn_main': 0x80030460, 'companion': 0x8003055C, 'end': 0x8003077C,
             'update': 0x80030090}
BAG2_HOOKS = {'handler_a': 0x8002C0A8, 'handler_b': 0x8002C768, 'pause_gate_a': 0x8002C04C,
              'pause_gate_b': 0x8002C714}
# Resident globals at their Studio (pre-relink) address: name -> (address, bytes, BAG1 USA twin).
GLOBALS = {
    **{name: P.GLOBALS[name] for name in ('g_frame_step', 'g_paused', 'g_screen_mat', 'g_ot', 'g_prim_next',
                                         'g_actor')},
    'g_sin': (0x8004F800, 5120 * 2, 0x80051B74),            # byte-identical, 5120 entries
    'g_frame_parity': (0x8005E7C8, 4, 0x800674A8),           # g_FrameParity (game_flow_globals.h) / BAG1 the same
    'g_stage': (0x8008A2C8, 4, 0x800979D4),                  # stage object pointer (byte 0 = stage kind)
    'g_shadow_on': (0x8005E53C, 4, None),                    # shadows on (BAG2 8002C60C / 80028F9C test > 0)
    **P.REFLECT_GLOBALS,
}
FLAGS = P.FLAGS
# His overlay's one sound: 0x1A05 at the first drawn beam frame (BAG1 801DAA98); renumbered with his bank.
SFX = {0x1A05: 0x2C05}
# Hand codes his overlay handles (BAG1 801DAF60, a 7-entry jump table); his clips send CLIP_HAND_CODES.
HAND_CODES = {0, 1, 2, 3, 4, 5, 6}
CLIP_HAND_CODES = {4, 5}                  # BAG1 clip 62 frames 194 / 162
ATTACK_EVENTS = {0}                       # clip 63, frame 1, type 0x10 (BAG1 801DB030 ignores the value)
ATTACK_CLIP_FRAME = (63, 1)
BAG1_SCALE = 124                          # 800558FC[10]
VICTIM = (200, 0xFF)                      # 80054E78[10]: state 200, effect 0xFF = no effect call (BAG1 80022590)
BAG2_VICTIM = (200, 0)                    # BAG2: effect 0 = none (Match_UpdateFrame calls Actor_StartEffect if != 0)
WINNER_VOICE = 0x1A03                     # 80054E3C[10]


def resident(base):
    """{symbol: (runtime address, size or None)} for every resident symbol the C may use, and the side's pair
    bytes."""
    import relayout
    out = {name: (address, None) for name, (address, _, _) in FUNCTIONS.items()}
    for name, (address, size, _) in GLOBALS.items():
        out[name] = (relayout.linked(address), size)
    out['capoeira1_pair_hands'] = (base + PAIR_HANDS, 2)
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
        obj = WORK/f'{name}_{base:08X}.o'
        subprocess.run([str(tools['gcc']), *FLAGS, '-I', str(SOURCE_DIR), '-c', str(SOURCE_DIR/f'{name}.c'),
                        '-o', str(obj)], check=True)
        objects.append(str(obj))
    elf = WORK/f'capoeira1_overlay_{base:08X}.elf'
    symbols = ''.join(f'{name} = 0x{address:08X};\n' for name, (address, _) in resident(base).items())
    blocks_spec = routines(base)
    sections = ''.join(
        f' .{name} 0x{base + off:08X} : {{ *(.text.{name}) __{name}_text_end = .; *(.rodata.{name}) '
        + ''.join(f'*(.rodata.{d}) ' for d in data) + '}\n'
        for name, (off, room, data) in blocks_spec.items())
    lo, hi = effect(base)
    eff = lambda kind: ' '.join(f'*{o}_{base:08X}.o({kind})' for o in EFFECT_OBJECTS)
    own = f'*capoeira1_overlay_{base:08X}.o'
    sections += (f' .effect 0x{base + lo:08X} : {{ {eff(".text*")} {own}(.text*) __effect_text_end = .; '
                 f'{eff(".rodata*")} {eff(".data*")} {own}(.rodata*) {own}(.data*) }}\n')
    script = WORK/f'capoeira1_overlay_{base:08X}.ld'
    script.write_text(symbols + 'SECTIONS {\n' + sections +
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'capoeira1_init', '--no-check-sections',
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
    the rest zeros (no BAG2 Capoeira code is left for the global-data relink to analyse)."""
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
    """Prove DEAD and the bss dead in BAG2 Capoeira's overlay body once his entries are replaced: the bytes are
    BAG2 Capoeira's audited ones, every live entry lies in his code (it is replaced), and every j/jal, pointer
    word and lui pair into DEAD or into the bss comes from inside DEAD. Returns the reference counts; raises on
    anything else."""
    side_of(base)
    if len(body) != BODY_SIZE:
        raise ValueError(f'overlay body is {len(body)} bytes, BAG2 Capoeira\'s is {BODY_SIZE}')
    digest = hashlib.sha256(dead_bytes(body, base)).hexdigest()[:16]
    if digest != DEAD_SHA256[base]:
        raise ValueError(f'{dead(base)} is not BAG2 Capoeira\'s audited code ({digest})')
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
    """BAG2 Capoeira's DBI_ (12-byte header + body) of the side at base with BAG1 Capoeira's routines in place."""
    size, bss = struct.unpack_from('<II', dbi, 4)
    if dbi[:4] != b'DBI_' or size != BODY_SIZE or bss != RETAIL_BSS:
        raise ValueError('not BAG2 Capoeira\'s retail DBI_')
    body = bytearray(dbi[12:12 + size])
    if body[:4] != struct.pack('<I', (0x13, 0x26)[side_of(base)]):
        raise ValueError(f'not the DBI_ of the side at {base:08X}')
    audit_dead_range(bytes(body), base)
    for off, code in compile_side(base).items():
        body[off:off + len(code)] = code
    return dbi[:12] + bytes(body) + dbi[12 + size:]


def retail_dbi(row):
    """BAG2 Capoeira's retail DBI_ (12-byte header + body) from archive row 89 / 90 (161 / 162)."""
    import build_frida_model as f
    retail = f.kids(f.BAG2_BIN.read_bytes())
    return next(c for c in f.kids(retail[row]) if c[:4] == b'DBI_')


if __name__ == '__main__':
    for row, base in zip(TEX_ROWS, BASES):
        dbi = retail_dbi(row)
        body = dbi[12:12 + BODY_SIZE]
        print(f'{base:08X} dead sha256', hashlib.sha256(dead_bytes(body, base)).hexdigest()[:16])
        print(f'{base:08X} dead-range audit', audit_dead_range(body, base))
        blocks, names = link_side(base)
        print(f'{base:08X}', {n: f'+{o:#x} {len(c)}/{r}' for n, (o, r, c, t) in blocks.items()})
