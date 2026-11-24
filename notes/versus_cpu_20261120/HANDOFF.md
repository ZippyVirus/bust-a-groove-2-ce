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

# Round 3, 2026-11-22: P2 waits, joins as the CPU or controller 2, CPU tag, CPU LEVEL box

Round 2 committed first (7dd9dd8, local candidate-20261110 fast-forwarded in `C:/workspace/candidate-build-20261112`).

User request (verbatim): "Ensure that even when a second controller, the second player appears as a cpu on the 2 player
css until a input from the second player is detected. The second cursor and portrait shouldn't appear until either the
first players character is selected (cpu), or the second controller input is detected (human player). When either of
these happens, the second portrait grows to show comets color and portrait. The default background color (when the
second player is selected) should be the default blue (that's behind the CSS). When the 2nd controller input is
confirmed in the game, the standard confirm sound that is already in the sound bank should be emitted. When the cursor is
a cpu, the cursor text should say "CPU" in the same Tengoku mix font, size, and color. After choosing a cpus difficulty
(Easy, Normal, or Mix), another box appears (in the same style) titled "CPU LEVEL" (ensure the sizing works). By default,
the cursor is selected on 30. But the options range from 10-90. The selected cpu level should override the debug menu's
cpu level choice"

Readings taken: "the default background ... when the second player is [not there]" = P2's panel shows the middle
column's blue bands until it joins; "the cursor text" = the grid cursor's 2P tag (the 20x8 tag over the cursor), not the
large 2P emblem on the portrait; "difficulty (Easy, Normal, or Mix)" = the native command box.

## Baselines

- Retail: VERSUS needs two pads; both cursors choose from the start (SelectCursors_Setup); P2 starts on its last
  character; the command box (SelectUiSprites[9], entry 13 child 10, 112x56 4bpp, CLUT rows 487..489 one per mode: 0
  NORMAL, 1 MIX, 2 EASY highlighted) is drawn by CommandModeLabel_Draw (CommandMode_Input when anim_timer > 8,
  PlayerPanel_DrawCommandMode growing it from its middle over 8 frames). Decompiled already: select_cursor.c,
  select_panels.c, select_flow.c (SelectState_Choosing skips inactive cursors; CharacterSelect_TryCommit needs both
  anim_timers >= 8), PanelBackground_Draw (the bands span g_PanelSlot[0].x + 152 .. g_PanelSlot[1].x).
- CE before this round (7dd9dd8): P2 was the CPU only while controller 2 was missing (pad status), from the start of
  the select, its cursor and portrait shown at once; P2's level 50 unless DEBUG > P2 CPU LEVEL was set; the grid tag
  said 2P (grey for the CPU).

Mid-task (verbatim): "Square should be the button to revert the player character back to a CPU, even for player 1. And
make sure that you shrunk the size of the change variant text hint slightly / The square button only works when
selecting a character, not when the the character is already confirmed. No controller hint is needed as of now / The
Random character name should be in the Tengoku Mix font, generated from the project site". Readings: Square hands a
choosing player's own side to the CPU only while both sides are players (someone always plays); the CPU side's own
controller pressing any button takes it back; "the project site" = the Lettering Studio (its renderer).

## Changes (all NEW CE)

1. Who plays each side (`select_soundtrack/versus_players.c` Versus_Update + route, resident; `versus_cpu.c` is now a
   thin wrapper in the 800A8C00 slot: restores a locked CPU's override at a new select, clears the state outside
   VERSUS, calls Versus_Update at 800C40A0). VERSUS_CPU[0]: bits 0..3 = 0 both players, 1 CPU (steered by the other
   player once it decided), 2 locked, 3 P2 waiting; bit 4 = the CPU side is P1. Every VERSUS select starts at 3; P1's
   decided dancer -> 1; the CPU side's own controller (status 0, digital/analog) pressing anything before the lock ->
   0 (the press only joins); Square on a choosing player's own pad while both are players -> that side 1; the CPU's
   decided cursor -> 2, override[side] = its CPU LEVEL (cursor byte +1D), the DEBUG value saved in [1] and put back.
   Routing generic per side (steering, Triangle steps the player back, stage-select back button). The match pause check
   still reads [0] == 2 (P2 locked: controller 1 only); a locked P1 (0x12) keeps the retail check (both pads are in).
2. Screen (`select_variants.c` versus_ui + vs_box, row 212): P2 hidden while waiting (cursor inactive, anim 0 blocks
   TryCommit, panel slot x 512 so PanelBackground_Draw's bands reach the edge); join -> Comet, Portrait_Upload, 8-frame
   grow of portrait + Comet's colour (Soundtrack_VersusDraw), then the native wipe-in; confirm sound 0x201 when a player
   takes a side or Square hands it over; CPU LEVEL box for the CPU side (P1's at x 19, P2's at 383): Cross on the
   command box opens it (native box hidden: SelectUiSprites[9].h = 0 while open), Up/Down 10..90 (held: every 15
   frames), Cross decides, Triangle reopens the command box; 30 at first.
3. Drawing (`versus_players.c` Soundtrack_VersusDraw at 800A8560, tags, quad): the box = retail command box with
   VS_BLANK_CLUT + title + values (tools/versus_level_art.py); the tags: every VERSUS frame GP0 A0 loads of the portrait
   tags' CLUT (512,481) entries 1..10 and the grid tags' (528,485) 2..9 (grey for the CPU side: P1 1,3,6,8 / 2,5,8; P2
   4,9 / 3,4,6) and GP0 80 copies of each side's CPU tag or retail tag over the grid tags (544,376 / 544,384), then GP0
   01. Replaces round 8's tag_colours.
4. IconGrid_DrawCursor (select_grid.c): the CPU side's frame colour grey (P1 too); the two tag blocks are one loop
   (slot room); alloc_sprt noinline (it is a placed local function).
5. Art: tools/versus_level_art.py (page 13, VRAM 832,0: free on the VERSUS select and the SOUNDTRACK screen; 768,0 held
   texels on the SOUNDTRACK screen): CPU LEVEL title (91x6, the COMMAND header's lettering, C from retail, P U L E V
   drawn), values 10..90 (216x10, NORMAL's style), CPU tags for both sides, retail tag copies, the blank CLUT.
   tools/random_name_art.py: RANDOM in Tengoku Mix via the Lettering Studio renderer (lettering_font.studio_font /
   native_pixels, select one-line preset 176x34 fill, select palette), committed as tools/assets/select/random_name.tim
   + .json (git add -f), uploaded to (960,420) = page 31 v 164; select_variants.c label() draws it with the name CLUT and
   command-mode row at the name's scale (draw_small_text lettering before). Needs pip fontTools, skia-pathops, aggdraw
   only to regenerate.
6. Resident room: tools/select_soundtrack.py RESIDENT_GAPS r, q (800A8560..800A87FF: the preloader's own zero tail),
   s (800C40A0..800C43FF) and t (800C4600..800C47FF) (RAM after row 43's data / around PORTRAIT_CLUT, dead once the
   select's rows load, before Pinky's row 156 at 800C4800); the code child is a table {count; address, words, words}
   and soundtrack_preload.c copies each (preloader 560/560 bytes). The preloader now runs (HUD pack read) in the ONE
   PLAYER select too (marker 0, game types 1 and 2), for the RANDOM name; the art child cap 0x4000.
7. CHANGE VARIANT hint 10/16 (was 11/16).
8. Tests: test_versus_cpu (12, rewritten: slot + resident together), test_versus_join (9, new, in the gate),
   test_song_title (code child table), test_sound_soundtrack (all resident gaps), test_pool_variant_shading (loads the
   package's ext sections).

## Build and runtime (round 3)

- `BAG2_build/tests/vsjoin-1` (P2-only version, before the Square request): built, gate passed; runtime `cpu` case
  passed (P2 hidden at entry, Comet growing in, CPU tag in VRAM, CPU LEVEL 30 -> 40 -> 10 -> 30, Triangle, locked 40,
  match with P2's override 40).
- `BAG2_build/tests/vsjoin-2` (final): gate passed (`build7.log`), BAG1 compatibility passed for all 12 ports, BIN
  sha256 `f3a270eb484b3f198e45717c0bdbce0f1c1be4ec101e0c938bcdaf98bec4b8a0`. Runtime (`runtime/vsjoin_rt.py` -> `vsjoin_rt.json`, own DuckStation 2517, cold boots):
  - `cpu` ([Pad2] None): as vsjoin-1; the match ran 19 s in state 19, VERSUS_CPU 2, P2 override 40.
  - `onep`: the ONE PLAYER select loads in 1.1 s with the HUD pack read; RANDOM's Tengoku Mix name (`vj_1p_random`).
  - `square` ([Pad2] DigitalController): controller 2's Start joins (0); its Square: P2 the CPU (1, grid tag CPU);
    its Cross: a player again (0, 2P tag); P1's Square: 0x11 (P1's tag CPU, P2's 2P; grey 1P cursor/tag/streak,
    `vj_sq_p1cpu`); P2 picks; controller 2 steers P1 to Strike, P1's CPU LEVEL box on the left (`vj_sq_p1_level`),
    Down, Cross: 0x12, P1 override 40; the match ran 19 s with P1 the CPU.
  - `human` ([Pad2] DigitalController): P2 hidden at entry with the pad in (3); controller 2's Start: grow, 0, 2P tag;
    both pick (P2 through the native command box), match with no override.
  - Private card sha 7322A7FB... unchanged; [Pad2] back to None; emulator shut down.
- Not run at runtime: holding Up/Down in the CPU LEVEL box (unit-tested), backing out of the stage select with P1 as the
  CPU (unit-tested), the SOUNDTRACK screen after the preloader change (its uploads go to VRAM free there, unit-tested
  layout), the pool editor.

## Remaining binary dependencies / not done (round 3)

- Live Studio import pending (as rounds 1-2): the C (BAG2CE_CompileC; offline c_import_offline.py was run: 10 regions,
  the planner re-placed helpers after IconGrid_DrawCursor), `tools/select_soundtrack.py --apply` (preloader).
- The large 1P/2P emblem on the portraits still says 1P/2P (only its colour greys for a CPU side); the user asked for
  the cursor text.

# Round 4, 2026-11-22: CPU level kept on the card, "Random", P1's mark, the "Cpu" portrait emblem

User (verbatim): "Ensure that the selected cpu level persists through saves, as in when you go select the cpu level in the
menu, the cursor is already highlighted on the last selected cursor / Only the R in random should be capitalized. Also,
the capital D here looks broken anyways / The 01/04 on the top left of the first character should be a couple of pixels
to the left. And remember that the 2p should say CPU on its cursor on its portrait. Remember to use Tengoku mix to
generate it. Only the C should be capitalized, and it should be in the same font. You can reuse the the lowercase p in 2p"

## Changes (all NEW CE)

1. CPU level on the card: the save tail (Song_Ram + 4; soundtrack_pick.c packs it into each card record at +0x94)
   grows 52 -> 56 bytes (tools/soundtrack_songs.py TAIL_SIZE; CAPACITY stays 51 entries); byte CPU_LEVEL_AT 52 (record
   +0xC8, always zero on older cards) = the last locked CPU level. Versus_Update: every select seeds both cursors'
   level from it (30 when 0 or out of 10..90); a lock writes it. vs_save (gap c): at the select's exit fade (match or
   title), dark frame, a level changed in this select is saved to the card with the SOUNDTRACK screen's save() (its
   update() snapshots the tail on entry in VERSUS too). A level set and kept without leaving the select is saved at the
   next exit.
2. RANDOM's name: "Random" (tools/random_name_art.py TEXT; same preset, palette and VRAM place).
3. P1's variant number 2 pixels further left (select_variants.c MARK_LEFT_EDGE 12; MARK_EDGE 14 stays for ALT on the
   right). In DuckStation's default overscan crop the left edge of its first digit is now just cut.
4. Portrait emblem "Cpu" for the CPU side (P1 or P2): tools/cpu_emblem_art.py renders C and u with the Lettering
   Studio's Tengoku Mix renderer (fill, boxes 30x20 and 24x16) mapped onto the emblem's inks (outline 15, yellow ramp
   10..13), committed as tools/assets/select/cpu_emblem_glyphs.json; tools/versus_level_art.py emblems() composes them on
   the retail emblem (its p kept, the digit's yellow turned outline black, C at x 18 / 21, u at 67, 3) and uploads the
   two "Cpu" emblems and the two retail ones to x 832..879, y 64..119; versus_players.c tags() copies the CPU side's
   "Cpu" emblem (else the retail one) over the emblems (VRAM 534,320 / 534,348) every VERSUS frame (prim 32 words). Tag
   tables moved to gap q (gap t room). Art child cap 0x5000.
5. Tests: test_versus_cpu 13 (the kept level: seeding, out-of-range values, the lock writing it), test_versus_join 9
   (emblem sources per side, emblem uploads and the kept p).

## Build and runtime (round 4)

- `BAG2_build/tests/vsjoin-3` (before the card save at exit): gate passed; runtime `persist`: entry tail 0 -> box 30,
  locked at 60 (tail 60), back to the title and VERSUS again: both cursors 60, the box opens on 60; P2's "Cpu" emblem
  (`vj_persist_60`). `card`: the SOUNDTRACK screen did not save (its snapshot already held the new level), cold boot
  read 0: hence item 1's vs_save.
- `BAG2_build/tests/vsjoin-4` (final): gate passed (`build9.log`), BAG1 compatibility passed for all 12 ports, BIN sha256
  `7ec721b74543ab8ec4d0bdbe85475696312a9bdd31e5626c7c0f3bbac01565e5`. Runtime: `card`: locked at 80, back to the title
  (the exit saved: the private card changed), cold boot: tail 80; `persist` after that cold boot: entry level 80 on both
  cursors, the box opens on 80; `square` ([Pad2] DigitalController): P1 Square -> CPU, P1's "Cpu" emblem and grey tags
  (`vj_sq_p1_level`), P1's box opened on 80, locked at 90 (P1 override 0x5A), the match ran. The private card was
  restored from BAG2_build/memorycards/BAG2CE.mcd (7322A7FB) and [Pad2] set back to None.

# Round 5, 2026-11-22: the slit in Random's a

User: "The Random title has a little slit on the a". The Tengoku Mix contours join the a's hook to its stem (and the d's
bowl to its stem) with a gap thinner than a pixel, which the 34-row raster showed as a 1-pixel darker column inside the
yellow. tools/random_name_art.py close_seams(): a fill pixel between two bright fill pixels takes the darker of them, and
the seam's anti-aliased top pixel the average of its neighbours (6 pixels changed: the a rows 14..16, the d, n and m
joins). Build `BAG2_build/tests/vsjoin-5`: gate passed, BAG1 compatibility passed, BIN sha256 `5aebd76e091fcf9853069ef1d3ff712003ea9c9740c0dfe4d9cd98295a1d547f`; runtime ONE
PLAYER RANDOM cell (`vj_1p_random`): the a is solid. Private card unchanged.

# Round 6, 2026-11-22: one "Cpu" lettering for both emblems

User: "The p on the player 1 cursor appears differently, and the positioning of the letters is completely different
between the first and second players cpu cursor. As well, some pixels can be seen between the C and p on the second
cursor". tools/versus_level_art.py emblem_word(): one 28x96 lettering for both sides (Tengoku Mix C at x 21, the 2p
emblem's p as its connected yellow shape plus the outline within 2 of it, so no pixel of the 2 comes along, the Tengoku
Mix u at 67, 3); emblems(): each side's emblem with its old letters removed (yellow and outline ink within 6 of it: the
1p's outline reaches that far up), the lettering put in, and where old letters were, black within 2 of the new
lettering (no notches where the old outlines merged). The round-4 version kept each emblem's own p, placed the C per side
and turned the 2's yellow into black up to column 48, which left the 2's column-49 yellow between C and p. Test:
test_versus_join (equal lettering on both sides, the 2p's p, no stray yellow). Build `BAG2_build/tests/vsjoin-6`: gate
passed, BAG1 compatibility passed, BIN sha256 `f976101fdd212ac673c379ef2485e8353bddf6efecc7e70561f8e053ed932765`; runtime `square` ([Pad2] DigitalController): P2 and P1 as the CPU
show the same "Cpu" (`vj_sq_p2cpu`, `vj_sq_p1cpu`, crop `vj_emblems_crop`). The VERSUS exit saved the level to the
private card (as designed); the card was restored from BAG2_build/memorycards/BAG2CE.mcd, [Pad2] back to None.

# Round 7, 2026-11-22: P1's mark to the right, the u closer and lower

User: "The 01/04 needed to shift to the right, not the left / The u on the second Cpu is also too high / The p and u need
to be way closer, and the u needs to be slightly lower". select_variants.c MARK_LEFT_EDGE 12 -> 16 (2 pixels right of
the original 14). tools/versus_level_art.py EMBLEM_U_XY (67, 3) -> (66, 5); the u is drawn after the p, over its outline
but never its yellow, and a u-yellow pixel next to the p's yellow becomes outline (a 1-pixel line between them; the u's
slanted left stem leans into the bowl). Build `BAG2_build/tests/vsjoin-7`: gate passed, BAG1 compatibility passed, BIN
sha256 `ef1201de777b681ff5b170a2cee0d6c6fcfb58f4cc63a45b099d88bb83d3aa3d`; runtime `square`: P2 and P1 "Cpu" emblems and P1's "01/04" whole (`vj_sq_p2cpu`); card restored.

# Round 8, 2026-11-22: approved Cpu spacing, the streak kept whole

User: "Ask for my approval for the Cpu design before building. The p and u needs to move to the left, and the u needs to
be a couple of pixels to the right" (preview `art/cpu_emblem_proposal.png` sent, then "Approved, just ensure the grey by
the C is not broken in game"). tools/versus_level_art.py: EMBLEM_P_DX -5 (the p 5 left: 2 pixels of black after the C),
EMBLEM_U_XY (63, 5) (3 left: 2 further right of the p than round 7). Streak: the old letters' removal now takes their
yellow and their ink within 9 of it except ink within 2 of the streak's own colours (red / blue), so the streak's grey
shading and edges stay as retail (the 6-pixel removal had cut P2's grey under the C and P1's edge); the 2-pixel outline
margin became gap bridging (black only between new letters, across or down), which removed P1's black point above the
C-p joint. test_versus_join: retail streak pixels unchanged outside the lettering, the moved p. Build
`BAG2_build/tests/vsjoin-8`: gate passed, BAG1 compatibility passed, BIN sha256 `bb7b3a608ff81527a8314ca92298f62689699da971e4cec8134c15676f472254`; runtime `square`: both "Cpu"
emblems with the streak whole (`runtime/shots/vj_emblems_crop.png`); card restored, [Pad2] None.

# Round 9, 2026-11-22: the outline under the p, P1's stray pixel under the C

User: "And ensure the lettering looks the same on both p1 and p2 / It needs to have a single solid color, and all strokes
connected"; a one-colour, closed-outline proposal (`art/cpu_emblem_solid_proposal.png`) was rejected: "No, this isn't
correct. Maintain the top version, but ensure the stroke is connected under the p", then "There's some pixel bothering
under the left cursor C" (approved preview `art/cpu_emblem_under_p.png`, "Build"). The lettering is round 8's, unchanged
and the same on both sides. tools/versus_level_art.py emblems(): EMBLEM_UNDER_P (rows 17..22, columns 52..61): the clear
notch right of the p's stem below its bowl (blank pixels with art within 5 on both sides of the row) is black on both
sides; a 1-2 pixel hole in a row of the art where the old letters were gets the retail pixel back (P1's lone black pixel
under the C sat between two such holes: the streak's bottom edge is the retail 1p's again). 9 pixels change on P1, 16 on
P2. Open: P2 keeps two 1-pixel notches where the streak meets the lettering (row 5 column 22 by the C, row 22 column 47
left of the p's stem); not changed without approval. test_versus_join: no row holes in P1's emblem or under P2's p, P1's
edge under the C as retail. Build `BAG2_build/tests/vsjoin-9`: gate passed, BIN sha256 `12581c4130ed5f78e4dbb02b2d8f22a3d7b54ffe710ef88355d95c0241bda4e1`; runtime `square`: both
"Cpu" emblems (`runtime/shots/vj9_emblems_crop.png`); card restored, [Pad2] None.
# Round 10, 2026-11-22: RANDOM's panel one colour; its cycle checked against the unlocks

User: "Pick a single color for the background of random to avoid potential seizures. And ensure the portraits correctly
reflect what characters are actually unlocked" (after `art/random_cycle.gif`, `runtime/random_gif_rt.py`: the panel
took each shown dancer's colour every 4th frame). select_variants.c: RANDOM_PANEL 0x00E8B860 (r 60 g B8 b E8, the
select's own blue: PanelBackground_Draw's lower band, the colour behind the waiting P2) written as Select_PanelColors[23]
by upload_assets whenever the screen changes; the per-pick copy of the dancer's colour is gone. Unlocks: random_pick
already took selectable_mask (= unlocked_mask outside Dance View); the cells with "?" art in the GIF are the six secret
dancers (objects 12..17, Columbo .. Hustle Kong), whose icon is "?" even when unlocked, and the test card has them all.
Runtime `runtime/random_shown_rt.py` (200 stepped frames each): completed card, masks 0xFFFFFF, one panel colour;
`locked` (save flags 8004F667..6E cleared at the title, as a new card), masks 0xFC07BF, shown 0-5, 7-10, 18, 21, 22, never
Pander, Robo-Z or 12..17, one panel colour. test_select_random: the panel colour, and 200 cycle frames + 40 rolls on a
locked mask. Some portraits paint their own background (Shorty's purple), which covers the panel as before. Build
`BAG2_build/tests/vsjoin-10`: gate passed, BIN sha256 `dd0c5b5064392ac74764d702c49d482d6db02858cfc8bf9cf91da6de49299163`; GIF `art/random_cycle_one_colour.gif`; card unchanged.
# Round 11, 2026-11-22: no RANDOM tile in the Character Pool editor

User: "Ensure that random is not a character that appears in the pool select menu, have its icon gone there". RANDOM was
already locked there (CharacterSelect_LoadUnlocks unlocks object 23 only for marker 0 in game types 1 and 2), so the
cursor skipped it and Cross could not add it, but its retail locked tile showed (`runtime/shots/pool_before.png`).
select_variants.c pool_frame (marker 4 only) now puts icon 23 at y 400 every frame, as IconGrid_Initialize does for
Pander there. First tried in IconGrid_Initialize (select_grid.c), but that is an in-place Studio C function and the build
refuses it until `tools/ce_c.py build` runs with Studio open, so the package does it instead. SOUNDTRACK (marker 5),
the ending viewer, Dance View and the other selects still show the locked tile in that cell. Runtime
`runtime/pool_cell_rt.py` (Options > TWEAKS > RIVALS, now the first TWEAKS row, > CHARACTER POOL): icon 6 and 23 at y 400,
the cell empty (`runtime/shots/pool_after.png`); ONE PLAYER still cycles RANDOM on one panel colour. Build
`BAG2_build/tests/vsjoin-11`: gate passed, BIN sha256 `6ddd3bf9fb524f32875f8d7664919bed6318b69512e29680ad69e07dca158220`; card unchanged.
# Round 12, 2026-11-23: no RANDOM tile on any select that does not offer it

User: "Yes, hide it everywhere" (after round 11, asked whether SOUNDTRACK and the other selects should lose the locked
tile too). The round-11 pool-editor line moved to the top of select_variants.c pool_frame, which CE_Pool_SelectUpdate
calls on every select: when unlocked_mask lacks object 23 (anything but the ONE PLAYER and VERSUS selects with marker 0),
icon 23 sits at y 400. Runtime `runtime/random_cell_rt.py` (cold boot per case): SOUNDTRACK (marker 5) y 400, PRACTICE
(game type 3) y 400, CHARACTER POOL (marker 4) y 400, ONE PLAYER and VERSUS y 140 with the RANDOM tile
(`runtime/shots/cell_all.png`; the SOUNDTRACK shot shows its stage page). Not visited: Dance View and the ending viewer (same
rule: their masks lack bit 23). Build `BAG2_build/tests/vsjoin-12`: gate passed, BIN sha256 `0d3cb5bc0b27028cd88b0848d87360b2d135959c3fcc1af5f969039986aa0cd7`; card 7322A7FB.
# Round 13, 2026-11-23: last VERSUS dancers and command difficulties kept; the variant marks' places per screen

User: "the previous selected character in versus mode should persist when going back into the versus screen. as well,
the positioning of 01/04 on the versus screen needs to be a couple of pixels to the left. and the positioning of this
indicator, and the alt indicator should only be the way it is on the multiplayer screen, not the single player screen.
as well, ensure the soundtrack menu inherents from the versus screen stage select", then "have the command difficulty
persist like the cpu difficulty does".
- Save tail (tools/soundtrack_songs.py VS_LAST_AT 53): [53] P1's and [54] P2's last VERSUS cell + 1, [55] each side's last
  command difficulty (2 bits per side). In the tail, so on the card whenever the card is saved; RAM until then.
- versus_players.c Versus_Update: at the stage select vs_keep (gap e) keeps both cursors' cells (RANDOM's 23 before its
  roll); at the setup frame vs_open (gap c) puts them in g_PlayerCharacter, where SelectCursors_Setup opens the cursors
  (the other modes overwrite g_PlayerCharacter). Soundtrack_VersusDraw grows P2 in its own panel colour; tag_grey moved to
  gap r (q's room). Gap s had no room for the loops (GCC peeled them, 160 bytes), hence the two row-212 helpers.
- select_variants.c: versus_ui keeps P2's kept cell at the join (Comet only without one); command_keep: a command box
  opens on the side's kept difficulty and keeps the one shown (every select with a box; the native code clears
  command_mode on each Triangle back-step). draw_marks: VERSUS keeps the portrait corners (MARK_LEFT_EDGE 14, was 16);
  every other select has the number and ALT beside the stats card again (STATS_INSET / COUNTER_GAP / ALT_GAP, the
  pre-round-2 layout, only while Profile_Draw draws the card). Variants are not kept (no room). Room: frame_body and
  label at SV_COMPACT (optimize without jump threading, -130 bytes; pool_frame keeps its plain signature for
  test_ported_end_shots), pool_bit moved to ext1.
- Tests: test_versus_cpu (the cells kept at the stage select and reopened; the harness now loads row 212's parts),
  test_select_random (the command box opens on the kept difficulty in 1P and VERSUS).
- Runtime `runtime/vs_persist_rt.py`: VERSUS P1 Comet (2) at difficulty 2, the CPU Shorty (5) at 1: tail 03 06 06; back to
  the title and VERSUS again: P1 on 2, its box on 2, the CPU joins on 5, its box on 1; ONE PLAYER Heat R1: ALT above and
  02/04 below the stats card (`runtime/shots/vp_all.png`). Not done: "the soundtrack menu inherents from the versus
  screen stage select" (meaning asked). Build `BAG2_build/tests/vsjoin-13`: gate passed, BIN sha256 `63c1562d7c33b688ea2f423bd7b1f528ac09e82918fdb58c8dcdcc82abefe70b`; card restored.
# Round 14, 2026-11-23: SOUNDTRACK on the VERSUS stage select layout

User (asked what "the soundtrack menu inherents from the versus screen stage select" meant): "Soundtrack should take the
stage select, its layout, and how the track menu pops open and closes, moving the stage select up". select_soundtrack.c:
enter() puts the stage panel at REST_Y 76 (the VERSUS rest; STAGE_Y 37 until now); draw() runs the VERSUS box path on
both screens (the box grows up from its bottom over OPEN_FRAMES, pushing the preview, name and arrows up to STAGE_Y, and
back down as it closes; SOUNDTRACK's box grew from its middle under a raised stage before); the "Select TRACKS" hint
above the stage on both screens, and Select opens the list on SOUNDTRACK too (Cross as before). test_sound_soundtrack:
SOUNDTRACK at 76, Select / Cross open, the stage rises to 37, back to 76 after closing. Runtime
`runtime/st_layout_rt.py st` (stepped frames): panel y 76 x8, 72 67 62 57 52 47 42 37, open, 42 .. 72 76 after Triangle
(`art/soundtrack_track_menu.gif`). Build `BAG2_build/tests/vsjoin-14`: gate passed, BIN sha256 `e94e3f5067e91209723c7761471e3d3bc12c997b7f435823f5a58b735acf294e`; card unchanged.