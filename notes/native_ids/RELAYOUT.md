# Global-data relink (memory-map re-layout), 2026-10-26

Goal (user, 2026-10-26): do the full memory-map re-layout now, so native
character tables (and later ports) have room, as a rebuilt executable would.

## Why the executable had no room

- RAM above the executable is fully used during play: a canary fill of
  `8008F6C0..801FE000` at the entry point was overwritten almost everywhere
  after title, select and one match (only 248 bytes untouched).
- The executable image (`80010000..8005E2E0` initialised data) has about
  1.2 KB of unused retail code left; CE hooks use the rest.
- Its BSS (`8005E2E0..8008F6C0`, cleared by the entry code at `80038270`)
  ends where the game-mode modules are linked, so it cannot simply grow.

## The slack: libcd's directory cache

`8008BCF8` holds 128 x 44-byte directory records (PsyQ libcd path table,
filled by `800412C4`, searched by `80041588`). The disc has 2 directories
(root and `XA`). The relink keeps 8 records and moves every BSS object below
the cache up by `SHIFT` = 0x14A0 (5,280) bytes. The image grows by that much
(header `t_size` 0x4E800 -> 0x4F800), and the new initialised-data area is
`8005E2E0..8005F780`, the home for the larger character tables and the
extended save block. Overlays and every module above `8008F6C0` stay put.

## Tools

- `python tools/relayout.py scan` checks completeness without changing
  anything (report: `notes/native_ids/relayout_scan.json`).
- `python tools/relayout.py apply IN OUT` relinks a built candidate's
  `SLUS_011.59` and `BUST2.BIN` (every manifest component, packed payloads
  repacked) into `OUT/files`.
- `python tools/relayout_diff.py run NAME CUE [frames]` and
  `compare REF NEW frame`: a frame-timed cold boot of both discs, with RAM
  compared through the address map. The reference disc's executable is padded
  to the same size.

### How references are found

Data flow from every `lui` with an upper half in range, over the whole
program (all 119 code modules at once):

- Followed: branches, delay slots, jump tables (`jr` through a
  `lui/addiu/addu/lw` table with an `sltiu` bound), `j` into another module
  when the target code jumps back (CE hooks), tail calls to function entries,
  frame spills and reloads (`sp`/`fp`), `addu` index arithmetic, and `or rd,
  rs, zero` moves.
- Calls: registers the callee writes are dropped. The callee is read directly
  up to `jr ra`, so hand-written CE helpers that preserve temporaries are
  modelled. BIOS stubs and tail jumps follow the ABI.
- Values passed implicitly: CE hooks read caller temporaries. For example,
  `8002D944` reads g_StageId through the caller's `v1`. Temporaries and
  arguments are followed into the callee.
- Each `lui` and all its uses get one new upper half; luis that share a use
  are grouped. A group that cannot keep a common upper half stops the relink.
- 32-bit words in the moved range are shifted, apart from 7 reviewed
  image-data words (`NOT_POINTERS`).
- The three `slti ..., 0x80` directory-slot limits become 8.

Result on the current candidate: 9,648 groups, 12,860 uses, 0 unexplained,
about 12,900 words changed.

### Source changes the relink needed

The compiler may share one `lui` between a moved BSS global and an unmoved
data table. After the shift, no single upper half reaches both. Fixed at the
source, as a linked build would be:

- `decomp/hamm/hamm_burger.c`: game globals are linker symbols
  (`tools/hamm_burger.py GLOBALS`); reinstalled in Studio.
- CE C: `export_decomp.LINKED_GLOBALS` (g_RouteIndex, g_RouteNode,
  g_RouteNodeState) are emitted as `extern ... /* @0xADDR */`. The same goes
  for `bag2_select_externals.h`. `ce_c_functions.marker_bindings` binds the
  markers (kind `global`). Turning every global into a symbol made two in-place
  functions exceed their slots, so only conflicting globals are linked.
  `relayout.py` names any new conflict ("no common upper half").

## Verification so far

Frame-timed cold boots of the padded reference and the relinked disc (input:
skip intro, 1P, default picks), compared at frames 600-9000:

- Up to frame ~2600 (boot, title, select, loading Stage 1), RAM agrees through
  the map. That covers ~8,500 shifted pointers and all relinked code copies.
  The only leftovers are ±1 timer values, upper-half-only values on stacks,
  compressed-stream bytes, image data, and one stack word made of two
  halfwords.
- The relinked match is correct: Strike's stage, both dancers, scoring and
  CPU play. Two bugs found by this test were fixed: the missed hook use above,
  and a false use in a burger callee.
- After ~2600 the runs drift by a frame (timer and animation counters ±1).
  The relinked entry clears 5,280 fewer BSS bytes, which shifts CPU timing
  against the CD. This is not a reference error; a reference error shows up
  as wrong content (wrong stage, missing dancers).

## In the candidate build (2026-10-26)

`tools/build.py` runs `relayout.apply` as the final link step: after the
Ghidra edits, before mkpsxiso. Studio keeps the old addresses as its logical
layout. The unrelinked files are kept in `BAG2_build/candidate/prelink/`:

- The port and integration tests read them (they check instruction bytes at
  Studio addresses).
- `check_port_compatibility.check_relink` verifies that `files/` is exactly
  their relink.
- Test harnesses that read globals use `relayout.linked(address, exe)`.
  `notes/hamm_port/fix_20261024/hamm_input.py` uses `rval` for runtime
  pointers, which are already relinked.

Cold-boot tests of the relinked candidate (DuckStation MCP), all passing:

| Mode | Result |
| --- | --- |
| Boot, memory card load | Save block holds the completed card's flags |
| 1P campaign, Frida vs Comet | Comet's stage, both dancers, full match, game over, demo |
| 1P campaign, Hamm vs Hiro (input harness) | Two burger throws: attack events 1 and 2 at beats 36 and 72; Hiro flattened (Y squash 0) and restored; scores 7690 to 3110 |
| 1P campaign, Michael Doi vs Hiro | Match loads |
| Practice, Hamm | Stage picker; Heat stage; Ready |
| Dance View, Hamm | Hamm stage animated; pause menu; quit to title |
| Options | Tweaks (packed CE page) and Debug render |
| Memory card | Save OK; Load OK restores a cleared unlock byte (+0x17); card file identical to the backup afterwards |
| Ending viewer | Hamm credits ending; Heat's full ending (host intro, then ending movie) |
| VS game type via Debug Stage Select, Frida vs Hamm | Heat stage, both dancers, CPU scoring |

Limitations:

- The title "2 player game" was not tested: DuckStation has no controller in
  port 2, and MCP cannot add one. VS selection and VS loading were covered
  through Debug Stage Select (game type 2).
- Practice and stage select show Heat's art for Hamm. The prelink build shows
  the same, so this is not a relink regression.
- The card backup is at `notes/native_ids/BAG2CE_card_before_relink_20261026.mcd`.

## Character tables at capacity 32 (2026-10-26)

`tools/native_tables.py` (run by the relink) moves 17 executable tables into
the new data area. They take 3,936 of its 5,280 bytes:

| Table | Old | Layout | New |
| --- | --- | --- | --- |
| CharOverlay_HandlerA | 80052CE0 | [2][19] -> [2][32] fnptr | 8005E2E0 |
| CharOverlay_HandlerB | 80052D78 | [2][19] -> [2][32] | 8005E3E0 |
| CharTexSlots | 800548CC | [2][19] -> [2][32] ptr | 8005E4E0 |
| CharOverlay_Init | 80054964 | [2][19] -> [2][32] | 8005E5E0 |
| CharOverlay_Setup | 800549FC | [2][19] -> [2][32] | 8005E6E0 |
| CharOverlay_Event | 800565DC | [2][19] -> [2][32] | 8005E7E0 |
| CharOverlay_HandlerC | 80056674 | [2][18] -> [2][32] | 8005E8E0 |
| CommandTableLong | 8004F00C | [18][4][2] -> [32][4][2] | 8005E9E0 |
| CharDanceBytes | 8004F41C | [18][16] -> [32][16] | 8005EDE0 |
| BaseCharacter, VoiceGroup | 80052684, 80052698 | [18] -> [32] | 8005EFE0, 8005F000 |
| WinnerVoiceId | 8005279C | [18] u16 -> [32] | 8005F020 |
| HitReactionClip | 800527D0 | [18][2] -> [32][2] | 8005F060 |
| VsNames | 800527F4 | [19] -> [32] char* | 8005F0A0 |
| CharDrawParam | 80052C7C | [18] -> [32] | 8005F120 |
| CharAnimBlock, LoadNameVoice | 80056704, 80056B2C | [18][2] u16 -> [32][2] | 8005F140, 8005F1C0 |

How the move works:

- **New rows:** rows for new ids copy Heat's row. A port registry will
  replace them with real rows.
- **Every reference is classified.** It is either a reader (retargeted) or
  listed in `EXCLUDE`. For example, 8002EF2C/48 read the secret-to-stage
  table at 80052E14 as `0x80052E08 + id`, which only falls inside the
  80052D78 range by coincidence. Unclassified references stop the build.
- **Index rewrites, side-major tables:** each read's index is analysed as a
  linear expression over its inputs. The side × 19 (or ×18) multiply chain
  becomes a single shift with the same instruction count. Load offsets that
  reach the other side's row (0x4C) become 0x80.
- **Hand plans (`MANUAL`):** shared partial products in FUN_80030A4C and
  Match_ReplayReset, and Frida's camera code, which multiplies by the
  constant 0x4C.
- **Scale:** 669 readers and 3,212 instruction edits, most of them in the
  character modules' CharTexSlots reads.

Not moved yet, because the Frida/Hamm costume hooks extend these tables:

- 80056778, 80056808, 80056850, 80056910 and 80056990;
- the CE table at 8003B8BC.

They move when Frida and Hamm switch to native ids. 8004F6D4 is indexed by
side, not character, so it stays.

Verification:

- Frame-timed RAM comparison against the prelink build: identical to the
  relink-only result (same counts at frames 1500, 2400 and 3000).
- Cold boots of the candidate:
  - Frida campaign match through game over;
  - Hamm campaign with the input harness: two burger throws, flatten and
    restore, events at the same beats as before;
  - Practice and Dance View with Hamm;
  - Heat's ending and Hamm's credits ending;
  - Frida vs Hamm VS-type match via Debug Stage Select;
  - card load flags, save OK, and load restoring a cleared flag. The card is
    unchanged on disk.

## Not done yet

- Costume-indexed tables (above), then Frida -> id 19 and Hamm -> id 20.
- Extend the save block (`8004F650`) with a card migration.
- Tables inside code modules (Game Flow, Stage Play endings, Character Select).

## Archive-row tables and exact secret ranges (2026-10-27, Pinky groundwork)

Done in a separate copy of the project (`.claude/worktrees/...`, see
`notes/pinky_port/PORTING_LOG.md`), built with the same tools.

- Three more tables move to the new data area (5,088 of 5,280 bytes now used):
  | Table | Old | Layout | New |
  | --- | --- | --- | --- |
  | CharOverlayRows (CE copy of 80056778) | 800448CC | [4 cost][2 side][18] -> [4][2][32] u16 | 8005F240 |
  | CharModelRows (CE copy of 80056850) | 8003B8BC | [4][2][18] -> [4][2][32] | 8005F440 |
  | LoadPortraits | 80056990 | [2][18] -> [2][32] | 8005F640 |
- The costume axis stays 4 (Heat 0/1, Frida 2/3) until Frida and Hamm get native
  ids; Hamm's 4/5 rows come from his loader hooks (80047DDC..), which read past the
  table and replace the row, as before.
- `relayout.TABLE_HI` adds the luis of 0x8003/0x8004 to the data flow, since these
  CE tables sit below the BSS. Relinking an unchanged table list gives identical
  files, so the extra flows change nothing else. A far move can need the target's
  own upper half (`his` in `relink`).
- `native_tables.plan_site_nd` rewrites [cost][side][id] readers: the cost x72
  chain becomes one shift (x128), and the P2 load offset 0x24 becomes 0x40.
  Portrait readers index in CE helpers (8004A948/8004A974): `MANUAL` entries.
- `RANGE_FIXES` (applied to the program before tracing, so the relink sees them):
  "id >= 12 is a secret" becomes 12..18 at Actor_BindData 80029390 (offsets
  80052C9C), Game Flow 8009D960 and Mode 1 80091CF0 (secret -> stage 80052E14).
  Same instruction count; ids 0..18 behave exactly as before.

Evidence: frame-timed boots (`relayout_diff.py run`) of the current candidate and
the new disc through title, select, loading and a Heat vs Strike match: RAM equal
at frames 1500-6000 apart from the edited code words and the new tables. Cold
boots with real input (`notes/pinky_port/runtime/select_load.py`): Frida (0x40),
Frida alt (0x60) and Hamm (0x80) load their own models and play the match.

Still open: the CPU route remaps at 8002EF1C/8002EF38 (route value >= 12 ->
secret stage) need a stage for each native id; ending tables; module tables;
save block.

## Handoff applied to the main checkout (2026-10-27, later)

- `git apply --ignore-whitespace` of `HANDOFF_native_ids.patch` (worktree branch not merged).
- **Test builds outside the candidate:** `python tools/ce_build.py build --experiment community
  --out DIR` runs the same generators and the port gate against DIR (`BAG2CE_CANDIDATE`, read
  through `tools/ce_paths.py` by check_port_compatibility, its seven test modules and
  `native_tables report`), skips the OneDrive ROM copy and is never published.
  `BAG2_build/candidate` stays untouched. The current test build is `BAG2_build/native_test`.
- **id 21 HUD probe** (`select_load.py CUE 0 --poke-id 21 --tag hud_id21`): P1 packed 0x15 plays
  the match, and the name label is drawn cleanly (Heat's row, the template for new ids). Before the
  NameLabelRecords move it was garbled (`probe_id21.png` in the worktree). Evidence:
  `notes/pinky_port/runtime/hud_id21.png`/`.json`.
- Save block: see SAVE_BLOCK.md "Implementation" (instances moved into vacated table slots;
  5 instance homes + SaveBlock_LoadRecord use HandlerA/B, CharTexSlots/Init/Setup, Event slots).
