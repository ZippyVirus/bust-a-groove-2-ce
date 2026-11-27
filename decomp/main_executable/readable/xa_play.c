/*
 * xa_play.c -- notes on Xa_Play 80035760..800358C7 (Main Executable). The code is in xa_track_map.c since 2026-11-27
 * (one implementation: vanilla Xa_Play with the CE route chain and the final-link track map marked, compiled and proven
 * by tools/prove_exe.py against the USA, prelink and disc executables; tools/proof_units/exe_x1.py). The caller list
 * and the chain history below stay here.
 * Decompiled 2026-11-18 with Options > SOUNDTRACK (notes/soundtrack_menu_20261118/PLAN.md s5). Evidence: MIPS listing
 * of the current Studio bytes (patches/ghidra/edits.json workspace image), read instruction by instruction.
 *
 * Retail: the third word, 80035768, is `move s1, a0` (s1 = track). CE replaces it with a `j` into a chain of NEW CE
 * routes that each may change s1 and then continue. Prelink: Hamm/added-stage route 80038E80 -> Frida 8004AA44 ->
 * the retired TWEAKS swap 8002ECF0 -> 80035770. Disc (final link): Fever 8005F6D0 (bag1_fever.install) -> 80038E80
 * -> 8004AA44 -> Song_XaHook 8002ECF0 (soundtrack_pick.install, NEW CE 2026-11-18) -> back to 80035770. Song_XaHook
 * replaces the retired TWEAKS soundtrack stub at 8002ECF0 (decomp/legacy_features CE_SoundtrackTrack_Legacy):
 *
 *     if (track & 0x100) s1 = track & 0xFF;              // exact request (the SOUNDTRACK preview), no pick
 *     else               s1 = Song_Pick(track);          // registry variant group: the scene's rolled variant
 *
 * Callers found by scanning every component for `jal 80035760` (Confirmed): Main 80035B34 (Xa_Update loop restart,
 * flag 1), Game Flow 800987C4 / 8009DD4C (the match song, track byte 8008A308) and 800990F4 (track 28), Character
 * Select 80092968 (select music 13, or 14 when 8005FB71 is set), Title and Options 80092630, 8009305C / 8009309C (BGM
 * TEST hand-off, decomp/options/readable/sound_options.c) and 800988FC (track 30). 8008A308 is written by the match
 * setups (Main 8001E2D0, Game Flow 80096578 / 80099CA0: = g_Stage 8005FB56, then Scene_LoadStep(0)) and by Game Flow
 * 8009D95C (stage, or table 80052E14[stage - 12] for stages >= 12). So every stage song, Dance View's included,
 * reaches the pick through this entry; which 8009D95C caller is Dance View is not established (Likely Mode 1's).
 */
