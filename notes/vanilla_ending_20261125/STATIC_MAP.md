# Vanilla USA BAG2: campaign clear -> "Stage Play" ending -> Title (static, 2026-11-25, pass 5)

Retail only, read from untouched bytes; **nothing here was observed at run time yet** (`RUNTIME_CHECKS.md`).
Readable C: `decomp/main_executable/readable/ending_flow_retail.c` (state 32, route reset),
`decomp/endings/readable/ending_host_retail.c` (entry 3: states 26/27, director, outro, exit). Earlier passes:
`notes/vanilla_lifecycle_20261125/MEMORY_MAP.md` (state 33, Scene_LoadStep, slots),
`decomp/main_executable/readable/mode_lifecycle_retail.c`, `decomp/game_flow/readable/match_lifecycle_retail.c`.
Proposed names: `annotations_proposed.json` (not merged).

## 0. Inputs and payloads

| File / payload | sha256 |
|---|---|
| SLUS_011.59 | `9b30dfd0b3a9c1caf30397d83ea718b2638931004dd12c1518aeaea68a5d22ab` |
| BUST2.BIN | `e2d32cf59ea7b911d18ec945000f58378b01852ba89b90745dab34aeb1be0cf5` |
| entry 3 (DBI_, 0xAC7D, TOC 0x64000) | `60ee0bae16ed22c6616f4e318fe06e78e474f8fff8d35072798cfca86a2a3168`; installed bytes `static/bin/e3.ovl` `34b2ac8e…69a1` |
| entry 2 (DBI_, Title/Options) | `9794dcc28cc4e4d6410356e8c5663a6414d1dd8c560e43a8197452ba4efeb61b` (`e2.ovl` `55a7c5cb…0ae6`) |
| entry 4 (Game Flow, `e4.ovl`) | `2eef43bbc8144db2db8afac7280aeedf777f872d1e7544eb9ad5d10cbe2f13da` (`e4.ovl` `31cc1540…0650`) |
| entry 8 (shared archive) | `dbbb703a9199a74f633fd242918db007bc0b238c1893ce00d81b9d5964729614` |
| entry 245 (stage 12 package) | `85e90a192d0eec2cee9d57ba3b36b10196119b417d05a39f1997659e5ca2233d`; child 0 DBI_ `49d19c19…c1ba0` (`e245_0.ovl` `b012773c…0e`) |
| entry 320 (host overlay pkg, Heat; = 410 Pander) | `df02e63fb6a8ed1b22e0bd0334ee2e28865fac66f0d52758199a58d3e39492dc`; child 0 DBI_ `10507868…a049` (`e320_0.ovl` `218e0b41…69a1`) |
| entry 321 (host model, Heat) | `787da329ff6e11cb43a3f9c19b2f57620b427edac5681ec62db7461c4dcb513c` |
| entry 338 (winner ending model, Heat c0) | `b4bae68dd9072b2b9d4627ee01f7693de8f826edd85687793639cbd9ebcb4640` |
| entry 93 (Heat P1 overlay pkg, c0) | `9d9791e3f137c5add204604ff78620f7792d68f1b3b1cdc16d21db6af1dfcbbf`; DBI_ child 1 body 0x4E40, zero 0x15FE |
| entry 246 (presentation TIMs) | `f340f7220d96029599b8eebdf891e014c8ef4bc69b0ec13f5d0ac1f26e4d274d` |

Tools: `static/extract.log`, `static/extract2.log` (`python ../vanilla_lifecycle_20261125/static/extract.py static/bin 245`
and `… 320 321 338 246 97`), `static/dump_listings.py` -> `static/listings/`, `static/decode_scripts.py` ->
`static/scripts_decoded.txt`. `static/listings/e3_full.lst` is the whole entry-3 listing. The 12 host overlays
(80056808 entries 320 448 294 485 366 423 410 387 344 252 274 415) were compared: identical DBI_ size (body 0x578C,
zero 0x53), identical code and identical script region 801D915C..801D92BC; only their TIM/SEDT children differ.

## 1. What retail shows, and the name

There is **one** post-clear scene. The chain is final win -> state 32 -> state 33 (mode 3) -> state 26 -> state 27 ->
state 33 (mode 4) -> Title (6) or name entry (30). No other state is queued in between: the only writer of the queue
80060A40/44/48 in Game Flow is the final-node branch (80096BD0..80096BEC), state 32 draws only memory-card text, and
state 27 is the only state that renders a stage. What state 27 shows: stage 12 (BUST2.BIN 245, the TV studio set) with
the **winner** (P1 slot; ending model package 80056910) and the **host** (character 0x12, P2 slot; overlay 80056808,
model 800568E0) dancing on a beat clock to the credits theme (XA track 31 = `\XA\BUST2_04.XA;1` channel 7, 172 s),
while the stage-12 overlay runs the credit roll (director command 4 -> 801E0EAC / per-frame 801E0EC8). The US build gives
every winner except Pander the same lists (docs/ENDINGS.md: the per-character scripts survive unread).

"Stage Play" is the project's name for entry 3 (docs/BUST2_BIN.md "stage play + ending", Likely from the mode table);
entry 3 has no ASCII strings (scan of `e3.ovl`), so the name is not retail text. By evidence the retail "Stage Play" and
the "ending host" scene are the same thing: entry 3 states 26/27. Entry 3 owns only those two states (8004F778[26] =
80092450, [27] = 800927F8; the other table words that fall inside 8008F6C0..8009A331 are not function starts in entry 3
or belong to other overlays sharing the base).

## 2. Transitions

| # | Transition | Requester (instructions) | CD / DMA | Installed / written | Cleared |
|---|---|---|---|---|---|
| T1 | final win -> state 32 | GameFlow_FinishMatch: winner == active side + 1 (80096B14..80096B20), node 8005FC7C in {7, 12, 16} (80096B88..80096BA8), Campaign_RecordClearUnlocks 800968CC (80096BB0), g_GlobalState = 32 (80096BC0), queue 80060A40 = 33, 80060A48 = 3, 80060A44 = 26, g_FlowPhase = 0 (80096BC8..80096BEC). Match_StopAudio 80096A58 before (80096B80) | none | save block flags in RAM (cleared[char], route cleared, unlocks) | - |
| T2 | state 32 phases 0 -> 1 -> (2..31) -> 100 | AutoSave_Run 80024EA0 (ending_flow_retail.c). Phase 1: `g_Save+0x80` (8004F6D0) == 1 -> card save, else straight to 100 (80024F5C..80024F70) | memory card only (`bu00:BASLUS-01159…`): probe, optional load+merge (phase 4), write 0x400 bytes + verify (phase 6) | g_SaveBackupB 80060990 = g_Save (phase 2); g_Save merged/settings/ranking (phases 4, 5) | phase 0 Frame_ResetGraphics, Xa_Stop |
| T3 | state 32 phase 100 -> state 33 | 800256F0..80025730: g_FlowPhase = 0, 8005E6B4 = 1, Frame_EndCleanup, g_GlobalState = *80060A40, g_NextOverlayMode = *80060A48, g_NextState = *80060A44 | none | - | - |
| T4 | state 33, mode 3 | ModeChange_Run 8002A798: Xa_Stop, ModeOverlay_Load(3) -> entry 80052CBC[3] = **3**, Sfx_StopAll, g_GlobalState = 26 | entry 3: 22 sectors (TOC 0x64000) into the stack buffer 801EAF58..801F5F58 | Overlay_Install: 8008F6C0..8009A331 (code+data, body 0xAC71) | zero-fill 8009A331..801C9EA4 (0x12FB73): Game Flow code/BSS, its stage heap 8009F3C0.., its packages 800DDF98../80155234.. all gone |
| T5 | state 26 Ending_Init 80092450 (one call) | g_GameType 5, 8005E6CC 2, Frame_ResetGraphics, Display_SetSize(512, 240), Xa_Stop, then the scene request (8009249C..8009253C) and Scene_LoadStep(0) (80092538); script pointers; g_GlobalState = 27 (80092780) | entry 8 via Match_LoadSharedArchive(8009C798, 8009C7A8) (8009248C..80092494): 40 sectors into 8009C7A8.., index kept at 8009C798 | 8008A318 = winner (+0x20 costume 1), 8008A319 = 0x12, 8008A308 = 12, 8008A310 = 8009C7A8, 8008A314 = 80113A44, 8008A304 = 8018ACE0 | 801C9DA8 display slots = -1; ending vars set |
| T6 | state 27 phase 0: Scene_LoadStep(1) each frame (80092868), nothing drawn | sub-steps as in MEMORY_MAP s2 with game type 5 tables (rows below) | see T6 table | see T6 table | slot BSS only |
| T7 | load done -> phase 1 -> phase 2 in ONE frame | 80092870..80092948 | entry 246 (3 sectors) into the stack buffer of 8009278C (sp+0x10 = 801EAEB8..801EC6B8 with the computed chain) -> two TIMs to VRAM | Ending_PrepareScene 80094328, g_EndingHandler[winner](0), beat table 8005F7E0, Camera_InitMatch, 4 x Actor_BindData | actor byte +0 of P1, P1 companion, P2 cleared |
| T8 | first director records (timer 0) | 80092950..80092AAC: see s4 | XA track 31 starts (Xa_Play 80092B1C) | host scale 0xF00, credits roll flag 801C9E90 = 1 | - |
| T9 | end of show | director command 25 at timer 10320 (Pander 11400) -> Ending_RunOutro (8009242C) -> steps 0..3 -> 0; or **START** on the active pad any frame after loading (80094194..800941B8) | Xa_StopNow (outro step 0) | wipe, fade, black TILE 121 frames | - |
| T10 | -> state 33, mode 4 | Ending_ExitToTitle 80095258: Frame_EndCleanup, 8005E6B4 = 1, Xa_StopNow, mix 0, close banks >= 2, g_GlobalState 33, mode 4, next = (8005FBA4 > 8004F6CC) ? 30 : 6 (800952A4..800952D0) | entry 2 (29 sectors, TOC 0x55800) into 801EAF58.. | 8008F6C0..8009D7A9 | zero 8009D7A9..80191CEA |
| T11 | Title or name entry | state 6 (800987F8, entry 2) or 30 (8009042C, entry 2). Name entry exits through state 32 with queue state 6 only (e2 800903D4..800903E8: g_GlobalState 32, g_FlowPhase 0, 80060A40 = 6) when a card session is active (Likely; the Title path at 80092FDC..8009300C makes the same choice on g_Save+0x80) | memory card if saving | ranking in g_Save | - |

### T6: what game type 5 loads (Scene_LoadStep, exe; tables are exe data)

| Sub-step | Entry (USA table) | Read to | Installed / used at |
|---|---|---|---|
| 0/1 | winner overlay package 80056778[costume][0][id] (Heat c0: 93, 119 sectors) | 8009C7A8 | DBI_ child -> **801CC510** (Heat: ..801D1350, BSS ..801D294E), TIMs to VRAM, CharOverlay_InstallP1 8003235C; extra child to *8008A304 = 8018ACE0 (both sides present, 8003248C..) |
| 2/3 | host overlay 80056808[costume * 18 + id] (game type 5 and P2 & 0x1F == 0x12, 80034044..8003409C); 320 for Heat | 8009C7A8 | DBI_ child 0 -> **801D3B64..801D92F0**, BSS ..801D9343; TIMs (960,256) 64x256, (896,256) 64x256, (832,256) 64x128 halfwords, CLUTs (960,16) 16x11, (976,16) 16x7, (992,16) 16x1; SEDT children 4/5 |
| 4/5 | stage 80056958[12] = **245** (119 sectors) | 8009C7A8 (to 800D7FA8 by whole sectors) | DBI_ child 0 -> **801DB1B8..801E8EAB**, BSS ..801E9520 (0x675); TIMs (768,0) and (832,0) 64x256, CLUTs (992,32) 16x12, (992,44) 16x10, (1008,48) 16x6; Stage_Build(12, 8018ACE0, &g_StageObject) |
| 6/7 | winner ending model 80056910[costume * 18 + id] (80034254..80034280; 338 Heat c0, 95 sectors) | 8008A310 = 8009C7A8 | Actor_BuildP1 80032AC0 (80034310) -> g_CharSetup / g_CharInit[id] in the P1 slot |
| 8/9 | host model 800568E0[costume * 12 + (id < 12 ? id : 0)] (80034364..800343B4; 321 Heat) | 8008A314 = 80113A44 (to 8014AA44) | built at sub-step 11 |
| 10 -> 11 | type 5 skips the loading-screen tail (80034D98: types 3..5 -> sub-step 11, 8008A2FC = 4) | - | - |
| 11 | - | - | Actor_BuildP2 80032D34 (80034478): **g_CharSetup[37] = 801D52C4, g_CharInit[37] = 801D6958** (host overlay); Scene_FinishActors 800329B4 -> Stage_RunInit -> **g_StageInit[12] = 801DDFF0** first run |
| 12 | - | - | 8008A2FC >= 4 already -> returns 0 |

VRAM rectangles are the TIM header rectangles (Likely destinations; the upload helpers were not re-read for type 5).
SEDT blocks (245/1, 320/4, 320/5) are sound data; their SPU upload path was not traced in this pass.

## 3. Memory during state 27

| Range | Content | Set by |
|---|---|---|
| 8008F6C0..8009A331 | entry 3 code + data (handlers 80099900, script tables 80099EAC.., director tables 8008F72C/8008F794/8008F7AC, outro 80099AA8) | T4 |
| 8009C798..8009C7A7 | entry 8 index (8005E668 points here, Likely as in matches) | T5 |
| 8009C7A8.. | scratch for every package read, then the winner ending model package (Heat 338: ..800CBFA8) | T5/T6 |
| 80113A44.. | host model package (Heat 321: ..8014AA44) | T6 |
| 8018ACE0.. | stage heap: overlay extra child, then stage record (g_StageObject) + stage-12 model, then init allocations (g_StageHeapCursor 8008A2CC) | T6 |
| 801C99A8..801C9EA4 | ending variables: effect ring 801C99A8..801C9D68 ([3][16] x 20 bytes), cursors 801C9D68/78 [3], first-frame bytes 801C9D84/85, script pointers 801C9D88..801C9D98 and 801C9E6C..801C9E80, display slots 801C9DA8 (16 x 12), outro 801C9E8C/801C9E9C, fade 801C9E94/98, clock 801C9EA0 | T5 (zeroed by T4) |
| 801CC510.. | winner's character overlay | T6 0/1 |
| 801D3B64..801D9343 | host overlay (code, common scripts 801D915C..801D92BC, BSS) | T6 2/3 |
| 801DB1B8..801E9520 | stage-12 overlay (callbacks, Pander scripts 801E5A78..801E5BB4, beat header 801E787C, credits state 801E9514..801E951C) | T6 4/5 |
| 801EAF58..801F5F58 / 801EAEB8..801EC6B8 | transient stack buffers: entry 3 read (state 33), entry 246 read (phase 1) | - |

Stack margin: stage-12 BSS ends at 801E9520, below every computed frame in MEMORY_MAP s4 (deepest 801EA198).

## 4. Callbacks: when they become valid and invalid

| Callback | Valid from | Invalid after |
|---|---|---|
| Game Flow code (entry 4: Match_*, GameFlow_*) | - | T4 overwrites 8008F6C0.. (state 32 still runs with entry 4 resident but never calls it) |
| final-match stage callbacks (kind of the final stage, e.g. 11 Robo-Z / 6 Pander) and g_StageObject -> 8009F3C0 | - | T4 zero-fills the record (kind byte reads 0); the stage-11 overlay stays in 801DB1B8 until T6 sub-step 5 but nothing calls g_Stage*[11] in states 32/33/26/27-phase-0 |
| g_StageInit/Update/PreDraw/PostDraw[12] = 801DDFF0 / 801DDDD4 / 801DDDF4 / 801DDDFC | T6 sub-step 5 (overlay in place, g_StageObject = 8018ACE0 kind 12); init first runs at sub-step 11; update from phase 2 via Exe_FrameUpdateA (80093AE8); pre/post draw via Exe_FrameUpdateB (80094140, only while fade < 0xFF) | T10/T11: entry 2 zero-fills 8018ACE0.. (g_StageObject's record) though the overlay bytes remain |
| g_CharSetup/g_CharInit[id] (winner, P1) and [37] (host) | T6 sub-steps 1/3 install, run from sub-steps 7 and 11 | next install of the slot (next match load) |
| g_EndingHandler[18] (80099900): Heat 8008F858 (entry 3), others in P1 (801CC52C, 801CC590, 801CC6FC), stage-12 (801DC018, 801DC7EC, 801DCAA0, 801DCDC8, 801DCE80) or host slots (801D3BE0, 801D4388, 801D52AC x6) | phase 1 (first call 800928A4) | T10 |
| stage-12 frame hook 801E0EC8 | director command 4 (801C9E90 = 1) | T10 |
| outro steps 80099AA8[0..3] | command 25 | state 0 -> exit |

## 5. State carried across each transition

| Carried | Through | Used by |
|---|---|---|
| g_SelChar 8005FB90/94, g_SelCostume 8005FB58/59, g_ActiveSide 8005FBB8 | T1..T5 | Ending_Init: winner (+0x20 for costume 1) into the P1 slot (800924A0..800924F8) |
| g_TotalScore 8005FBA4 | T1..T10 | Ending_ExitToTitle: name entry if > g_Save ranking[5].score (8004F6CC = +0x7C) |
| g_Save 8004F650 (+0x1F+id cleared, +0x31+route, unlocks +0x17..) | T1 (RAM) -> T2 (card if +0x80 == 1) -> T11 | Title, Character Select, Dance View |
| route 8005FB50, node 8005FC7C (final), node states 8005FB78[17] | all | not read by entry 3 (no reference in e3.ovl); reset by Campaign_InitNewRun 8001FE24 at the next 1P start |
| g_StageObject 8008A2C8 | T4: dangling into zeroed 8009F3C0; T6 sub-step 5: 8018ACE0 | stage callbacks |
| queue 80060A40/44/48 | T1 -> T3; stays 33/26/3 afterwards | name-entry autosave rewrites only A40 |
| overlays physically present | P1/P2/stage slots keep the final match's dancers and stage until T6; after T10 they keep winner/host/stage 12 | nothing until the next Scene_LoadStep |
| g_GameType 8005E6A4 = 5 | T5 -> T10 | Scene_LoadStep tables; Title overwrites later |
| 8005E6B4 = 1, 8005E6CC = 2 | T3, T10 / T5 | Unknown |
| VRAM | final-match textures until overwritten by T5/T6/T7 uploads; ending textures persist into Title until overwritten | - |

## 6. CD, XA, STR

- CD archive reads (in order, non-Pander, Heat costume 0): entry 3 -> 8 -> 93 -> 320 -> 245 -> 338 -> 321 -> 246 -> (exit) 2.
  Pander (id 6): 80056778 Pander overlay, host 410 (= 320 bytes), 245, 80056910[6] = 412, host model 411.
- XA: only track 31 (credits). Xa_StopNow / Xa_ApplyTrackVolume / Xa_Play(31, 0) at 80092AFC..80092B1C; length table
  80056B88[31] = 172 s; volume 80056BC8[31] = 185; stopped by the outro (800919D0 -> 800358C8) and again by the exit.
  The music step holds the script clock while it is in states 1..3.
- STR: none. `extracted/USA/STR` holds only `BUST2_OP.STR` (opening); entry 3 has no MDEC/STR path read here.

## 7. Unresolved

1. Everything is static. Runtime confirmation: `RUNTIME_CHECKS.md` E1..E16.
2. 8004F6D0 (`g_Save+0x80`) semantics: which actions set it to 1 (card load at boot, AUTO SAVE ON in Options, a save)
   was not traced; it alone decides whether the campaign clear touches the memory card.
3. Ending_PrepareScene 80094328, Ending_Tick 80094FC0, the per-character handlers (80099900 targets), the stage-12
   commands 801DD8E0 (13 cases) and the outro steps 1/2 are summarised, not decompiled.
4. Actor byte +0 cleared by phase 1 and commands 11..13: meaning Unknown (visibility or motion reset).
5. Music state 1 condition (8005F7D4 < *8008A34C) and the beat-clock fields: semantics Unknown.
6. Slot-4 effect ring: resolved by arithmetic, not yet live: 3 tracks x 16 x 20 bytes = 801C99A8..801C9D68 exactly
   (the init clears three cursors each at 801C9D68 and 801C9D78, 8009265C..80092680; the scripts use tracks 0..2).
   A track byte >= 3 in a script would overwrite the cursors; none occurs in the retail lists.
7. Type-5 texture upload destinations (TIM headers vs the upload helper) and the SEDT/SPU uploads for the host and
   stage 12 were not traced.
8. Same as MEMORY_MAP s5 item 9: CharOverlay_InstallP1's extra child copied to 8018ACE0 before Stage_Build uses the
   same base.
9. Name-entry (state 30/31) and Title autosave exits (e2 800903D4.., 80092FD4..) only skimmed: the condition for
   state 32 vs direct state 6 is Likely g_Save+0x80 / a settings compare, not confirmed.
10. Phase 1 calls g_EndingHandler[winner](0) and the first director record calls it again with 0 in the same frame;
    whether that is idempotent for every character was not checked.
