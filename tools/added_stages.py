"""Added BAG1 stages on host stage 0 (Hamm, Pinky): compile and install the C loader.

decomp/pinky/stage/added_stages.c is the source of AddedStage_Load, which replaces the
hand-assembled Hamm_Stage_Load (Main 800403E0, still in Studio, no longer called). Like the
controller-remapping resident code, it is installed by the final link (tools/relayout.py
apply -> install), compiled against the relinked addresses:

  8004F18C  AddedStage_Load (vacated CommandTableLong slot after NameLabelRecords, to 8004F24C)
  800296E0  Pinky's 14 host-table values (dead padding skipped by `b 80029740`)
  8004F460  the added-stage list (ADDED_STAGES entries of 12 bytes, a count since 2026-11-02:
            Hamm, Pinky, Gas-O, Heat (BAG1), Strike (BAG1)) in the vacated CharDanceBytes slot after
            the campaign route backup 8004F41C..8004F460, to 8004F4C8 (8 entries; 2026-10-29: the old
            list room 8002971C..80029740 held only two stages)
  data area Gas-O's 14 values (native_tables.reserved('GasoValues'); at 8004F490 until 2026-11-02,
            when the list needed their room)
  80052684  g_AddedStageTrack = 0 (vacated BaseCharacter slot; native_tables.STRINGS)
  80038EE4  the Dance View wrapper's `jal 800403E0` becomes `jal 8004F18C`

The song route stays the hand-written hook at 80038E80 with four guarded Studio instruction
edits (ROUTE_EDITS): it keeps the callback in t5 so t6 still holds 0x80050000 and loads
g_AddedStageTrack instead of Hamm's constant track 27.

    python tools/added_stages.py      # compile and print sizes
"""
import importlib
import struct
import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from ce_c_functions import toolchain
import port_registry

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT/'decomp/pinky/stage'
WORK = ROOT/'BAG2_build/generated/pinky/added_stages'
LOAD, LOAD_END = 0x8004F18C, 0x8004F24C
VALUES, VALUES_END = 0x800296E0, 0x8002971C
FINISH, FINISH_END = 0x8002971C, 0x80029740     # AddedStage_Finish (the rest of the dead padding)
LIST, LIST_END = 0x8004F460, 0x8004F4C8
GASO_VALUES_SIZE = 56
VACATED = ('CharDanceBytes', 0x8004F41C, 0x8004F53C)   # old slot of a moved table (native_tables)
TRACK = 0x80052684
WRAPPER_CALL = 0x80038EE4
OLD_LOADER = 0x800403E0
# NEW CE 2026-11-19 (user report, relayed: STAGE SKIP from Robo-Z (1G)'s stage into the final Pander match: the song
# plays, the screen stays black, no pause menu). Scene_LoadStep (Main 80033324) state 4, decompiled from the listing:
#     if (g_SceneStage == 6)                                     // 8003413C..80034148: Pander's stage
#         Archive_StartRead(PanderRows[rand() % 3], g_SceneBuffer); // 80034150..80034198: rows 238/239/240 (80056974)
#     else
#         Archive_StartRead(StageRows[g_SceneStage], g_SceneBuffer); // 800341A8..800341C4 (80056958)
#     state = 5;
# CE routes only the second read through the Dance View wrapper (800341C0 jal 80038EBC -> AddedStage_Load ->
# Roster_StageLoad -> Frida_StageLoad 80018818), which zeroes g_AddedStageTrack and restores the 13 host words of
# native stage 0, among them the per-frame call at 80013E18 (jal Camera_BuildView). Pander's read skipped all that:
# after any added or roster stage (Robo-Z (1G) at campaign node 15 is the only one that can precede Pander's node 16;
# in VS / Debug Stage Select any of them), stage 6 kept the previous stage's per-frame jal into the stage window and
# its track, and the frame jumped into Pander's overlay. PANDER_READ takes the same wrapper (a0 = row, a1 = buffer
# are set the same way; no added stage or roster record matches Pander's identity or marker, so the native path
# reads the same row).
PANDER_READ = 0x80034198
WRAPPER = 0x80038EBC
ARCHIVE_START_READ = 0x8001F5E8
def gaso_values_address():
    """Gas-O's values: a block of the new data area (tools/native_tables.py RESERVED)."""
    import native_tables
    return native_tables.reserved('GasoValues')


GASO_VALUES = gaso_values_address()
GASO_VALUES_END = GASO_VALUES + GASO_VALUES_SIZE
STUDIO = dict(g_DebugActive=0x8008A308, g_PackedP2=0x8008A319, g_StageMarker=0x8002ED49,
              g_FridaHookPtr=0x80055F64, g_AddedStageTrack=TRACK, HammSlots=0x800396DC,
              PinkyValues=VALUES, GasoValues=GASO_VALUES, Archive_StartRead=0x8001F5E8,
              Roster_StageLoad=0)   # resolved in compile_loader: it follows the freed RAM's layout
FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0',
         '-Os', '-std=c11', '-ffreestanding', '-fno-builtin', '-fno-common', '-fno-stack-protector',
         '-fno-unwind-tables', '-fno-asynchronous-unwind-tables', '-ffunction-sections',
         '-fdata-sections', '-Wall', '-Werror', '-I', str(SRC)]
# Studio (pre-relink) instruction edits of the song route Hamm_XA_Route (80038E80).
ROUTE_EDITS = {
    0x80038E8C: (0x8DCE2F44, 0x8DCD2F44),   # lw t6,0x2f44(t6)  -> lw t5,0x2f44(t6): t6 keeps 0x80050000
    0x80038E98: (0x11CF0005, 0x11AF0005),   # beq t6,t7,hamm     -> beq t5,t7,added
    0x80038EA0: (0x15CF0004, 0x15AF0004),   # bne t6,t7,native   -> bne t5,t7,native
    0x80038EB0: (0x2404001B, 0x91C42684),   # addiu a0,zero,27   -> lbu a0,0x2684(t6) = g_AddedStageTrack
}


# The list itself is data: tools/bag1_ports.json `added_stages`, in order. A stage that reuses another
# stage's 14 host values carries only its own per-frame call (slot 12, Main 80013E18).
CALL_SLOT, STAGE_BASE = 12, 0x801DB1B8
_entry = {e['port']: e for e in port_registry.ADDED_STAGES}
HEAT1_ROW, HEAT1_TRACK = port_registry.stage_row(_entry['Heat (BAG1)']), _entry['Heat (BAG1)']['track']
STRIKE1_TRACK = _entry['Strike (BAG1)']['track']


def shared_call(stage, who):
    """AddedStage.call for a stage that reuses Gas-O's values: its per-frame jal's low half, after
    checking every other host value equals Gas-O's."""
    import gaso_stage
    mine, gaso = list(stage.build()[1].values()), list(gaso_stage.build()[1].values())
    other = [i for i in range(len(mine)) if i != CALL_SLOT and mine[i] != gaso[i]]
    if other:
        raise ValueError(f'{who} host values differ from those of Gas-O outside the call slot: {other}')
    return low_call(mine[CALL_SLOT], who)


def stage_row_byte(entry):
    row = port_registry.stage_row(entry)
    if not 0 < row < 256:
        raise ValueError('the added-stage list stores the stage row in a byte')
    return row


def strike1_row():
    return stage_row_byte(_entry['Strike (BAG1)'])


def heat1_call():
    return entry_call(_entry['Heat (BAG1)'])


def strike1_call():
    return entry_call(_entry['Strike (BAG1)'])


def low_call(jal, who):
    """AddedStage.call: the low half of a stage's per-frame jal (high half CALL_HIGH)."""
    if jal >> 16 != 0x0C07:
        raise ValueError(f'{who}: call slot {jal:08X} is not a jal into 801C0000..801FFFFF')
    return jal & 0xFFFF


def hamm_call():
    """Hamm's per-frame call is the installed slot table's (Studio, Hamm_Stage_Slots at HammSlots: the
    wrapper 801DB7B8 into the shared camera C). hamm_stage.build() describes its frozen baseline, whose
    camera copy at the end of the package is dead: calling that one skipped the shared camera."""
    from hamm_studio import Plan
    slot = STUDIO['HammSlots'] + CALL_SLOT*8
    address, value = struct.unpack('<II', Plan().get('Main Executable', slot, 8))
    if address != 0x80013E18:
        raise ValueError(f'Hamm slot {CALL_SLOT} is for {address:08X}, not the per-frame call')
    return low_call(value, 'Hamm')


def entry_call(e):
    """An entry's per-frame call, from its own host values (the loader stores it after them)."""
    if e['call'] == 'hamm':
        return hamm_call()
    module = importlib.import_module(e['module'])
    if e['call'] == 'shared':
        return shared_call(module, e['port'])
    return low_call(list(module.build()[1].values())[CALL_SLOT], e['port'])


def list_source():
    """The C initialisers of the stage list, in registry order, for added_stages.c to include."""
    lines = []
    for e in port_registry.ADDED_STAGES:
        values = '&HammSlots[0].value' if e['values'] == 'HammSlots' else e['values']
        lines.append(f"    {{{0x80 + e['stage']:#x}, {e['identity']:#x}, {stage_row_byte(e)}, {e['track']}, "
                     f"{values}, {e['stride']}, 0, {entry_call(e):#x}}},   /* {e['port']} */\n")
    return ''.join(lines)


def linked_symbols(exe):
    import relayout as R
    fixed = {'GasoValues'}                  # in the new data area (a final address): not a relinked global
    return {k: v if k in fixed else R.linked(v, exe) for k, v in STUDIO.items()}


def compile_loader(symbols):
    import roster
    symbols = dict(symbols, Roster_StageLoad=roster.compile_code()[1]['Roster_StageLoad'])
    tools = toolchain()
    tool = lambda name: str(tools['gcc']).replace('gcc.exe', name + '.exe')
    WORK.mkdir(parents=True, exist_ok=True)
    obj, elf = WORK/'added_stages.o', WORK/'added_stages.elf'
    (WORK/'added_stage_list.inc').write_text(list_source())
    defines = [f'-DADDED_STAGES={len(port_registry.ADDED_STAGES)}', '-I', str(WORK)]
    subprocess.run([str(tools['gcc']), *FLAGS, *defines, '-c', str(SRC/'added_stages.c'), '-o', str(obj)], check=True)
    script = WORK/'added_stages.ld'
    script.write_text(''.join(f'{k} = 0x{v:08X};\n' for k, v in symbols.items()) + 'SECTIONS {\n'
                      f' .load 0x{LOAD:08X} : {{ *(.text.AddedStage_Load) }}\n'
                      f' .finish 0x{FINISH:08X} : {{ *(.text.AddedStage_Finish) }}\n'
                      f' .list 0x{LIST:08X} : {{ *(.rodata.added) }}\n'
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'AddedStage_Load', str(obj), '-o', str(elf)], check=True)
    out = {}
    for sect in ('.load', '.finish', '.list'):
        blob = WORK/f'{sect[1:]}.bin'
        subprocess.run([tool('objcopy'), '-O', 'binary', '-j', sect, str(elf), str(blob)], check=True)
        out[sect] = blob.read_bytes()
    sections = subprocess.run([tool('objdump'), '-h', str(elf)], check=True, capture_output=True, text=True).stdout
    for kind in ('.text', '.data', '.bss', '.rodata'):
        if any(line.split()[1].startswith(kind) and line.split()[1] not in ('.load', '.finish', '.list')
               for line in sections.splitlines() if len(line.split()) > 1 and line.split()[0].isdigit()):
            raise ValueError(f'unplaced section {kind} in added_stages.c')
    if len(out['.load']) > LOAD_END - LOAD or len(out['.list']) > LIST_END - LIST \
            or len(out['.finish']) > FINISH_END - FINISH:
        raise ValueError(f"loader {len(out['.load'])} B, finish {len(out['.finish'])} B, "
                         f"list {len(out['.list'])} B: too large")
    return out


def stage_values(module, end_room):
    import hamm_stage
    slots = module.build()[1]
    if list(slots) != list(hamm_stage.build()[1]):
        raise ValueError(f'{module.__name__} slot addresses differ from Hamm table 800396DC')
    data = b''.join(struct.pack('<I', v) for v in slots.values())
    assert len(data) <= end_room
    return data


def pinky_values():
    import pinky_stage
    return stage_values(pinky_stage, VALUES_END - VALUES)


def gaso_values():
    import gaso_stage
    return stage_values(gaso_stage, GASO_VALUES_SIZE)


def install(exe):
    """Write the loader, its data and the call-site patch into the relinked executable image."""
    off = lambda a: 0x800 + a - 0x80010000
    import native_tables as N
    name, lo, hi = VACATED
    vacated = next(t for t in N.TABLES if t.name == name)
    if vacated.home is not None or (vacated.old, vacated.old + vacated.size) != (lo, hi):
        raise ValueError(f'{name} slot is no longer a vacated table slot')
    N.layout()
    for t in N.TABLES:
        for a, b, what in ((LOAD, LOAD_END, 'loader'), (LIST, LIST_END, 'list'),
                           (GASO_VALUES, GASO_VALUES_END, 'Gas-O values')):
            if t.new is not None and t.new < b and a < t.new + t.new_size:
                raise ValueError(f'added-stage {what} overlaps {t.name}')
    if GASO_VALUES != N.reserved('GasoValues'):
        raise ValueError('Gas-O values are not at their reserved data-area block')
    if any(a < LIST_END and LIST < a + len(d) for a, d in N.STRINGS.items()):
        raise ValueError('a native_tables string overlaps the added-stage list')
    if any(exe[off(VALUES):off(0x80029740)]):
        raise ValueError('dead padding 800296E0..80029740 is not zero')
    old = struct.unpack_from('<I', exe, off(WRAPPER_CALL))[0]
    if old != 0x0C000000 | (OLD_LOADER >> 2) & 0x3FFFFFF:
        raise ValueError(f'Dance View wrapper call at {WRAPPER_CALL:08X} is {old:08X}')
    code = compile_loader(linked_symbols(bytes(exe)))
    exe[off(LOAD):off(LOAD) + len(code['.load'])] = code['.load']
    values = pinky_values()
    exe[off(VALUES):off(VALUES) + len(values)] = values
    exe[off(FINISH):off(FINISH) + len(code['.finish'])] = code['.finish']
    exe[off(LIST):off(LIST_END)] = code['.list'] + bytes(LIST_END - LIST - len(code['.list']))
    values = gaso_values()
    exe[off(GASO_VALUES):off(GASO_VALUES) + len(values)] = values
    struct.pack_into('<I', exe, off(WRAPPER_CALL), 0x0C000000 | (LOAD >> 2) & 0x3FFFFFF)
    jal = lambda a: 0x0C000000 | (a >> 2) & 0x3FFFFFF
    if struct.unpack_from('<I', exe, off(0x800341C0))[0] != jal(WRAPPER):
        raise ValueError('800341C0 no longer calls the Dance View wrapper 80038EBC')
    old = struct.unpack_from('<I', exe, off(PANDER_READ))[0]
    if old != jal(ARCHIVE_START_READ):
        raise ValueError(f'Pander stage read at {PANDER_READ:08X} is {old:08X}')
    struct.pack_into('<I', exe, off(PANDER_READ), jal(WRAPPER))


if __name__ == '__main__':
    out = compile_loader(STUDIO)
    print({k: len(v) for k, v in out.items()}, 'loader room', LOAD_END - LOAD, 'list room', LIST_END - LIST)
