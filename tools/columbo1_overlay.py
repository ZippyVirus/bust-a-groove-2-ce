"""Compile BAG1 Columbo's overlay routines into BAG2 Columbo's overlay (Columbo (1G), roster id 40, template 12).

NEW CE port tool (2026-11-25). BAG1 Columbo's overlay (USA PLAYER1E/P_PET_A1.DFS, DBI_ child 3) is BAG1 Shorty's
without her pigtails, her blink A and the Columbo jump, so most of it is already C: decomp/shorty1/overlay/
shorty1_attack.c (the candy attack, the blink, the face frames) is compiled a second time here with -DPORT_COLUMBO1
(one implementation: his actor scale 34, landing sound 0x2E06, sprite size 0xA0, one blink, no second actor, the
columbo1_* entry names), and decomp/columbo1/overlay/columbo1_overlay.c holds his own entries (node map from
columbo_map.h, hand handler, three tail calls). Shorty (1G)'s recipe (tools/shorty1_overlay.py, Strike (BAG1)'s
dead-range placement): his slot's per-[side][id] overlay table rows copy BAG2 Columbo's, so his routines live at
BAG2 Columbo's entry points inside his own archive rows.

BAG2 Columbo's overlay (rows 113 / 114; costume-2 rows 185 / 186 hold byte-identical DBI_ children): 9288-byte body,
bss 173, bases 801CC510 / 801D3B64, the same layout on both sides:
  +0x0000..+0x0004  a word (0x15); kept (outside the code, as Shorty (1G) keeps her leading word)
  +0x0004..+0x1784  code (the last `jr ra` of his Setup is +0x177C); no data of its own
  +0x1784..+0x20D0  his command lists, +0x20D0..+0x2448 their pointer tables (CommandTableShort/Long rows of id 12
                    point at +0x20D0, +0x217C, +0x21F8, +0x22A4, +0x2320, +0x23CC): kept, bag1_commands.repack
                    refills them
Placement (offsets in that body):
  ROUTINES  his five exe-table entries (HandlerA +0x1698 is BAG2 Columbo's `jr ra`, kept);
  EFFECT    +0x4..+0x113C plus every routine block's room after its entry: the effect's functions and constant
            data are packed into them (first fit, largest first: the dead code is split by the entry points,
            which must stay where the tables point);
  STATE     the effect's state (zero-initialised; BAG1 kept it in bss) in the overlay bss from +0x2448: the DBI
            loader 8001F7E0 zeroes header.bss bytes at each load. It outgrows BAG2 Columbo's 173-byte bss, so
            install() raises the header's bss (Strike (BAG1)'s rule); body + bss stay inside the 0x7654 window;
  DEAD      +0x4..+0x1698 and +0x16A0..+0x1784: audit_dead_range() proves nothing outside it reaches it
            (sha256-guarded) and install() clears it before placing the blocks.
The executable makes no direct call into this body (its id-12 calls land at +0x282C / +0x4410, past it) and reads
no byte of it (its only absolute reads into the windows are Capoeira's +0x3EA7/+0x3EA8, id 10 only).

The rows are code rows outside the Studio manifest (native_tables.CODE_ROWS, from the registry's roster); the relink
leaves the ranges compile_side() returns as built (native_tables.linked_ranges), so this code links at the
relinked executable's addresses: relayout.linked() for globals, the native_tables.layout() home for CharTexSlots.
Evidence and the BAG1 analysis: notes/columbo1_port/OVERLAY.md.

    python tools/columbo1_overlay.py      # audit, compile both sides and print the placement
"""
import hashlib
import re
import struct
import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from ce_c_functions import toolchain
import gaso_overlay
import shorty1_overlay as S1

ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIR = ROOT/'decomp/columbo1/overlay'
SHARED_DIR = S1.SOURCE_DIR                # decomp/shorty1/overlay: shorty1_attack.c, columbo_map.h
# object -> (source, extra flags): the shared effect is BAG1 Shorty's C, built for him
SOURCES = {'columbo1_overlay': (SOURCE_DIR/'columbo1_overlay.c', ('-DPORT_COLUMBO1',)),
           'columbo1_attack': (SHARED_DIR/'shorty1_attack.c', ('-DPORT_COLUMBO1',))}
WORK = ROOT/'BAG2_build/generated/columbo1/overlay'
P1, P2 = BASES = (0x801CC510, 0x801D3B64)  # overlay body, P1 / P2
TEX_ROWS = (113, 114)                     # BAG2 Columbo costume 1
ALT_TEX_ROWS = (185, 186)                 # costume 2: byte-identical DBI_
BODY_SIZE = 9288                          # both sides (0x2448)
RETAIL_BSS = 173                          # 0xAD
WINDOW = 0x7654                           # 801CC510..801D3B64..801DB1B8 (stage at 801DB1B8)
# routine -> (offset in BAG2 Columbo's overlay body, room up to the next entry or kept block)
ROUTINES = {
    'columbo1_node_map': (0x113C, 0xB4),
    'columbo1_hand': (0x11F0, 0x35C),
    'columbo1_attack': (0x154C, 0x14C),
    'columbo1_frame': (0x16A0, 0xA8),
    'columbo1_init': (0x1748, 0x3C),
}
EFFECT = (0x4, 0x113C)
CODE = (0x4, 0x1784)                      # BAG2 Columbo's code
DEAD = ((0x4, 0x1698), (0x16A0, 0x1784))
# sha256 of BAG2 Columbo's retail bytes in DEAD (rows 113 / 114): the audited code is the code replaced.
DEAD_SHA256 = {P1: '85a5c04d08372471', P2: '3265d1120f83a81a'}
HANDLER_A = (0x1698, 0x16A0)              # BAG2 Columbo's `jr ra; nop`, kept
COMMANDS = (0x1784, 0x2448)               # lists +0x1784..+0x20D0, pointer tables +0x20D0..+0x2448 (kept)
COMMAND_TABLES = (0x20D0, 0x2448)
STATE_OFFSET = BODY_SIZE                  # bss state from the body end (4-aligned)
# Entry points the exe calls for his slot (template Columbo; tools/test_columbo1_overlay.py reads them from the
# retail tables at id 12).
LIVE_ENTRIES = {'Init': 0x113C, 'Event': 0x11F0, 'HandlerC': 0x154C, 'HandlerA': 0x1698,
                'HandlerB': 0x16A0, 'Setup': 0x1748}
ROLES = {'Init': 'columbo1_node_map', 'Event': 'columbo1_hand', 'HandlerC': 'columbo1_attack',
         'HandlerB': 'columbo1_frame', 'Setup': 'columbo1_init'}
# The executable's direct calls gated on id 12 (test_pinky_overlay.EXE_DIRECT_CALLS) and where they land: past
# BAG2 Columbo's body + retail bss (Shorty's file's companion entries: her id-12 companion, Actor_LoadCompanion
# 80030704 / the side + 2 pose hook). +0x282C falls inside the effect state here; neither call is reachable for
# his slot (ids 25/26, no template_branches, no companion), nor was it for BAG2 Columbo's own overlay.
DIRECT_ID12 = {0x8002C0D4: 0x4410, 0x8002C0E4: 0x4410, 0x800308D8: 0x282C, 0x800308E8: 0x282C}
CAPOEIRA_READS = S1.CAPOEIRA_READS        # the exe's only absolute reads into the windows (id 10 only)

# BAG1 overlay (USA, the source) and its per-id tables (SCUS_942.63, [side * 14 + id], Columbo = id 12)
BAG1_ID = 12
USA_BASES = (0x801DA778, 0x801DDF94)      # P_PET_A1 / P_PET_B1 (B1 voted from its jal targets: 10 of 10, as Shorty's)
BAG1_LAYOUT = (0x1674, 0x41A)             # body, bss
BAG1_TABLES = S1.BAG1_TABLES              # node map, hand, attack, frame, init: the same five tables
BAG1_ROUTINES = {'node_map': 0x801DA77C, 'hand': 0x801DA828, 'attack': 0x801DAA1C, 'blink': 0x801DBB00,
                 'frame': 0x801DBC04, 'init': 0x801DBD64}
# His attack and candy helpers = BAG1 Shorty's 801DB00C..801DC0F0, word for word apart from these (his offset ->
# (his word, hers)): overlay addresses (relocated), the texture record of id 12 (+0x30) vs id 5 (+0x14) and:
BAG1_EFFECT = ((0x801DAA1C, 0x801DBB00), (0x801DB00C, 0x801DC0F0))
BAG1_SPRITE_SIZE = {0x801DB18C: 0xA0, 0x801DB94C: 0xA0, 0x801DBAA8: 0xA0}   # hers 0x100 at the same places
BAG1_MAP = ((0x801DA77C, 0x801DA828), 0x801DA9F0)   # his node map = Shorty's file's Columbo map
# His four static call tables = Shorty's 801DD4E0 / 801DD4EC / 801DD4F4 / 801DD4FC (targets + 0x5F0 = hers); candy
# colours {2, 6, 7} at 801DBDD0 (hers 801DD4E8).
BAG1_STATIC_TABLES = {0x801DBDC8: (0x801DB854, 0x801DB98C), 0x801DBDD4: (0x801DB024, 0x801DB420),
                      0x801DBDDC: (0x801DB854, 0x801DB98C), 0x801DBDE4: (0x801DADF4, 0x801DAB7C)}
BAG1_COLORS = 0x801DBDD0
# Resident executable functions and globals the C uses (a subset of Shorty (1G)'s, same evidence).
_FUNCTIONS = ('CompMatrix', 'SetRotMatrix', 'SetTransMatrix', 'SetPolyFT4', 'SetSemiTrans', 'Rand', 'Sfx_Play',
              'Sfx_PlayOnVoice', 'RotTransPers', 'MoveImage')
FUNCTIONS = {name: S1.FUNCTIONS[name] for name in _FUNCTIONS}
_GLOBALS = ('g_frame_step', 'g_paused', 'g_actor', 'g_screen_mat', 'g_ot', 'g_prim_next', 'g_voices', 'g_sin',
            'g_match_side', 'g_judge_tick')
GLOBALS = {name: S1.GLOBALS[name] for name in _GLOBALS}
TABLES = dict(S1.TABLES)                  # g_tex_slots -> CharTexSlots[2][32]
FLAGS = S1.FLAGS
SFX = {0x1C06: 0x2E06}                    # BAG1 sound id -> his renumbered bank (the candy landing)
HAND_CODES = {0, 101, 102, 103}           # BAG1 801DA828's cases
BAG1_SCALE = 34                           # 800558FC[12]
CANDY_SCALE = 0xA0                        # BAG1 801DB18C (Shorty 0x100)
VICTIM = (202, 1)                         # 80054E78[12]: state 202, effect 1 (chicks)
WINNER_VOICE = 0x1C03                     # 80054E3C[12] (-> 0x2E03, the registry)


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


def _tool(name):
    return str(toolchain()['gcc']).replace('gcc.exe', name + '.exe')


def compile_objects():
    """Compile both objects; {object: path}."""
    gcc = str(toolchain()['gcc'])
    WORK.mkdir(parents=True, exist_ok=True)
    out = {}
    for name, (source, extra) in SOURCES.items():
        obj = WORK/f'{name}.o'
        subprocess.run([gcc, *FLAGS, *extra, '-I', str(SHARED_DIR), '-c', str(source), '-o', str(obj)], check=True)
        out[name] = obj
    return out


_SECTION = re.compile(r'^\s*\d+\s+(\S+)\s+([0-9a-f]{8})\s+[0-9a-f]{8}\s+[0-9a-f]{8}\s+[0-9a-f]{8}\s+2\*\*(\d+)')
_DROP = ('.comment', '.MIPS.', '.reginfo', '.pdr', '.gnu.', '.note', '.mdebug')


def sections(obj):
    """[(name, size, alignment)] of an object's non-empty allocated sections."""
    out = []
    for line in subprocess.run([_tool('objdump'), '-h', str(obj)], check=True, capture_output=True,
                               text=True).stdout.splitlines():
        m = _SECTION.match(line)
        if m and int(m.group(2), 16) and not m.group(1).startswith(_DROP):
            out.append((m.group(1), int(m.group(2), 16), 1 << int(m.group(3))))
    return out


def plan(objects):
    """Pack every code and constant-data section into the dead blocks. Returns
    ({block: (offset, room, [(object, section)...] text first, then data)}, [(object, section)] state).
    Each routine block starts with its entry's .text; the rest is first fit, largest first (ties by name)."""
    entries = {f'.text.{name}': name for name in ROUTINES}
    blocks = {name: [off, room, [], [], 0] for name, (off, room) in ROUTINES.items()}
    lo, hi = EFFECT
    blocks['effect'] = [lo, hi - lo, [], [], 0]
    order = ['effect', *ROUTINES]
    rest, state = [], []
    align = lambda v, a: (v + a - 1) & -a
    for obj, path in objects.items():
        for name, size, a in sections(path):
            if name.startswith(('.data', '.bss', '.sdata', '.sbss')):
                state.append((obj, name, size, a))
            elif name.startswith(('.text', '.rodata')):
                if name in entries and obj == 'columbo1_overlay':
                    b = blocks[entries[name]]
                    b[2].append((obj, name))
                    b[4] = size
                else:
                    rest.append((obj, name, size, a))
            else:
                raise ValueError(f'{obj}: unexpected section {name}')
    for b in blocks.values():
        if not b[4] and b is not blocks['effect']:
            raise ValueError('an entry routine was not compiled')
    # text first in every block: pack text, then data, each largest first
    for kind in ('.text', '.rodata'):
        for obj, name, size, a in sorted((s for s in rest if s[1].startswith(kind)), key=lambda s: (-s[2], s[1])):
            for key in order:
                b = blocks[key]
                at = align(b[4], a)
                if at + size <= b[1]:
                    b[2 if kind == '.text' else 3].append((obj, name))
                    b[4] = at + size
                    break
            else:
                free = {k: blocks[k][1] - blocks[k][4] for k in order}
                raise ValueError(f'{obj}({name}): {size} bytes do not fit the dead range (free {free})')
    return {k: (b[0], b[1], b[2], b[3]) for k, b in blocks.items()}, [(o, n) for o, n, _, _ in state]


def link_side(base):
    """Compile and link for the overlay loaded at base.

    Returns (blocks, symbols): blocks {name: (offset, room, bytes, text bytes)}, symbols {name: address};
    symbols['__state_start'] / ['__state_end'] bound the bss state. Raises on any block that does not fit, overlaps
    another, lies outside DEAD, or has an R3000 load-delay / HI-LO hazard in its code."""
    side_of(base)
    objects = compile_objects()
    placed, state = plan(objects)
    for obj, name in state:
        blob = WORK/f'{obj}_state.bin'
        subprocess.run([_tool('objcopy'), '-O', 'binary', '-j', name, str(objects[obj]), str(blob)], check=True)
        if any(blob.read_bytes()):
            raise ValueError(f'{obj}({name}): initialised state cannot live in the zeroed bss')
    elf = WORK/f'columbo1_overlay_{base:08X}.elf'
    symbols = ''.join(f'{name} = 0x{address:08X};\n' for name, (address, _) in resident().items())
    put = lambda items: ''.join(f'*{obj}.o({name}) ' for obj, name in items)
    script = ''.join(f' .{name} 0x{base + off:08X} : {{ {put(text)}__{name}_text_end = .; {put(data)}}}\n'
                     for name, (off, room, text, data) in placed.items())
    script += (f' .state 0x{base + STATE_OFFSET:08X} (NOLOAD) : {{ __state_start = .; {put(state)}'
               '__state_end = .; }\n')
    ld = WORK/'columbo1_overlay.ld'
    ld.write_text(symbols + 'SECTIONS {\n' + script +
                  ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([_tool('ld'), '-T', str(ld), '-e', 'columbo1_init', '--no-check-sections',
                    *map(str, objects.values()), '-o', str(elf)], check=True)
    leftover = subprocess.run([_tool('objdump'), '-h', str(elf)], check=True, capture_output=True, text=True).stdout
    for kind in ('.text', '.data', '.bss', '.sbss', '.rodata', '.scommon', '.sdata'):
        if f' {kind} ' in leftover or f' {kind}.' in leftover:
            raise ValueError(f'unplaced section {kind} in {elf.name}')
    names = {}
    for line in subprocess.run([_tool('nm'), str(elf)], check=True, capture_output=True,
                               text=True).stdout.splitlines():
        parts = line.split()
        if len(parts) == 3:
            names[parts[2]] = int(parts[0], 16) & 0xFFFFFFFF
    blocks = {}
    for name, (off, room, text_items, data_items) in placed.items():
        blob = WORK/f'{name}_{base:08X}.bin'
        subprocess.run([_tool('objcopy'), '-O', 'binary', '-j', '.' + name, str(elf), str(blob)], check=True)
        code = blob.read_bytes()
        if not code or len(code) > room:
            raise ValueError(f'{name}: {len(code)} bytes for {room} bytes of room')
        if name in ROUTINES and names.get(name) != base + off:
            raise ValueError(f'{name}: entry not at the block start')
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
    if start != base + STATE_OFFSET or end <= start or STATE_OFFSET < BODY_SIZE:
        raise ValueError('state section misplaced')
    if any(start <= base + r < end for r in CAPOEIRA_READS):
        raise ValueError('state overlaps the executable\'s Capoeira reads')
    if end - base > WINDOW:
        raise ValueError(f'state ends at +{end - base:#x}, beyond the overlay window')
    return blocks, names


def compile_side(base):
    """{offset in the overlay body: bytes} for the overlay loaded at base: every DEAD range, the blocks placed and
    the rest zeros (no BAG2 Columbo code is left for the global-data relink to analyse; Kelly (1G)'s lesson).
    HandlerA (+0x1698) is outside every range and stays."""
    out = {}
    for a, b in DEAD:
        out[a] = bytearray(b - a)
    for off, room, code, text in link_side(base)[0].values():
        a = next(a for a, b in DEAD if a <= off < b)
        out[a][off - a:off - a + len(code)] = code
    return {a: bytes(b) for a, b in sorted(out.items())}


def bss_size(base, names=None):
    """The DBI_ header bss size that covers BAG2 Columbo's own bss and the effect state."""
    names = names or link_side(base)[1]
    return max(RETAIL_BSS, names['__state_end'] - base - BODY_SIZE)


def references(body, base, end=None):
    """[(referrer offset, target offset)]: every j/jal target, pointer word and lui-pair address in the body that
    lands in [base, end) (default: the whole window). As gaso_overlay.references."""
    return gaso_overlay.references(body, base, end if end is not None else base + WINDOW)


def dead_bytes(body):
    return b''.join(body[a:b] for a, b in DEAD)


def audit_dead_range(body, base):
    """Prove DEAD and the bss dead in BAG2 Columbo's overlay body once his entries are replaced: the bytes are BAG2
    Columbo's audited ones, every live entry lies in his code (it is replaced, or is the kept HandlerA), and every
    j/jal, pointer word and lui pair into DEAD or into the bss comes from inside DEAD. Returns the reference counts;
    raises on anything else."""
    side_of(base)
    if len(body) != BODY_SIZE:
        raise ValueError(f'overlay body is {len(body)} bytes, BAG2 Columbo\'s is {BODY_SIZE}')
    digest = hashlib.sha256(dead_bytes(body)).hexdigest()[:16]
    if digest != DEAD_SHA256[base]:
        raise ValueError(f'{DEAD} is not BAG2 Columbo\'s audited code ({digest})')
    inside = lambda off, r: r[0] <= off < r[1]
    for name, off in LIVE_ENTRIES.items():
        if not inside(off, CODE):
            raise ValueError(f'entry {name} +{off:#x} is not in the code being replaced')
    if body[HANDLER_A[0]:HANDLER_A[1]] != struct.pack('<II', 0x03E00008, 0):
        raise ValueError('HandlerA is not BAG2 Columbo\'s `jr ra`')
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
    """BAG2 Columbo's DBI_ (12-byte header + body) with BAG1 Columbo's routines in place and the header bss raised
    to cover the effect state."""
    size, bss = struct.unpack_from('<II', dbi, 4)
    if dbi[:4] != b'DBI_' or size != BODY_SIZE or bss != RETAIL_BSS:
        raise ValueError('not BAG2 Columbo\'s retail DBI_')
    body = bytearray(dbi[12:12 + size])
    audit_dead_range(bytes(body), base)
    for off, code in compile_side(base).items():
        body[off:off + len(code)] = code
    new_bss = bss_size(base)
    if size + new_bss > WINDOW:
        raise ValueError('body + bss outgrow the overlay window')
    return dbi[:4] + struct.pack('<II', size, new_bss) + bytes(body) + dbi[12 + size:]


def retail_dbi(row):
    """BAG2 Columbo's retail DBI_ (12-byte header + body) from archive row 113 / 114 (185 / 186)."""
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
