# VERSUS against the CPU: fixes 2026-11-20

Branch `claude/versus-cpu-fixes-20261120` (worktree `.claude/worktrees/two-player-cpu-issues-3b3f1e`), on e6dc94d
(round 8 of `notes/arcade_songs_20261118/HANDOFF.md`, where one-controller VERSUS was added in round 7).

User reports: (1) "When going into 2 player mode with a cpu, the game pauses and says controller removed." (2) "the
select button prompt is too low." (3) "when backing out on the stage select, you are unable to change the cpu player."
Mid-task: (4) "the 1p and 2p indicators on the left and right side should be slightly lower. the characters names
should also be on the same level as the 'vs' text".

## Baselines

- Retail: `Pad_ReadPressedCheckConnected` exists twice, Game Flow 80097384..8009747B (Pause_CheckOpen opens the pause
  when it returns 0; RetryMenu_Draw draws CONTROLLER REMOVED) and Main Executable 80035554..8003564B (the executable's
  pause 80034FC8, CANCEL / QUIT / CONTROLLER REMOVED, reached through a pointer). In VERSUS (game type 2) both demand
  usable pads on both ports (status 0, type 4 or 7). Same code; only the absolute `j` targets differ.
- CE before this branch: round 7 made VERSUS available with one controller and P2 a locked CPU (VERSUS_CPU 8001F7DE
  = 2), but the match's pause check was untouched, so the match paused at once. Round 7's runtime "match" screenshot
  (`vs1_match.png`) is the VS intro card, not gameplay, which is why this was missed.
- CE before this branch, back-out: SelectState_StageSelect's Triangle from controller 1 sets stage_owner = P1, so
  only P1 went back to the grid; P2 (the CPU) stayed decided and controller 1 had no way to reach it.

## Changes (all NEW CE)

1. `tools/versus_cpu_pad_check.py` (guarded Studio edit, both copies rewritten in place, 40 of 62 words, rest nop;
   receipt `decomp/game_flow/versus_cpu_pad_check.json`): while VERSUS_CPU[0] == 2 the VS branch reads controller 1
   alone (connected test and pressed buttons). Retail behaviour otherwise. One lui per global so tools/relayout.py
   relinks g_GameType / g_ActiveSide / g_Pad / g_PadStatus. Readable C note in
   `decomp/game_flow/readable/game_flow/flow_pause_sound_gauge.c`. Test `tools/test_versus_cpu_pad_check.py` (in the
   gate): unicorn, new vs retail at both sites over 3 game types x 2 active sides x 3 lock states x 5x5 pad statuses.
2. `select_soundtrack.c` VS_HINT_BELOW 87 -> 77: "Select TRACKS" lettering 5 rows under the stage name (153 at rest),
   matching the name's 5-row gap under the preview, clear of the VS emblem.
3. `versus_cpu.c`: on the stage select and while the icons fly back (states 3, 4) controller 1's Triangle/Circle is
   handed to P2's pressed word, so the native stage select returns the CPU's cursor alone (stage_owner = P2) with P1
   still decided; when the CPU's cursor is choosing again (or a new select starts) the lock is released and the
   override restored, and controller 1 steers it as before (Triangle there steps P1 back, existing rule). The tracks
   list still closes on Triangle (the SOUNDTRACK frame reads pad 1 | pad 2). Space: the slot 800A8C00 (0x300, shared
   with rivals_slots and cpu_override) overflowed by 0x50; fixed by one merged restore/unlock block, the override
   pointer computed once (non-volatile), the state pointer pinned in a register, and `optimize("Os")` on the routine:
   0x2FC / 0x300. Tests: test_versus_cpu 10 (2 new: back-out routing, unlock + re-lock with and without a DEBUG level).
4. `select_panels.c` PlayerPanel_Draw (VERSUS only): tags ty -32 -> -24 (y 18), names dy 0 -> 17 so their middle is
   216, the VS emblem lettering's middle (rows 205..227 measured on round 8's `r8_vs_stage.png`; names were at
   192..205).

## Build and runtime

Build `BAG2_build/tests/vcpu-1` (worktree, `ce_build.py build --experiment community --out`, BAG2CE_MAIN = worktree,
CRLF mirror applied): BIN sha256 `619ecb01529a1926586f88fb8a8cb6253c8f68c1a112da6b7ec06ca920f6ca27`, port gate
944 OK, BAG1 compatibility passed for all 12 ports, test_versus_cpu 10 OK, test_versus_cpu_pad_check 3 OK (`build2.log`;
`build1.log` failed only on the missing mkpsxiso copy). C import: 3 regions (CE_DebugSelect_Update, PlayerPanel_Draw,
C_SelectExitCode, whose one changed byte is the moved rivals_slots call).

Runtime (`runtime/vcpu_rt.py` -> `runtime/vcpu_rt.json`, own DuckStation `C:/workspace/ds_versus_cpu_20261120`, MCP
2517, `[Pad2] Type = None`, private card `memcards/vcpu_private.mcd` = BAG2_build/memorycards/BAG2CE.mcd sha 7322A7FB...,
cold boot, controller 1 only):
- Title > VS: game type 2, VERSUS_CPU 1. P1 picks; controller 1 picks P2: VERSUS_CPU 2, override 50, stage select.
- Triangle on the stage select: select state 1, P1 still decided (3), P2 choosing (1), VERSUS_CPU 1, override 0xFF.
  Right x2 moved P2's cursor (5 -> 1); P2's pick locked it again (2, 50) and reached the stage select.
- Heat's stage: Select opened the tracks, Triangle closed the list only (still stage select, both decided).
- Cross: the match ran 24 s in state 19 with g_PauseActive 0 throughout; pad status `0073 ff00` (controller 2 absent);
  screenshot `vcpu_match.png` shows gameplay, no CONTROLLER REMOVED.
- Layout (`vcpu_stage_heat.png`): "TRACKS" right under the stage name; 2P name lettering lines 206..222 (middle 214)
  against the VS lettering 205..227 (middle 216); 2P tag lettering lines 15..29 (was 6..20). `vcpu_back.png`: after
  the back-out the grey CPU cursor is on the grid, P1 chosen.
- Not run at runtime: the executable copy of the pause check (80035554; its pause routine is reached through a pointer
  outside the match), VERSUS with two controllers after these edits (covered by the unicorn tests: retail-identical
  unless VERSUS_CPU is 2), a 1st Groove variant's label under a lowered name in VERSUS (label_draw keeps it inside
  SAFE_BOTTOM 231, so a 1G label can come up under a name's last rows).

## Remaining binary dependencies / not done

- Live Studio import pending (as for rounds 4-8): `tools/versus_cpu_pad_check.py --apply`, BAG2CE_CompileC for the C
  (offline: `notes/arcade_songs_20261118/c_import_offline.py`), `tools/select_soundtrack.py --apply`.
- Ghidra renames: none new (Pad_ReadPressedCheckConnected already named in decomp/game_flow annotations).

## Pitfalls met

- Worktree build: junctions for BAG2_build/{candidate,ghidra,memorycards} and the ignored inputs, `generated` copied
  from the arcade worktree (same commit), BAG2CE_MAIN = worktree, CRLF mirror
  (`notes/versus_cpu_20261120/tools/crlf_mirror.py apply|restore`) for the remapping receipt
  ("Retail function binding entry changed in Ghidra: Options_DrawPopupFrame" without it).
- `widescreen.write_offline` writes edits.json as LF; converted back to CRLF.

# Round 2, 2026-11-21: select-screen hints, marks, RANDOM cell, grid wrap

User requests (verbatim, in order): (1) "move the square Play and stop button hint up a few pixels as its touching the
very bottom of the screen, and position it to the bottom corner of the screen when it appears" (2) "Move the tracks
button hint to be above the stage image preview" (3) "shrink the size of the change variant button hint slightly so its
not pertruding into the characters portraits" (4) "move the 1p and 2p indicators down more. on the top left of both
portraits, add the alt slot indicator, and to the top right of the portrait, add the alt indicator if the costume is
classified as an alt" (5) "for the very last unused icon (in both 1 player and 2 player), create a new "character", with
their name stating "Random". Use the question mark icon used by normal secret characters. When the Random is looked at,
it quickly cycles through all charcter portraits, at the same speed that the Random stage cycles through all preview
images (ensure that random stage is also using new preview images). Obviously, this character should select a random
character and variant for the player upon selecting the stage" (6, mid-task) "on the character select screen, allow for
pushing through the icons at the very edge, meaning that holding or pressing up on the very top will allow for jumping to
the icon on the same column at the bottom, and etc".

## Baselines

- Retail: the grid has no links past its edges (IconGrid_Initialize writes 0 there, decompiled in select_grid.c);
  CharacterSelect_LoadUnlocks has 18 objects; the RANDOM stage (StageCursor_Input, retail asm) shows a new available
  stage every 4th frame (g_SelectFrameCounter & 3 == 3), its picker modulo patched by tools/stage_ring.py to the ring.
- CE before this round (a0d2f7f): object 23 reserved (locked tile, Heat's record copies); the variant number and ALT
  (on odd variants) beside the 1P stats card only; PLAY / STOP 2 rows under the song box (icon to row 232, the last
  line shown is 231); "Select TRACKS" under the stage name; CHANGE VARIANT at 3/4 (222 units, the middle column's
  whole width); VERSUS tags at y 18; the variant package 7492 / 7680 bytes.

## Changes (all NEW CE)

1. `select_soundtrack.c`: PLAY / STOP at the screen's bottom right corner, fixed (HINT_RIGHT 500, HINT_TOP 214: icon rows
   214..227, 4 above line 231). "Select TRACKS" above the stage preview (VS_HINT_ABOVE 19: rows 57..70 at rest).
2. `select_variants.c`: CHANGE VARIANT at 11/16 (HINT_SIZE); draw_small_text takes x + alignment and size in
   sixteenths.
3. `select_panels.c`: VERSUS tags ty -16 (y 26). `select_variants.c` draw_marks: the variant number (01/04) at the
   portrait's top left, ALT at its top right while the variant's costume is 1 (the registry's alt costume; it was "odd
   variant" beside the stats card), in the choosing state and in VERSUS states 2..5; the stats-card copies are gone.
4. RANDOM, object 23 (select_grid.c LoadUnlocks: unlocked + selectable in game types 1 and 2 with CE marker 0;
   select_extension_tables.c: the secret dancers' question mark UV (88, 0), an empty name rectangle, profile all
   unknown -> "???"). select_variants.c frame_body: on the cell the portrait shows a random selectable dancer's variant
   (one with a portrait: not Hamm/Pinky) every 4th frame, the RANDOM stage's pace, and Select_PanelColors[23] takes
   its colour; the name is RANDOM in the stage select's own lettering (stats font, palette 3) at a name's size (2x, VS
   1.5x). Roll: ONE PLAYER (and a challenger) when the cursor is decided, 8 frames before CharacterSelect_TryCommit
   stores it (cursor index, costume, variant state, Profile_FormatText; the native commit, mirror rule and rival
   routes then see the dancer); VERSUS at the exit fade, after the stage is chosen (the native commit had stored id 0
   for the cell): the cursor, variant state and g_PlayerCharacter / g_PlayerCostume (commit_id = the native chain's
   mapping; identity variants by apply_identities), then the mirror rule (equal id and costume: the rolled side, P2
   when both, gets the other costume). Random pick: a selectable family uniformly, then one of its variants.
5. Grid wrap (select_grid.c IconGrid_Initialize): links wrap at all four edges; the locked-cell walk is bounded (a ring
   of locked cells, e.g. the secret row on a new card, leaves 0) and a link back to the cell itself is 0.
6. Space: the variant package outgrew its 7680 bytes (8692). Three more sections of the same link
   (tools/select_variants.py EXT_SECTIONS): ext1 800CFDB8..800D0000 (the package's runtime CLUT buffer moved to
   800C4400, RAM no row fills: after row 43's last sector, before Pinky's preview row 156), ext2 800CB178..800CB200
   (after Gas-O's label block), ext3 800D02B8..800D09D8 (rows 1..12 of Heat's supplied portrait TIM, blank: the upload
   sends its zero row 0 for all 13 blank rows, upload_portrait HEAT_BLANK). Main 6980 / 7680, ext1 472 / 584, ext2 76 /
   136, ext3 1384 / 1824.
7. Tests: tools/test_select_random.py (gate; unicorn: grid wrap, ring, self-link, the unlock per mode, the package's
   cycle, 1P roll, VERSUS roll + stored id/costume + mirror, ext layout). test_gaso_port: ext2 in the label tail.
   test_ending_ws_bars: the cave check skips overlays at the cave's own addresses (Character Select's LoadUnlocks loop
   now branches inside 800926C8..80092708 of its own code; only resident code can enter Stage Play's cave), a false
   positive, the invariant kept for the Main Executable.

## Build and runtime (round 2)

- `BAG2_build/tests/random-1` (worktree build, as round 1): gate 944 OK, BAG1 compatibility passed for all 12 ports,
  BIN `f4ee0985e55b68f5d226a09f3fc12a062fb7afe25fe2e23f44caa9612a636061`. Two earlier attempts failed on the gate:
  test_ending_ws_bars' cave false positive (above) and test_hamm_port's LoadUnlocks shape pin (it read the routine's
  entry; the routine outgrew its slot and the C build left `j 800945F0` there, its body in Profile_Draw's spare room;
  the test follows the jump; "object 23 must stay reserved" now says the constant masks never hold bit 23).
- `runtime/random_rt.py vs` (own DuckStation 2517, cold boot, controller 1 only): game type 2, unlocked 0xFFFFFF; Up on
  Heat -> 20 (Pinky), Down -> 0, Left -> 1 (Strike), Up -> 23 (RANDOM); on RANDOM 14 dancers and 14 panel colours in
  3 s; Heat R1 -> variant 1 ("02/04" + ALT), R1 -> 2; RANDOM decided (index 23, state 3); the CPU's pick; stage select:
  P1 still 23, still cycling; the RANDOM stage slot (24) showed stage ids 0..10, 13..18, 20..25 in 10 s (every added
  stage's own preview; 11 and 19 are not offered: Robo-Z's stage needs bit 11 of the stage mask, stage 19 is not in the
  ring); Heat's tracks: PLAY in the bottom right corner; stage decided: P1 rolled 15 (Michael Doi) costume 1, stored id
  15; the match ran 19 s in state 19 with no pause (screenshot rnd_match: M-DOI v COMET).
- Layout seen on random-1 and fixed for random-2: P1's "02/04" cut at x 0 (VERSUS rests P1's portrait partly off
  screen: the number keeps to x >= 0); RANDOM at 2x ran off the left edge (now 1.5x, VERSUS 1.125x); PLAY touched the
  right edge at x 500 (488).
- `runtime/random_rt.py 1p`: on RANDOM 10 dancers in 2 s; decided -> rolled 21 (Gas-O) costume 1 before the commit;
  stored id 22. The first rival was also Gas-O (route value 22) and the match stayed black in state 15 for 40 s.
  `runtime/pick_1p_rt.py 21` (Gas-O picked directly): rival 26 (Hiro 1G), the match plays. `pick_1p_rt.py 21 force=22`
  (direct Gas-O, every route's first rival set to 22): black in state 15 for 45 s, the same hang. A PRE-EXISTING port
  mirror-match hang in ONE PLAYER (Match_Prepare allows mirror matches; the RANDOM SELECT rival pool does not exclude the
  player's dancer), not caused by RANDOM; not fixed here.
- `BAG2_build/tests/random-2` (the three layout fixes): gate 944 OK, compatibility passed, BIN `3b45ab45...`; VERSUS run
  passed again (rolled Strike costume 1); RANDOM inside the portrait, PLAY clear of the edge, but "02/04" still lost its
  first column: the emulator's overscan crop, not the panel position. 1P run: rolled Kitty-N costume 0, the campaign's
  first match (Kitty-N v McLoad) plays; stats card "???" for RANDOM.
- `BAG2_build/tests/random-3` (the marks at least MARK_EDGE 14 inside the screen's edges): gate 944 OK, BAG1
  compatibility passed for all 12 ports, BIN `8d1af544130ca7f9d8ac47a4302b410ce3f6383ee17de56aecefca7bc5bc3ae9`
  (build5.log). VERSUS run: wrap as before, 14 dancers cycling in 3 s, the RANDOM stage 23 stage ids in 10 s, rolled
  Capoeira (10) costume 1 stored, match 19 s in state 19; "02/04 ALT" whole (rnd_css_heat_v2). 1P run: rolled Shorty
  costume 1, stored id 5, rival 23 (Heat 1G), 40 s in state 15; 1P layout shot rnd_1p_heat_v2.
- Private card sha 7322A7FB... unchanged after all runs; emulator shut down.
- Not run at runtime: the pool editor and SOUNDTRACK screen after these edits (RANDOM stays locked there by
  LoadUnlocks' marker test, unit-tested; the grid wrap applies there too), Practice, Dance View, a challenger with
  RANDOM, two controllers in VERSUS with RANDOM on both sides (unicorn: both rolled, mirror rule), the exit-fade frame
  with the rolled portrait (the screenshot comes too late, black).

## Remaining binary dependencies / not done (round 2)

- Live Studio import pending, as round 1: the C (BAG2CE_CompileC; offline c_import_offline.py was run: CharacterSelect_
  LoadUnlocks, IconGrid_Initialize, PlayerPanel_Draw and the Select Extension tables), `tools/select_soundtrack.py
  --apply`.
- Pre-existing, not fixed: a port mirror match in ONE PLAYER (e.g. Gas-O v Gas-O, possible with RANDOM SELECT rivals)
  stays black in state 15.
- Nothing committed for round 2; BAG2_build/candidate not rebuilt.
