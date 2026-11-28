# 1 PLAYER modes: FIRST GROOVE / SECOND GROOVE / TENGOKU MIX (started 2026-11-27)

Branch `claude/one-player-modes-20261127`, worktree `C:/workspace/one-player-modes-20261127`, base `ef40d393`
(disc-size branch = origin candidate 39f0b73c + the 71:00 layout). Plan:
`C:/Users/NinSe/.claude/plans/for-bust-a-groove-velvet-wombat.md`.

## User decisions

2026-11-27 (plan questions):
- Base the branch on ef40d393.
- **FIRST GROOVE is an exception to the no-BAG1-2D-art rule.** Its select and VS screens may reuse BAG1 2D art,
  including BAG1's VS screen. Recorded in docs/PORTING_BAG1.md s0, AGENTS.md and CLAUDE.md.
- Robo-Z (1G), Columbo (1G) and Burger Dog get credits only (no BAG1 movie), using the ported BAG1 credits.
- FIRST GROOVE random rivals: the 10 BAG1 regulars + Columbo (1G) + Burger Dog, minus the player, no repeats.
  Stage 4 is Capoeira (1G), stage 8 Robo-Z (1G).

2026-11-27 (art):
- **Box.** The retail COMMAND box (BUST2 entry 13 child 10) nine-sliced, header **MODE**.
  - The rows use the narrower HUD name font (resident font 2), because the user asked for a box "slightly smaller,
    and drawn to the right of 1 player game". The first preview used the stats font at 224 px; the approved box is
    142 x 51.
  - Position x 358..500, y 99..150 (user: "shift it a couple of pixels to the right").
  - Highlights follow the COMMAND colours: FIRST GROOVE green (EASY), SECOND GROOVE yellow (NORMAL), TENGOKU MIX
    blue (MIX).
- **Description box** (user: "experiment with drawing a subtitle box (from the character endings) on the title
  screen that changes depending on what mode is selected"). Variant C was picked:
  - Ending text box shape: rounded, captured live from Heat's ending at x 4..507, y 172..228, about -80 per channel.
  - Box at x 32..480, y 160..210, darkened twice as much as the ending box.
  - CE ending font (MS Gothic atlas).
  - The other title menu rows are hidden while the MODE box is open.
- Description texts (drafts, kept by the user):
  - FIRST: "The first game, remixed: eight random 1st Groove rivals, Capoeira on stage 4 and Robo-Z waiting at the
    end."
  - SECOND: "Bust A Groove 2 as it shipped: the original rivals, branching routes and endings."
  - TENGOKU: "Anything goes! Rivals are drawn at random from your CHARACTER POOL, different every run."
- Previews: `art_preview/` (`full_font2.png`, `C_rows_hidden_darker_strip.png`; earlier rejected variants kept for
  history).
- Generator: `tools/title_mode_box.py` (box texture + CLUT rows, preview/composite).

## Findings

**Title menu.** `8009996C` (title substate 2), slot 0x1348 bytes; substate table `8009C810`.
- Cursor `80191C40`.
- Confirm sets `80191C4C`/`80191C48`, then fades `80191C44`. Dispatch is the switch at `80099A78` (jump table
  `8008F7F4`): case 0 is `Campaign_InitNewRun` 8001FE24, then state 33 / mode 2 / next 12, g_GameType 1.
- The title is global state 7 in the current CE build (6 = init). `notes/ending_english_20261105/capture_endings.py`
  says 3, which is stale.

**Title overlay RAM.**
- Overlay BSS ends exactly at `80191CEA` (USA entry 2: body 0xE0E9, bss 0xF4541), so there is no free tail.
- Plan: keep the box state in the zero-filled tail of the rewritten menu's own in-place slot. The overlay is
  reloaded from disc on every title entry, so the state starts at zero each time.

**Remembered mode.**
- Save `+0x47` bits 0-3 are NOT safe: `select_soundtrack.c` `save()` clears them on a card's first SOUNDTRACK save
  (`TAIL[0] == 0`), which can happen in the select mid-run.
- Plan: grow the save tail (`tools/soundtrack_songs.py` `TAIL_SIZE` 56 -> 60) and add a mode byte at 56
  (value = mode + 1, 0 = never chosen; default cursor SECOND GROOVE). The RAM slot (Song_Ram, 0x84 bytes) and the
  card record (up to +0xFB) both have room.

**Fonts.** Resident `SF` tables in SLUS_011.59 at file offsets 0x428D8 / 0x42ABC / 0x42CA0 (fonts 0/1/2, heights
8/10/10). Font 1 = the stats font; the COMMAND box's EASY/NORMAL/MIX were rendered from it (same shapes).
Font 2 = the narrower HUD name font (9 visible rows; indices 13 outline, 14 edge, 15 fill).

**Runtime pitfalls.**
- MCP `press_button` takes `duration_frames`. `auto_release_frames` is ignored and leaves the button held, which
  blocks every later press.
- A task-owned DuckStation must not keep the shared candidate mounted while another session rebuilds it.

## Phase 1 implementation (in progress)

**Change of plan: resident mode bytes.**
- `8002ED4A` = `g_OnePlayerMode`: 0 none / CE debug launch, 1 FIRST, 2 SECOND, 3 TENGOKU.
- `8002ED4B` = the box's last row + 1, kept for the session; the first open highlights SECOND GROOVE.
- Both are the unreferenced, zero-initialised half of the CE marker word `8002ED48`. They are below the relinked BSS,
  so no relink is involved.
- This replaces the save-tail plan. Remembering the mode on the card would need `TAIL_SIZE` 56 -> 60 (a follow-up if
  wanted).

**Assets.** `tools/title_mode_box.py assets` writes:
- `tools/assets/title/mode_box.tim`: 4bpp, VRAM (640,256), 3 CLUT rows at (752,256).
- `tools/assets/title/mode_desc.tim`: 448 x 144 4bpp at (640,308), CLUT (752,260).
- `decomp/options/readable/title_mode_assets.h`.

`tools/build_title_logo.py` appends both TIMs to title entry 14 as children 7 and 8, inside its VRAM disjointness
check (tested on the retail archive). The free area is x 640..767, y 256..495; nothing else uses it during the title.

**Code.** `decomp/options/readable/title_menu.c` + `title_menu.h`:
- The readable C of `8009996C`, renamed `Title_MenuUpdate`. Every retail test and packet is kept in the original link
  order. The jump table is an if-chain and the row tables are packed immediates, because in-place C has no `.rodata`.
- New CE code: the box, its input, the description box, and texture upload on open from the entry-14 buffer at
  800B0000. The upload is guarded by DFS magic, count 9 and TIM headers; if it fails, the retail 1P exit runs.
- Size: 0x10A8 of 0x1338 bytes, compiled with the C importer's flags.
- Box state lives in the slot's last 16 bytes: `IN_PLACE_STATE_TAIL`, zero on disc.

**Importer registration** (`tools/ce_c_functions.py`):
- `IN_PLACE['Title_MenuUpdate']` (whole slot), `IN_PLACE_STATE_TAIL`, `tm_*` LOCAL_FUNCTIONS.
- Bindings: `SetPolyF4`, `Campaign_InitNewRun`, `Title_InitOtherModes` (8001FEF4), `Title_DrawMirroredQuad`
  (8009ACB4), `Title_DrawLogoWobble` (8009AE4C).
- `title_menu.h` markers; `-fno-ipa-ra` for the unit.

**Next.**
1. Isolated `BAG2_build`: copy `generated` from `C:/workspace/candidate-build-20261112` once its running build ends.
2. `ce_c.py compile`, then offline import (`notes/arcade_songs_20261118/c_import_offline.py` pattern).
3. Test build with `ce_build.py --out BAG2_build/tests/one-player-modes-a`, then a cold boot on DuckStation 2350.
4. Ghidra names and annotations for 800987F8 / 80098A5C / 8009996C / 8009ACB4 / 8009AE4C / 8001FEF4.

## Phases 1-4 built and runtime-checked (2026-11-27/28)

**Test images** (worktree `BAG2_build/tests/`, `ce_build.py build --experiment community --out ...`, all gates
passed):
- `one-player-modes-a`: the title box.
- `one-player-modes-b`: the box + TENGOKU / SECOND / FIRST route wiring.

**Runtime** (own DuckStation, port 2350, runtime `C:/workspace/ds_1pmodes_20261127`, private card copy):

`runtime/title_box.py` -> `runtime/box_a/` (title_box.json, sheet.png, exit_sheet.png):
- The box opens over 8 frames on SECOND GROOVE. Down cycles 1 -> 2 -> 0 -> 1 with the description changing.
- Triangle closes it; it reopens.
- Up + Cross store 8002ED4A = 1, 8002ED4B = 1; the exit fade carries the box; then the select (state 12/13) with
  game type 1.
- The cold boot reaches the title as global state 9 (14 s timeout). A plain-menu frame captured during the overlay
  switch is a stale framebuffer.

`runtime/modes_check.py` -> `runtime/modes_b/modes_check.json`:
- SECOND: unlocked mask 0x3FFFF; route row = pristine; R1 x3 on Heat -> player id 0 costume 1.
- TENGOKU: route row refilled from the pool.
- FIRST:
  - After the first Game Flow install the row is 36 32 23 37 19 40 34 38 (Kitty-N, Burger Dog, Heat, Capoeira,
    Frida, Columbo, Shorty (1G), Robo-Z (1G)).
  - Branch table `02 03 03 .. 04 05 05`, with record_b = record_a.
  - Node 0's rival is Kitty-N (1G) on her stage (`first_match2.png`). The rival reads 26 = the roster slot ids 32+
    dance in.

**Build pitfalls in this worktree.**
- Isolated `BAG2_build`: `generated` copied from the primary's, the rest junctioned (`candidate`, `ghidra`,
  `memorycards`, `archive`); `extracted`, `roms` and `tools/toolchains` junctioned.
- Copy the ignored `tools/` files (`robocopy /XC /XN /XO` from `C:/workspace/candidate-build-20261112/tools`) and
  `mkpsxiso.exe` / `dumpsxiso.exe` into the worktree root.
- `crlf_mirror.py apply` before `ce_c.py compile`, and **restore before committing**.
- Space:
  - `CharacterSelect_LoadUnlocks` must fit Profile_Draw's spare slot. Its unused cell count was dropped (the only
    caller ignores it).
  - `test_hamm_port` forbids a 0xFC upper half in that routine: empty asm barriers keep the SECOND lock and the
    RANDOM bit out of the constant mask.
  - The select variant package hit HEAT1_PREVIEW: `crop_saved`/`vsp` moved to `.text.ext1.*` (zero on the disc),
    and the mode test is a tiny `.ext2` helper.
- FIRST GROOVE needs the Game Flow Extension (the default). After the `gfx_ext.c` edit, run
  `tools/game_flow_extension.py map-workspace` in this worktree.

**Not yet:**
- The canonical Studio import. Everything is offline in this worktree's `patches/ghidra/edits.json` and its
  `generated` receipts.
- TWEAKS > RIVALS RANDOM SELECT removal (packed Options Pages controller, Studio).
- FIRST GROOVE's linear map (it shows BAG2's branching dots).
- Endings (BAG1 STR + credits), the BAG1 select, the BAG1 VS screen.

## Status

- [x] Branch, docs exception, memory.
- [x] Art approved (box + description variant C).
- [~] Title menu C written and compiling; import, build and runtime test pending.
- [ ] TENGOKU MIX / SECOND GROOVE wiring.
- [ ] FIRST GROOVE route, endings (BAG1 STR + credits), BAG1 select, BAG1 VS.
