# DEBUG Options menu implementation

> Superseded 2026-10-16: the DEBUG menu now uses the Options style; see `OPTIONS_TWEAKS_IMPLEMENTATION.md`.

The current revision adds a DEBUG root and ENDING VIEWER. See
`ENDING_VIEWER_IMPLEMENTATION.md` for the current menu, compressed loader,
addresses and validation. The stage-only layout and raw payload addresses below
describe the predecessor and are retained as research history.

2026-10-15, USA SLUS-01159. Entry point changed at the user's request from a
title-screen button chord to a fourth Options item, **DEBUG**, in the game's
existing Options font. The submenu uses simple white bitmap text on black.

## Build and use

```
python tools/ce_build.py build
# Cold-boot/test candidate, shut down emulation, then:
python tools/ce_build.py publish
```

Open `C:/BAG2_build/BAG2CE_USA.cue` in DuckStation. From the title choose
Options, then DEBUG. Up/Down chooses Robo-Z or Pander. X or Start opens normal
character selection; select a character and command difficulty as usual.
Triangle returns from DEBUG to Options. The original Options controls still
operate outside the debug submenu.

Two generated patches are required together:

- `patches/debug_menu_dispatch.patch`: state 21's resident dispatch pointer
  at `0x8004F7CC` changes from `0x80092828` to `0x8009D7AC`.
- `patches/debug_menu_overlay.patch`: extends title overlay #2, moves its
  temporary archive buffer, adds one selection and a cursor position.

This build also includes the existing three ending-restoration patches.
Original files under `extracted/` are unchanged. The main image under `C:/BAG2_build` now includes the debug patches.
See `docs/BUILD_WORKFLOW.md` for publication and persistent completed-save setup.

## Memory and rendering design

The title overlay's archive slot begins at BUST2.BIN offset `0x55800`. Its
original size is `0xE0F5`, followed by `0x70B` bytes of archive padding.
The new patch consumes `0x700` bytes of that padding without moving any other
archive entry. It updates the top-level entry size, increases the DBI body
size by `0x700`, and decreases the BSS size by the same amount. The total
overlay-plus-BSS extent is unchanged.

Payload starts at aligned RAM address `0x8009D7AC`, immediately after the old
body. The temporary asset buffer previously started at `0x8009D7B0`; all six
title-overlay immediate references to it move to `0x8009DEB0`. The new payload
is 1656 bytes; its available body space is 1789 bytes. Mutable menu state
occupies four explicit bytes inside the added body and resets when the title
overlay reloads. No persistent scratch-RAM cave or new VRAM region is used.

The wrapper calls the original Options update while closed and draws DEBUG
through resident `0x8001F970` with the original font ID 1 and palette 5/6.
The original menu count byte at title-overlay `0x8009C3AC` changes 2 -> 3.
The fourth main-menu cursor coordinate at `0x8009C46C` becomes (70,170);
the DEBUG label sits at (94,172).

While open, the wrapper initializes a normal frame but bypasses the original
Options handler. A private 5x7 font draws 2x2 white TILE primitives through
the normal packet allocator at `0x80052E10` and UI ordering table pointer
`0x8006EE74`. Black is drawn through the scene ordering table pointer
`0x8006EE88`. This ordering was visually verified. No texture palette is
modified. Original-font palette 0 was tested and rejected because it produced
colored text; that experiment is not in the final payload.

On cancellation the current input edge is consumed inside the submenu. Calling
the original handler with that same Triangle edge would also exit Options, so
normal Options processing resumes on the following frame.

## Stage launch

On confirmation, the wrapper calls the original Options audio cleanup
`0x800927F4`, display cleanup `0x8002C9CC`, and single-player reset
`0x8001FE24`. It then writes:

```
8005FC7C  byte       7 (Robo-Z) or 16 (Pander)
8005FB78 + index    byte 1 (selected stage available, not cleared)
8005FBB8  byte       0 (P1 active)
8005E6A4  halfword   1 (normal single player)
8005E7B4  word       33 (overlay transition)
80060CC4  byte       2 (character-select overlay mode)
80060CC0  word       12 (character-select initialization)
```

The reset clears the special mode flag at `0x8005FB71`. Normal character select
and battle setup derive the boss/arena from the existing route table. The debug
menu does not modify the result or force an ending. Natural game completion
code compares the selected progression index against 7/12/16 after a P1 win.

The loading screen may say STAGE 1 because the separate cleared-stage count
starts at zero. The progression index and boss are still the selected final
stage. This cosmetic counter is not modified by this implementation.

## Runtime evidence so far

All interactions used native DuckStation HTTP MCP, including input sequences,
RAM reads, screenshots, and later the corrected payload upload. Desktop input
automation was not used.

- First disc cold-booted through the publisher screens, intro, title, Options.
  All six temporary-buffer relocations were exercised on those paths.
- DEBUG appears as a fourth Options item, matches the existing font, highlights
  in the original selected color, and has the original selection marker.
- Up from Sound Option wraps to DEBUG. X opens the submenu.
- Revised payload displays white text on black and a visible `>` cursor.
- Down selects Pander; Triangle returns to Options while staying in state 21.
- Robo-Z launch reached Heat vs Robo-Z: arena 11, opponent 11, progression 7.
- Pander launch passed through normal character and command selection and
  reached Heat vs Pander: arena 6, opponent 6, progression 16.
- The revised white-text/cancel payload was uploaded while paused in title
  state 7, when the Options wrapper was not active. The final disc contains that
  same payload; final cold-boot verification is recorded below when complete.

Images are in `notes/debug_menu_research/`: `debug_options.png`,
`debug_selected.png`, `debug_white.png`, `debug_cancel.png`,
`debug_pander_selected.png`, and `debug_pander_battle.png`.

## Test-state handling

Before save-state slot 10 was used for recovery, its original file was copied
to `notes/debug_menu_research/original_slot10.sav`. The pre-test title snapshot
is `debug_title_checkpoint.sav`; a Robo-Z battle checkpoint is
`debug_robo_checkpoint.sav`. The original slot file is restored at completion.
Do not load an old checkpoint to test the final disc: save states retain old
code and can remount their original disc path.

For the Pander completion test only, the database's P1 Max Dance Score and
P2 No Dance Score cheats were temporarily enabled, with target speed 4x.
These are test controls, not part of the disc patches. They must be disabled
and speed restored to 1x after the experiment. Any ending observation with
these controls is a score-assisted completion test, not a normal-play result.

## Completed validation and remaining limits

- **Pander completion passed (score assisted):** a win with the existing score
  cheats reached state 27. The Dancing Heroes ending/credits appeared. Heat's
  music-list pointer had advanced to `0x8009609C` and the ending timer reached
  `0x268E` (9870), beyond his credits start. This verifies battle-to-ending
  routing and script progression; the entire dialogue/host/audio/epilogue was
  not individually inspected.
- Both test cheats were disabled and target speed restored to 1x. Cheat status
  afterward reported zero active cheats.
- **Final disc cold boot passed:** mounted
  `C:/BAG2_build/BAG2CE_USA.cue`, reached title and Options, and opened the
  white debug menu without a RAM upload or save-state load. The 1656 payload
  bytes read back from RAM matched the generator output exactly.
- **Original Options regression checks passed:** opened Sound Option, opened
  the Memory Card submenu without saving/loading, and opened/canceled the
  Vibration popup without changing the setting. DEBUG remained reachable.
- Decoder inspected all 290 generated instructions and found no immediate
  load-delay dependencies in the straight-line scan. This is a narrow check,
  not a full MIPS execution proof. Details: `debug_build_validation.json`.
- **Existing CE content preserved:** extracted the executable and archive
  directly from `C:/BAG2_build/BAG2CE_USA.bin` and the final test image. Their
  differences match exactly the two new debug patches, byte for byte. Existing
  ending patches were preserved. Details: `ce_disc_comparison.json`.
- Original slot 10 was restored and compared byte for byte with its backup.

Final image MD5: `9c31297c62a2e233a8b7e61a646acad3`.
Payload SHA-256: `e6be9f61f430aaeb6bb7dc19bb3ba87f6b89be2c09afea0efb1fb4425a9ba31c`.

The final image is left running at the debug menu for review. The name reported
by DuckStation is the retail database title "Bust A Groove 2"; the mounted path
and the file comparison above establish that this is the modified CE test image.

Remaining limits: Robo-Z victory-to-ending was not separately replayed, a
normal-play victory without test cheats was not attempted, all characters and
P2 control have not been exhaustively tested, and real hardware is untested.
Complete validation of the earlier ending restoration is a separate task.
