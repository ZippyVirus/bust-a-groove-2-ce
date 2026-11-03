"""Character tables at capacity 32, placed in the relinked data area (notes/native_ids/RELAYOUT.md).

A rebuilt game with NUM_CHARACTERS = 32 would have larger tables and readers whose
index arithmetic uses the new row size. This module is that rebuild for the
shipped code, applied by tools/relayout.py as part of the final link:

- every table in TABLES moves to the new data area at 8005E2E0 (after the
  relink), with rows for ids up to 31 (new rows copy a template row);
- every reference to a table is found by the relink's data flow and must be
  classified: a reader (its address remapped, its index arithmetic rewritten
  from 19 or 18 rows to 32) or explicitly excluded (an address that only lands
  inside the table range, such as another table's base minus an offset);
- index arithmetic is analysed as a linear expression over its inputs; the
  multiply-by-row-size chain is rewritten in place (same instruction count).
  Sites the analysis cannot rewrite safely stop the build until handled in
  MANUAL.

    python tools/native_tables.py report [TABLE]   # every reader, its index, the planned edit
"""
import collections, struct, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import relayout as R

ROOT = Path(__file__).resolve().parents[1]
CAPACITY = 32
# Id-major tables keep their row stride, so their capacity only bounds the ids present:
# rows for ids 0..23 (native Frida 19, Hamm 20, Pinky 21, Gas-O 22, Heat (BAG1) 23). The data area
# cannot hold both command tables at 32 rows (2026-10-28); grow this when a new id needs it. Id 23
# (2026-11-02) needed 64 more bytes: VoiceGroup, CharDrawParam and FeverClipCount (24 bytes each)
# moved to the vacated LoadNameVoice slot (80056B2C..80056B73, unused since LoadNameVoice moved).
# Their own old slots stay unused; the widescreen code owns the old WinnerVoiceId/HitReactionClip
# slots (tools/widescreen.py SLOTS), which therefore must stay data-area tables.
# Id 24 (Strike (BAG1), 2026-11-02) needed 120 more bytes with no vacated slot left and the relink
# shift fixed (widescreen and Controller Remap residents are linked at the current shift). A side-
# major table keeps its CAPACITY row stride, but only ids below ID_MAJOR_CAPACITY exist, so the
# last row's tail (ids 25..31) is never read: data-area tables no longer allocate it (TAIL_TRIM).
ID_MAJOR_CAPACITY = 25


class Table:
    def __init__(self, name, old, elem, dims, char_axis, template=0, new_dims=None,
                 module='Main Executable', home=None):
        self.name, self.old, self.elem, self.dims = name, old, elem, tuple(dims)
        self.char_axis = char_axis
        self.module = module       # where the old bytes are (a code module's table moves too)
        self.home = home           # fixed new address (a vacated old table slot), else allocated
        nd = list(dims); nd[char_axis] = ID_MAJOR_CAPACITY if char_axis == 0 else CAPACITY
        self.new_dims = tuple(new_dims or nd)
        self.template = template
        self.size = elem
        for d in self.dims:
            self.size *= d
        self.new_size = elem
        for d in self.new_dims:
            self.new_size *= d
        # TAIL_TRIM (2026-11-02): a data-area table whose character axis is its last axis and has
        # CAPACITY ids allocates only up to id ID_MAJOR_CAPACITY - 1 of its final row; readers keep
        # the CAPACITY stride, and no id at or above ID_MAJOR_CAPACITY exists to read the rest.
        if home is None and char_axis and char_axis == len(self.new_dims) - 1                 and self.new_dims[char_axis] == CAPACITY:
            self.new_size -= (CAPACITY - ID_MAJOR_CAPACITY) * elem
        self.new = None            # assigned by layout()

    def strides(self, dims):
        out = []
        s = self.elem
        for d in reversed(dims):
            out.append(s); s *= d
        return list(reversed(out))

    def remap_offset(self, off):
        """Byte offset in the old table -> byte offset in the new one (rows re-strided)."""
        idx, rem = divmod(off, self.elem)
        coords = []
        for d in reversed(self.dims):
            idx, c = divmod(idx, d); coords.append(c)
        coords = list(reversed(coords))
        if idx:
            raise ValueError(f'{self.name}: offset {off:#x} outside the table')
        return sum(c * s for c, s in zip(coords, self.strides(self.new_dims))) + rem

    def build(self, old_bytes):
        """New table bytes: old rows kept, new character rows copy the template character."""
        out = bytearray(self.new_size)
        n = self.size // self.elem
        for i in range(self.new_size // self.elem):
            coords = []; idx = i
            for d in reversed(self.new_dims):
                idx, c = divmod(idx, d); coords.append(c)
            coords = list(reversed(coords))
            if coords[self.char_axis] >= self.dims[self.char_axis]:
                coords[self.char_axis] = TEMPLATES.get(coords[self.char_axis], self.template)
            src = sum(c * s for c, s in zip(coords, self.strides(self.dims)))
            out[i * self.elem:(i + 1) * self.elem] = old_bytes[src:src + self.elem]
        return finish(self, out)


# Executable tables indexed by character id (notes/native_ids/scope.json).
TABLES = [
    Table('CharOverlay_HandlerA', 0x80052CE0, 4, (2, 19), 1),
    Table('CharOverlay_HandlerB', 0x80052D78, 4, (2, 19), 1),
    Table('CharTexSlots', 0x800548CC, 4, (2, 19), 1),
    Table('CharOverlay_Init', 0x80054964, 4, (2, 19), 1),
    Table('CharOverlay_Setup', 0x800549FC, 4, (2, 19), 1),
    Table('CharOverlay_Event', 0x800565DC, 4, (2, 19), 1),
    Table('CharOverlay_HandlerC', 0x80056674, 4, (2, 18), 1),
    # id-major or one-dimensional: the row size is unchanged, only the base moves.
    # Both command tables are [id][config][side] pointers (readers 80011A9C/80011B00,
    # Game Flow 800992C0.., 8009C70C..); the short one was missed by the first scope scan
    # and made id 21 read the long table's old slot (found 2026-10-28).
    Table('CommandTableShort', 0x8004EDCC, 4, (18, 4, 2), 0),
    Table('CommandTableLong', 0x8004F00C, 4, (18, 4, 2), 0),
    Table('CharDanceBytes', 0x8004F41C, 1, (18, 16), 0),
    Table('BaseCharacter', 0x80052684, 1, (18,), 0),
    Table('VoiceGroup', 0x80052698, 1, (18,), 0, home=0x80056B2C),
    Table('WinnerVoiceId', 0x8005279C, 2, (18,), 0),
    Table('HitReactionClip', 0x800527D0, 1, (18, 2), 0),
    Table('VsNames', 0x800527F4, 4, (19,), 0),
    Table('CharDrawParam', 0x80052C7C, 1, (18,), 0, home=0x80056B48),
    # Result win-pose count and Fever clip count per id (clip = base + rand() % count). Missed by
    # the first scope scan; id 21 read the pad bytes (5 and 6) and could name clips she does not
    # have: a stalled result or a Fever crash at 8002AA90 (found 2026-10-28, CPU LEVEL agent).
    # With id 22 the data area was 8 bytes short (2026-10-29): this table takes the free bytes of
    # the vacated VsNames slot after the PINKY and GAS-O strings (80052808..8005283F).
    Table('WinPoseCount', 0x80052B5C, 1, (18,), 0, home=0x80052808),
    # Id 24 (2026-11-02): three 25-byte tables no longer fit the 72-byte LoadNameVoice slot, so this
    # one moved to the rest of the vacated VsNames slot, after WinPoseCount (80052824..8005283C).
    Table('FeverClipCount', 0x80052B70, 1, (18,), 0, home=0x80052824),
    Table('CharAnimBlock', 0x80056704, 2, (18, 2), 0),
    Table('LoadNameVoice', 0x80056B2C, 2, (18, 2), 0),
    # archive rows per costume and side (2026-10-27, for native ids 19..21). The CE copies of
    # the retail overlay/model tables (80056778, 80056850) hold 4 costumes: Heat 0/1 and
    # Frida 2/3; Hamm's 4/5 come from loader hooks reading past the table. When Frida and
    # Hamm move to native ids, the costume axis goes back to 2.
    Table('CharOverlayRows', 0x800448CC, 2, (4, 2, 18), 2),
    Table('CharModelRows', 0x8003B8BC, 2, (4, 2, 18), 2),
    Table('LoadPortraits', 0x80056990, 2, (2, 18), 1),
    # Game Flow's HUD name-label records [costume][id] x 6 bytes (Hud_DrawNameLabel). The new
    # data area is nearly full, so the table takes the vacated CommandTableLong slot.
    Table('NameLabelRecords', 0x8009EB20, 6, (2, 18), 1, module='Game Flow', home=0x8004F00C),
    # The extended autosave shim at 8002EF70 owns the halfword at 8002EF8A.
    # Keep its instruction intact and relocate the 4x17 backup route bytes.
    # Use the vacated dance-byte table, clear of the remapping input routine,
    # HUD name records and AddedStage_Load at 8004F18C..8004F24B.
    Table('CampaignRoutePristine', 0x8002EF8A, 1, (4, 17), 0,
          new_dims=(4,17), home=0x8004F41C),
]
# Native characters' own archive rows (tools/build_pinky.py writes them). The rows reused are
# byte-identical P2 model copies; ROW_ALIASES points their previous users at the twin they equal
# (the only live reader is CharModelRows; 8004A868 and the retail 80056850 copy have none).
PINKY = 21
PINKY_ROWS = dict(tex1=124, tex2=126, model=128, alt_tex1=140, alt_tex2=142, alt_model=144,
                  fever=148, stage=150, preview=156)
# Gas-O (2026-10-29) takes the next free copies, costume-2 P2 model rows 196..212 (each equal to the
# odd row before it; readers: CharModelRows and the retail 80056850 copy only).
GASO = 22
GASO_ROWS = dict(tex1=196, tex2=198, model=200, alt_tex1=202, alt_tex2=204, alt_model=206,
                 fever=208, stage=210, preview=212)
# Heat (BAG1) (2026-11-02): native id 23 on BAG2 Heat's packages, the next free costume-2 P2 model
# copies 214..230 (each equal to the odd row before it; same readers as Gas-O's). His stage preview
# lives in row 212 with the select variant package (tools/build_heat1.py), so no preview row.
HEAT1 = 23
HEAT1_ROWS = dict(tex1=214, tex2=216, model=220, alt_tex1=222, alt_tex2=224, alt_model=226,
                  fever=228, stage=230)
# Strike (BAG1) (2026-11-02): native id 24 on BAG2 Strike's packages. No plain P2 copy was left, so these
# are the last eight byte-identical rows; every reader of each is pointed at its twin
# (notes/strike1_port/ROW_AUDIT.md). The stage row must be below 256 (the added-stage list stores a byte).
# His stage preview lives in row 212 (select_variants.NAMED_PREVIEWS).
STRIKE1 = 24
STRIKE1_ROWS = dict(tex1=161, tex2=162, model=500, alt_tex1=154, alt_tex2=158, alt_model=410,
                    fever=468, stage=152)
# row -> the row with the same retail bytes. 152/154/158/161/162: read through the moved row tables, so
# finish() rewrites them. 410/468/500: read through tables that are not moved, so they are guarded Studio
# data edits (tools/strike1_studio.py); the entries here record the twin for the asserts.
STRIKE1_TWINS = {152: 151, 154: 153, 158: 157, 161: 89, 162: 90, 410: 320, 468: 409, 500: 499}
ROW_ALIASES = {124: 123, 126: 125, 128: 127, 140: 139, 142: 141, 144: 143, 148: 147, 150: 149, 156: 155,
               **{r: r - 1 for r in GASO_ROWS.values()}, **{r: r - 1 for r in HEAT1_ROWS.values()},
               **STRIKE1_TWINS}
# Code in those rows: (module name, load address, row key, DBI_ child). They are not Studio
# components, so tools/relayout.py adds them to the relinked program itself; without that her
# stage and the Kelly code her overlays keep read pre-relink BSS (2026-10-28: her stage draw
# took a bus error at 801E2A08 through the stage-object pointer 8008A2C8).
# A row key names PINKY_ROWS; an int is the row itself (row_of).
CODE_ROWS = (('Pinky - P1', 0x801CC510, 'tex1', 1), ('Pinky - P2', 0x801D3B64, 'tex2', 0),
             ('Pinky - Alt - P1', 0x801CC510, 'alt_tex1', 1), ('Pinky - Alt - P2', 0x801D3B64, 'alt_tex2', 0),
             ('Pinky - Stage', 0x801DB1B8, 'stage', 0),
             # Gas-O on Bi-O's packages: P1 rows keep a TIM before the DBI_ (child 1), P2 rows do not
             ('Gas-O - P1', 0x801CC510, GASO_ROWS['tex1'], 1), ('Gas-O - P2', 0x801D3B64, GASO_ROWS['tex2'], 0),
             ('Gas-O - Alt - P1', 0x801CC510, GASO_ROWS['alt_tex1'], 1),
             ('Gas-O - Alt - P2', 0x801D3B64, GASO_ROWS['alt_tex2'], 0),
             ('Gas-O - Stage', 0x801DB1B8, GASO_ROWS['stage'], 0),
             # Heat (BAG1) on BAG2 Heat's packages: P1 rows keep a TIM before the DBI_, P2 rows do not
             ('Heat (BAG1) - P1', 0x801CC510, HEAT1_ROWS['tex1'], 1),
             ('Heat (BAG1) - P2', 0x801D3B64, HEAT1_ROWS['tex2'], 0),
             ('Heat (BAG1) - Alt - P1', 0x801CC510, HEAT1_ROWS['alt_tex1'], 1),
             ('Heat (BAG1) - Alt - P2', 0x801D3B64, HEAT1_ROWS['alt_tex2'], 0),
             ('Heat (BAG1) - Stage', 0x801DB1B8, HEAT1_ROWS['stage'], 0),
             # Strike (BAG1) on BAG2 Strike's packages: same child layout as Heat (BAG1)'s
             ('Strike (BAG1) - P1', 0x801CC510, STRIKE1_ROWS['tex1'], 1),
             ('Strike (BAG1) - P2', 0x801D3B64, STRIKE1_ROWS['tex2'], 0),
             ('Strike (BAG1) - Alt - P1', 0x801CC510, STRIKE1_ROWS['alt_tex1'], 1),
             ('Strike (BAG1) - Alt - P2', 0x801D3B64, STRIKE1_ROWS['alt_tex2'], 0),
             ('Strike (BAG1) - Stage', 0x801DB1B8, STRIKE1_ROWS['stage'], 0))


def row_of(key):
    return key if isinstance(key, int) else PINKY_ROWS[key]


def linked_ranges(name, base):
    """Byte ranges of a code row already linked at runtime addresses, which keep their built bytes:
    the overlay C of tools/pinky_overlay.py links against relayout.linked() and the moved tables."""
    if name.endswith('Stage'):
        return []
    if name.startswith('Gas-O'):
        import gaso_overlay as overlay
    elif name.startswith('Heat (BAG1)'):
        import heat1_overlay as overlay
    elif name.startswith('Strike (BAG1)'):
        import strike1_overlay as overlay
    else:
        import pinky_overlay as overlay
    return [(o, o + len(c)) for o, c in overlay.compile_side(base).items()]
# Template character per native id: its rows are copied for every table not overridden.
# Pinky is built on Kelly (id 4) by user request (2026-10-28); other new ids copy Heat.
# Gas-O is built on Bi-O (id 9) by user request (2026-10-29).
# Heat (BAG1) is built on BAG2 Heat (id 0) by user request (2026-11-02): the player picks him as
# Heat's variants 03/04 (select_variants.json), but he is his own character id.
# Strike (BAG1) likewise on BAG2 Strike (id 1), Strike's variants 03/04 (2026-11-02).
TEMPLATES = {PINKY: 4, GASO: 9, HEAT1: 0, STRIKE1: 1}
ALIASED_TABLES = ('CharModelRows', 'CharOverlayRows')
_R = PINKY_ROWS
_G = GASO_ROWS
_H = HEAT1_ROWS
_S = STRIKE1_ROWS
OVERRIDES = {   # table -> {coords: value}; costumes 2/3 exist for Heat's CE costumes only
    'CharOverlayRows': {**{(c, s, PINKY): _R[('alt_' if c == 1 else '') + f'tex{s + 1}']
                           for c in range(4) for s in range(2)},
                        **{(c, s, GASO): _G[('alt_' if c == 1 else '') + f'tex{s + 1}']
                           for c in range(4) for s in range(2)},
                        **{(c, s, HEAT1): _H[('alt_' if c == 1 else '') + f'tex{s + 1}']
                           for c in range(4) for s in range(2)},
                        **{(c, s, STRIKE1): _S[('alt_' if c == 1 else '') + f'tex{s + 1}']
                           for c in range(4) for s in range(2)}},
    'CharModelRows': {**{(c, s, PINKY): _R['alt_model' if c == 1 else 'model']
                         for c in range(4) for s in range(2)},
                      **{(c, s, GASO): _G['alt_model' if c == 1 else 'model']
                         for c in range(4) for s in range(2)},
                      **{(c, s, HEAT1): _H['alt_model' if c == 1 else 'model']
                         for c in range(4) for s in range(2)},
                      **{(c, s, STRIKE1): _S['alt_model' if c == 1 else 'model']
                         for c in range(4) for s in range(2)}},
    # her own SFX bank replaces Kelly's: BAG1 winner voice 0x1604 (table 80054E3C[6]) -> 0x2304;
    # his: BAG1 0x1804 (80054E3C[9]) -> 0x2404 (Bi-O's 0x1909 is Bi-O's voice)
    # BAG1 Heat: 0x1004 (80054E3C[0]) -> 0x2504 (BAG2 Heat's 0x1007 is BAG2 Heat's voice)
    # BAG1 Strike: 0x1207 (80054E3C[1]) -> 0x2607
    'WinnerVoiceId': {(PINKY,): 0x2304, (GASO,): 0x2404, (HEAT1,): 0x2504, (STRIKE1,): 0x2607},
    # victim effect when her attack lands (FUN_80019AE0 reaction id): 3 = the green spinning
    # skulls (HUD sprites 8004F6F8[8], CLUT row 7), a complete native effect no BAG2 id uses;
    # Kelly's 1 is the dizzy chicks. Clip byte [0] stays Kelly's 202.
    'HitReactionClip': {(PINKY, 1): 3,
                        # Gas-O's victim chokes in the jar. BAG1 gives attacker 9 its own victim
                        # state 0x7B (80022564) instead of its table 80054E78: clip 70, a static
                        # choking pose every BAG1 dancer carries (runtime notes/gaso_port/runtime/
                        # bag1_jar/). BAG2 dancers have no such clip; state 0x6C plays slot 70
                        # (80052C00, a pre-song stance otherwise), which gaso_attack.c lends BAG1's
                        # pose clip while his attack runs. Default blend 0x400/+0x100 as BAG1's.
                        # Bi-O's 202 crumpled the victim to the floor (user report 2026-10-29); 0x6A
                        # (the still stance, clip 71) was not BAG1's pose (user report 2026-10-30).
                        (GASO, 0): 0x6C,
                        # Gas-O draws his own victim effect (gas jar, smoke, cough; gaso_attack.c):
                        # 0 = no exe-side effect (as ids 2, 6, 7, 10, 13-15); Bi-O's 1 added stars
                        (GASO, 1): 0},
    # Fever routine row (Fever_LoadStep 800313EC); the second entry (shared row 33) stays Kelly's
    'CharAnimBlock': {(PINKY, 0): _R['fever'], (GASO, 0): _G['fever'], (HEAT1, 0): _H['fever'],
                      (STRIKE1, 0): _S['fever']},
    # name on the Japanese-style name-only VS screen (a plain string, drawn in the game's font)
    'VsNames': {(PINKY,): 0x800527F4, (GASO,): 0x80052800},
    # HUD name label [costume][id] {u, v, w, h, texture slot, 0}: GAS-O (65 pixels) lettered into a
    # free strip of his second model TIM (gaso_assets.LABEL); Bi-O's 45-pixel record is too narrow
    'NameLabelRecords': {**{(c, GASO): bytes((0, 248, 65, 7, 1, 0)) for c in range(2)},
                         # BAG1 Heat: BAG2's retail HEAT label copied into the free bottom strip of his
                         # second model TIM (heat1_assets.label_record(); test_heat1_port checks it)
                         **{(c, HEAT1): bytes((0, 249, 62, 7, 1, 0)) for c in range(2)},
                         # BAG1 Strike: BAG2's retail STRIKE label, same recipe (strike1_assets.label_record())
                         **{(c, STRIKE1): bytes((0, 249, 80, 7, 1, 0)) for c in range(2)}},
    # actor normalisation (Actor_BindData): Bi-O's 98 would draw the boy taller than Heat. BAG1
    # sizes Gas-O 116 against Heat's 128 (table 800558FC); BAG2 draws Heat at 85: 85*116/128 = 77
    # BAG1 sizes Strike 127 against Heat's 128 (800558FC[1]): 85*127/128 = 84; BAG2 Strike's 98 is taller
    'CharDrawParam': {(GASO,): 77, (STRIKE1,): 84},
}
# Strings for new characters, placed in a vacated table slot (VsNames' old home) by
# install_strings at link time.
STRINGS = {0x800527F4: b'PINKY\0\0\0', 0x80052800: b'GAS-O\0\0\0', 0x80052684: bytes(1),   # 80052684: g_AddedStageTrack (tools/added_stages.py)
           0x800527FC: b'\xff\xff'}   # Options DEBUG P1/P2 CPU LEVEL, 0xFF = OFF (tools/options_menus/cpu_level.c)


def install_strings(exe):
    """Write STRINGS into the relinked executable image; each must lie in a vacated slot that no
    table or save instance was given as its new home."""
    import save_block
    homes = [(t.new, t.new_size) for t in TABLES if t.home is not None] + \
            [(s.new, save_block.NEW_SIZE) for s in save_block.INSTANCES]
    for a, data in STRINGS.items():
        if not any(t.home is None and t.module == 'Main Executable' and t.old <= a and
                   a + len(data) <= t.old + t.size for t in TABLES):
            raise ValueError(f'string {data!r}: {a:08X} is not inside a vacated table slot')
        if any(h < a + len(data) and a < h + n for h, n in homes):
            raise ValueError(f'string {data!r}: {a:08X} overlaps a relocated table or save instance')
        at = 0x800 + a - 0x80010000
        exe[at:at + len(data)] = data


def finish(tab, data):
    """Apply row aliases and per-character overrides to a built table."""
    if tab.name == 'CampaignRoutePristine':
        exe=(ROOT/'extracted/USA/SLUS_011.59').read_bytes()
        at=0x800+0x800526AC-0x80010000
        original=exe[at:at+68]
        if bytes(data[2:])!=original[2:] or bytes(data[:2]) not in (original[:2],b'\x6a\xa5'):
            raise ValueError('Campaign backup differs from the reviewed autosave overlap; reconcile it')
        return original
    if tab.name not in ALIASED_TABLES and tab.name not in OVERRIDES:
        return bytes(data)
    out = bytearray(data); fmt = {1: 'B', 2: '<H', 4: '<I'}.get(tab.elem)
    if tab.name in ALIASED_TABLES:
        for i in range(0, len(out), tab.elem):
            v = struct.unpack_from(fmt, out, i)[0]
            struct.pack_into(fmt, out, i, ROW_ALIASES.get(v, v))
    for coords, v in OVERRIDES.get(tab.name, {}).items():
        at = sum(c * s for c, s in zip(coords, tab.strides(tab.new_dims)))
        if isinstance(v, bytes):                   # a whole record (elements of other sizes)
            assert len(v) == tab.elem, (tab.name, coords)
            out[at:at + tab.elem] = v
        else:
            struct.pack_into(fmt, out, at, v)
    return bytes(out)


# Not moved yet: the ending tables 80056808, 800568E0 and 80056910 (ending mode only; added
# characters take the credits-only ending), the retail 80056778/80056850 (no readers left)
# and 8004F6D4, which is indexed by side, not character.

# References into a table's old range that belong to something else.
EXCLUDE = {
    ('Main Executable', 0x8002EF2C): 'secret->stage table 80052E14 indexed by id 12..17 (base - 12)',
    ('Main Executable', 0x8002EF48): 'secret->stage table 80052E14 indexed by id 12..17 (base - 12)',
    ('Main Executable', 0x80038EB0): 'song route reads g_AddedStageTrack 80052684 (tools/added_stages.py)',
    ('Main Executable', 0x80035BF4): 'Xa_ApplyTrackVolume reads g_AddedStageTrack 80052684 (game_flow/c_build/xa_volume.c)',
}

def _sll(rd, rt, sa):
    return rt << 16 | rd << 11 | sa << 6


V0, V1, A3, T6, S0 = 2, 3, 7, 14, 16
FRIDA_STRIDE = 0x240B004C                # addiu t3, zero, 0x4C (side * 19 * 4), multiplied by side

# Hand-checked index rewrites for references the generic chain rewrite cannot handle:
# (module, reference) -> [(address, old word, new word)]. Shared partial products in
# FUN_80030A4C (local side*4 at 0x34(sp), side at 0x64(sp)) and constant multiplies.
MANUAL = {
    # FUN_80030A4C: s0 = ((side*4 + side) * 4 - side) * 4 = 76*side, used by Init and TexSlots
    ('Main Executable', 0x80030C1C): [(0x80030C30, 0x00C78021, _sll(S0, A3, 7)), (0x80030C34, 0x00108080, 0),
                                      (0x80030C38, 0x02078023, 0), (0x80030C3C, 0x00108080, 0)],
    ('Main Executable', 0x80030C60): [],          # reads s0 set at 80030C30
    # Setup[side][10] and Setup[side][14]: v1 = 76*side from side*4 and side
    ('Main Executable', 0x80030F9C): [(0x80030FAC, 0x01AE1821, _sll(V1, T6, 7)), (0x80030FB0, 0x00031880, 0),
                                      (0x80030FB4, 0x006E1823, 0), (0x80030FB8, 0x00031880, 0)],
    ('Main Executable', 0x80031040): [(0x80031050, 0x00C71821, _sll(V1, A3, 7)), (0x80031054, 0x00031880, 0),
                                      (0x80031058, 0x00671823, 0), (0x8003105C, 0x00031880, 0)],
    # Setup[side][id]: v0 = 19*side from side*4 and side, then (+id) * 4
    ('Main Executable', 0x80031380): [(0x80031390, 0x00C71021, _sll(V0, A3, 5)), (0x80031394, 0x00021080, 0),
                                      (0x80031398, 0x00471023, 0)],
    # Match_ReplayReset keeps the Setup base in fp; the index is built ~200 instructions later
    ('Main Executable', 0x80031EB8): [(0x800321B4, 0x00031080, _sll(V0, V1, 5)), (0x800321B8, 0x00431021, 0),
                                      (0x800321BC, 0x00021080, 0), (0x800321C0, 0x00431023, 0)],
    # LoadPortraits: the VS portrait helpers index by id*2 in a CE helper (8004A948 P1,
    # 8004A974 P2); only P2's side offset changes (lhu a0, 0x24(t0) -> 0x40)
    ('Main Executable', 0x80033390): [],
    ('Main Executable', 0x80033400): [(0x8004A978, 0x95040024, 0x95040040)],
    # NameLabelRecords: Hud_DrawNameLabel (Game Flow 80093E00) adds id*6 and a costume offset
    # returned by the CE helper 80041AD8 (t0 = costume). Its costume 0/1 chain t0*108 becomes
    # t0*192 (sll 1, addu, sll 6). The helper's Frida (8004AA24) and Hamm (80041B1C) paths
    # return (own record - table base), so those base references are only retargeted.
    ('Game Flow', 0x80093E00): [],
    ('Main Executable', 0x80041B1C): [(0x80041AF0, 0x000810C0, 0x00081040), (0x80041AF4, 0x00481023, 0x00481021),
                                      (0x80041AF8, 0x00021080, 0x00021180), (0x80041AFC, 0x00481023, 0),
                                      (0x80041B04, 0x00021080, 0)],
    ('Main Executable', 0x8004AA24): [],
}
for _side, _ref, _k in (('P1', 0x801CCBAC, 0x801CCB98), ('P2', 0x801D4200, 0x801D41EC)):
    for _c in ('Green', 'Blue'):        # Frida's camera code multiplies side by the row size
        MANUAL[(f'Frida - {_c} - {_side}', _ref)] = [(_k, FRIDA_STRIDE, 0x240B0080)]


def _i(op, rs, rt, imm):
    return op << 26 | rs << 21 | rt << 16 | (imm & 0xFFFF)


def _beqz(pc, rs, target):
    return _i(4, rs, 0, (target - pc - 4) >> 2)


AT, A1, S1, SP = 1, 5, 17, 29
ADDIU, SLTIU, LUI, LH, LBU, SB, SW = 9, 11, 15, 0x21, 0x24, 0x28, 0x2B


def _addu(rd, rs, rt):
    return rs << 21 | rt << 16 | rd << 11 | 0x21


# "id >= 12 means a secret character" becomes the exact range 12..18 (the secrets and the
# ending host 18, whose index 6 reads the zero after each table, as before), so ids 19+ take
# the default path. Same instruction count as the original code; (module, start) -> (old
# words, new words). Scratch register $at is never live across compiled statements.
RANGE_FIXES = {
    # Actor_BindData: secret-only draw offset table 80052C9C[id - 12]
    ('Main Executable', 0x80029390): (
        [0x92220004, 0x00000000, 0x2C42000C, 0x1440000B, 0x3C038005, 0x3C028005, 0x92230004, 0x24422C9C,
         0x2463FFF4, 0x00031840, 0x00621821, 0x84640000, 0x00000000, 0xAFA40014, 0x3C038005],
        [_i(LBU, S1, V0, 4), 0, _i(ADDIU, V0, V0, -12), _i(SLTIU, V0, AT, 7),
         _beqz(0x800293A0, AT, 0x800293CC), _i(LUI, 0, V1, 0x8005),
         _i(LUI, 0, AT, 0x8005), _i(ADDIU, AT, AT, 0x2C9C), _sll(V0, V0, 1), _addu(AT, AT, V0),
         _i(LH, AT, 4, 0), 0, _i(SW, SP, 4, 0x14), 0, 0x3C038005]),
    # Game Flow: secret -> stage table 80052E14[id - 12] (v0 = id)
    ('Game Flow', 0x8009D960): (
        [0x2C42000C, 0x14400007, 0x3C028005, 0x90A3A308, 0x24422E14, 0x00621821, 0x9064FFF4, 0x00000000,
         0xA0A4A308],
        [_i(ADDIU, V0, V1, -12), _i(SLTIU, V1, V1, 7), _beqz(0x8009D968, V1, 0x8009D984),
         _i(LUI, 0, V1, 0x8005), _i(ADDIU, V1, V1, 0x2E14), _addu(V1, V1, V0), _i(LBU, V1, 4, -12), 0,
         _i(SB, A1, 4, -0x5CF8)]),
    # Mode 1: the same lookup (v1 = id)
    ('Mode 1', 0x80091CF0): (
        [0x2C63000C, 0x14600009, 0x00002021, 0x3C028005, 0x90A3A308, 0x24422E14, 0x00621821, 0x9064FFF4,
         0x00000000, 0xA0A4A308, 0x00002021],
        [_i(ADDIU, V1, V0, -12), _i(SLTIU, V0, V0, 7), _beqz(0x80091CF8, V0, 0x80091D1C), 0x00002021,
         _i(LUI, 0, V0, 0x8005), _i(ADDIU, V0, V0, 0x2E14), _addu(V1, V1, V0), _i(LBU, V1, 4, -12), 0,
         _i(SB, A1, 4, -0x5CF8), 0x00002021]),
}


def apply_range_fixes(prog):
    """Install RANGE_FIXES in the program's words before its references are traced."""
    for (name, start), (old, new) in RANGE_FIXES.items():
        assert len(old) == len(new), (name, hex(start))
        mod = next((m for m in prog.mods if m.name == name), None)
        if mod is None:
            continue                     # a partial program (one module) does not need it
        i = (start - mod.base) // 4
        if mod.W[i:i + len(old)] == new:
            continue
        if mod.W[i:i + len(old)] != old:
            raise ValueError(f'{name} {start:08X}: range fix expects different code')
        mod.W[i:i + len(old)] = new


# Other initialised data placed in the new data area after the tables (name -> bytes); its owner
# writes the bytes at link time and links against reserved(name).
# GasoValues (2026-11-02): Gas-O's 14 added-stage host values (tools/added_stages.py) moved here from
# the vacated CharDanceBytes slot, so the added-stage list there can grow to 8 entries (Strike (BAG1)).
RESERVED = (('GasoValues', 56),)
_reserved = {}


def layout():
    """Assign each table its place in the new data area (8-byte aligned), or its fixed home in a
    vacated table slot, then the RESERVED blocks."""
    off = 0
    for t in TABLES:
        if t.home is not None:
            t.new = t.home
            hole = next((h for h in TABLES if h.home is None and h.old <= t.home
                         and t.home + t.new_size <= h.old + h.size), None)
            if hole is None:
                raise ValueError(f'{t.name}: home {t.home:08X} is not inside a vacated table slot')
            continue
        t.new = R.BSS_START + off
        off += (t.new_size + 7) & ~7
    for name, size in RESERVED:
        _reserved[name] = R.BSS_START + off
        off += (size + 7) & ~7
    if off > R.SHIFT:
        raise ValueError(f'tables need {off} bytes; the new data area has {R.SHIFT}')
    return off


def reserved(name):
    """Address of a RESERVED block in the new data area."""
    layout()
    return _reserved[name]


def table_at(address, mod=None, prog=None):
    """The table containing address, as seen from code module mod. A code module's table is
    only visible to its own module and to modules that can be in RAM with it; a module
    loaded over it (same addresses) means its own data."""
    for t in TABLES:
        if t.old <= address < t.old + t.size:
            if mod is not None and t.module != 'Main Executable' and mod.name != t.module:
                home = next(x for x in prog.mods if x.name == t.module)
                if mod.base < home.end and home.base < mod.end:
                    continue
            return t
    return None


# ---- linear index analysis -------------------------------------------------------------

def _defs_back(W, j, reg, lo):
    """Index of the last instruction before j (and >= lo) that writes reg, or None."""
    for k in range(j - 1, lo - 1, -1):
        if R.dest_reg(W[k]) == reg:
            # a write in a branch delay slot still executes on both paths
            return k
    return None


def expr(W, j, reg, lo, depth=0):
    """Value of reg just before instruction j as {leaf: coefficient}, plus the instructions used.

    Leaves are ('in', reg) for values from before the window, or ('def', k) for a
    non-linear definition at k. Returns (terms, instrs) where instrs maps each linear
    instruction index to the terms it computed."""
    if reg == 0:
        return {}, {}
    k = _defs_back(W, j, reg, lo)
    if k is None or depth > 24:
        return {('in', reg): 1}, {}
    w = W[k]; op = w >> 26; s = (w >> 21) & 31; t = (w >> 16) & 31; sa = (w >> 6) & 31; f = w & 0x3F
    used = {}
    def sub(r):
        e, u = expr(W, k, r, lo, depth + 1); used.update(u); return e
    def lin(*parts):
        out = collections.Counter()
        for c, e in parts:
            for leaf, v in e.items():
                out[leaf] += c * v
        return {a: b for a, b in out.items() if b}
    if op == 0 and f == 0 and w:                       # sll
        e = lin((1 << sa, sub(t)))
    elif op == 0 and f in (0x20, 0x21):                # addu
        e = lin((1, sub(s)), (1, sub(t)))
    elif op == 0 and f in (0x22, 0x23):                # subu
        e = lin((1, sub(s)), (-1, sub(t)))
    elif op == 0 and f == 0x25 and (s == 0 or t == 0):  # or rd, rs, zero: move
        e = sub(s or t)
    elif op == 0x09:                                   # addiu
        e = lin((1, sub(s)), (R.s16(w & 0xFFFF), {('const',): 1}))
    else:
        return {('def', k): 1}, {}
    used[k] = e
    return e, used


def index_site(prog, m, j, kind, table):
    """For a reference at (m, j) to table: the instruction that adds the index, the index register
    and its expression. Returns dict or None."""
    W = prog.mods[m].W
    w = W[j]
    if kind == 'addiu':
        base = (w >> 16) & 31
        # forward: first addu that combines the base register with another register
        for k in range(j + 1, min(j + 48, len(W))):
            x = W[k]
            if x >> 26 == 0 and x & 0x3F in (0x20, 0x21) and base in ((x >> 21) & 31, (x >> 16) & 31):
                other = (x >> 16) & 31 if (x >> 21) & 31 == base else (x >> 21) & 31
                e, used = expr(W, k, other, max(0, k - 48))
                return dict(add=k, index_reg=other, terms=e, used=used, base_reg=base,
                            result=(x >> 11) & 31)
            if R.dest_reg(x) == base:
                break
        return None
    # mem consumer: the base register is lui-high + index, added before j
    basereg = (w >> 21) & 31
    for k in range(j - 1, max(j - 24, -1), -1):
        x = W[k]
        if R.dest_reg(x) == basereg:
            if x >> 26 == 0 and x & 0x3F in (0x20, 0x21):
                a, b = (x >> 21) & 31, (x >> 16) & 31
                # the lui operand is the one defined by a lui
                for hi, other in ((a, b), (b, a)):
                    d = _defs_back(W, k, hi, max(0, k - 32))
                    if d is not None and W[d] >> 26 == 0x0F:
                        e, used = expr(W, k, other, max(0, k - 48))
                        return dict(add=k, index_reg=other, terms=e, used=used, base_reg=hi, result=basereg)
            return None
    return None


def plan_site(table, site):
    """Rewrite the row-stride chain of a table read. Returns list of (index, new word) or a reason."""
    row_bytes = table.strides(table.dims)[0] if table.char_axis == 1 else None
    terms = site['terms']
    rows = table.dims[1] if table.char_axis == 1 else None
    want = table.elem * rows                       # bytes per side row (e.g. 76)
    leaves = [l for l, c in terms.items() if c % want == 0 and l != ('const',)]
    side = [l for l in leaves if terms[l] in (want, -want)]
    if len(side) != 1:
        return f'no single side*{want} term in {terms}'
    leaf = side[0]
    new_coef = table.elem * table.new_dims[1]
    # instructions whose value is a pure multiple of the side leaf
    chain = sorted(k for k, e in site['used'].items() if set(e) == {leaf} and e[leaf] != 1)
    if not chain:
        return 'side term has no arithmetic chain'
    used = site['used']
    top = max(chain)                               # the last step yields the side term
    top_coef = used[top][leaf]
    if top_coef * new_coef % want:
        return f'side coefficient {top_coef} does not scale'
    new_top = top_coef * new_coef // want
    shift = new_top.bit_length() - 1
    if new_top != 1 << shift:
        return f'new coefficient {new_top} is not a power of two'
    return dict(leaf=leaf, chain=chain, top=top, top_coef=top_coef, new_top=new_top, shift=shift)


def plan_site_nd(table, site):
    """Row-stride rewrites for a [..][..][id] table (character axis last): every outer axis whose
    stride changes needs one index term with exactly the old stride, computed by a multiply chain.
    An axis with no term is selected by a load offset (offset_edits). Returns a list of plans
    (as plan_site) or a reason."""
    old, new = table.strides(table.dims), table.strides(table.new_dims)
    terms = site['terms']
    if terms.get(('const',)):
        return f'constant index term in {terms}'
    plans = []
    for axis in range(table.char_axis):
        if old[axis] == new[axis]:
            continue
        leaves = [l for l, c in terms.items() if c == old[axis]]
        if not leaves:
            continue
        if len(leaves) != 1:
            return f'several x{old[axis]} terms in {terms}'
        leaf = leaves[0]
        chain = sorted(k for k, e in site['used'].items() if set(e) == {leaf} and e[leaf] != 1)
        if not chain:
            return f'x{old[axis]} term has no arithmetic chain'
        top = max(chain)
        top_coef = site['used'][top][leaf]
        if top_coef != old[axis]:
            return f'chain for axis {axis} ends at x{top_coef}'
        shift = new[axis].bit_length() - 1
        if new[axis] != 1 << shift:
            return f'new stride {new[axis]} is not a power of two'
        plans.append(dict(leaf=leaf, chain=chain, top=top, top_coef=top_coef, new_top=new[axis], shift=shift))
    return plans


def offset_edits(prog, m, site, table):
    """Loads/stores through the indexed address whose offset reaches another row (e.g. +0x4C
    for the second side) get the offset of that element in the new layout."""
    W = prog.mods[m].W; r = site['result']; out = []
    row = table.strides(table.dims)[table.char_axis - 1]     # bytes of one character row
    for k in range(site['add'] + 1, min(site['add'] + 24, len(W))):
        x = W[k]; op = x >> 26
        if op in R.LOADS | R.STORES and (x >> 21) & 31 == r:
            o = R.s16(x & 0xFFFF)
            if o >= row:
                n = table.remap_offset(o)
                out.append((k, (x & 0xFFFF0000) | n))
        if R.dest_reg(x) == r or R.is_transfer(x):
            break
    return out


def chain_edits(prog, m, plan):
    """Replace the side-multiply chain by one shift into the same register; the rest become nops."""
    W = prog.mods[m].W; chain = plan['chain']
    dests = {R.dest_reg(W[k]) for k in chain}
    if len(dests) != 1:
        return 'chain writes several registers'
    d = dests.pop(); first = chain[0]
    w = W[first]
    if w >> 26 != 0 or w & 0x3F != 0:
        return 'chain does not start with a shift'
    src = (w >> 16) & 31
    for k in range(first + 1, plan['top'] + 1):
        if k in chain:
            continue
        if any(r == d for r, role in R.source_regs(W[k])) or R.dest_reg(W[k]) == src or R.is_transfer(W[k]):
            return 'chain interleaved with uses of its register'
    edits = [(first, _sll(d, src, plan['shift']))] + [(k, 0) for k in chain if k != first]
    return edits


def plan(prog, flows):
    """readers {(m, j): table}, edits [(m, index, old word, new word)], problems [text]."""
    layout()
    readers, edits, problems = {}, [], []
    byname = {mod.name: i for i, mod in enumerate(prog.mods)}
    done = set()
    for f in flows:
        for (m, j), (k, lo) in f.consumers.items():
            tg = R.target(f, k, lo); t = table_at(tg, prog.mods[m], prog)
            if t is None or (m, j) in done:
                continue
            done.add((m, j)); mod = prog.mods[m]; at = mod.base + 4 * j
            if (mod.name, at) in EXCLUDE:
                continue
            readers[(m, j)] = t
            if t.char_axis == 0:
                continue                                  # id-major: rows keep their size
            if (mod.name, at) in MANUAL:
                for a, old, new in MANUAL[(mod.name, at)]:
                    i = (a - mod.base) // 4
                    if mod.W[i] != old:
                        problems.append(f'{mod.name} {a:08X}: expected {old:08X}, found {mod.W[i]:08X}')
                    edits.append((m, i, old, new))
                continue
            site = index_site(prog, m, j, k, t)
            if site is None:
                problems.append(f'{mod.name} {at:08X}: no index found for {t.name}'); continue
            for i, new in offset_edits(prog, m, site, t):
                edits.append((m, i, mod.W[i], new))
            if len(t.dims) > 2:
                ps = plan_site_nd(t, site)
                if isinstance(ps, str):
                    problems.append(f'{mod.name} {at:08X}: {ps}'); continue
                for p in ps:
                    e = chain_edits(prog, m, p)
                    if isinstance(e, str):
                        problems.append(f'{mod.name} {at:08X}: {e}'); break
                    edits += [(m, i, mod.W[i], new) for i, new in e]
                continue
            if set(site['terms']) <= {('const',)} or site['terms'] == {l: c for l, c in site['terms'].items()
                                                                       if c == t.elem or l == ('const',)}:
                continue                                  # index by id only; side by load offset
            p = plan_site(t, site)
            if isinstance(p, str):
                problems.append(f'{mod.name} {at:08X}: {p}'); continue
            e = chain_edits(prog, m, p)
            if isinstance(e, str):
                problems.append(f'{mod.name} {at:08X}: {e}'); continue
            edits += [(m, i, mod.W[i], new) for i, new in e]
    for mod in prog.mods:
        for i, w in enumerate(mod.W):
            if table_at(w, mod, prog):
                problems.append(f'{mod.name} {mod.base + 4 * i:08X}: pointer word {w:08X} into '
                                f'{table_at(w, mod, prog).name}')
    # one edit per word
    seen = {}
    for m, i, old, new in edits:
        if seen.setdefault((m, i), new) != new:
            problems.append(f'{prog.mods[m].name} {prog.mods[m].base + 4 * i:08X}: conflicting edits')
    return readers, edits, problems


def report(name=None):
    import ce_paths
    P = {n: ce_paths.CANDIDATE / 'prelink' / n for n in ('SLUS_011.59', 'BUST2.BIN')}
    manifest, files, mods = R.load(P)
    prog = R.Program(mods); flows = R.all_flows(prog)
    layout()
    stats = collections.Counter()
    for t in TABLES:
        if name and t.name != name:
            continue
        print(f'==== {t.name} {t.old:08X} {t.dims} -> {t.new_dims} at {t.new:08X}')
        seen = set()
        for f in flows:
            for (m, j), (k, lo) in f.consumers.items():
                tg = R.target(f, k, lo)
                if not (t.old <= tg < t.old + t.size) or (m, j) in seen:
                    continue
                seen.add((m, j)); mod = prog.mods[m]; at = mod.base + 4 * j
                if (mod.name, at) in EXCLUDE:
                    stats['excluded'] += 1; continue
                site = index_site(prog, m, j, k, t)
                if site is None:
                    print(f'  {mod.name[:26]:26} {at:08X} {k:5} +{tg - t.old:<4} NO INDEX'); stats['no index'] += 1
                    continue
                p = plan_site(t, site)
                if isinstance(p, str):
                    print(f'  {mod.name[:26]:26} {at:08X} {k:5} +{tg - t.old:<4} {p}'); stats['unplanned'] += 1
                else:
                    stats['planned'] += 1
                    if name:
                        print(f'  {mod.name[:26]:26} {at:08X} ok top {mod.base + 4 * p["top"]:08X} x{p["top_coef"]}->{p["new_top"]}')
    print(dict(stats))


if __name__ == '__main__':
    if sys.argv[1:2] == ['report']:
        report(sys.argv[2] if len(sys.argv) > 2 else None)
    else:
        print(__doc__)
