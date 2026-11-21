# Options > DEBUG: paging, UNLOCK ALL, STAGE SKIP (2026-11-18)

User request: "Create a debug option to unlock everything in game, and a seperate option for enabling the stage skip
code for arcade. enable paging within the debug menu if the options become too large".

Branch `claude/debug-menu-unlock-skip-20261118` (worktree `.claude/worktrees/debug-menu-unlock-skip-f82d6f`), on
58b40b9 (candidate-20261110). Not pushed.

Integration (user: "Yes, integrate", 2026-11-18): `studio_import.py` here, one transaction under the shared ghidra
lock (BAG2CE_SCRIPT_ROOT = primary checkout, the registered script folder): live Studio export equal to 58b40b9's
edits in all 94 components, `debug_page.py` plan applied (CE Options Menus 2, CE Options Pages 1, Game Flow 1
guarded changes), re-export equal to a820dd8 in every component. candidate-20261110 fast-forwarded to this branch.

## What the player sees

| Row | Page 1 | Page 2 |
|---|---|---|
| 0 | PAGE 1 | PAGE 2 |
| 1 | STAGE SELECT | UNLOCK ALL (value DONE once everything is set) |
| 2 | ENDING VIEWER | STAGE SKIP OFF/ON (Vibration-style box, ON above OFF) |
| 3 | P1 CPU LEVEL | |
| 4 | P2 CPU LEVEL | |

Paging works like TWEAKS > SOUNDTRACK: Cross on PAGE arms it (yellow arrows), Left/Right flip and wrap,
Cross/Triangle/Up/Down disarm. Six items do not fit the five-row panel, hence two pages.

- UNLOCK ALL: sets every retail unlock as a finished game does (secret characters, Dance View, route secrets
  cleared). In RAM until the next memory-card save.
- STAGE SKIP ON: the retail arcade skip (hold L2, press Start during a 1P match before the song ends: the match
  counts as won and the campaign advances) works without the retail condition (all 18 retail characters cleared).
  RAM-only, OFF at every boot, like CPU LEVEL. OFF = retail rule.

## Retail component and evidence (decompiled, not just recompiled)

- `GameFlow_Init` (Game Flow 800972BC): sets `g_StageSkipEnabled` (801CC4D4) to 1, then clears it on the first
  zero among `g_Save` cleared[0..17] (8004F66F). `GameFlow_Update` (80096E04, skip check 80096EAC..80096F4C) skips
  to `GameFlow_FinishMatch` with the active side as winner and `g_RouteBranchFlagA = 1` on L2 held + Start pressed,
  not paused, `g_FlowStep < 4`, no challenger. Readable C: `decomp/game_flow/readable/game_flow/flow_pause_sound_gauge.c`
  (both checked against the Studio listing 800972BC..80097384 in this task).
- Unlock bytes: `notes/CHARACTER_UNLOCKS.md` (save +0x17..+0x1E; `CharacterSelect_LoadUnlocks` 800926B4;
  `Campaign_RecordClearUnlocks` 800968CC sets cleared[id] and route cleared). Expanded save layout:
  `notes/native_ids/SAVE_BLOCK.md` (route cleared now +0x41..+0x44).
- Options memory-card load screen (Title 8009026C) copies the working copy to `g_Save` only after a card load,
  so a write to `g_Save` from the menu persists in RAM (as SOUNDTRACK / WIDESCREEN already rely on).

## CE code (NEW)

- `tools/options_menus/debug_page.c` - the DEBUG page; supersedes `cpu_level.c` (removed; CPU LEVEL behaviour
  unchanged, rows 2/3 -> 3/4). Entries at 800A7800 / 800A7970 (where WIDESCREEN already chains), body at CE
  Options Menus 800A5700..800A60BF (unused tail of the 47x25 heading TIM's slot). Wraps Controller Remap
  800A2360 / 800A2C70 (read from the live chain words; the cpu_level receipt's 800A2338/2C48 are stale).
- The packed controller (CE Options Pages) keeps the two launches: the C presents its row 0 (STAGE SELECT) or 1
  (ENDING VIEWER) for the press, then restores the cursor. Its DEBUG label pointers are now "" (C draws rows).
- Game Flow 8009732C..8009735F (in place, 13 words): the clear-flag loop reads the RAM byte 800527FE first
  (addressed 0x80052840 - 0x42, the relink-safe form CPU LEVEL uses) and, when ON, leaves the flag at 1.
- `tools/native_tables.py` STRINGS: 800527FC = FF FF 00 (CPU LEVEL OFF x2, STAGE SKIP OFF).
- Import: `tools/options_menus/debug_page.py` (guards: CPU LEVEL allocation or this receipt; zero body region;
  retail loop bytes; WIDESCREEN chaining; arrow TIM hash; label strings). Receipt `decomp/options/debug_page_import.json`.
  `cpu_level.py` make() now refuses (its Game Flow GAME_FLOW asm is still the source of those edits).
- Ghidra names: `decomp/options/menus_annotations.json` (CE_DebugPage*, DebugPage_*).

## Tests

- `tools/test_debug_page.py` (9 tests, added to ce_build.py's Options gate): page 1 rows/values, page 2 rows,
  UNLOCK ALL writes exactly +0x17..+0x30 and +0x41..+0x44 (CE bytes cleared[24]/[27]/[28] and +0x47 untouched),
  paging and wrap, armed Triangle, launch-row translation, CPU LEVEL steps, STAGE SKIP box order/store, and the
  Game Flow loop for both option values against all-set / one-missing / none-set flags.
- `tools/test_ported_stage_guards.py` chain test extended: entries and body must equal the receipt.
- Runtime: see below.

## Runtime (own DuckStation C:/workspace/ds_debug_menu_20261118, MCP 2462, empty private card)

Test image `ce_build.py build --experiment community --out BAG2_build/tests/debug-menu-20261118` (worktree, isolated
BAG2_build, BAG2CE_MAIN set): BIN sha256 91875596cc11291a..., gate 862 tests OK, BAG1 compatibility checks passed for
all 12 ports. Driver `runtime/debug_rt.py` (+ `mask_rt.py`), results `runtime/debug_rt.json`, screenshots `runtime/shots/`.
Cold boots, real pad input, no save states, no RAM writes.

| Case | Result |
|---|---|
| Enter DEBUG: cursor on PAGE row, page 1 rows/values (`p1_enter.png`) | PASS |
| PAGE armed: arrows; Right -> page 2 (`p2_armed.png`); Down disarms; Up wraps within page 2; Triangle -> main page | PASS |
| UNLOCK ALL on an empty card: +0x17..+0x1E = 01 x8, cleared[0..17] = 01, cleared[18..31] untouched (00), routes 01 x4, CE bytes +0x45..+0x47 untouched | PASS |
| After UNLOCK ALL: title shows DANCE VIEW; 1P select mask 0x7C07BF -> 0x7FFFFF, Robo-Z/Columbo + the six secret cells appear (`mask_0.png` / `mask_1.png`) | PASS |
| STAGE SKIP OFF, empty card, 1P match: g_StageSkipEnabled 0, L2 + Start only pauses (retail) | PASS |
| STAGE SKIP box: OFF highlighted on open, Up -> ON (ON above OFF, `skip_box_on.png`), Cross stores 800527FE = 1 | PASS |
| STAGE SKIP ON, empty card, 1P match: g_StageSkipEnabled 1; L2 + Start -> phase 0, route node 0 -> 1, stages cleared 1, STAGE 2 loading (`skip_1_later.png`) | PASS |
| CPU LEVEL rows 3/4: Right steps (P1 80, P2 40 = 50 28); Cross on a CPU row launches nothing | PASS |
| ENDING VIEWER (row 2): marker 8002ED48 = 1, character select | PASS |
| STAGE SELECT (row 1): marker 2, character select (state 13) | PASS |

Not run: a whole campaign with STAGE SKIP to an ending; STAGE SKIP in Debug Stage Select; UNLOCK ALL followed by a
memory-card save/load cycle (the bytes are ordinary g_Save fields that the card already round-trips); widescreen
mode; hardware.

## Found in passing (not this task)

TWEAKS > SOUNDTRACK native rows store their JP bits at expanded save +0x37, which is cleared[24] (Strike (1G)'s clear
flag), while the game reads the Tweaks byte at +0x47 (relinked 8004F687). Runtime on this image
(`runtime/soundtrack_probe.py`): COMET -> JP left +0x37 = 0x08 and +0x47 = 0x00. `soundtrack_ports.c` /
`soundtrack_rows.py` SAVE_TWEAKS = 0x37 is an old-layout offset used with the expanded-layout save pointer.
Fixed in f7aef02 (claude/soundtrack-tweaks-offset-20261118, notes/soundtrack_tweaks_offset_20261118/HANDOFF.md).
Correction from that work: cleared[24] is not a CE settings byte (the stray bits came from this bug); only
cleared[27] and [28] are. The UNLOCK ALL behaviour is unaffected (it writes ids 0..17 only); the debug_page.c
header comment still lists [24] and should be corrected at its next re-import.

## Remaining binary dependencies / next steps

- Packed controller (CE Options Pages) still owns the DEBUG launches and popup choice; it is binary (generator
  `tools/build_debug_menu.py` + Studio edits), reconstructed only as diagnostics in `decomp/options/readable/ce_pages.c`.
- Integration: import into live Studio with `python tools/options_menus/debug_page.py --apply` under the ghidra
  lock (it accepts the current CPU LEVEL allocation or this receipt), then the combined candidate.

## Candidate (2026-11-18, after integration)

candidate-20261110 = this branch (d2b8f62, then this record). `ce_build.py build --experiment community --out
BAG2_build/tests/candidate-20261118b` from that commit (waited for the shared ghidra lock; gate 862 tests OK, all 12 BAG1
port checks passed): BIN sha256 91875596CC11291AD3DD971B5827303C36AC8A56D8F1C40914C707F47FD14656, byte-identical to the
tested image above. Mirrored into C:/Bust a Groove 2 CE/BAG2_build/candidate (was A7322BEF) and copied to OneDrive by
sync-rom.ps1 (SHA256 verified). Cold boot of BAG2_build/candidate (FIX_IMAGE=../candidate): paging and STAGE SKIP ON
(enabled 1, skip -> node 0 -> 1, STAGE 2 loading) PASS. Not pushed; primary checkout's main not changed.

## Combined candidate with the SOUNDTRACK Tweaks-offset fix (2026-11-18, user: "intigrate and merge to candidate")

- Merge 6e7b460: claude/soundtrack-tweaks-offset-20261118 (f7aef02) into this branch, no conflict. patches/ghidra/edits.json:
  only CE Options Menus changed on both sides, 0 overlapping bytes, merged image = DEBUG page + the 4 songs[] bytes.
- Live Studio: `studio_import_soundtrack.py` under the ghidra lock: export equal to 8eeb041 in all 94 components; 4 guarded
  data bytes 800A6C48/50/58/60 37 -> 47; re-export equal to the merge in every component.
- Build `--out BAG2_build/tests/candidate-20261118c`: gate 863 tests OK, 12 BAG1 port checks passed. BIN sha256
  A557C281FB4659B7A2BF8299CFF69A6B290BB66E14E65CF793D066A71180D807, mirrored into BAG2_build/candidate (was 91875596),
  OneDrive copy verified.
- Cold boots of BAG2_build/candidate (own DuckStation, empty card): DEBUG paging, UNLOCK ALL (same bytes as before),
  STAGE SKIP ON (enabled 1, node 0 -> 1) PASS; SOUNDTRACK COMET -> JP: +0x47 = 0x08, +0x37 = 0 PASS.
- candidate-20261110 fast-forwarded to this record. Not pushed; main not changed.
