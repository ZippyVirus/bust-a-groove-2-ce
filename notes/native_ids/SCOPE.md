# Native character ids: scope (2026-10-26)

Goal (user): new characters and features are built as if the original
developers added them: no hooks into spare code, real character ids.
Background and plan: `notes/NATIVE_CHARACTER_IDS.txt`. Data: `scope.json`,
produced read-only by `python tools/roster_scope.py` from the current
candidate (all 119 mapped code modules, CE additions included).

## Findings

- **The host is a character.** James Suneoka is id 18: the [2][19] code tables,
  texture-descriptor table and VS-name table include him; the 18-wide tables
  (commands, voices, attacks, select) do not. New ids start at 19.
- **Id byte.** `costume << 5 | id`: ids 0-31, costumes 0-7. Capacity 32 is the
  engine's own limit.
- **Character tables:** 50 found, 778 references. 32 in the executable
  (~173 bytes per extra character, ~5.5 KB at capacity 32 versus ~3.2 KB now),
  5 in the ending module, 2 in game flow, 11 in character select (most already
  moved to the 24-object Select Extension C tables).
- **Strides.** Readers multiply by 18, 19, 36, 72 or 152. At capacity 32 every
  stride is a power of two (one shift), so each reader can be edited in place:
  the edited code is never longer than the original. No code has to move.
- **No small-data model.** Only data words decode as $gp accesses; every
  address is an instruction pair, a jump target or a 32-bit pointer.
- **Id-specific behaviour.** Character exceptions (Shorty 5, Pander 6,
  Kitty-N 7, Capoeira 10, Michael Doi 15) leave new ids on default paths. The
  "id >= 12 means secret" logic must become an exact range (12..17):
  secret->base `80052684`, secret->stage `80052E14`, secret offsets
  `80052C9C`, ending host model clamp (`800568E0`, `800343B0`), the ending
  module's clamps, opponent table `800527C0` (indexed by base opponent).
- **Space in the executable** (image `80010000..8005E800`, globals follow
  directly, so the image keeps its size):
  - unused retail functions still untouched: ~3.0 KB (largest 448 B);
  - unused functions already holding CE hooks: ~6.2 KB, of which the
    Frida/Hamm identity hooks are retired by this work;
  - the old table slots once their tables move: ~3.2 KB.
  The largest table at capacity 32 (commands, `8004F00C`) needs 1 KB
  contiguous: available only after retiring hooks or by grouping freed areas.
- **Code modules** load at fixed addresses with their working memory directly
  after, so their tables must grow inside dead space of the same module.
- **Save data** (0x84-byte block `8004F650`) has fixed per-character slots:
  unlock flags, cleared flags [18], Dance View flags, ranking 6x12. Native new
  characters need their own slots. Extending the block changes the memory-card
  format (existing saves need migration); unused bytes +0x35/+0x36 exist.

## Space, measured (pass 2)

The earlier space estimate was too high. Measured against the candidate:

- Retail dead code still untouched and unreferenced: **1,172 bytes** in 13
  pieces (largest 448 B at `8004B52C`). Every other dead region now holds CE
  code, mostly the Frida/Hamm port hooks (`tools/hamm_studio.py`,
  `notes/hamm_port/*`, character-select externals).
- Zero runs inside the image (`800576C8`, 4200 B; `80056D00`, 1036 B) are
  live buffers, not slack.
- BSS (`8005E2E0..8008F6C0`, cleared by the entry point `80038270`) has no
  clean slack. Runs that stayed zero across title, select and a full match are
  sparsely used arrays. For example, `8008BD00..8008D300` is the 44-byte x 128
  CD directory cache. Growing the image means moving the BSS and every module
  linked at `8008F6C0`: a memory-map change, not a table edit.
- Table needs (executable, 23 growable tables, 2,806 B now):
  capacity 24 = 3,672 B (+866 B; fits the vacated slots plus the untouched dead code);
  capacity 32 = 4,896 B (+2,090 B; only after the Frida/Hamm hooks are retired).
- Strides at capacity 24 keep every reader's instruction count:
  x18 -> x24, x19 -> x24, x36 -> x48 and x72 -> x96 are each sll/addu/sll.
  At capacity 32 they become one shift.

Plan revision (user, 2026-10-26): do the full memory-map re-layout now
instead of a capacity-24 interim. `RELAYOUT.md` gives 5,280 bytes of new
initialised data at `8005E2E0` by relinking the BSS above a trimmed libcd
directory cache. That covers the capacity-32 tables (4,896 B) as the
developers' linker would place them.

## Save block (user decision 2026-10-26: extend, with card migration)

- The block is 0x84 bytes at `8004F650`. The save state machine
  (`80024380..80026F00`, state at `80060A32..80060A3D`) works as follows.
- Loading merges the card copy at `80060900` into RAM with fixed loops:
  unlock flags +0x17 x8, cleared +0x1F x18, route cleared +0x31 x4. It then
  copies the 6 x 12 ranking rows from +0x38, and sets +0x80 = 1.
- Saving copies 0x80 bytes (8 x 16) from `8004F650` to the card write
  buffer `80191B60`.
- The table after the block (`8004F6D4`, [18] u16) moves with the capacity
  work, so the block can grow in place to 0xA8 bytes. That is room for
  cleared[24] and unlocks for the new ids, done the developer way: array
  lengths grow and the later fields' offsets shift.
- Migration: a card whose block lacks the new version marker loads through
  the old layout and is rewritten in the new one on the next save.

## Strategy

Move each character table whole to a larger home at capacity 32 and edit the
original readers in place (address and power-of-two stride). This yields the
structure a developer build would have, without code jumps. Tables in code
modules grow in their own module. Then:

1. Executable tables to capacity 32; exact secret ranges; verify all 18 native
   characters, the host and every mode by cold boot.
2. Frida -> id 19, Hamm -> id 20: their rows in every table (code module,
   textures, models, portraits, names, voices, commands, Fever, endings, CPU,
   select). Retire their Heat-costume hooks, the 4-costume tables and the
   Heat-mirror exception. Costumes return to 0/1.
3. Stages 13/14 as native stage ids (stage table and 11 stage-indexed tables),
   retiring the host-stage-0 loader hooks.
4. Save data for ids 19+ (decision below).
5. One registry generates every row, so later ports add data, not hooks.

## Decisions needed

- Save format: extend the save block (native, needs a card migration for
  existing saves) or keep the size and use spare bytes for new characters'
  flags.
- Coordination: the work changes tables and readers that the other agent's
  recent edits also touch (e.g. `8002DB10` mirror exception, select fixups).
  Only one agent should edit Studio while it runs.
