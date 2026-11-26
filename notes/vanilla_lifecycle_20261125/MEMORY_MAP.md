# Vanilla USA BAG2: overlay lifetimes and memory map (static, 2026-11-25)

Retail only. Inputs (read-only, `C:/Bust a Groove 2 CE/extracted/USA`):

| File | sha256 |
|---|---|
| SLUS_011.59 | `9b30dfd0b3a9c1caf30397d83ea718b2638931004dd12c1518aeaea68a5d22ab` |
| BUST2.BIN | `e2d32cf59ea7b911d18ec945000f58378b01852ba89b90745dab34aeb1be0cf5` |
| SYSTEM.CNF | `f1242cd506d49a06e21bec7c99b4b085053afb4ff2f182881457274066523438` |

Entry hashes: `static/extract.log` (`python static/extract.py <outdir> 242 97 98`). Character and stage extents:
`static/overlay_extents.log`. Stack arithmetic: `static/stage_stack_margin.log`. Listings: `static/listings/`.
Readable source: `decomp/main_executable/readable/mode_lifecycle_retail.c`,
`decomp/game_flow/readable/match_lifecycle_retail.c`. Everything here is from instructions and data;
**nothing was observed at run time yet**. `RUNTIME_CHECKS.md` lists what to confirm live.

## 1. Regions

| Range | Owner | Initialised / cleared by | Lifetime |
|---|---|---|---|
| 80010000..8005E2E0 | exe code + data | disc load | always |
| 8005E2E0..8008F6C0 | exe BSS (globals, packet/OT buffers 80062E48 and 80068E48 (0x6000 each, `Frame_ResetGraphics` 8002CA58..8002CA70), g_StageObject 8008A2C8, scene loader inputs 8008A2C8..8008A320) | startup loop 80038280..8003828C | always |
| 8008F6C0..body end | top-level overlay code+data (one of entries 2..6) | `Overlay_Install` 8001F7E0 from `ModeOverlay_Load` 8002A6C0 (state 33) | until the next state 33 |
| body end..(body + zero_bytes) | that overlay's zero-filled working area | same install, byte loop 8001F814..8001F830 | same |
| 801CC510..801D3B62 (worst) | P1 character overlay | `CharOverlay_InstallP1` 8003235C (Scene_LoadStep sub-step 1) | until the next Scene_LoadStep sub-step 1 |
| 801D3B64..801DB1B6 (worst) | P2 character overlay | `CharOverlay_InstallP2` 80032508 (sub-step 3) | until the next sub-step 3 |
| 801DB1B8..801EA098 (worst, stage 11) | stage overlay (Shorty: ..801E4363 code+data, BSS ..801E67D9) | `StageOverlay_Install` 800326F8 (sub-step 5) | until the next sub-step 5 |
| ~801EA190..80200000 | stack: per-frame renderer work areas and load buffers (section 4) | nobody; overwritten every frame | transient |
| 8008F6C4..801F8004 | PsyQ InitHeap range (800382C0..800382FC) | never allocated from (no malloc caller found) | n/a |

Top-level overlays (header `DBI_, body, zero_bytes`, all at 8008F6C0; zero range ends just below 801CC510 for
Game Flow, lower for the others, so **no top-level install touches the character or stage slots**):

| Mode | Entry | Content | body end | zero-filled to |
|---|---|---|---|---|
| 0 | 4 | Game Flow (1P, VS, Practice, HUD, pause) | 8009EDFB | 801CC509 |
| 1 | 6 | Dance View helper (select pair (24, 1) 80090BE8) | 800925BC | 801BF930 |
| 2 | 5 | Character Select | 80096CBC | 801BBF4C |
| 3 | 3 | ending / stage-12 flow (states 26/27) | 8009A331 | 801C9EA4 |
| 4 | 2 | Title / Options (states 6..9) | 8009D7A9 | 80191CEA |
| 5 | 0 | DFS, not code (BPE path 8002A720 is never valid for it) | - | - |

Game Flow's working area (after its own C BSS 8009EE00..8009F3BC) holds, fixed by the scene requests
(Match_Prepare 800964DC..80096578, VsMatch_LoadScene 80099C04..80099CA0, Practice_LoadScene 8009D8CC..8009D9B4):

| Address | Use | Writer |
|---|---|---|
| 8009F3C0.. | stage heap: the stage model first (live: 8009F3C0 starts with the model header, 0x2D = 45 nodes), then the stage record (**live: g_StageObject = 800B5D0C**, node array from 800B5E50, object matrices 800B8328, per-node flags 800B5E20, OT bias 800B5DC4, per-object results 800B8304) and the prebuilt mesh packets; then the stage init callback's own allocations. Live after sub-step 11: cursor 8008A2CC = 800DDF88, i.e. the heap is used up to the entry-8 index | Stage_Build 80031740 (800328A4), Stage_RunInit 80031DE0 |
| 800DDF88..~800DDF94 | entry 8 child 0 + index (8005E668 -> here, 8005E66C = end) | SharedArchive_LoadEntry8 8003227C |
| 800DDF98.. | scratch for every package read (entry 8, P1 overlay package, P2 overlay package, stage package 242 = 0x747CC bytes to 80152764), then the P1 model package | Scene_LoadStep (g_SceneLoadDest 8008A2E0) |
| 80155234.. | P2 model package | Scene_LoadStep sub-step 8 |

**Reuse to note:** the stage package and both character-overlay packages are read into the same scratch
(800DDF98) one after another and only their DBI_ children are copied out; the P1 model package then overwrites the
scratch. Anything the stage overlay keeps pointing into its package must have been copied to the stage heap.

## 2. Transitions (select -> load -> match -> Retry -> exit)

| Transition | Requester (instructions) | Archive entries read | Installed at | Cleared |
|---|---|---|---|---|
| Title -> Character Select | e2 80099A8C..80099B60: 33 / mode 2 / next 12, each followed by a store of 1, 3 or 4 (menu kind, not traced); VS: next 16 (80099AE0) | 5 (stack buffer 801EAF58) | 8008F6C0 | 80096CBC..801BBF4C |
| Title -> attract demo | e2 80099B88..80099BA4: 33 / mode 0 / next 10 (exe state 10 8001E7B4) | 4 | 8008F6C0 | as Game Flow |
| Select -> 1P match | e5 8008FC54..8008FC64 (33, record +0x22 = 0, +0x20 = 14) | 4 | 8008F6C0 | 8009EDFB..801CC509 (old stage record, packages, previous match data) |
| state 14 GameFlow_Init 800972BC | dispatcher | none | - | flags only (8005FC92, 8005FB71) |
| Match_Prepare step 1 | 80096574 Scene_LoadStep(0) | 8 (to 800DDF98, index to 800DDF88, TIMs to VRAM) | - | - |
| Scene_LoadStep 0..5 | 80033F68..80034210 | P1 overlay pkg (80056778), P2 overlay pkg (+0x24), stage pkg 242 (80056958[5]) | 801CC510, 801D3B64, 801DB1B8 (each DBI body + BSS zeroed) | slot BSS only |
| Scene_LoadStep 6..11 | 80034220..800344AC | P1 model pkg (80056850) to 800DDF98, P2 model pkg to 80155234 | stage model/record into 8009F3C0.. | - |
| first frame of phase 1 | Match_Prepare step 3 sets g_FlowPhase 1 (80096678) | none | - | - |
| Pause -> RETRY | Pause_UpdateMenu 8009761C/80097620, phase 0 | **none** (Match_Prepare step 0 jumps to 3 on g_RetryFlag, 800964A8) | - | in place: Match_ReplayReset 80031E70 |
| Pause -> QUIT | 80097664..80097680: 33 / mode 4 / next 6 | 2 (Title) | 8008F6C0 | 8009D7A9..80191CEA |
| 1P win, next opponent | GameFlow_FinishMatch, g_FlowPhase 0 (80096ACC) | 8, all four packages again | all three slots re-installed | as for the first load |
| 1P loss + CONTINUE | 80096768 sets g_RetryFlag; FinishMatch 80096D58..80096D70 | none | - | in place |
| Game over | 80096D8C..80096DEC: 33 / mode 4 / next 30 or 6 | 2 | 8008F6C0 | 8009D7A9..80191CEA |
| Campaign end | 80096BC0: state 32, queued (33, mode 3, 26) at 80060A40/48/44 | 3, then stage 12 package via the ending's Scene_LoadStep (e3 80092538) | stage slot replaced | - |
| Challenger | 80096AD0..80096B08: 33 / mode 2 / next 16, g_GameType 2 | 5 | 8008F6C0 | - |
| VS exit | VsMatch_Exit 8009D628..8009D648: 33 / mode 2 / next 16; challenger win: state 14 with **no** state 33 (8009D61C) | 5 / none | - | - |
| Practice exit | 8009E5A4..8009E5C4: 33 / mode 4 / next 6 | 2 | - | - |

What the next mode inherits after exit: the exe globals (selection 8005FB90/94, g_StageId 8005FB56, score,
g_GameType), g_StageObject still pointing into the stage heap (live 800B5D0C; zero-filled by the next top-level install), and the
character and stage overlays still physically in their slots (no top-level zero range reaches 801CC510). Nothing
outside a match calls the stage or character callbacks (callers: Match_UpdateFrame 8009A090/8009A098, the ending
e3 80093AE8/80094140, mode 1 e6 8008FAF8/8008FB00, Practice/VS updates, Scene_LoadStep and Retry resets).

## 3. Callbacks

All four stage tables and both character tables are **initialised exe data** (no store anywhere in the exe or
overlays 2..6). "Registration" is therefore implicit: installing an overlay at the slot address makes the entries
for that stage kind / character id point at real code.

| Table | Index | Shorty / example target | First run | Valid until |
|---|---|---|---|---|
| g_StageInit 80055F98 | g_StageObject[0] (kind) | 801E2E14 | Scene_LoadStep sub-step 11 -> Scene_FinishActors 800329B4 -> Stage_RunInit 80031DE0 (80031E30); again on every Retry/Continue (80032234 in Match_ReplayReset) | next stage install (sub-step 5 of a later load, or the ending's) |
| g_StageUpdate 80052F10 | kind | 801E2DAC -> 801DB388 | first Match_UpdateFrame of phase 1 via Exe_FrameUpdateA 80013644 -> 8002F1A8 | same |
| g_StagePreDraw 80052F44 | kind | 801E2DCC -> 801DB430 (step dispatcher, sets/clears 801E67D8) then exe 80022D48 | same frame, Exe_FrameUpdateB 8002F248.. | same |
| g_StagePostDraw 80052F78 | kind | 801E2DF4 -> 801DB8EC | same frame, after the stage object loop (8002F4EC..) | same |
| g_CharSetup 80054964 / g_CharInit 800549FC | slot*19 + id | P1 char 4: 801D132C/... | Actor_LoadModelPackage 80030A4C (80030920.., 80030F9C..) during sub-steps 7/11; g_CharInit again on Retry (800321D8) | next install of that slot |

Shorty's init (801E2E14) calls 801DB234, which zeroes 801E663C..801E6645, sets 801E6648 = 1, 801E6646 = 0x28A
and **801E67D8 = 0** (801DB2BC, the tunnel-phase flag Exe_FrameUpdateB tests at 8002F3D8), then
Light_SetStageLights 80023504 (values copied, no pointer kept). Because Retry re-runs the init callback, the tunnel
flag and step bytes are reset in place on Retry, without reinstalling the overlay; any overlay BSS the init does not
touch keeps its value across Retry (it was zeroed only by the install).

Exe code also calls character overlays directly: 80030900 `jal 801CF6B0` (P1 slot) and 80030910 `jal 801D6D04`
(P2 slot) in Actor_LoadModelPackage's companion path.

## 4. Stack and the renderer's work areas

Game_Main is entered with sp = **0x80200000** (startup 800382A8..800382BC reads 0x00200000 at 80038320, ORs
0x80000000), not SYSTEM.CNF's 801FFF00. Frames from prologues:

| Path | Chain (frame sizes) | sp at the big frame | work buffer |
|---|---|---|---|
| Stage draw, 1P | Game_Main 0x38, GameFlow_Update 0x48, Match_Update 0x20, Match_UpdateFrame 0xC0, Exe_FrameUpdateB 0xA0, **Stage_DrawNodeList 0x15068** | 801EAD98 | 801EADA8..801FFDF8 (seam xy, seam z, lit colours at work+0xB400) |
| ... then | Stage_DrawNode 0x38 x depth, Mesh_Draw 0x848 (vertex/light/primitive routines are leaf) | Shorty depth 5: Mesh_Draw sp **801EA438** | Mesh_Draw z buffer on its own frame when verts > 0x80 |
| Dancer draw | Match_UpdateFrame -> 80027B10 0xD8 -> 8002ABA8 0x40 -> 8002BEB4 0xA8 -> **Model_DrawTreeEntry 0x15060** -> Model_DrawTree 0x38 x depth -> Mesh_Draw | 801EAC80; deepest dancer tree 12 -> Mesh_Draw sp **801EA198** | |
| VS / Practice | VsMatch_Update 0x20 / Practice_Update 0x28 instead of GameFlow_Update + Match_Update | 0x48 higher | |
| Mode change | Game_Main 0x38, state 33 0x18, **ModeOverlay_Load 0x15068** | 801EAF48 | load buffer 801EAF58.. (entry <= 0xF800 bytes) |
| Texture upload | TimTable_DecompressUpload wrapper 800302CC frame 0x15058 (BPE decode buffer), called in every package install | depends on caller | |

Margins to the stage slot end (`static/stage_stack_margin.log`): Shorty 801E67D9 vs 801EA438 = 0x3C5F bytes.
**Stage 11 (Robo-Z, entry 241) ends at 801EA098**: 0x368 bytes below its own deepest stage Mesh_Draw frame and
only 0x100 below the deepest dancer Mesh_Draw frame (801EA198). Retail stays clear, narrowly, if the sp chain
above is right. The CE limit "stage overlays end <= 801EA000" (memory note) is therefore stricter than retail.

Rendering link: the work areas the render pass (`notes/vanilla_stage_render_20261125`) uses for seam vertices
and lit colours are not cleared between objects or frames (decomp/main_executable/readable/mesh_draw.c), and the
same RAM is the mode-change load buffer and the BPE decode buffer. Their contents at the start of the first match
frame are leftovers of the stage/character installs.

## 5. Unresolved (needs a runtime check or more reading)

Live status (TRACE.md, runs life1/life2/vs1, cold-booted retail): item 1 confirmed (sp 80200000 at Game_Main;
Stage_DrawNodeList entered at 801FFE00 in 1P and 801FFE48 in VS; minimum Mesh_Draw sp 801EA208 over two frames);
item 2 confirmed for 1P (33, 0, 14) and VS (33, 0, 18), Title -> VS select is (mode 2, next 16); the stage record
is at 800B5D0C, after the stage model at 8009F3C0 (item 9's question is still open: no Overlay_Install copies to
8009F3C0, the extra child copy is a plain memcpy not caught by the callee breakpoints). VS reads two extra entries
(61, 80) into the scratch before the packages; their content is not identified.

1. sp = 0x80200000 at Game_Main and the min sp in Mesh_Draw during Shorty and Robo-Z frames (RUNTIME_CHECKS R1, R9).
2. Which Character Select choice writes which (next, mode) pair (80090BAC..80090C00); 1P assumed (14, 0).
3. Stage_Build 80031740, Stage_ResetCamera 80031C1C, Stage_ResetRecord 8002F0E8 and Actor_BuildP1/P2
   80032AC0/80032D34 were not decompiled; what they allocate in the stage heap and model buffers is inferred from
   their arguments.
4. Scene_LoadStep's loading-screen tail (800345AC..80034F94) that moves sub-step 10 -> 11 for each game type.
5. Exe state 32 (80024EA0) and the queued transition at 80060A40..80060A48 (campaign end -> ending).
6. Character and stage overlays were not scanned for malloc or for stores into the exe callback tables (only the
   exe and top-level overlays 2..6 were).
7. Match_Prepare head 800962F4..80096440 (route, opponent, stage) is summarised from annotations, not re-read.
8. Practice helper install 80032FBC (entry 12 SEDT / entry 7 TIM) and Stage_MatchStart 8009999C not decompiled.
9. When both sides have dancers, CharOverlay_InstallP1 copies one more package child to *8008A304 = 8009F3C0
   (8008A2F0, 800324A8..800324E8) and CharOverlay_InstallP2 copies children to 8008A2F8 (= *8008A314 + 0x7729C -
   size, 8003265C..80032694) and *8008A2F4 (800326C8..800326D4). Stage_Build later starts at the same 8009F3C0
   (800328A4). Whether that first copy is consumed before the stage build overwrites it is unresolved: watch
   8009F3C0 across S4..S8 of RUNTIME_CHECKS.md.
