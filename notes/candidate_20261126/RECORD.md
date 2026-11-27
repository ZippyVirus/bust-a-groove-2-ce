# Candidate 2026-11-26: the combat rebalance merged, Columbo (1G) reconciled

User (2026-11-26): "ensure the latest combat build has been merged to candidate and built"; then "Handle this merge
conflict and merge Columbo to candidate".

## Commits on `candidate-20261110`

- 760826b4 (fast-forward from origin: a docs commit, "Require verified vanilla components before CE changes").
- bb352966: merge of `experiment/combat-rebalance-phase1-20261118` 8ba1490f (the combat line, disc
  combat-rebalance-af code). Git conflicts: `patches/ghidra/edits.json` (word-level three-way merge,
  `edits_merge3.py` in the combat session's scratch: no word changed by both sides; Game Flow from combat, Character
  Select / Select Extension from candidate's Columbo import), `tools/ce_build.py` (both sides' independent changes),
  `tools/check_port_compatibility.py` (union of the two test lists).
- this commit: the Columbo (1G) reconciliation (below) and the corrected timing receipt.

## Canonical Studio (one locked transaction, `studio_sync.py`, log `studio_sync.log`)

Live Studio equalled candidate 760826b4 (checked by export); the Game Flow Extension program was imported through the
open CodeBrowser (BAG2CE_Setup, then BAG2CE_ApplyAnnotations linked: 37 names) and saved; the delta to the merged
edits (75 components, 169,227 bytes, 70,785 ranges) imported by BAG2CE_ImportEditsDelta; re-export equal to the merged
edits in every component. C sync (`studio_c_sync.py`): the C import receipt
(BAG2_build/generated/c_source/applied.json, backup `applied_before_reconcile.json`) still listed
DebugSceneCall_80096574 / _80096584, the jal CE_DebugScene_LoadStep hooks in native Match_Prepare; since 2026-11-19 those
addresses are timing-pool slots (match_load.c calls it itself) and tools/ce_c_functions.py skips them (a0c0b8c). The two
entries were dropped; the sync then imported 0 guarded regions, export unchanged, receipt current.

## The Columbo (1G) conflict (the port gate failed 4, then 2 tests)

Combat rules met the Columbo (1G) port (3a2d578, 2026-11-25), which candidate gained after combat last took candidate:
1. Sound ids: combat's voice fix moved Frida's bank to 0x2Exx (2026-11-24), Columbo (1G) took 0x2Exx the next day. He
   now uses 0x0F00..0x0F0F (winner voice 0x0F03, landing sound SFX_LAND 0x0F06 in decomp/shorty1/overlay/
   shorty1_attack.c, his C assets, tools, registry, tests; `columbo1_sfx_move.py`). 0x23..0x2F are all ports, 0x30/0x31
   name calls, 0x22 the ending bank, 0x10..0x21 natives; 0x0F is used by no SFX table and stays inside the window
   tools/test_port_voices.py checks.
2. Mix: Columbo (1G) had BAG2 Columbo's old Mix lists. Added to tools/combat/mix_rebalance.py VARIANT (+ LATE_PORTS:
   NORMAL lists from his C table, tempo of the shared Shorty (1G) stage) and mix_lists.py ASSETS; mix_middle.py
   regenerates every other character byte-identical; his lists vary BAG2 Columbo's rebalanced ones by one step in 15
   commands.
3. tools/test_port_identity.py INHERITED['Columbo (BAG1)'] gains EndPoseCount (combat's 287d86a covers every id).
4. tools/test_columbo1_port.py test_bag2_columbo_is_untouched leaves out the code overlay (DBI) child, which combat
   edits for every BAG2 dancer, as the other 1st Groove ports' checks do; every other child still equals retail.

## Test build

`BAG2_build/tests/candidate-combat-a` (ce_build build --experiment community, Game Flow Extension on): port gate
**1010 tests OK** (1 skipped), BAG1 compatibility for all 13 ports including Columbo (BAG1); CRC32 3FF38741,
sha256 acd430c0204f4131.... The shared `BAG2_build/candidate` image is not rebuilt yet (next: with the SHOW STEALER!
spacing / cheer / word hiding from the combat line).

## SHOW STEALER! update and the shared image (afternoon)

- 03e68f9a: merge of combat 91a91acc (SHOW STEALER! retail letter spacing, the ending crowd cheer as SFX 0x19 in the
  common sound bank, combo words hidden behind it; verified on combat disc ag). No conflicts; the timing pool is
  byte-identical (receipt unchanged); the Game Flow Extension baseline re-registered (map-workspace, 9,048 bytes).
- Shared image `BAG2_build/candidate` (ce_build build --experiment community, Game Flow Extension on): port gate
  **1010 tests OK** (1 skipped), BAG1 compatibility for all 13 ports; CRC32 **C9F79E33**, sha256 a3e11d02d9c40210....
- Cold boots of the shared image (combat session's DuckStation, MCP 2433, private card): VERSUS Heat v Hiro with a
  forced steal (P1 hit_flag_b / recover_bars held, FORCED): SHOW STEALER! over P2, SFX 0x19 playing in voice slot 4,
  VAB header heap 64,192 of 71,360 bytes (`runtime/stealer_candidate.json`); VERSUS Heat v Kitty-N, both CPU 100, the
  whole song to its end (beat 281), no hang (`runtime/soak_candidate_1.json`).
- Not run on this image: Columbo (1G) in play (his sound move is unit-tested and gated), 1P campaign, Practice,
  endings, widescreen.
- Canonical Studio: the Game Flow Extension program is one version behind the new baseline (source-owned, not read by
  the build). BAG2CE_RefreshComponent refuses while the program is open in the CodeBrowser and patch_bytes refuses
  writes over defined instructions; rerun `studio_ext_refresh.py` once its tab is closed. (BAG2CE_RefreshComponent.java
  was copied unchanged into the primary checkout's ghidra/scripts, Ghidra's registered script folder.)

## Logo and SHOW STEALER! exit (evening)

User: "Finish what's not done" (after the smoothed CE logo and the SHOW STEALER! break-up exit were verified on combat
disc combat-rebalance-ah, commit 7efb8ef3).

- 054aa52f: merge of combat 7efb8ef3 on top of local f5a6225b (the retail Game Flow decomp merge). No conflicts.
- Build fixes, no source changes: `game_flow_extension.py map-workspace` (the extension C changed); the
  controller-remapping receipt hashes the CRLF copy of tools/options_menus/remapping.c, but the 13:38 EOL cleanup
  before 5d9497bc had put the LF checkout back. `notes/combat_rebalance_20261117/tools/crlf_mirror.py apply` before
  the build, `restore` after it (mirrored 1 file).
- Shared image `BAG2_build/candidate` (ce_build build --experiment community, Game Flow Extension on): port gate
  **1010 tests OK** (1 skipped), BAG1 compatibility for all 13 ports; CRC32 **452E8F0B**, sha256 bc4834e2254bc1ce....
- Cold boots of the shared image (combat DuckStation, MCP 2433, private card), records in the combat worktree's
  `notes/combat_rebalance_20261117/runtime/cand/`: the title (smoothed COMMUNITY EDITION strip, black outlines,
  title blue through the clear texels); VERSUS Heat v Hiro, FORCED steal: SHOW STEALER! holds one bar, breaks into
  shards that spin and fall, none left by frame 180; packet buffer peak 14,100 of 19,328 bytes (8,736 before the steal).
- Canonical Studio: `studio_ext_refresh.py` (log `studio_ext_refresh.log`). BAG2CE_RefreshComponent now closes the
  component in its own CodeBrowser first when it has no unsaved changes (it was left open on that tab, which blocked
  the refresh since the afternoon); the stale baseline was removed, BAG2CE_Setup imported the current one,
  ApplyAnnotations named it (42 applied), saved; export equals this checkout's edits.json in every component. The
  script change is in ghidra/scripts and copied to the primary checkout's ghidra/scripts (registered folder).

## Whole-letter exit and the logo outline (2026-11-27)

User: "the left edge of the C in the CE logo is cut off a bit. as well, the individual letters should shatter, not
everything should shatter into a million pieces"; then "A: whole letters". Image 452E8F0B above was not pushed.

- 79f951b5: merge of combat 035c4b9c (SHOW STEALER! letters leave one by one, each whole and spinning; the logo crop
  keeps the outer outline). Same build steps (crlf_mirror apply / restore, map-workspace).
- Shared image `BAG2_build/candidate`: port gate **1010 tests OK** (1 skipped), BAG1 compatibility for all 13 ports;
  CRC32 **02CD2A62**, sha256 d977d39cc2a75d9d....
- Cold boots (combat worktree `notes/combat_rebalance_20261117/runtime/cand2/`): title with the C's outline whole;
  FORCED steal: letters leave one by one, spin and fall; packet buffer peak 12,412 of 19,328 bytes (9,032 before).
- Canonical Studio: `studio_ext_refresh.py` again (log `studio_ext_refresh_2.log`): 42 names, export equals this
  checkout's edits.json in every component.

## SHOW STEALER! behind the HUD (2026-11-27)

User: "The letters animations need to be behind the UI layer (including command bars and score". 09e2608a: merge of
combat 0a0a0fe9 (both SHOW STEALER! draws on FX_SLOT 3, as the orbs). Shared image: port gate **1010 tests OK**
(1 skipped), BAG1 compatibility for all 13 ports; CRC32 **94AEB67C**, sha256 b268442c4f91494a.... Cold boot, FORCED
steal: letters behind the command row, the name and the score bar (combat worktree `runtime/cand3/zoom.png`); packet
peak 14,084. Studio: `studio_ext_refresh_3.log`, export equals edits.json in every component.
