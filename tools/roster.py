"""Loaded character slots: the final-link half. NEW CE tool (2026-11-02, notes/character_capacity/DESIGN.md s3).

Ids 25 and 26 are slots; roster characters are ids from ROSTER_FIRST. decomp/main_executable/c_build/roster.c binds them.
This module places that code in the archive slot's freed RAM, hooks Scene_LoadStep, and writes each roster character's
record into its own archive row.

    python tools/roster.py     # compile and print sizes
"""
import struct
import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from ce_c_functions import toolchain
import archive_dir as D
import port_registry

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT/'decomp/main_executable/c_build/roster.c'
WORK = ROOT/'BAG2_build/generated/roster'
SLOT_FIRST, ROSTER_FIRST, RECORD_ROWS, RECORD_FIRST_ROW = 25, 32, 56, 501
# The window: directory rows a record points at its character's rows. The tables hold these row numbers.
WINDOW = RECORD_FIRST_ROW + RECORD_ROWS
WINDOW_KEYS = ('tex', 'alt_tex', 'model', 'alt_model', 'fever')
STAGE_WINDOW = WINDOW + 2 * len(WINDOW_KEYS)
FIRST_FILE_ROW = D.RAM_ROWS                # a roster character's own rows start here in the file
if STAGE_WINDOW + 1 != D.RAM_ROWS:
    raise ValueError('archive_dir.RAM_ROWS must be retail + records + window')
FIRST_ROSTER_STAGE = 19                  # stage 19 is roster character 32's, and so on
SELECT_OBJECTS = D.FREED_END - 8
SCENE_LOAD = 0x80033324
SELECT_SETUP = 0x8002D9D4              # the select setup's tail: j 800A8A00
SCENE_WORDS = (0x27BDFF98, 0xAFBF0064)   # addiu sp, sp, -0x68 / sw ra, 0x64(sp)
FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0',
         '-Os', '-std=c11', '-ffreestanding', '-fno-builtin', '-fno-common', '-fno-stack-protector',
         '-fno-unwind-tables', '-fno-asynchronous-unwind-tables', '-ffunction-sections', '-fdata-sections',
         '-fno-ivopts', '-Wall', '-Werror', f'-DSLOT_FIRST={SLOT_FIRST}', f'-DROSTER_FIRST={ROSTER_FIRST}',
         f'-DRECORD_ROWS={RECORD_ROWS}', f'-DROSTER_ICONS={RECORD_ROWS - 4}', f'-DRECORD_FIRST_ROW={RECORD_FIRST_ROW}',
         f'-DFIRST_ROSTER_STAGE={FIRST_ROSTER_STAGE}', f'-DSTAGE_WINDOW={STAGE_WINDOW}', '-DCALL_ADDRESS=0x80013E18u']
# 2026-11-25: the map records cover roster ids 32..83 (52 bytes): PoolEntries grew by 4 bytes (nine entries) and the
# roster code after these blocks must stay at the address Studio C calls (campaign_icons.ROSTER_MAP_ICON). Ids 84..87
# show '?' on the campaign map.
ICONS_SIZE = RECORD_ROWS - 4
if ICONS_SIZE != dict(__import__('native_tables').FREED_RESERVED)['RosterIcons']:
    raise ValueError('native_tables.FREED_RESERVED RosterIcons must hold ICONS_SIZE bytes')
# The model loader's prop class (FUN_80030A4C 80031104..80031174, retail, read 2026-11-05): ids 3, 4, 5, 8..12, 14
# and 16 load one prop object from the model package's child 2 into 80060E20/28 (s1 = 1), 7 and 15 two (s1 = 2), and
# every other id none; in game type 5 (ending) only id 0x12 does (one). CE's hook at 800240AC (Studio, entered from
# 80031104) maps an id to the id whose class it should take before that chain: Hamm (id 0, costume 4/5) -> 4,
# Gas-O (22) -> 7. prop_hook() rewrites that hook so ids 22..26 read the class from PropClass instead: Gas-O 7,
# Heat (BAG1) and Strike (BAG1) none, and the two slots whatever their bound roster character's record wrote. The
# table holds class ^ id, so the hook's last instruction is one xor for both paths (NEW CE code).
PROP_FIRST = 19                          # 22 until 2026-11-18; 19 since Frida and Hamm have ids 19 and 20
if SLOT_FIRST + 2 - PROP_FIRST != 8:
    raise ValueError('PropClass (native_tables.RESERVED) holds 8 bytes, ids 19..26')
PROP_CLASS = {0: 0, 1: 4, 2: 7}          # prop objects -> an id of that class in the retail chain
PROP_HOOK = 0x800240AC
PROP_HOOK_WORDS = (0x93C30004, 0x93C80006, 0x38690016, 0x31080004, 0x15200002, 0x00681825, 0x24030007, 0x0800C443,
                   0x00000000, 0x00000000)   # Gas-O's version: lbu v1,4(fp); lbu t0,6(fp); xori t1,v1,0x16; ...
POOL_ENTRY_MAX = 9                       # select_pool.c / select_variants.c (pool bits 23..31, 2026-11-25)
# Floor offset (NEW CE data, 2026-11-07, notes/bdog_port/FLOAT_FIX.md). Actor_BindData (80029088) gives the retail
# secret ids 12..17 a vertical spawn offset from the halfword table 80052C9C[id - 12] (McLoad -236, H-Kong -144 ...);
# CE's range fix (native_tables.RANGE_FIXES, 80029390) limits that to ids 12..18. BAG1 has the same kind of offset
# (BAG1 bind 800309D0..80030A04: BAG1 id 12 -64, id 13 Burger Dog -80, id 5 +56), and a port without it floats or
# sinks. draw_offset_hook() widens the lookup to ids 12..26 so the two slots take a value from their record:
# the table becomes signed bytes in units of 4 (every retail value is a multiple of 4) in the vacated CharDrawParam
# slot 80052C7C (18 B; CharDrawParam lives at 80056B48 since 2026-11-02 and nothing reads the old slot).
DRAW_OFFSET_HOOK = 0x80029390
DRAW_OFFSET_TABLE = 0x80052C7C
DRAW_OFFSET_FIRST = 12
DRAW_OFFSET_COUNT = SLOT_FIRST + 2 - DRAW_OFFSET_FIRST
RETAIL_DRAW_OFFSETS = (-88, -80, -88, -40, -236, -144)   # retail 80052C9C, ids 12..17
ORDER = ('Roster_MapIcon','Roster_SelectOpen', 'Roster_SelectCells', 'Roster_SceneEntry', 'Roster_Bind', 'Roster_StageLoad')   # helpers follow; Roster_MapIcon stays first (campaign_icons.py)


def code_start():
    """After the tables and blocks in the freed RAM (native_tables.layout())."""
    import native_tables
    return native_tables.layout_freed_end()


def icons_address():
    import native_tables
    return native_tables.reserved('RosterIcons')


def symbols(exe=None):
    import relayout as R
    import native_tables
    state = native_tables.reserved('RosterState')
    return dict(g_PlayerCharacter=R.linked(0x8005FB90), g_PlayerCostume=R.linked(0x8005FB58),
                g_PackedPlayer=R.linked(0x8008A318), g_StageMarker=0x8002ED49, g_FridaHookPtr=0x80055F64,
                g_AddedStageTrack=0x80052684, HammSlots=0x800396DC,
                Song_Pick=__import__('soundtrack_pick').SONG_PICK, g_ArchiveDir=D.DIR_START, Archive_LoadEntry=0x8001F6C0, Archive_StartRead=0x8001F5E8,
                Frida_StageLoad=0x80018818, Memcpy_Fast=0x8001F038, g_Roster=state, g_RosterBound=state + 2, g_SelectObjects=SELECT_OBJECTS, g_RosterIcons=icons_address())


def compile_code():
    tools = toolchain()
    tool = lambda name: str(tools['gcc']).replace('gcc.exe', name + '.exe')
    WORK.mkdir(parents=True, exist_ok=True)
    obj, elf, script, blob = WORK/'roster.o', WORK/'roster.elf', WORK/'roster.ld', WORK/'roster.bin'
    subprocess.run([str(tools['gcc']), *FLAGS, '-c', str(SRC), '-o', str(obj)], check=True)
    text = ''.join(f' *(.text.{n})\n' for n in ORDER)
    script.write_text(''.join(f'{k} = 0x{v:08X};\n' for k, v in symbols().items()) + 'SECTIONS {\n'
                      f' .roster 0x{code_start():08X} : {{\n{text} *(.text.*) }}\n'
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'Roster_SceneEntry', str(obj), '-o', str(elf)], check=True)
    subprocess.run([tool('objcopy'), '-O', 'binary', '-j', '.roster', str(elf), str(blob)], check=True)
    code = blob.read_bytes()
    # the last 8 bytes of the freed RAM keep the commit's select cells (Studio C reads them at SELECT_OBJECTS - SHIFT)
    if code_start() + len(code) > SELECT_OBJECTS:
        raise ValueError(f'roster code ends {code_start() + len(code):08X}, past {SELECT_OBJECTS:08X}')
    listing = subprocess.run([tool('nm'), str(elf)], check=True, capture_output=True, text=True).stdout
    entries = {p[2]: int(p[0], 16) & 0xFFFFFFFF for p in (l.split() for l in listing.splitlines()) if len(p) == 3}
    return code, entries


def prop_value(character, slot):
    """PropClass byte of a slot bound to character: its prop class (registry `prop`: objects in the model
    package's child 2, default none) xor the slot id."""
    return PROP_CLASS[character.get('prop', 0)] ^ slot


def prop_table():
    """PropClass's initial bytes, ids PROP_FIRST..SLOT_FIRST + 1: Gas-O two objects, Hamm (20, 2026-11-18) the
    burger (class of id 4, as when he was Heat's costume 4), Frida, Pinky, Heat (BAG1) and Strike (BAG1) none,
    unbound slots none. Other native ids take their registry `prop`."""
    classes = {22: 7}
    classes.update({p['id']: PROP_CLASS[p['prop']] for p in port_registry.NATIVE if 'prop' in p})
    return bytes(classes.get(i, 0) ^ i for i in range(PROP_FIRST, SLOT_FIRST + 2))


def draw_offset_value(character):
    """A roster character's floor-offset byte: BAG1's offset (registry `bag1_draw_offset`, BAG1 units) in BAG2 units
    (BAG2 85 = BAG1 128, the CharDrawParam rule), in units of 4. On a BAG1-framed stage the shared actor-scale helper
    multiplies the spawn Y by 132/85 as for every dancer (Burger Dog: -80 -> -52 here -> -81 on Hamm's stage)."""
    bag1 = character.get('bag1_draw_offset', 0)
    value = round(bag1 * 85 / 128 / 4)
    if not -128 <= value <= 127:
        raise ValueError(f"{character['name']}: floor offset {bag1} does not fit the signed byte table")
    return value & 0xFF


def draw_offset_table():
    """The table's initial bytes, ids 12..26: the retail secrets 12..17, the ending host 18 and the native ports
    19..24 none (BAG1 gives Frida, Hamm, Pinky, Gas-O, Heat and Strike none), the slots none until a record binds."""
    values = [v // 4 for v in RETAIL_DRAW_OFFSETS] + [0] * (DRAW_OFFSET_COUNT - len(RETAIL_DRAW_OFFSETS))
    return bytes(v & 0xFF for v in values)


def draw_offset_hook(exe):
    """Rewrite CE's Actor_BindData range fix (guarded: native_tables.RANGE_FIXES' exact words) to read ids
    12..26 from the byte table (NEW CE code, same 15 words; $at scratch as before):
        lbu v0,4(s1); nop; addiu v0,v0,-12; sltiu at,v0,15; beqz at,800293CC; lui v1,0x8005
        lui at,%hi(T); addiu at,at,%lo(T); addu at,at,v0; lb a0,0(at); nop; sll a0,a0,2
        sw a0,0x14(sp); nop; lui v1,0x8005"""
    import native_tables as N
    off = lambda a: 0x800 + a - 0x80010000
    fixed = N.RANGE_FIXES[('Main Executable', DRAW_OFFSET_HOOK)][1]
    words = list(struct.unpack_from('<15I', exe, off(DRAW_OFFSET_HOOK)))
    if words != fixed:
        raise ValueError(f'{DRAW_OFFSET_HOOK:08X}: not the Actor_BindData range fix: ' + ' '.join(f'{w:08X}' for w in words))
    retail = struct.unpack_from(f'<{len(RETAIL_DRAW_OFFSETS)}h', exe, off(0x80052C9C))
    if retail != RETAIL_DRAW_OFFSETS:
        raise ValueError(f'80052C9C holds {retail}, not the retail secret offsets')
    old = bytes(exe[off(DRAW_OFFSET_TABLE):off(DRAW_OFFSET_TABLE) + 18])
    if old != bytes.fromhex('5562554255475c5a5c624a551a35355a5562'):
        raise ValueError(f'{DRAW_OFFSET_TABLE:08X}: not the vacated retail CharDrawParam slot ({old.hex()})')
    hi, lo = (DRAW_OFFSET_TABLE + 0x8000) >> 16, DRAW_OFFSET_TABLE & 0xFFFF
    new = list(fixed)
    new[3] = 0x2C410000 | DRAW_OFFSET_COUNT        # sltiu at, v0, 15
    new[6:12] = [0x3C010000 | hi, 0x24210000 | lo, 0x00220821, 0x80240000, 0x00000000, 0x00042080]
    struct.pack_into('<15I', exe, off(DRAW_OFFSET_HOOK), *new)
    exe[off(DRAW_OFFSET_TABLE):off(DRAW_OFFSET_TABLE) + DRAW_OFFSET_COUNT] = draw_offset_table()
    return new


def prop_hook(exe, table):
    """Rewrite the prop-class hook at PROP_HOOK (guarded: Gas-O's exact version) to read ids >= PROP_FIRST
    from table (PropClass). Ids below keep `id | (costume & 4)`, which xor gives as well: only id 0 has costume 4/5.
        lbu v1,4(fp); lbu t0,6(fp); sltiu t1,v1,22; bnez t1,CC; andi t0,t0,4
        lui t1,%hi(T-22); addu t1,t1,v1; lbu t0,%lo(T-22)(t1)
    CC: j 8003110C; xor v1,v1,t0"""
    off = 0x800 + PROP_HOOK - 0x80010000
    words = struct.unpack_from('<10I', exe, off)
    if words != PROP_HOOK_WORDS:
        raise ValueError(f'{PROP_HOOK:08X}: not the prop-class hook Gas-O installed: ' + ' '.join(f'{w:08X}' for w in words))
    base = table - PROP_FIRST
    hi, lo = (base + 0x8000) >> 16, base & 0xFFFF
    new = (0x93C30004, 0x93C80006, 0x2C690000 | PROP_FIRST, 0x15200004, 0x31080004,
           0x3C090000 | hi, 0x01234821, 0x91280000 | lo, 0x0800C443, 0x00681826)
    struct.pack_into('<10I', exe, off, *new)
    return new


def window_row(key, side):
    """The directory row that stands for a character's row `key` on a side."""
    return WINDOW + side * len(WINDOW_KEYS) + WINDOW_KEYS.index(key)


def character_rows(table, old_bytes, character, slot):
    """(byte offset in the new table, bytes) of a roster character's rows, as if it were `slot`."""
    import native_tables as N
    template = character['template']
    overrides = dict(N.character_overrides(character).get(table.name, {}))
    side = slot - SLOT_FIRST
    if table.name in ('CharOverlayRows', 'CharModelRows', 'CharAnimBlock'):      # its rows are the window rows
        own = {v: k for k, v in character['rows'].items()}
        for coords, row in overrides.items():
            key = own[row].removesuffix('1').removesuffix('2')
            overrides[coords] = window_row(key, side)
    out = []
    count = table.new_size // table.elem
    for i in range(count):
        coords, idx = [], i
        for d in reversed(table.new_dims):
            idx, c = divmod(idx, d)
            coords.append(c)
        coords.reverse()
        if coords[table.char_axis] != slot:
            continue
        source = list(coords)
        source[table.char_axis] = template
        src = sum(c * s for c, s in zip(source, table.strides(table.dims)))
        value = bytes(old_bytes[src:src + table.elem])
        if table.name in N.ALIASED_TABLES and table.elem == 2:
            value = struct.pack('<H', N.ROW_ALIASES.get(struct.unpack('<H', value)[0], struct.unpack('<H', value)[0]))
        key = list(coords)
        key[table.char_axis] = character['id']
        over = overrides.get(tuple(key))
        if isinstance(over, bytes):
            value = over
        elif over is not None:
            value = over.to_bytes(table.elem, 'little')
        out.append((i * table.elem, value))
    return out


def directory_entry(file_rows, row):
    """A row's 4-byte RAM directory entry, from the file's 8-byte one."""
    offset, size = file_rows[row]
    if offset % 2048 or offset >> 11 > 0xFFFF or size > 0xFFFF0 or not size:
        raise ValueError(f'row {row}: offset {offset:#x} size {size} does not fit the RAM directory')
    return struct.pack('<HH', offset >> 11, (size + 15) >> 4)


def record_bytes(character, old_tables, file_rows):
    """The record of one roster character. old_tables: {table name: its old bytes}; file_rows: the archive's entries."""
    import native_tables as N
    N.layout()
    blocks = [[], []]
    rows = character['rows']
    for side in range(2):
        slot = SLOT_FIRST + side
        own = dict(tex=rows['tex1' if side == 0 else 'tex2'], alt_tex=rows['alt_tex1' if side == 0 else 'alt_tex2'],
                   model=rows['model'], alt_model=rows['alt_model'], fever=rows['fever'])
        window = bytearray().join(directory_entry(file_rows, own[k]) for k in WINDOW_KEYS)
        blocks[side].append([D.DIR_START + window_row('tex', side) * 4, window])
        for table in N.TABLES:
            if table.name not in old_tables:
                continue
            run = None
            for offset, value in character_rows(table, old_tables[table.name], character, slot):
                dest = table.new + offset
                if run and run[0] + len(run[1]) == dest:
                    run[1] += value
                else:
                    run = [dest, bytearray(value)]
                    blocks[side].append(run)
        if 'vs_name' in character:
            names = N.reserved('RosterNames') + side * 12
            text = character['vs_name']['text'].encode() + b'\0'
            if len(text) > 12:
                raise ValueError('a roster VS name holds 11 letters')
            blocks[side].append([names, bytearray(text)])
            vs = next(t for t in N.TABLES if t.name == 'VsNames')
            blocks[side].append([vs.new + slot * vs.elem, bytearray(struct.pack('<I', names))])
        # the prop loader's class for this slot (prop_hook): every record writes it, so a slot keeps no stale class
        blocks[side].append([N.reserved('PropClass') + slot - PROP_FIRST, bytearray((prop_value(character, slot),))])
        # the slot's id-branch byte (tools/roster_template_branches.py): its template for a record with
        # template_branches, else the slot itself; every record writes it, so a slot keeps no stale branch
        import roster_template_branches as TB
        blocks[side].append([TB.BRANCH + slot, bytearray((TB.branch_value(character, slot),))])
        # the slot's VS screen route (tools/vs_presentation.py, 2026-11-17): 0 = the US portrait screen for a 1st
        # Groove character, 1 = the name-only screen; every record writes it, so a slot keeps no stale route
        import vs_presentation as VS
        blocks[side].append([VS.TABLE + slot - VS.FIRST, bytearray((VS.slot_value(character),))])
        # the slot's floor offset (draw_offset_hook): every record writes it, so a slot keeps no stale offset
        blocks[side].append([DRAW_OFFSET_TABLE + slot - DRAW_OFFSET_FIRST, bytearray((draw_offset_value(character),))])
    stage = character.get('stage')
    # the stage's own directory entry, for the stage window, and where its 14 host values are
    head = (directory_entry(file_rows, stage['row']) if stage else bytes(4)) + \
        struct.pack('<HBBHH', stage['call'] if stage else 0, stage['track'] if stage else 0, 1 if stage else 0,
                    len(blocks[0]), len(blocks[1])) + \
        struct.pack('<IHBB', stage['values'] if stage else 0, stage['stride'] if stage else 0,
                    stage.get('alt_track', 0) if stage else 0, stage.get('alt_bit', 0) if stage else 0)
    body = bytearray(head)
    for side in range(2):
        for dest, data in blocks[side]:
            body += struct.pack('<IH', dest, len(data)) + data
            body += bytes((-(6 + len(data))) % 4)
    if len(body) > 2048:
        raise ValueError(f"{character['name']}: record of {len(body)} B does not fit one sector")
    return bytes(body)


HEADER = '<4sHBBHHIHBB'             # roster.c RosterHeader
HEADER_SIZE = struct.calcsize(HEADER)


def parse_record(record):
    """(header fields, [blocks of slot 0, blocks of slot 1]) of a record; a block is (dest, data)."""
    stage, call, track, has_stage, n0, n1, values, stride, alt_track, alt_bit = struct.unpack_from(HEADER, record)
    blocks, p = [[], []], HEADER_SIZE
    for side, count in enumerate((n0, n1)):
        for _ in range(count):
            dest, length = struct.unpack_from('<IH', record, p)
            blocks[side].append((dest, bytes(record[p + 6:p + 6 + length])))
            p += (6 + length + 3) & ~3
    head = dict(stage=stage, call=call, track=track, has_stage=has_stage, values=values, stride=stride,
                alt_track=alt_track, alt_bit=alt_bit)
    return head, blocks


def record_of(archive, roster_id):
    """A roster character's record row, from a built BUST2.BIN."""
    _, rows = D.read_header(archive)
    offset, size = rows[RECORD_FIRST_ROW + roster_id - ROSTER_FIRST]
    return bytes(archive[offset:offset + size])


def bound_bytes(archive, roster_id, side, address, length):
    """The bytes a roster character's record writes at address..address+length when it binds to a side
    (the bytes its slot's table rows hold in a match); raises if the record does not write them all."""
    _, blocks = parse_record(record_of(archive, roster_id))
    out = bytearray(length)
    seen = set()
    for dest, data in blocks[side]:
        for i in range(length):
            if dest <= address + i < dest + len(data):
                out[i] = data[address + i - dest]
                seen.add(i)
    if len(seen) != length:
        raise ValueError(f'roster {roster_id} side {side}: its record does not write {address:08X}+{length}')
    return bytes(out)


def stage_entry(character, exe=None):
    """Resolve a registry stage (row, call, track, host values and their stride) for the record.

    `stage: {"shared": port}` (2026-11-05): the character dances on that port's added stage, as BAG1 sends
    Burger Dog to Hamm's (BAG1 80032264: stage 13 -> 3). The record then names the same row, call, track and
    host values as that stage's added-stage entry, so the character needs no stage id or row of its own.
    Otherwise `stage: {id, track, module}` is its own stage in its own row, on the host values added
    stages share (Gas-O's).

    NEW CE 2026-11-25 (Columbo (1G)): `shared` may also name a roster character with a stage of its own, as BAG1
    sends Columbo to Shorty's (BAG1 80032264: stage 12 -> 5). The record then carries that character's resolved
    stage (row, call, track, host values, stride, alternate track), so both records load the same stage."""
    import added_stages as A
    import importlib
    import native_tables as N
    s = character.get('stage')
    if not s:
        return character
    host = next((r for r in port_registry.ROSTER if 'shared' in s and r['name'] == s['shared']), None)
    if host is not None:
        if 'shared' in host.get('stage', {}):
            raise ValueError(f"{character['name']}: shares {host['name']}'s stage, which is shared itself")
        h = stage_entry(host, exe)['stage']
        return dict(character, stage=dict(s, **{k: h[k] for k in ('row', 'call', 'track', 'values', 'stride')},
                                          **{k: h[k] for k in ('alt_track', 'alt_bit') if k in h}))
    if 'shared' in s:
        e = port_registry.added_stage(s['shared'])
        symbols = A.linked_symbols(exe) if exe is not None else dict(A.STUDIO)
        values = symbols['HammSlots'] + 4 if e['values'] == 'HammSlots' else symbols[e['values']]
        return dict(character, stage=dict(s, row=port_registry.stage_row(e), call=A.entry_call(e), track=e['track'],
                                          values=values, stride=e['stride']))
    module = importlib.import_module(s['module'])
    call = A.low_call(list(module.build()[1].values())[A.CALL_SLOT], character['name'])
    return dict(character, stage=dict(s, row=character['rows']['stage'], call=call, values=N.reserved('GasoValues'),
                                      stride=4))


# NEW CE 2026-11-19 (user report: after Pause > RETRY against the giant Robo-Z (1G) he "turns back small and goes to
# the other tower"). A Retry re-enters Match_Prepare (Game Flow 800962F4, decomp/game_flow/readable/game_flow/
# hud_score_and_match_setup.c) with g_FlowSubStep 0, so the node's opponent is picked from the route table again
# (80096374..800963D0: g_PlayerCharacter[other] = the route value, a roster character's raw id) and its costume reset
# (80096434: the CPU costume helper below), but step 0 skips Scene_LoadStep when g_RetryRequested is set, so
# Roster_Bind never maps the id to its slot; step 3 re-runs Actor_BindData, and every reader of g_PlayerCharacter
# (a ported stage's giant rule, per-id tables indexed past their capacity) saw the raw id for the retried match.
# The scene is still loaded and the slot's rows still hold that character, so RETRY_CPU restores what Roster_Bind
# set for the first attempt: the slot id and the costume the packed byte was loaded with (Roster_Bind's mirror rule
# may have flipped it). Any other id (a native CPU, or a different character) keeps the retail result.
#   Main 800187E8 (frida_hamm_ids EDITS): addu v0, a2, v0; jr ra; sb zero, 0(v0)   (a2 = other, t2 = &ids[0])
#   ->                                    addu v0, a2, v0; j RETRY_CPU; sb zero, 0(v0)
# RETRY_CPU lives in Frida's retired CPU costume helper (800449EC..80044A4F, 25 words; since frida_hamm_ids its only
# reference is the retired Hamm helper's tail 800481F0, itself unreferenced). Match_Prepare reloads everything it
# uses after the call (80096440..: fresh lui/lw and s registers), so t3..t7 are free. No room in the roster code
# (1200 of 1232 bytes), hence asm.
RETRY_HOOK = 0x800187EC
JR_RA = 0x03E00008
RETRY_CPU = (0x800449EC, 0x80044A50)


def retry_cpu_source(exe=None):
    import relayout as R
    import native_tables
    retry, packed = R.linked(0x8005FC92, exe), R.linked(0x8008A318, exe)
    bound = native_tables.reserved('RosterState') + 2
    hi = lambda a: ((a + 0x8000) >> 16) & 0xFFFF
    lo = lambda a: (a & 0xFFFF) - (0x10000 if a & 0x8000 else 0)
    return f'''
    lui t3, {hi(retry)}
    lbu t3, {lo(retry)}(t3)           # g_RetryRequested
    sll t4, a2, 2
    beq t3, zero, out
    addu t4, t4, t2                   # &g_PlayerCharacter[other]
    lw t5, 0(t4)                      # the id just picked from the route
    lui t6, {hi(bound)}
    addu t6, t6, a2
    lbu t6, {lo(bound)}(t6)           # g_RosterBound[other]
    lui t7, {hi(packed)}
    addu t7, t7, a2
    lbu t7, {lo(packed)}(t7)          # g_PackedPlayer[other], as the scene was loaded
    bne t6, t5, out
    andi t6, t7, 31                   # its id
    addiu t3, a2, {SLOT_FIRST}
    bne t6, t3, out
    srl t7, t7, 5                     # its costume
    sw t6, 0(t4)                      # g_PlayerCharacter[other] = the slot
    sb t7, 0(v0)                      # g_PlayerCostume[other] = the loaded costume
out:
    jr ra
    nop
'''


def retry_cpu_words(exe=None):
    from frida_extasm import ExtAssembler
    a = ExtAssembler(RETRY_CPU[0])
    a.add(retry_cpu_source(exe))
    code = a.finish()
    if RETRY_CPU[0] + len(code) > RETRY_CPU[1]:
        raise ValueError(f'RETRY_CPU is {len(code)} bytes, room {RETRY_CPU[1] - RETRY_CPU[0]}')
    return code


# Frida's retired CPU costume helper as the Studio executable holds it (guard: a changed region stops the build)
RETRY_CPU_STUDIO = (0x00C21021, 0xA0400000, 0x00066080, 0x018A6021, 0x8D8D0000, 0x240E0013, 0x15AE0010, 0x240E0002, 0xAD800000, 0x38CF0001, 0x000FC080, 0x030AC021, 0x8F180000, 0x3C198006, 0x17000007, 0x032FC821, 0x932F0FF8, 0x00000000, 0x39F80002, 0x2F180001, 0x01D87021, 0x00000000, 0xA04E0000, 0x03E00008, 0x00000000)


def retry_cpu_hook(exe):
    off = lambda a: 0x800 + a - 0x80010000
    word = struct.unpack_from('<I', exe, off(RETRY_HOOK))[0]
    if word != JR_RA:
        raise ValueError(f'{RETRY_HOOK:08X} holds {word:08X}: not the CPU costume helper jr ra')
    have = struct.unpack_from(f'<{len(RETRY_CPU_STUDIO)}I', exe, off(RETRY_CPU[0]))
    if have != RETRY_CPU_STUDIO:
        raise ValueError(f'{RETRY_CPU[0]:08X}: not the retired Frida CPU costume helper')
    code = retry_cpu_words(exe)
    room = RETRY_CPU[1] - RETRY_CPU[0]
    exe[off(RETRY_CPU[0]):off(RETRY_CPU[0]) + room] = code + bytes(room - len(code))
    struct.pack_into('<I', exe, off(RETRY_HOOK), 0x08000000 | (RETRY_CPU[0] >> 2) & 0x3FFFFFF)


def install(exe, files, old_tables):
    """Place the code in the relinked executable and the records in the relinked archive."""
    off = lambda a: 0x800 + a - 0x80010000
    code, entries = compile_code()
    exe[off(code_start()):off(code_start()) + len(code)] = code
    words = struct.unpack_from('<2I', exe, off(SCENE_LOAD))
    if words != SCENE_WORDS:
        raise ValueError(f'Scene_LoadStep starts {words[0]:08X} {words[1]:08X}')
    struct.pack_into('<2I', exe, off(SCENE_LOAD), 0x08000000 | (entries['Roster_SceneEntry'] >> 2) & 0x3FFFFFF, 0)
    word = struct.unpack_from('<I', exe, off(SELECT_SETUP))[0]
    if word != 0x08000000 | (0x800A8A00 >> 2) & 0x3FFFFFF:
        raise ValueError(f'8002D9D4 holds {word:08X}: not the select setup chain')
    struct.pack_into('<I', exe, off(SELECT_SETUP), 0x08000000 | (entries['Roster_SelectOpen'] >> 2) & 0x3FFFFFF)
    icons = bytearray(b'\x0c' * ICONS_SIZE)        # record 12 is the '?' icon
    for character in port_registry.ROSTER:
        if not ROSTER_FIRST <= character['id'] < ROSTER_FIRST + RECORD_ROWS:
            raise ValueError(f"{character['name']}: roster ids are {ROSTER_FIRST}..{ROSTER_FIRST + RECORD_ROWS - 1}")
        if character['id'] - ROSTER_FIRST >= ICONS_SIZE and character.get('map_icon', 12) != 12:
            raise ValueError(f"{character['name']}: roster ids past {ROSTER_FIRST + ICONS_SIZE - 1} have no map record")
        if character['id'] - ROSTER_FIRST < ICONS_SIZE:
            icons[character['id'] - ROSTER_FIRST] = character.get('map_icon', 12)
        for key, row in character['rows'].items():
            if row < FIRST_FILE_ROW:
                raise ValueError(f"{character['name']} {key}: a roster character's rows start at {FIRST_FILE_ROW}")
        _, file_rows = D.read_header(files['BUST2.BIN'])
        D.put_row(files['BUST2.BIN'], RECORD_FIRST_ROW + character['id'] - ROSTER_FIRST,
                  record_bytes(stage_entry(character, exe), old_tables, file_rows))
    exe[off(icons_address()):off(icons_address()) + ICONS_SIZE] = icons
    import native_tables as N
    prop = N.reserved('PropClass')
    exe[off(prop):off(prop) + SLOT_FIRST + 2 - PROP_FIRST] = prop_table()
    prop_hook(exe, prop)
    import roster_template_branches as TB
    TB.install(exe)                 # id-specific sites read BRANCH[id]; records write the slots' bytes
    import vs_presentation as VS
    VS.install(exe, port_registry.NATIVE)   # VS screen route per id (2026-11-17); records write the slots' bytes
    import build_frida_model as _f            # VS portrait extra part by loaded row, not raw id (2026-11-25)
    VS.install_portrait_rows(exe, _f.BAG2_EXE.read_bytes(), N.reserved('VsPortraitRows'))
    import frida_hamm_ids
    frida_hamm_ids.install(exe)     # Frida id 19, Hamm id 20 instead of Heat costumes 2..5 (2026-11-18)
    retry_cpu_hook(exe)             # Retry keeps a roster CPU in its slot (2026-11-19)
    import vs_first_groove
    vs_first_groove.install(exe)    # 1st Groove label on the US VS screen, in the retired Frida/Hamm hooks (2026-11-18)
    draw_offset_hook(exe)
    import native_tables as N
    entries_at = N.reserved('PoolEntries')
    size = dict(N.FREED_RESERVED)['PoolEntries']
    table = bytearray(b'\xff' * size)          # 0xFF: no entry
    # 2026-11-25 (Columbo (1G), user: "expand the pool"): 9 entries, pool bits 23..31 (select_pool.c POOL_ENTRY_MAX)
    if len(port_registry.POOL_ENTRIES) > POOL_ENTRY_MAX or POOL_ENTRY_MAX * 2 > size:
        raise ValueError(f'the rival pool holds {POOL_ENTRY_MAX} entries, bits 23..31')
    for k, (obj, route) in enumerate(port_registry.POOL_ENTRIES):
        table[k * 2:k * 2 + 2] = bytes((obj, route))
    exe[off(entries_at):off(entries_at) + size] = table
    return entries


if __name__ == '__main__':
    code, entries = compile_code()
    print(len(code), 'B from', hex(code_start()), 'to', hex(code_start() + len(code)), 'room ends', hex(D.FREED_END))
    print({k: hex(v) for k, v in entries.items() if k.startswith('Roster')})
