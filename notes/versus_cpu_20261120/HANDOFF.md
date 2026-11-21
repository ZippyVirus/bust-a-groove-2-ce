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
