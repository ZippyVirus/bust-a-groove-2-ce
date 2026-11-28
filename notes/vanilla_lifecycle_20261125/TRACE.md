# Vanilla USA scene and overlay lifecycle: live trace (2026-11-25)

Static map and readable source: [`MEMORY_MAP.md`](MEMORY_MAP.md), [`RUNTIME_CHECKS.md`](RUNTIME_CHECKS.md),
[`mode_lifecycle_retail.c`](../../decomp/main_executable/readable/mode_lifecycle_retail.c),
[`match_lifecycle_retail.c`](../../decomp/game_flow/readable/match_lifecycle_retail.c). Rendering baseline that shares
memory and callbacks with this trace: [`../vanilla_stage_render_20261125/TRACE.md`](../vanilla_stage_render_20261125/TRACE.md).

## Procedure

Same pinned disc, emulator and driver as the render trace (`../vanilla_stage_render_20261125/runtime/vdrv.py`:
`roms/Bust A Groove 2 (USA).bin` MD5 a91343a9…1587, task runtime `C:/workspace/ds_vanilla_render_20261125`,
MCP 2525). `runtime/trace_lifecycle.py <tag> 1p` cold-boots and walks: title → 1 PLAYER GAME → Character Select
(route-table fixture: node 0 of every route = 5, so the first opponent is Shorty; data only) → Heat, NORMAL →
loading → match on Shorty's stage → (DANCE step) pause → RETRY → (DANCE step) pause → QUIT → title. Execution
breakpoints record registers and probes at each check of RUNTIME_CHECKS.md; write watchpoints sit on the four
stage-callback words for stage 5. `runtime/events.py` is the logger, `runtime/summarize_life.py` writes
`out/<tag>/SUMMARY.md` (expected vs observed). RAM dumps at the installs (git-ignored).

Pitfalls found on the way (all fixed in the scripts): a breakpoint ON a `jal` shows stale argument registers (the
delay slot and the load delay have not run), so loads/installs are recorded at the callee entries
(Archive_StartRead 8001F5E8, Overlay_Install 8001F7E0) with `ra` naming the call site; a mid-block PC (80029590)
is not a reliable breakpoint under the recompiler, function entries and branch targets are; the pause menu only
opens during play (wait for g_FlowStep 8005E7BC = 3); RETRY is the default pause choice (8005FC08 = 0).

## Results, run life1 (1P, Shorty's stage)

| Check | Static prediction | Live | |
|---|---|---|---|
| R1/R2 | sp = 80200000 at Game_Main 8001E840 (word 80038320 = 00200000), not SYSTEM.CNF's 801FFF00 | 80200000 / 00200000 | ✔ |
| R3/R4 | state table [14] = 800972BC; mode→entry table 80052CBC = 4 6 5 3 2 0 | same | ✔ |
| R5 | stage callback words [5] = 801E2DAC / 801E2DCC / 801E2DF4 / 801E2E14; never written | same at every check; write watches 0 hits for the whole run | ✔ |
| M1-M4 (title) | state 33, mode 4 → entry 2 into the stack buffer 801EAF58 (ModeOverlay_Load sp 801EAF48), installed at 8008F6C0, zero-filled to 80191CEA | mode 4 next 2; sp 801EAF48; buffer 801EAF58; zero end 80191CEA | ✔ |
| (select) | mode 2 → entry 5, zero end 801BBF4C | mode 2 next 12; zero end 801BBF4C | ✔ |
| M5 | select request (33, mode 0, next 14) | 0x21, 0, 14 | ✔ |
| (match) | mode 0 → entry 4, zero end 801CC509 | mode 0 next 14; zero end 801CC509 | ✔ |
| slot installs | P1 char overlay at 801CC510, P2 at 801D3B64, stage at 801DB1B8, each zeroing its BSS | zero ends 801D294E (Heat, P1), 801D90D0 (Shorty, P2), 801E67D9 (stage 242) | ✔ |
| S8 | Stage_Build(a1 = 8009F3C0, a2 = &g_StageObject 8008A2C8); overlay = entry 242/0 | a1 8009F3C0, a2 8008A2C8; overlay bytes equal the item at that moment | ✔ |
| S8 (record) | g_StageObject = 8009F3C0 (Likely) | **800B5D0C**: the model comes first at 8009F3C0 (header 0x2D = 45 nodes), the record after it; nodes 800B5E50, object matrices 800B8328, node flags 800B5E20, OT bias 800B5DC4, results 800B8304 | corrected |
| S10 | first stage init: jalr v0 = 801E2E14, a0 = heap | v0 801E2E14, a0 800B5D0C, 8008A300 = 800DDF88; tunnel flag 0 | ✔ |
| S11 | first per-frame stage update with g_FlowPhase 1 | phase 1, frame 3253 | ✔ |
| R7 | sp at Stage_DrawNodeList entry 801FFE00 (work area 801EADA8..801FFDF8) | 801FFE00, frame **3251** (the first stage draw precedes the first stage update by 2 frames) | ✔ |
| R8 | sp at Model_DrawTreeEntry entry 801FFCE0 | 801FFCE0 (first dancer draw at frame 3683) | ✔ |
| T1-T4 | RETRY: 8005FC92 = 1, Match_ReplayReset re-runs the stage init (80032234, same heap), Match_Prepare jumps from step 0 to step 3, 8005FC92 cleared | all four hit in that order; init v0 801E2E14, a0 800DDF88 | ✔ |
| T3a | no Archive_StartRead, no Overlay_Install, no scene request between RETRY and play | 0 hits on all three (breakpoint hit counters) | ✔ |
| T3b | g_StageObject unchanged, tunnel flag reset | 800B5D0C; 801E67D8 = 0, Shorty's step byte back to its start | ✔ |
| T5 | QUIT: state 33, mode 4, next 6 → entry 2 | the following state-33 load: mode 4 next 6, zero end 80191CEA | ✔ |
| T6 | after QUIT the stage record is zeroed (inside the Title zero range) while the stage overlay stays in its slot | first words at 800B5D0C all zero; P1 slot still holds Heat's overlay | ✔ (slot code: run life2) |
| natural exit | – | (life1, first attempt) with no input the retried match played to its end, P1 lost and the game returned to Title, then the attract demo (state 33, mode 0, next 10) | observed |

## Results, run life2 (same flow; loads recorded at the callee entries)

Every BUST2.BIN read (Archive_StartRead 8001F5E8: entry, destination, size from the RAM TOC, call site) and every
DBI install (Overlay_Install 8001F7E0: source, destination, header) of the whole flow, in order:

| When (state) | Entry → destination (size) | Install (DBI header: body, zero) → slot, zero-fill end | Call site |
|---|---|---|---|
| boot (0) | 0 → 8009D7B0 (31,832), 1 → 8009D7B0 (313,248) | – | Archive_LoadEntry 8001F6E0 |
| Title load (33) | 2 → 801EAF58 (57,589) | 0xE0E9 + 0xF4541 → 8008F6C0, end 80191CEA | ModeOverlay_Load 8002A774 |
| Title (2, 6) | 9 → 8009D7B0 (16,864), 14 → 8009D7B0 (66,448) | – | 8001F6E0 |
| Select load (33) | 5 → 801EAF58 (30,216) | 0x75FC + 0x125290 → 8008F6C0, end 801BBF4C | 8002A774 |
| Select (12) | 13 → 80096FCC (400,683) | – | 8001F6E0 |
| Match load (33) | 4 → 801EAF58 (63,303) | 0xF73B + 0x12D70E → 8008F6C0, end 801CC509 | 8002A774 |
| Match_Prepare step 1 (15) | 8 → 800DDF98 (80,900) | – | 8001F6E0 (Match_LoadSharedArchive) |
| Scene_LoadStep sub-steps 0-1 | 93 (Heat's P1 package) → 800DDF98 (242,756) | child at 800DFC58: 0x4E40 + 0x15FE → **801CC510**, end 801D294E | read 80033FC0, install 800323B8 |
| sub-steps 2-3 | 106 (Shorty's P2 package) → 800DDF98 (199,592) | child at 800DDFC8: 0x52DC + 0x290 → **801D3B64**, end 801D90D0 | read 800340E8, install 80032564 |
| sub-steps 4-5 | 242 (Shorty's stage) → 800DDF98 (477,132) | child at 800DE000: 0x91AB + 0x2476 → **801DB1B8**, end 801E67D9 | read 800341CC, install 8003273C |
| sub-steps 6-9 | 129 (P1 model package) → 800DDF98 (340,816); 142 (P2 model package) → 80155234 (300,976) | – (the P1 model overwrites the scratch that held the stage package) | 800342B8, 800343FC |
| first frame | – | – | stage overlay code equal to item 0 at play start |
| pause → RETRY | **nothing** | **nothing** | – |
| pause → QUIT (33) | 2 → 801EAF58 | Title again → 8008F6C0, end 80191CEA | 8002A774 |
| Title (6) | 14 → 8009D7B0 | – | 8001F6E0 |

Each install's body + zero equals its observed zero-fill end (e.g. 801DB1B8 + 0x91AB + 0x2476 = 801E67D9).
After QUIT, Shorty's overlay code (801DB1B8..801E41A0) is still byte-identical to item 0 in the stage slot, P1's
overlay is still in its slot, and the stage record at 800B5D0C is zero (the Title install zero-fills up to
80191CEA). Stage callbacks for kind 5 still point at 801E2DAC.. — valid code, but no one calls them outside a
match (MEMORY_MAP section 2).

R9 (Mesh_Draw entries over two frames early in the song, 80029588; sp after the prologue = entry sp − 0x848):
68 calls, 26 from Stage_DrawNode (ra 80029EC0) and 42 from the dancer walker (ra 80029D10); minimum sp
**801EA208** (a dancer frame), maximum 801EA518. Shorty's overlay ends at 801E67D9: 0x3A2F bytes of margin. The
static worst case over all characters (801EA198) and stage 11's end (801EA098) are not exercised by this run.

## Results, run vs1 (2 PLAYER GAME, P1 Heat, P2 Shorty, Shorty's stage; no fixture)

Inputs (retail layout, read from screenshots `runtime/out/vs_*`): P2's cursor starts on Comet; Down, Left, Left
reaches Shorty (the girl icon); both NORMAL; VS has its own **Stage Select** ring (HEAT → COMET → SHORTY → … →
RANDOM), two Rights from Heat for Shorty's stage.

| Step | Live | Differs from 1P? |
|---|---|---|
| Title → select | state 33, mode 2, **next 16** (entry 5, zero end 801BBF4C), then entry 13 → 80096FCC in state 16 | next state 16 instead of 12 |
| select → match | M5: (33, mode 0, **next 18**) → entry 4 → state 18 VsMatch_Init → state 19 | VS init/update states |
| scene load | entry 8, then **61 (190,600 B) and 80 (64,544 B) into 800DDF98**, then 93 → P1 slot, 106 → P2 slot, 242 → stage slot, 129, 142: same slots, same install routines and call sites as 1P; Stage_Build (8009F3C0, 8008A2C8); g_StageObject 800B5D0C; stage init 801E2E14 | two extra entries (VS-only assets, content not identified) |
| play | Stage_DrawNodeList entered at **sp 801FFE48** (0x48 higher than 1P, as predicted: VsMatch_Update's frame replaces GameFlow_Update + Match_Update) | stack offset |
| pause → RETRY | T1 (8009761C) and the stage init re-run (80032234, v0 801E2E14) at frame 5,907; **no archive read and no install for the next ~10,200 frames** | same as 1P (the 1P-only Match_Prepare points T3/T4 do not apply) |
| song end, no input | VsMatch exit: state 33 → entry 5 (select) at frame 16,129 → state 16 → entry 13: back to VS select | VS exit (mode 2, next 16) |

So VS exercises a different request pair, two extra scene-time reads and a different exit, but the same slot
installs, stage record, callbacks and stack layout (offset 0x48).

## Links to the rendering trace

| Shared item | Lifecycle fact (this trace) | Rendering fact (render trace) |
|---|---|---|
| Stage callbacks 80052F44[5] / 80052F78[5] | exe data, never written; valid while entry 242/0 is installed at 801DB1B8 (sub-step 5 of a load, until the next stage install) | Exe_FrameUpdateB calls them before and after the object loop (801E2DCC → step dispatcher; 801E2DF4 → empty) |
| Tunnel flag 801E67D8 | stage overlay BSS, zeroed by the install and by the stage init (first load and every Retry) | forces objects 4..7 visible (8002F3D8); set at 801DB5B8 (step 11) |
| Stage record (g_StageObject) | 800B5D0C in the Game Flow stage heap; zeroed by the next top-level install | +0x0C results, +0x10 OT bias, +0x14 node flags, +0x28 matrices read every frame |
| Stack work area | Stage_DrawNodeList entered at sp 801FFE00, frame 0x15068 → work area 801EADA8..801FFDF8; dancer walker at 801FFCE0 | seam xy/z and lit colours, not cleared between objects or frames |
| Stage slot end vs stack | Shorty's overlay ends 801E67D9 (BSS); live minimum Mesh_Draw sp 801EA208 (life2, R9) | the renderer's frames grow down toward the stage slot; 0x3A2F bytes to spare on this stage |
