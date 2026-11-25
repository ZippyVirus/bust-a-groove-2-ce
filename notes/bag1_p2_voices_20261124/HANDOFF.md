# BAG1 port voices: VS winner calls and Hamm's Fever SFX (2026-11-24)

Branch `claude/bag1-p2-voices-20261124`, cut from `candidate-20261110` = 2b33eb3 (image B4AA5B6F). Port and sound code
only; no combat files. Worktree `.claude/worktrees/hungry-cerf-0fa17f`.

User reports (verbatim):
1. "Hamm's 2 player voice when winning does not play. Ensure all BAG1 character ports have their 2nd player announcer
   lines from the first game."
2. "Hamm's sfx plays over and over again when he got a fever time as the second player with Kitty-N first groove as the
   first on Kelly's first groove stage."

## Baselines

- Retail: BAG2 USA SLUS_011.59 / BUST2.BIN (`extracted/USA`); BAG1 USA SCUS_942.63 (`extracted/BAG1_USA`), BAG1 JPN
  (`extracted/BAG1_JPN`).
- CE: candidate 2b33eb3, image B4AA5B6F (`BAG2_build/candidate`, copied to `C:/workspace/p2voices_base` for runtime).

## 1. VERSUS winner call (fixed)

"2 player" is VERSUS (game type 2). BAG2's per-character VS lines (all through `Sfx_PlayInSlot` 8002D050, which plays
the FIRST `g_SfxTable` entry with the id; readable C `decomp/main_executable/readable/sfx_lookup.c`, NEW decompilation):

- intro name calls: P1 `LoadNameVoice[id][0]`, "vs" 0x3130, P2 `LoadNameVoice[id][1]` (Scene_LoadStep 80034DEC..);
  P1 rows hold 0x3n00, P2 rows 0x3n01. All ports right already (P1 rows: BAG1's P1 take; P2 rows: BAG1's P2 take).
- winner call: Game Flow `MatchEnd_DecideWinner` step 3 (`match_end_vs_practice.c`):
  `Sfx_PlayInSlot(14, WinnerVoiceId[winner id])`, then "wins" 0x100.

Cause: Frida (id 19) and Hamm (id 20) had no registry `winner_voice`, so `native_tables` gave them the template's
(Heat's 0x1007). Their banks are 0x1Cxx / 0x1Dxx: no 0x1007, so the call found nothing (Sfx_PlayInSlot returns -1) and
the win was silent, as P1 or P2. Frida's remap at Main 8002D868 (0x1000..0x1007 -> +0xC00) needs `g_SfxSide` != 0,
which only clip events set; the winner call runs with 0. Candidate table (8005F050 linked): ids 19, 20 = 0x1007.
Every other port already had its BAG1 winner id renumbered into its own bank (Gas-O 0x2404 ... Robo-Z (1G) 0x2D01).

Fix (shared, registry -> tables): `tools/bag1_ports.json` Frida `winner_voice` (BAG1 80054E3C[2] = 0x1104 ->
FRIDA_SFX), Hamm (80054E3C[3] = 0x1307 renumbered with his bank); `native_tables.character_overrides` now raises when a
record has no `winner_voice` (it was "optional, default the template's"). `test_frida_hamm_ids` expects the new ids.

Gate: `tools/test_port_voices.py` (added to `check_port_compatibility.py`): every gated port + Pinky, both sides, both
costumes: winner id and the side's name-call id resolve in that side's overlay row to BAG1's own sample (USA or JPN
disc), and P1 rows hold no 0x3n01 / P2 rows no 0x3n00. On the unfixed candidate it fails exactly the 8 Frida/Hamm
winner rows; name calls pass for all (Hiro (1G) against the JPN disc).

Their banks then also moved out of the native range (section 2), so the final ids are Frida 0x2E07, Hamm 0x2F07.

## 2. Hamm's Fever SFX repeating (fixed)

Repro (runtime, base image B4AA5B6F): VERSUS, P1 Kitty-N (1G) CPU 80, P2 Hamm, stage 20 (Kelly (1G)), both scores
forced above the Fever threshold within 1000 points (`voices_rt.py debug 7 2 19 0 20 both`) so both dance Fever
(`g_FeverMode` 2). `Sfx_Play` from the clip-event player (return 8002AE68, type-2 events, both sides) was called 1,025
times: on single frames, every native's 0xNN00 (25 times each) and 0xNN01 (33 times each), 0x1000..0x2101 with Columbo's
0x1C04/0x1C05. All missed except Hamm's 0x1D00 / 0x1D01, which played every time: "Hamm's sfx plays over and over".

Cause: `CharAnimBlock[id][1]`, the second Fever child (rows 33..50, one near-identical copy per native, row 35 8 bytes
shorter), holds the shared two-dancer routines; their sound events name every native's ids on one frame and only the
dancer's own bank answers (`decomp/main_executable/readable/sfx_lookup.c`: first loaded entry with the id plays).
Hamm's bank was renumbered to 0x1Dxx = native Sushi Boy's (id 13, rows 121/122); Frida's to 0x1Cxx = Columbo's (id 12,
rows 113/114; she answered 0x1C05). The same overlap also made the earlier-opened bank answer both characters' ids
against Sushi Boy / Columbo, winner calls included. Not stage- or Kitty-specific: any two-dancer Fever with Hamm/Frida.
A one-dancer Fever (mode 1) plays only the dancer's own clips: two baseline runs showed Hamm's BAG1 32-beat routine
once (0x130B "step" x8-12, his most-used BAG1 dance sound, authentic) and no stuck SPU voice.

Fix (shared rule + both ports): Hamm 0x2Fxx (`hamm_assets.HAMM_SFX`: bank, clip/Fever events; burger `SFX_LAND`
0x2F06), Frida 0x2Exx (`FRIDA_SFX`; `frida_fx.SFX` 0x2E06 for the installed reflect build, `BASELINE_SFX` 0x1C06 keeps the
frozen generated baseline; Main 8002D868 remap +0x1E00, `ghidra/assembly/frida_runtime.s`), winner ids 0x2F07 / 0x2E07.
No bank or code used 0x2E/0x2F (scan of the built exe and archive). The three code immediates are Studio edits:
`patches/ghidra/edits.json` changed offline (9 bytes: 4 Hamm overlays, 4 Frida overlays, Main); `hamm_burger.py` and
`frida_fx.build(reflect=True)` reproduce the edited bytes exactly. **Canonical Studio import pending** (integration).
Gate: `test_port_sfx_ids_are_their_own` (port SFX ids outside 0x1000..0x21FF and unique) and
`test_shared_fever_block_names_natives_only` (the retail premise).

## Runtime

Own DuckStation `C:/workspace/ds_p2voices_20261124` (portable copy, MCP 2471, private card copy
`memcards/BAG2CE_select1p.mcd`, never reset). Driver `runtime/voices_rt.py` (VERSUS with one controller: DEBUG P1 CPU
LEVEL 80, P2 the CPU at 90, stage by id; Sfx_PlayInSlot breakpoints; `g_SfxTable` dumps).

SFX table during a VERSUS match (P1 Kitty-N (1G), P2 Hamm, stage 20), lookup order: common 0x00..0x18 (25), announcer
0x100..0x111 (18), P1 bank 0x2B00..0x2B09, stage 0x5000..0x5007 + 0x4000, then (intro only) P1 name bank 0x3070/0x3130
and P2 name bank 0x3001; after the intro the name banks close and P2's bank 0x1D00..0x1D0B opens (74 entries).

## Builds (worktree, `BAG2CE_MAIN` = worktree, isolated `BAG2_build`, CRLF mirror applied for the build only)

- `BAG2_build/tests/p2voices-1` (winner ids only, 0x1C07/0x1D07): BIN CRC32 21653D57, gate 957 tests OK, BAG1
  compatibility passed (12 ports). `build1.log`.
- `BAG2_build/tests/p2voices-3` (final: + EndPoseCount): BIN CRC32 D2617426, gate 961 tests OK (skipped 1), BAG1
  compatibility passed (12 ports). `build3.log`.
- `BAG2_build/tests/p2voices-2` (winner ids + bank moves): BIN CRC32 8E15795F, gate 959 tests OK (skipped 1),
  BAG1 compatibility passed for Frida, Hamm, Gas-O, Heat (BAG1), Strike (BAG1), Burger Dog, Kelly (BAG1), Shorty (BAG1),
  Hiro (BAG1), Kitty-N (BAG1), Capoeira (BAG1), Robo-Z (BAG1). `build2.log`.
  `ce_build.py build --experiment community --out BAG2_build/tests/p2voices-2`.

## Runtime evidence (cold boots, P1 CPU 80 from DEBUG, P2 the CPU at 90, stage 20, P2 score forced to win)

Files in `runtime/` (event lists with frame numbers; `misses` = Sfx_PlayInSlot found no loaded entry).

| Run | Image | Result |
|---|---|---|
| `base_run2_hamm_p2_fever.json` | B4AA5B6F | P2 Hamm wins: slot 14 call 0x1007 **missed**, then "wins" 0x100 only |
| `fix1_hamm_p2.json` | p2voices-1 | slot 14 0x1D07 found, then 0x100 |
| `fix1_kelly1_p2.json` | p2voices-1 | P2 Kelly (1G): intro 0x3041 found; winner 0x2803 found |
| `fix1_robo1_p2.json` | p2voices-1 | P2 Robo-Z (1G): intro 0x30B1; winner 0x2D01 |
| `fix1_capoeira1_p2.json` | p2voices-1 | P2 Capoeira (1G): intro 0x30A1; winner 0x2C03 |
| `fix1_frida_p2.json` | p2voices-1 | P2 Frida: intro 0x3001; winner 0x1C07 found |
| `fix1_hamm_both*_p2.json` | p2voices-1 | two-dancer Fever: 0x1D00 x25 / 0x1D01 x33 **found** (the loop), caller 8002AE68 |
| `fix2_hamm_both.json` | p2voices-2 | two-dancer Fever: all 702 sweep calls (37 ids) miss; bank 0x2F00..0x2F0B; winner 0x2F07 |
| `fix2_hamm.json` | p2voices-2 | P2 Hamm one-dancer Fever: winner 0x2F07 + 0x100; Fever steps 0x2F0B x12 (his BAG1 routine) |
| `fix2_frida.json` | p2voices-2 | intro 0x3001, bank 0x2E00..0x2E06; match did not end (see below) |
| `fix2_onep_hamm.json`, `onep_hamm_table.json` | p2voices-2 / -1 | 1P campaign (game type 1): Hamm vs Hiro / Pinky, match runs, P1 bank loaded |

| `fix3_frida1..6.json` | p2voices-3 | P2 Frida, 6 of 6 runs end normally (song, result, Fever, back to select); winner 0x2E07 + 0x100. Before: 4 of 9 hung (`stall_frida4/7.json`, base `base_frida.json`) |
| `fix3_hamm_both.json` | p2voices-3 | two-dancer Fever still clean: 702 shared-step calls miss, Hamm's 0x2F03 / winner 0x2F07 found |
| `fix3_onep_hamm.json` | p2voices-3 | 1P campaign match loads and runs (game type 1) |

Every intro also shows P1's first 0x3070 call missing once before the bank opens and the retail retry finding it.

## 3. VERSUS hang near the end of the song with Frida (fixed, 2026-11-25, user "fix the bugs you mentioned")

Symptom: P2 Frida v P1 Kitty-N (1G) on stage 20: the match stopped scoring and never ended (base image too). Driver
clock samples (`stall_frida4.json`, `stall_frida7.json`): the chart reached beat 192 of 192, then g_XaClock froze at
7162 and so did the VSync counter 8005E7B0 (the callback 8001ED0C increments both every vblank): the game was hung, PC
0xA0 / RA 0x1B10 in the BIOS exception path, cause 0x424 (code 9 = `break`), EPC 8009BD60 in Game Flow. That `break` is
the divide-by-zero trap of `rand() % EndPoseCount[actor id]` (Match_UpdateFrame D6e, 8009BD30: the end-of-section pose,
clip 0x65 + ...). `g_EndPoseCount` 80052B48 is a retail [18] byte table followed by two zero pad bytes; the capacity
relayout never moved it, so id 19 (Frida) read 0. It is reached only in some section ends (random), hence 4 of 9 runs.
Ids 20..26 read stale WinPoseCount bytes (3, 4) instead of their template's 2.

Fix: `native_tables` table `EndPoseCount`, grown in place to 27 rows (`extends_into=('WinPoseCount',)`: the pad and
WinPoseCount's vacated old slot; the data area had 16 spare bytes, and freed RAM placement moved fixed-address blocks /
the roster code, which broke 10 gate tests in the first attempt). Gate `tools/test_end_pose_count.py`; reviewed
inheritance entries in `test_port_identity.INHERITED`. Readers: Game Flow 8009BD40 / 8009BF30, Mode 1 8008F998.

Still open: ports play no step sound in the shared two-dancer Fever routines (natives hear their own 0xNN00/01 there).

## 4. VS portrait facing, 1st Groove win poses, READY/GO under the pause menu (fixed, 2026-11-25)

User reports (verbatim, relayed by the parent session): "robo z first groove has their versus sprite facing the wrong
direction (right), when second players should only be using their left facing portrait sprite"; "when hiro 1g won, he
did not play his victory animation, only his idle shuffle"; "when pausing on 1st groove stage (right at the beginning),
the ready, go text still appear over the pause menu". Shared design notes: `docs/PORTING_BAG1.md` "VS portraits, win
poses and the paused countdown".

**VS portraits.** Every 1st Groove slot already loads its template's rows (LoadPortraits). Scene_LoadStep also asks
the packed id: extra-TIM load 800333D0 / 8003343C (ids 11 / 13), extra-sprite draw 80033600 / 800339EC (id 11) and the
P2 draw-as-is test 80033AE8 (ids 9..11: Bi-O, Capoeira, Robo-Z Gold own left-facing P2 art in rows 52 / 54 / 78; every
other P2 is P1's art mirrored at 80033BE4). Slot ids 25 / 26 failed all of them, so Robo-Z (1G) as P2 lost its extra
sprites and was mirrored back to facing right (Capoeira (1G) likewise). Fix: `tools/vs_presentation.py
install_portrait_rows` (link time, from `roster.install`): the nops after the CE row helpers save the side's row in
RESERVED `VsPortraitRows` (4 bytes, 8005F770; P2 stores row >> 1), the load and id-11 draw tests compare that row with
the template rows, and the mirror test becomes a 32-bit mask test (0x01000030 for the retail P2 rows). Natives take
their retail paths (gate `tools/test_vs_portraits.py`: installed words, all 18 natives' paths, every "portrait" roster
record's classification equals its template's). Readable C: `decomp/main_executable/readable/vs_portraits.c`. Took
three builds: load tests only (p2voices-4) and + draw tests (p2voices-5) still showed a mirrored P2 Robo; the mirror
range test was the cause (p2voices-6).

**Win poses.** Logical 140 + rand() % WinPoseCount[id] picks physical 94..; the shared BAG1 policy fills only 94..96
(`bag1_animation_policy.RESULT_CLIPS`), physical 97 is ROLE ('F', 0) = BAG1 clip 0, his basic step. Ports inherited the
template's count: BAG2 Hiro has 4, so Hiro (1G) could draw 97 = the shuffle the user saw. Every port now gets
`WIN_POSES` = len(WIN_SLOTS) = 3 (`native_tables.character_overrides`; Hiro (BAG1)'s INHERITED entry removed from
`test_port_identity`; gate `test_end_pose_count.test_ports_win_poses_are_their_bag1_victories`). The bug itself was not
reproduced at runtime (random 1 in 4; base run `win_hiro1_p1.json` on p2voices-3 drew 94).

**Pause.** `decomp/frida_stage/readable/camera.c` FridaCamera_Update skips Bag1Stage_ReadyGoDraw while
`g_PauseActive` (8005FC07) is set (not 8005E7C4, which stays 0 while the menu is up: `run_pause_base.log`). The pause
menu is RETRY / QUIT only, so the countdown never resumes mid-way. All BAG1 stages compile this file: generated port
stages at build time; Frida's (C_FridaCameraCode 801DF000) and Hamm's (camera block 801DDFD0..801DE9C0) copies are
Studio code, recompiled offline into `patches/ghidra/edits.json` (`ce_c.py compile` +
`notes/arcade_songs_20261118/c_import_offline.py`; Hamm from `hamm_burger.current()`; components 'Frida - Stage' and
'Hamm - Stage' only, CRLF kept).

Builds: `BAG2_build/tests/p2voices-4` (win poses, pause, portrait load tests) BIN 388504BC, gate 962 OK;
`p2voices-5` (+ draw tests) AB24A57A, 962 OK; `p2voices-6` (final, + mirror mask test, `test_vs_portraits`) BIN
15A97065, gate 965 tests OK (skipped 1), BAG1 compatibility passed (12 ports). `build4..6.log`.

| Run | Image | Result |
|---|---|---|
| `fix4_win_hiro_p1_1..3.json` | p2voices-4 | P1 Hiro (1G) wins v P2 Robo-Z (1G), stage 20: win clips 96, 95, 96 (loser 99/100) |
| `fix4_win_hiro_p2.json` | p2voices-4 | P2 Hiro (1G) wins: clip 94 |
| `pause_7_2_19_0_20.json`, `pause_7_2_19_0_14.json` | p2voices-4 | Start in the banner window, stage 20 and Hamm's stage 14: paused frames show RETRY/QUIT and no READY/GO; after RETRY the intro's Ready/Go appears |
| `fix4_onep_hamm.json`, `onep_19_0.json` | p2voices-4 | 1P campaign match loads and runs |
| `vs_8_2_11_2_20.json` | p2voices-6 | P1 Hiro (1G) v P2 Robo-Z (1G): P2 portrait faces left, cape and extra sprites, identical to native Robo-Z Gold P2 (`vs_8_2_11_0_20.json`); `shots/vs_compare_p2voices6.png` |
| `vs_11_2_8_2_20.json` | p2voices-6 | P1 Robo-Z (1G): faces right like native P1; P2 Hiro mirrored as before |
| `vs_8_2_10_2_20.json`, `vs_8_2_4_2_20.json` | p2voices-6 | P2 Capoeira (1G): own art as is; P2 Kelly (1G): mirrored as before |
| `onep_11_2.json` | p2voices-6 | 1P campaign as Robo-Z (1G) v H-Kong: match runs (`shots/onep_11_2_later.png`) |
| `pause_8_2_11_2_25.json` | p2voices-6 | Robo-Z (1G) stage 25: no READY/GO under the menu, Ready after RETRY |

"1st Groove" under both VS names is BAG2's round label, not the 1G tag. Screenshots (`runtime/shots/`) are local only
(PNGs are git-ignored).

## Remaining binary dependencies / integration

- `patches/ghidra/edits.json` was edited offline (9 bytes for section 2; 2026-11-25 the
  'Frida - Stage' and 'Hamm - Stage' camera C for section 4). Import into canonical Studio at integration
  (`hamm_burger.py` plan shows 0 changes against it; `frida_fx.build(base, reflect=True)` equals the edited Frida code).
- `VsPortraitRows` and the Scene_LoadStep words are link-time (`roster.install`), not Studio edits.
- Decompiled this task: `decomp/main_executable/readable/sfx_lookup.c` (Sound_RegisterBankSfx excerpt, Sfx_PlayInSlot,
  Sfx_Play), annotations `Sound_RegisterBankSfx` 8002CBE0, `g_SfxTable` 80080678, `g_SfxTableCount` 8006EE98 (Ghidra
  renames pending with the Studio import). The VS winner call was already readable (`match_end_vs_practice.c`).

