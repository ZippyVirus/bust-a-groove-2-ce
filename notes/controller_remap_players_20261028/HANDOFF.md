# Controller Remap polish and independent players, 2026-10-28

Latest spacing follow-up: dropdown choices and their orange cursor are inset
8px farther right. Current build and visual checks: `dropdown_inset/HANDOFF.md`.

Latest layout follow-up: each shoulder row has its own dropdown Y position,
and Reset to Default stays visible below the expanded menu. Current build and
checks are recorded in `row_dropdown/HANDOFF.md`.

Current behavior: Apply is removed, and leaving Controller Remap automatically
saves changed P1/P2 profiles. See `auto_exit/HANDOFF.md` for this follow-up's
build and verification. The earlier manual-Apply behavior below is historical.

Latest label follow-up: UNSAVED has been removed. Current build and validation
are recorded in `no_unsaved/HANDOFF.md`.

Later selector-art follow-up: the latest candidate now uses the Japanese yellow
arrows beside P1/P2. Its current build hash and tests are in
`japanese_arrows/HANDOFF.md`. The details below describe the preceding build.

Candidate: `BAG2_build/candidate/BAG2CE_USA.cue`. Disc SHA256:
`502863e52977c6bf4436fc9fae254a404fbf9f8b777bfa2f16c39e6c5d0fe9a4`.
Built with `python tools/ce_build.py build --experiment community`.
The published snapshot was not changed. The wrapper verified the matching
OneDrive ROM copy. Existing Studio baselines, analysis and independent edits
were preserved. The build first rejected an existing unsynced select_stage.c;
the normal guarded `ce_c.py sync` imported its two pending C regions and
exported the workspace. No source edits were discarded to pass a check.

## Result and implementation

Controller Remap is under Tweaks. The exact supplied Lettering Studio TIM is
the heading. Its original bytes are copied to tools/assets/options and compiled
from `decomp/controller_remapping/assets/remap_art.c`. Original arrows and face
button texels/palettes form the dropdown icons. P1/P2 switch at the top with
Left/Right or Cross. Shoulder rows use text. Native orange dot, native animated
expanded dropdown and the existing Cross OK / Triangle EXIT helper are used.
Covered values/actions are hidden while the popup is open. UNSAVED appears
beside Apply, clear of Reset to Default. No Default dropdown choice exists.

The menu stages two drafts. Reset affects only the selected player. Apply
saves both drafts using the game's native save/retry path. Success updates the
Options working copy; failure preserves active settings and the pending edits.
Exit discards unapplied drafts. Jammer/Dodge remain mode-aware; there are no
new per-mode profiles or changes to vanilla Triangle/Square recognition masks.

P1 nibbles: expanded save +0x3F/40. P2: +0x92/93, enabled by layout version 2
at +0x91. Version 0/1 inherits P1 for P2. The new bytes occupy the serialized
tail word, not a larger save allocation. Native Main 800239CC copies through
the tail word after each copy loop; existing save_block crossings change its
end from +0x80 to +0x90. Both redundant card records contain these bytes and
their XOR checksum. Native load copies all 0x94 bytes for nonzero versions.

Current functions: CE_RemapUpdate 800A22D0, CE_RemapPopup 800A2A84,
CE_RemapDispatch 800A2B34. Native helper CE_MenuHelpSprite 800A0100. Native
card functions: ProbeRetry 80023D90, SaveRetry 80023E3C, Save 800239CC.
Gameplay history: bridge 800229FC -> C CE_RemapHistory 8004EDCC (476 bytes).
Save pointer words: 800A37E0/4. Heading: 800A1000. Icon atlas: 800A7AC0,
clear of independent code at 800A7A20..800A7AAF. The guarded source/allocation
receipt is `decomp/controller_remapping/imported.json`. Current C round-trip
exports are `raw/final_*` there; earlier compiled_/players_ exports are historical.

## Shared issues resolved

The enlarged input helper required moving CampaignRoutePristine from its
earlier 8004EF88 home. 8004F190 was rejected by the build because AddedStage_Load
owns 8004F18C..8004F24B. The final 68-byte route backup is at 8004F41C in the
vacated CharDanceBytes slot. Original route recovery remains strictly checked;
the overlapping autosave instruction and Studio bytes remain intact.

The Main selection shim at 8003FA5C jumps to Select Extension 800A2124, returning
to 8003FA64. The old linker proximity heuristic also followed CE Options Menus
at the same address. `footer_relink_flow.json` records the resulting false
global-base flow, which added 0x14A0 to unrelated sprite member offsets.
`relayout.MAIN_OVERLAY_ENTRIES` now names the actual owner. A synthetic
cross-overlay data-flow test checks that the Select global load is relinked
while Options member loads remain unchanged. The footer reuses the existing
helper rather than copying it. Both shared allocation/ownership corrections
are recorded in docs/PORTING_BAG1.md and decomp/controller_remapping/README.md.

## Validation

Mandatory compatibility gate: 39 tests passed, exact relink verification passed.
`python tools/test_controller_remapping.py`: 17 passed, including every mapping
in both controller histories, Normal/Mix/Easy action resolution, old shared-save
inheritance, separate player mappings, staged reset, successful Apply, missing
card/save failure rollback, dropdown bounds and VBlank register preservation.
Run that suite after the build finishes because its bridge check reads the
completed candidate executable.

`runtime.json` on the final candidate: P1 L1 -> Jammer (0200) and P2 L1 -> Up
(0400) were selected through the actual menu. Before Apply, active profiles
remained zero. Apply reported SAVED; a cold boot reloaded both distinct values
with version 2. Both players were restored to their original all-zero native
defaults through Reset to Default and Apply. The persistent card was saved
normally and was never reset or replaced.

Loading, animation, card-record evidence and final state are recorded below.
Earlier footer screenshots showed corrupted sprites;
only the final screenshots with native Cross OK / Triangle EXIT are passing
visual evidence. One test run was interrupted after saving by a rejected native
MCP protocol version. The local harness now retries that pre-execution rejection
with the version reported by the server. Defaults were restored through the
actual Reset/Apply menu before restarting the test; the card was not replaced.

Final native checks on this exact candidate all passed:

* Heat ordinary 1P campaign reached state 15, phase 1, music clock 767.
* Frida ordinary 1P campaign reached state 15, phase 1, clock 779.
* Hamm conditional VS loader reached scene-loaded phase 1, game type 2,
  clock 21. Only game type was changed at the native loader breakpoint.
  This was a loader branch test, not a played two-controller match.
* Debug Stage Select's sequential picker and stage 0 reached state 15,
  phase 1, clock 780.
* `growth.json` records the actual opening dimensions from 0x0 through
  16x8 increments to 240x110. `opening.png` and `final_dropdown.png` show
  the intermediate/expanded frames with correct native legends.
* The card API confirms the persistent project card. BASLUS-01159's two
  records at file +0x200/+0x300 have valid XOR checksums, version 2, and
  both original default mapping words zero. `regressions.json` and
  `saved_file.bin` preserve this read-only verification.
* Exit to Tweaks and reopen succeeded; `return_tweaks.png`, `reenter_menu.png`
  and `navigation.json` record it. The candidate is running at normal speed
  on Controller Remap, P1 selected, with the original defaults saved.

Final screenshots were visually inspected. `final_relink_changes.json` records
all 18 word changes in the remapping allocation: only the expected global
address pairs and the two explicit save-pointer words were relocated.

Limitations: no physical hardware, full song/result progression, real two-pad
VS match or memory-card removal during an actual write was tested. Save errors
were exercised by running the compiled MIPS menu with stubbed native card
results. Loading-only checks do not establish animation or full-match behavior.
