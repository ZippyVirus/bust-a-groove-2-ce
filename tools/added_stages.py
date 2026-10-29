"""Added BAG1 stages on host stage 0 (Hamm, Pinky): compile and install the C loader.

decomp/pinky/stage/added_stages.c is the source of AddedStage_Load, which replaces the
hand-assembled Hamm_Stage_Load (Main 800403E0, still in Studio, no longer called). Like the
controller-remapping resident code, it is installed by the final link (tools/relayout.py
apply -> install), compiled against the relinked addresses:

  8004F18C  AddedStage_Load (vacated CommandTableLong slot after NameLabelRecords, to 8004F24C)
  800296E0  Pinky's 14 host-table values (dead padding skipped by `b 80029740`)
  8004F460  the added-stage list (4 entries with the terminator), then Gas-O's 14 values at
            8004F490 (vacated CharDanceBytes slot after the campaign route backup 8004F41C..8004F460,
            to 8004F4C8; 2026-10-29: the old list room 8002971C..80029740 held only two stages)
  80052684  g_AddedStageTrack = 0 (vacated BaseCharacter slot; native_tables.STRINGS)
  80038EE4  the Dance View wrapper's `jal 800403E0` becomes `jal 8004F18C`

The song route stays the hand-written hook at 80038E80 with four guarded Studio instruction
edits (ROUTE_EDITS): it keeps the callback in t5 so t6 still holds 0x80050000 and loads
g_AddedStageTrack instead of Hamm's constant track 27.

    python tools/added_stages.py      # compile and print sizes
"""
import struct
import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from ce_c_functions import toolchain

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT/'decomp/pinky/stage'
WORK = ROOT/'BAG2_build/generated/pinky/added_stages'
LOAD, LOAD_END = 0x8004F18C, 0x8004F24C
VALUES, VALUES_END = 0x800296E0, 0x8002971C
LIST, LIST_END = 0x8004F460, 0x8004F490
GASO_VALUES, GASO_VALUES_END = 0x8004F490, 0x8004F4C8
VACATED = ('CharDanceBytes', 0x8004F41C, 0x8004F53C)   # old slot of a moved table (native_tables)
TRACK = 0x80052684
WRAPPER_CALL = 0x80038EE4
OLD_LOADER = 0x800403E0
STUDIO = dict(g_DebugActive=0x8008A308, g_PackedP2=0x8008A319, g_StageMarker=0x8002ED49,
              g_FridaHookPtr=0x80055F64, g_AddedStageTrack=TRACK, HammSlots=0x800396DC,
              PinkyValues=VALUES, GasoValues=GASO_VALUES, Archive_StartRead=0x8001F5E8,
              Frida_StageLoad=0x80018818)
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


def linked_symbols(exe):
    import relayout as R
    fixed = {'GasoValues'}                  # inside the vacated table slot: not a relinked global
    return {k: v if k in fixed else R.linked(v, exe) for k, v in STUDIO.items()}


def compile_loader(symbols):
    tools = toolchain()
    tool = lambda name: str(tools['gcc']).replace('gcc.exe', name + '.exe')
    WORK.mkdir(parents=True, exist_ok=True)
    obj, elf = WORK/'added_stages.o', WORK/'added_stages.elf'
    subprocess.run([str(tools['gcc']), *FLAGS, '-c', str(SRC/'added_stages.c'), '-o', str(obj)], check=True)
    script = WORK/'added_stages.ld'
    script.write_text(''.join(f'{k} = 0x{v:08X};\n' for k, v in symbols.items()) + 'SECTIONS {\n'
                      f' .load 0x{LOAD:08X} : {{ *(.text.AddedStage_Load) }}\n'
                      f' .list 0x{LIST:08X} : {{ *(.rodata.added) }}\n'
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'AddedStage_Load', str(obj), '-o', str(elf)], check=True)
    out = {}
    for sect in ('.load', '.list'):
        blob = WORK/f'{sect[1:]}.bin'
        subprocess.run([tool('objcopy'), '-O', 'binary', '-j', sect, str(elf), str(blob)], check=True)
        out[sect] = blob.read_bytes()
    sections = subprocess.run([tool('objdump'), '-h', str(elf)], check=True, capture_output=True, text=True).stdout
    for kind in ('.text ', '.data ', '.bss ', '.rodata '):
        if f' {kind}' in sections:
            raise ValueError(f'unplaced section {kind.strip()} in added_stages.c')
    if len(out['.load']) > LOAD_END - LOAD or len(out['.list']) > LIST_END - LIST:
        raise ValueError(f"loader {len(out['.load'])} B, list {len(out['.list'])} B: too large")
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
    return stage_values(gaso_stage, GASO_VALUES_END - GASO_VALUES)


def install(exe):
    """Write the loader, its data and the call-site patch into the relinked executable image."""
    off = lambda a: 0x800 + a - 0x80010000
    import native_tables as N
    name, lo, hi = VACATED
    vacated = next(t for t in N.TABLES if t.name == name)
    if vacated.home is not None or (vacated.old, vacated.old + vacated.size) != (lo, hi):
        raise ValueError(f'{name} slot is no longer a vacated table slot')
    for t in N.TABLES:
        for a, b, what in ((LOAD, LOAD_END, 'loader'), (LIST, GASO_VALUES_END, 'list and Gas-O values')):
            if t.new is not None and t.new < b and a < t.new + t.new_size:
                raise ValueError(f'added-stage {what} overlaps {t.name}')
    if any(a < GASO_VALUES_END and LIST < a + len(d) for a, d in N.STRINGS.items()):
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
    exe[off(LIST):off(LIST_END)] = code['.list'] + bytes(LIST_END - LIST - len(code['.list']))
    values = gaso_values()
    exe[off(GASO_VALUES):off(GASO_VALUES) + len(values)] = values
    struct.pack_into('<I', exe, off(WRAPPER_CALL), 0x0C000000 | (LOAD >> 2) & 0x3FFFFFF)


if __name__ == '__main__':
    out = compile_loader(STUDIO)
    print({k: len(v) for k, v in out.items()}, 'loader room', LOAD_END - LOAD, 'list room', LIST_END - LIST)
