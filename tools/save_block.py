"""Save block for native ids: cleared[18] -> cleared[32], applied by tools/relayout.py at link time.

notes/native_ids/SAVE_BLOCK.md has the audit. The 0x84-byte save struct (signature, settings,
unlocks, cleared[18], route cleared[4], CE bytes, ranking 6 x 12, loaded flag) has no slack, and
every instance of it is followed directly by other globals. A rebuild with 32 cleared flags
places the larger struct elsewhere; this module is that rebuild:

- the struct grows to 0x94: fields from +0x31 move up by 0x10 (cleared[32] ends at +0x3E, +0x3F
  and +0x40 are padding), the loaded flag moves to +0x90 and +0x91 is the layout version;
- its five instances move into slots vacated by tools/native_tables.py (the old character
  tables); every reference the relink traces is retargeted with that field remap;
- pointer users whose offsets cross +0x31 (base + offset, struct copies, the card merge loops,
  the ranking code) are rewritten in place, each listed in EDITS with its expected word;
- card load converts an old-layout record: the record is one 0x100-byte checksummed block whose
  bytes after the old struct are always zero, so a zero version byte means the old layout.
"""
import struct, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))

OLD_SIZE, NEW_SIZE = 0x84, 0x94
SPLIT, GROW = 0x31, 0x10               # first field after cleared[18]; bytes inserted there
VERSION_AT, VERSION = 0x91, 1          # old records hold zero here (record bytes after the struct)
TITLE = ('Main Executable', 'Title and Options', 'CE Options Menus', 'CE Options Pages')


def remap(off):
    """Byte offset in the old struct -> offset in the new one."""
    if not 0 <= off < OLD_SIZE:
        raise ValueError(f'save offset {off:#x} outside the struct')
    return off if off < SPLIT else off + GROW


class Instance:
    def __init__(self, name, old, new, scope=None):
        self.name, self.old, self.new = name, old, new
        self.scope = scope                 # modules that see this address as the struct (None: all)

    def has(self, address, module=None):
        return self.old <= address < self.old + OLD_SIZE and (
            self.scope is None or module is None or module in self.scope)

    def address(self, t):
        return self.new + remap(t - self.old)


# Homes: slots of tables that native_tables moves to the new data area (CharOverlay_HandlerA/B,
# CharTexSlots/Init/Setup); layout() checks that no other table takes them.
INSTANCES = [
    Instance('g_Save', 0x8004F650, 0x800548CC),
    Instance('g_SaveBackupA', 0x80060900, 0x80052CE0),        # card load state machine 1
    Instance('g_SaveBackupB', 0x80060990, 0x80052D78),        # card load state machine 2
    Instance('g_OptionsSave', 0x801919F8, 0x80054964, TITLE),  # Options working copy
    Instance('g_OptionsSaveOld', 0x80191B60, 0x800549FC, TITLE),  # copy compared before saving
]
LOAD_RECORD = 0x800565DC               # SaveBlock_LoadRecord: CharOverlay_Event's old slot


def instance_at(address, module=None):
    return next((s for s in INSTANCES if s.has(address, module)), None)


def _plus(*addresses):
    return [(a, None, GROW) for a in addresses]


# Pointer users whose access crosses +0x31 (or reaches the loaded flag), by module:
# (address, expected word or None for any, immediate delta). Found with the crossing audit
# described in SAVE_BLOCK.md; references made through a lui are retargeted by the relink.
CROSSING = {
    'Main Executable': [
        # struct copies: end = src + 0x80, then the tail word -> + 0x90
        *_plus(0x80023A6C, 0x80023AB0, 0x80024288, 0x8002458C, 0x80024FD8, 0x800263D4),
        # card merge (two state machines): route cleared from +0x31, ranking copy +0x38..+0x40
        *_plus(0x80024404, 0x800250D4),
        *_plus(0x800244D4, 0x800244D8, 0x800244DC, 0x800244E8, 0x800244EC, 0x800244F0),
        *_plus(0x80025190, 0x80025194, 0x80025198, 0x800251A4, 0x800251A8, 0x800251AC),
        # loaded flag through a base register
        *_plus(0x8002433C, 0x80024340, 0x80024508),
    ],
    'Title and Options': [
        *_plus(0x800901E8, 0x80090390, 0x80090494, 0x80092774),          # struct copies
        *_plus(0x80092744, 0x80092F68, 0x80092FDC),                      # loaded flag
        # ranking display, name entry and insertion (entries of 12 bytes at +0x38)
        *_plus(0x80091018, 0x8009102C, 0x80091090, 0x800910CC, 0x800912A0, 0x800912A4,
               0x800912A8, 0x80091364, 0x80091378, 0x80091624, 0x80091664, 0x800916A4,
               0x800916E4, 0x80091718, 0x80091728, 0x8009172C, 0x80091908, 0x80091A84),
    ],
    'Game Flow': _plus(0x80096920),                                      # route cleared[route]
}
EXPECT = {   # words at the CROSSING sites (asserted, so a changed program stops the build)
    0x80023A6C: 0x24640080, 0x80023AB0: 0x24640080, 0x80024288: 0x24650080, 0x8002458C: 0x24440080,
    0x80024FD8: 0x24650080, 0x800263D4: 0x24C80080, 0x80024404: 0x24450031, 0x800250D4: 0x24450031,
    0x800244D4: 0x8D620038, 0x800244D8: 0x8D63003C, 0x800244DC: 0x8D640040, 0x800244E8: 0xAD420038,
    0x800244EC: 0xAD43003C, 0x800244F0: 0xAD440040, 0x80025190: 0x8D620038, 0x80025194: 0x8D63003C,
    0x80025198: 0x8D640040, 0x800251A4: 0xAD420038, 0x800251A8: 0xAD43003C, 0x800251AC: 0xAD440040,
    0x8002433C: 0x90830080, 0x80024340: 0x90A20080, 0x80024508: 0xA0430080,
    0x800901E8: 0x24860080, 0x80090390: 0x24640080, 0x80090494: 0x24860080, 0x80092774: 0x24A70080,
    0x80092744: 0x90430080, 0x80092F68: 0x90E60080, 0x80092FDC: 0x90A20080,
    0x80091018: 0x90A7003E, 0x8009102C: 0x9047003E, 0x80091090: 0x9044003F, 0x800910CC: 0x9083003F,
    0x800912A0: 0x90620038, 0x800912A4: 0x90630039, 0x800912A8: 0x90A4003A, 0x80091364: 0x8CA30040,
    0x80091378: 0x8C430040, 0x80091624: 0x8C620040, 0x80091664: 0x8C830040, 0x800916A4: 0x2447003C,
    0x800916E4: 0x24C20038, 0x80091718: 0xA0E3003F, 0x80091728: 0xACC30040, 0x8009172C: 0xA0E2003E,
    0x80091908: 0x24D00038, 0x80091A84: 0x24A50038, 0x80096920: 0x24E20031,
}

# Whole-word rewrites: (module, address) -> (old, new)
NOP = 0


def _j(op, target):
    return op << 26 | (target >> 2) & 0x3FFFFFF


REWRITE = {
    # card merge: cleared[18] -> cleared[32] (sltiu v0, s1/s0, 18 -> 32)
    ('Main Executable', 0x800243E4): (0x2E220012, 0x2E220020),
    ('Main Executable', 0x800250B4): (0x2E020012, 0x2E020020),
    # card load (80023C90): the record -> g_Save copy becomes a call that also converts old cards.
    # v0 = g_Save (retargeted lui/addiu above), s0 = the checked record.
    ('Main Executable', 0x80023D3C): (0x24830080, _j(3, LOAD_RECORD)),    # jal SaveBlock_LoadRecord
    ('Main Executable', 0x80023D40): (0x8C850000, 0x00402821),            # move a1, v0 (delay slot)
    ('Main Executable', 0x80023D44): (0x8C860004, _j(2, 0x80023D78)),     # j over the old loop
    ('Main Executable', 0x80023D48): (0x8C870008, NOP),
}


def _i(op, rs, rt, imm):
    return op << 26 | rs << 21 | rt << 16 | (imm & 0xFFFF)


def _r(rs, rt, rd, fn):
    return rs << 21 | rt << 16 | rd << 11 | fn


A0, A1, V1, T0, T1, T2, T3, T4, RA = 4, 5, 3, 8, 9, 10, 11, 12, 31
ADDIU, SLTIU, LBU, SB, BNE = 9, 11, 0x24, 0x28, 5


def load_record_code():
    """SaveBlock_LoadRecord(a0 = card record, a1 = destination): copy a record into a save struct,
    converting the old layout (version byte zero) by moving fields from +0x31 up by 0x10."""
    L = {}
    code = [
        ('', _i(LBU, A0, T0, VERSION_AT)),       # t0 = record version
        ('', _i(ADDIU, 0, T1, 0)),               # t1 = i
        ('', _i(ADDIU, 0, T2, NEW_SIZE)),
        ('loop', ('bne', T0, 0, 'copy')),        # current layout: s = i
        ('', _r(T1, 0, T3, 0x25)),               #   move t3, t1 (delay)
        ('', _i(SLTIU, T1, T4, SPLIT)),
        ('', ('bne', T4, 0, 'copy')),
        ('', NOP),
        ('', _i(SLTIU, T1, T4, SPLIT + GROW)),   # the new cleared[18..31] and padding start zero
        ('', ('bne', T4, 0, 'store')),
        ('', _r(0, 0, V1, 0x25)),                #   move v1, zero (delay)
        ('', _i(ADDIU, T1, T3, -GROW)),
        ('copy', _r(A0, T3, T4, 0x21)),          # v1 = record[s]
        ('', _i(LBU, T4, V1, 0)),
        ('store', _r(A1, T1, T4, 0x21)),         # destination[i] = v1
        ('', _i(SB, T4, V1, 0)),
        ('', _i(ADDIU, T1, T1, 1)),
        ('', ('bne', T1, T2, 'loop')),
        ('', NOP),
        ('', ('bne', T0, 0, 'done')),
        ('', _i(ADDIU, 0, V1, VERSION)),         #   (delay)
        ('', _i(SB, A1, V1, VERSION_AT)),        # converted: mark the current layout
        ('done', 0x03E00008),                    # jr ra
        ('', NOP),
    ]
    for k, (label, _) in enumerate(code):
        if label:
            L[label] = k
    words = []
    for k, (_, w) in enumerate(code):
        if isinstance(w, tuple):
            _, rs, rt, label = w
            w = _i(BNE, rs, rt, L[label] - k - 1)
        words.append(w)
    return words


def build_save(old):
    """g_Save's initial bytes in the new layout (the executable's defaults: signature, ranking)."""
    if len(old) != OLD_SIZE:
        raise ValueError('save struct size')
    new = bytearray(NEW_SIZE)
    new[:SPLIT] = old[:SPLIT]
    new[SPLIT + GROW:] = old[SPLIT:]
    new[VERSION_AT] = VERSION
    return bytes(new)


def plan(prog, flows):
    """readers {(m, j): instance}, edits [(m, index, old word, new word)], problems [text]."""
    import relayout as R
    readers, edits, problems = {}, [], []
    for f in flows:
        for c, (k, lo) in f.consumers.items():
            mod = prog.mods[c[0]]
            s = instance_at(R.target(f, k, lo), mod.name)
            if s is not None:
                readers[c] = s
    byname = {mod.name: m for m, mod in enumerate(prog.mods)}
    for name, sites in CROSSING.items():
        if name not in byname:
            continue
        m = byname[name]; mod = prog.mods[m]
        for a, _, delta in sites:
            i = (a - mod.base) // 4; w = mod.W[i]
            if w != EXPECT[a]:
                problems.append(f'{name} {a:08X}: expected {EXPECT[a]:08X}, found {w:08X}'); continue
            edits.append((m, i, w, (w & 0xFFFF0000) | ((w + delta) & 0xFFFF)))
    for (name, a), (old, new) in REWRITE.items():
        if name not in byname:
            continue
        m = byname[name]; mod = prog.mods[m]; i = (a - mod.base) // 4
        if mod.W[i] != old:
            problems.append(f'{name} {a:08X}: expected {old:08X}, found {mod.W[i]:08X}'); continue
        edits.append((m, i, old, new))
    for m, mod in enumerate(prog.mods):
        for i, w in enumerate(mod.W):
            s = instance_at(w, mod.name)
            if s is not None:
                # The remapping module deliberately keeps save-base pointer words
                # so its +63/+64 reserved-byte accesses survive this layout change.
                # Accept only the reviewed sites and exact original bases.
                known = {('CE Options Menus', 0x800A37E0): 0x8004F650,
                         ('CE Options Menus', 0x800A37E4): 0x801919F8}
                site = (mod.name, mod.base + 4 * i)
                if known.get(site) == w:
                    edits.append((m, i, w, s.address(w)))
                else:
                    problems.append(f'{mod.name} {mod.base + 4 * i:08X}: pointer word {w:08X} into {s.name}')
    return readers, edits, problems


def check_homes(tables):
    """Each home (and the load routine) lies in the slot of a table moved to the new data area, and
    no table placed in a vacated slot overlaps it."""
    spans = [(s.new, NEW_SIZE, s.name) for s in INSTANCES] + \
            [(LOAD_RECORD, 4 * len(load_record_code()), 'SaveBlock_LoadRecord')]
    for a, n, name in spans:
        if not any(t.home is None and t.module == 'Main Executable' and t.old <= a and a + n <= t.old + t.size
                   for t in tables):
            raise ValueError(f'{name}: {a:08X} is not inside a vacated table slot')
        for t in tables:
            if t.home is not None and t.new < a + n and a < t.new + t.new_size:
                raise ValueError(f'{name}: {a:08X} overlaps {t.name} at {t.new:08X}')
    spans.sort()
    for (a, n, x), (b, _, y) in zip(spans, spans[1:]):
        if a + n > b:
            raise ValueError(f'{x} overlaps {y}')


def install(exe, bodies_by_name):
    """Write the instances' homes and the load routine into the relinked executable image."""
    base, body = bodies_by_name['Main Executable']
    at = lambda a: 0x800 + a - 0x80010000
    for s in INSTANCES:
        if s.name == 'g_Save':
            data = build_save(body[s.old - base:][:OLD_SIZE])
        else:
            data = bytes(NEW_SIZE)                 # BSS objects: zero at boot, as before
        exe[at(s.new):at(s.new) + NEW_SIZE] = data
    code = struct.pack('<%dI' % len(load_record_code()), *load_record_code())
    exe[at(LOAD_RECORD):at(LOAD_RECORD) + len(code)] = code
