"""Compile BAG1 Strike's overlay routines (decomp/strike1/overlay/*.c) into BAG2 Strike's overlay.

The C is the source; this only compiles it with the PSn00bSDK MIPS GCC used by
tools/ce_c_functions.py, links each routine at BAG2 Strike's routine address for one side, checks
it fits the room BAG2 Strike's routine had, and returns the bytes.

    python tools/strike1_overlay.py      # audit, compile both sides and print the sizes

BAG1 Strike (Japanese disc, SLPS_012.32) is native id 24 with template BAG2 Strike (id 1): the
executable's per-[side][id] overlay tables copy Strike's rows, so his routines live at BAG2
Strike's entry points inside his own archive rows. BAG2 Strike's two sides (rows 107 / 108;
costume-2 rows 179 / 180 hold byte-identical DBI_ children) are builds of one layout: 15894-byte
body, bss 3157, every routine at the same offset.

Placement (offsets in BAG2 Strike's DBI_ body; bases 801CC510 / 801D3B64):
  ROUTINES  six routines at BAG2 Strike's entry points (the exe calls them per [side][id]);
  EFFECT    all of strike1_attack.c (code and constant data) and the overlay tables over BAG2
            Strike's effect code +0x10..+0x1A78;
  DEAD      everything BAG2 Strike's code was, +0x10..+0x30CC, plus the data only it reads
            (+0x30CC..+0x30F8, incl. the function-pointer table +0x30DC its effect frame calls
            through, and +0x3E10..+0x3E16, his palette rows): nothing reaches it once the six
            entries are replaced. audit_dead_range() re-proves that on the overlay being patched
            (sha256-guarded), and install() refuses otherwise, then clears DEAD before placing
            the blocks;
  STATE     the effect's state (BAG1 kept it in bss too) in the overlay bss from +0x3EB0, past the
            two bytes +0x3EA7/+0x3EA8 the executable reads for Capoeira (80028E68.., id 10 only),
            so no executable access lands in it; it ends inside BAG2 Strike's own bss (3157
            bytes), so the DBI_ header is unchanged unless the state grows past it. Body + bss
            stay inside the 30292-byte window every character overlay has.
  Strike's command lists and their pointer tables (+0x30F8..+0x3E10; CommandTableShort/Long rows
  for id 1 point at +0x3A98..+0x3D94) and the four bytes +0x0..+0x10 are left as they are.
Evidence: notes/strike1_port/OVERLAY.md.

Resident addresses: as tools/heat1_overlay.py / tools/gaso_overlay.py. The rows are appended code
rows outside the Studio manifest (native_tables.CODE_ROWS); the relink leaves the ranges
compile_side() returns as built (native_tables.linked_ranges), so this code links at the relinked
executable's addresses: relayout.linked() for globals, the native_tables.layout() home for
CharTexSlots.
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
import pinky_overlay

ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIR = ROOT/'decomp/strike1/overlay'
SOURCES = ('strike1_overlay', 'strike1_attack')
WORK = ROOT/'BAG2_build/generated/strike1/overlay'
P1, P2 = BASES = (0x801CC510, 0x801D3B64)  # overlay body, P1 / P2
TEX_ROWS = (107, 108)                     # BAG2 Strike costume 1 (179/180 identical DBI_)
ALT_TEX_ROWS = (179, 180)
BODY_SIZE = 15894                         # both sides
RETAIL_BSS = 3157
WINDOW = 0x7654                           # 801CC510..801D3B64..801DB1B8 (stage at 801DB1B8)
# routine -> (offset in BAG2 Strike's overlay body, room up to the next routine, data sections)
ROUTINES = {
    'strike1_node_map': (0x1A78, 0x428, ()),
    'strike1_hand': (0x1EA0, 0x9A0, ()),
    'strike1_attack': (0x2840, 0x28, ()),
    'strike1_handler_a': (0x2868, 0x8, ()),
    'strike1_frame': (0x2870, 0xE8, ()),
    'strike1_init': (0x2958, 0x774, ('init',)),
}
# BAG1 Strike's effect (every section of strike1_attack.c) over BAG2 Strike's effect code.
EFFECT = (0x10, 0x1A78)
EFFECT_ROOM = EFFECT[1] - EFFECT[0]
# BAG2 Strike's code (+0x10..+0x30CC, the last `jr ra` of his Setup at +0x30C4) and the data only
# that code reads: +0x30CC..+0x30F8 (lui pairs at +0xC4/+0x1A0/+0x1D0, +0x440.., +0x88C, +0x7A0..,
# +0x234; the function pointers +0x30DC..+0x30F4, called through by +0x268) and +0x3E10..+0x3E16
# (his palette rows, lui pairs at +0x1DA0 / +0x1E50).
CODE = (0x10, 0x30CC)
DEAD = ((0x10, 0x30F8), (0x3E10, BODY_SIZE))
# sha256 of BAG2 Strike's retail bytes in DEAD (rows 107 / 108): the audited code is the code replaced.
DEAD_SHA256 = {P1: '88c0e05516c80e09', P2: 'b46afa43bf20dc85'}
STATE_OFFSET = 0x3EB0                     # past the exe's Capoeira reads at +0x3EA7 / +0x3EA8
CAPOEIRA_READS = (0x3EA7, 0x3EA8)
# BAG2 Strike's routines whose entry points are now BAG1 Strike's: full original extents (in DEAD).
REPLACED = {
    'node map (Init)': (0x1A78, 0x1C78), 'hand handler (Event)': (0x1EA0, 0x2840),
    'attack wrapper (HandlerC)': (0x2840, 0x2868), 'HandlerA (jr ra)': (0x2868, 0x2870),
    'per-frame hook (HandlerB)': (0x2870, 0x2958), 'Setup': (0x2958, 0x30CC),
}
# Entry points the exe calls for id 24 (template Strike; tools/test_strike1_overlay.py reads them
# from the retail tables at id 1).
LIVE_ENTRIES = {'Init': 0x1A78, 'Event': 0x1EA0, 'HandlerC': 0x2840, 'HandlerA': 0x2868,
                'HandlerB': 0x2870, 'Setup': 0x2958}
ROLES = {'Init': 'strike1_node_map', 'Event': 'strike1_hand', 'HandlerC': 'strike1_attack',
         'HandlerA': 'strike1_handler_a', 'HandlerB': 'strike1_frame', 'Setup': 'strike1_init'}

# BAG1 JP overlay (the source) and the USA one (another compile of the same source).
JP_BASES = (0x801D5888, 0x801D9340)       # SLPS 80010D28 / 80010D2C (overlay base table)
USA_BASES = (0x801DA778, 0x801DDF94)      # SCUS 8001209C / 800120A0
JP_BODY, JP_BSS = 0x1532, 0x752
# BAG1 per-id overlay tables (14 ids per side; Strike = id 1): role -> (JP table, USA table)
BAG1_TABLES = {'node_map': (0x80053BDC, 0x80057EC4), 'hand': (0x8005509C, 0x800593B4),
               'init': (0x80053C4C, 0x80057F34), 'attack': (0x8005510C, 0x80059424),
               'frame': (0x80051700, 0x80055924)}
# BAG1 JP routine -> its USA twin (same source, another compile; tools/test_strike1_overlay.py)
BAG1_ROUTINES = {
    'spark_spawn': (0x801D588C, 0x801DA77C), 'shot_spawn': (0x801D5930, 0x801DA81C),
    'shot_reset': (0x801D5B3C, 0x801DAA18), 'shots_both': (0x801D5B8C, 0x801DAA70),
    'shot_one': (0x801D5C10, 0x801DAAF0), 'effect_frame': (0x801D5C48, 0x801DAB28),
    'rnd': (0x801D637C, 0x801DB26C), 'rnd_mod': (0x801D63C8, 0x801DB2B4),
    'node_map': (0x801D6414, 0x801DB2FC), 'spin_left': (0x801D64F8, 0x801DB3F8),
    'spin_right': (0x801D6540, 0x801DB43C), 'palette_8': (0x801D6588, 0x801DB480),
    'palette_9': (0x801D662C, 0x801DB528), 'hand': (0x801D66D0, 0x801DB5D0),
    'attack': (0x801D6A2C, 0x801DB920), 'frame': (0x801D6A4C, 0x801DB940),
    'init': (0x801D6B20, 0x801DBA04), 'data': (0x801D6DA0, 0x801DBC80),
}

# Resident executable functions: name -> (BAG2 address, BAG1 USA twin, evidence).
_PINKY = ('CompMatrix', 'SetRotMatrix', 'SetTransMatrix', 'Rand', 'Sfx_Play')
FUNCTIONS = {
    **{name: pinky_overlay.FUNCTIONS[name] for name in _PINKY},
    **{name: heat1_overlay.FUNCTIONS[name] for name in ('RotTransPers', 'MoveImage')},
    'Sprite_Billboard': gaso_overlay.FUNCTIONS['Sprite_Billboard'],
    'ApplyMatrixSV': (0x80045D7C, 0x8004AE2C, 'byte-identical (checked; JP 80046E8C too)'),
    'VectorNormal': (0x8004540C, 0x8004A5BC, 'same routine, its internal call and scheduling differ '
                     '(checked)'),
    'NodeRotMatrix': (0x8001EEF8, 0x8001DED8, 'BAG2 Strike\'s own gun spin (+0x1C80) calls it with '
                      '(node, node+0x28) as BAG1 does; callgraph twin (funcmap)'),
    'RotMatrixX': (0x80046AEC, 0x8004BF7C, '99 of 102 words identical (checked); BAG2 Strike\'s own '
                   'gun spin calls it'),
}
# BAG1 JP twins of the functions the JP overlay calls (instruction similarity over whole functions;
# notes/strike1_port/research/fingerprint.py; tools/test_strike1_overlay.py checks the exact ones).
JP_FUNCTIONS = {
    'NodeRotMatrix': 0x8001B84C, 'Sfx_Play': 0x8003224C, 'Sprite_Billboard': 0x80032BDC,
    'VectorNormal': 0x8004662C, 'ApplyMatrixSV': 0x80046E8C, 'SetRotMatrix': 0x8004704C,
    'SetTransMatrix': 0x800470DC, 'RotTransPers': 0x800474CC, 'RotMatrixX': 0x80047FDC,
    'MoveImage': 0x80049ADC, 'Rand': 0x8004C758,
}
# Resident globals at their Studio (pre-relink) address: name -> (address, bytes, BAG1 USA twin).
GLOBALS = {**{name: pinky_overlay.GLOBALS[name] for name in
             ('g_frame_step', 'g_paused', 'g_actor', 'g_screen_mat', 'g_ot', 'g_prim_next')},
           **pinky_overlay.REFLECT_GLOBALS}
# BAG1 JP addresses of the same globals (read by the JP overlay; the test checks both overlays)
JP_GLOBALS = {'g_frame_step': 0x80075F00, 'g_paused': 0x80086121, 'g_actor': 0x8006F6C8,
              'g_screen_mat': 0x8006F650, 'g_ot': 0x80075EFC, 'g_prim_next': 0x80052A74,
              'g_tex_slots': 0x80053B6C}
TABLES = dict(pinky_overlay.TABLES)                # g_tex_slots -> CharTexSlots[2][32]
FLAGS = pinky_overlay.FLAGS
SFX = {0x1208: 0x2608}                             # BAG1 id -> his renumbered bank (played by the C)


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


def state_offset(base):
    return STATE_OFFSET


def hazards(code, address):
    """MIPS-I load-delay and HI/LO hazards in code (tools/test_pinky_overlay.py checks)."""
    import test_pinky_overlay as tp
    return tp.load_delay_hazards(code, address) + tp.hilo_hazards(code, address)


def in_dead(off):
    return any(a <= off < b for a, b in DEAD)


def link_side(base):
    """Compile and link for the overlay loaded at base.

    Returns (blocks, symbols): blocks {name: (offset, room, bytes, text bytes)}, symbols {name: address}.
    symbols['__state_start'] / ['__state_end'] bound the bss state. Raises on any block that does not
    fit, overlaps another, lies outside DEAD, or has an R3000 load-delay / HI-LO hazard in its code."""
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
    elf = WORK/f'strike1_overlay_{base:08X}.elf'
    symbols = ''.join(f'{name} = 0x{address:08X};\n' for name, (address, _) in resident().items())
    sections = ''.join(
        f' .{name} 0x{base + off:08X} : {{ *(.text.{name}) __{name}_text_end = .; '
        f'*(.rodata.{name}) ' + ''.join(f'*(.rodata.{d}) ' for d in data) + '}\n'
        for name, (off, room, data) in ROUTINES.items())
    lo, hi = EFFECT
    sections += (f' .effect 0x{base + lo:08X} : {{ *strike1_attack.o(.text*) __effect_text_end = .; '
                 '*strike1_attack.o(.rodata*) *strike1_attack.o(.data*) *strike1_overlay.o(.rodata*) }\n')
    sections += (f' .state 0x{base + state_offset(base):08X} (NOLOAD) : {{ __state_start = .; '
                 '*strike1_attack.o(.bss*) __state_end = .; }\n')
    script = WORK/'strike1_overlay.ld'
    script.write_text(symbols + 'SECTIONS {\n' + sections +
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'strike1_init', '--no-check-sections',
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
    start, end = names['__state_start'], names['__state_end']
    if start != base + state_offset(base) or end <= start or state_offset(base) < BODY_SIZE:
        raise ValueError('state section misplaced')
    if any(start <= base + r < end for r in CAPOEIRA_READS):
        raise ValueError('state overlaps the executable\'s Capoeira reads')
    if end - base > WINDOW:
        raise ValueError(f'state ends at +{end - base:#x}, beyond the overlay window')
    return blocks, names


def compile_side(base):
    """{offset in the overlay body: bytes} for the overlay loaded at base."""
    return {off: code for off, room, code, text in link_side(base)[0].values()}


def bss_size(base, names=None):
    """The DBI_ header bss size that covers BAG2 Strike's own bss and the effect state."""
    names = names or link_side(base)[1]
    return max(RETAIL_BSS, names['__state_end'] - base - BODY_SIZE)


def references(body, base, end=None):
    """[(referrer offset, target offset)]: every j/jal target, pointer word and lui-pair address in
    the body that lands in [base, end) (default: the whole window). As gaso_overlay.references."""
    return gaso_overlay.references(body, base, end if end is not None else base + WINDOW)


def dead_bytes(body):
    return b''.join(body[a:b] for a, b in DEAD)


def audit_dead_range(body, base):
    """Prove DEAD and the bss dead in BAG2 Strike's overlay body once the six entries are replaced:
    the bytes are BAG2 Strike's audited ones, every live entry lies in his code (it is replaced),
    and every j/jal, pointer word and lui pair into DEAD or into the bss comes from inside DEAD (the
    only data words pointing into his code are the function-pointer table +0x30DC..+0x30F8, itself
    in DEAD and read only by his code; his code has no `jr` through a register other than ra).
    Returns the reference counts; raises on anything else."""
    side_of(base)
    if len(body) != BODY_SIZE:
        raise ValueError(f'overlay body is {len(body)} bytes, BAG2 Strike\'s is {BODY_SIZE}')
    digest = hashlib.sha256(dead_bytes(body)).hexdigest()[:16]
    if digest != DEAD_SHA256[base]:
        raise ValueError(f'{DEAD} is not BAG2 Strike\'s audited code ({digest})')
    inside = lambda off, r: r[0] <= off < r[1]
    for name, off in LIVE_ENTRIES.items():
        if not inside(off, CODE):
            raise ValueError(f'live entry {name} +{off:#x} is not in the code being replaced')
    bss = (len(body), WINDOW)
    counts = {'inside': 0, 'bss': 0}
    for at, target in references(body, base):
        if not (in_dead(target) or inside(target, bss)):
            continue
        if not in_dead(at):
            raise ValueError(f'+{at:#x} references +{target:#x} (dead code or bss) from live bytes')
        counts['bss' if inside(target, bss) else 'inside'] += 1
    return counts


def dead_ranges(body, base):
    """[(start, end)] cleared by install()."""
    return list(DEAD)


def install(dbi, base):
    """BAG2 Strike's DBI_ (12-byte header + body) with BAG1 Strike's routines in place (and the bss
    grown if the effect state ever outgrows BAG2 Strike's)."""
    size, bss = struct.unpack_from('<II', dbi, 4)
    if dbi[:4] != b'DBI_' or size != BODY_SIZE or bss != RETAIL_BSS:
        raise ValueError('not BAG2 Strike\'s retail DBI_')
    body = bytearray(dbi[12:12 + size])
    audit_dead_range(bytes(body), base)
    blocks, names = link_side(base)
    # No BAG2 Strike remnants: the audited dead code and data are cleared (nothing reads them), so
    # neither the game nor the relink's analysis can follow them into the code placed there.
    for a, b in dead_ranges(bytes(body), base):
        body[a:b] = bytes(b - a)
    for off, room, code, text in blocks.values():
        body[off:off + len(code)] = code
    new_bss = bss_size(base, names)
    if size + new_bss > WINDOW:
        raise ValueError('overlay larger than its window')
    return dbi[:4] + struct.pack('<II', size, new_bss) + bytes(body) + dbi[12 + size:]


def retail_dbi(row):
    import build_frida_model as f
    retail = f.kids(f.BAG2_BIN.read_bytes())
    return next(c for c in f.kids(retail[row]) if c[:4] == b'DBI_')


if __name__ == '__main__':
    for row, base in zip(TEX_ROWS, BASES):
        dbi = retail_dbi(row)
        print(f'{base:08X} dead-range audit', audit_dead_range(dbi[12:12 + BODY_SIZE], base))
        blocks, names = link_side(base)
        print(f'{base:08X}', {n: f'+{o:#x} {len(c)}/{r}' for n, (o, r, c, t) in blocks.items()},
              f'state +{names["__state_start"] - base:#x}..+{names["__state_end"] - base:#x}',
              f'bss {bss_size(base, names)}')
