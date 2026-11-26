# Vanilla USA stage rendering: Shorty's tunnel, traced and verified (2026-11-25)

Scope: untouched retail only. CE is out of scope here; the follow-up BAG2CE widescreen pass builds on this baseline.
Readable source: [`decomp/main_executable/readable/stage_render_retail.c`](../../decomp/main_executable/readable/stage_render_retail.c).

## 1. Pinned inputs

| Input | Hash |
|---|---|
| Disc `roms/Bust A Groove 2 (USA).bin` (612,411,408 bytes, one MODE2/2352 track) | MD5 `a91343a99ddc96854a556df6461a1587` (the documented retail value), sha256 `b0384d6210808da733275f3909947ac990ee13e73748df51cdf8ac7b70814d30` |
| `extracted/USA/SLUS_011.59` | sha256 `9b30dfd0b3a9c1caf30397d83ea718b2638931004dd12c1518aeaea68a5d22ab` |
| `extracted/USA/BUST2.BIN` | sha256 `e2d32cf59ea7b911d18ec945000f58378b01852ba89b90745dab34aeb1be0cf5` |
| Entry 242 item 0 (Shorty's stage overlay, DBI_ code 0x91AB + BSS 0x2476 at 801DB1B8) | sha256 `4f911a0483f5cd841c5e88e2fa6d3bc648deed2deb9d812c2f7465099f4e4854` |
| Entry 242 item 10 (stage model, 45 nodes) / item 11 (camera block) | `2027ea61…d1f473` / `fd5bae63…11a65` (all items: `bin/` hashes in the log of `extract_stage242.py`) |

In the live runs the executable's render code in RAM equalled the file (80013000..80038100 and 80045000..80047000
compared byte for byte), and the installed overlay equalled item 0 except 23 bytes of its own variables
(801E41AC..801E4252, data written at run time).

## 2. Emulator and procedure

- Task-owned DuckStation, portable runtime `C:/workspace/ds_vanilla_render_20261125` (copy of a project runtime,
  private card, digital pads), MCP `http://127.0.0.1:2525/mcp`, PID 42832. Recompiler CPU, 4:3, enhancements and
  cheats off, no per-game patches. Cold boots only (fast boot skips the BIOS logo).
- `runtime/trace_tunnel.py <tag> <frames> [--force=…] [--replay]`: title → 1 PLAYER GAME → Character Select.
  **Test fixture (data, not code):** node 0 of all four rows of the route table at exe 800526AC (+17 per route) is
  set to 5 before the pick, so the first opponent is Shorty and stage 5 (entry 242) loads through the ordinary 1P
  path whichever route `rand() % 4` picks (retail never has Shorty at node 0; the earliest natural encounter is route
  D node 3). Heat, NORMAL, no input during the match.
- Frame 0 = first execution of the overlay store at **801DB5B8** (step 11 sets the tunnel flag 801E67D8 = 1);
  frame N = the N-th entry of Exe_FrameUpdateB after it. Per frame: GTE registers and RAM at 8002F278, every loop
  pass at 8002F2FC (s2, v0 = otz, SXY at sp+0x70, FLAG at sp+0x84), vis[] at 8002F394, stage+0x0C at 8002F4E0, and
  the list head and RAM at the `jal DrawOTagEnv` (8001EB0C).
- `runtime/analyze_trace.py <tag>`: re-runs **retail** Exe_FrameUpdateB in unicorn on the captured RAM with the
  live GTE control registers (tools/gte_flag_model.py) and compares every pass and the result with the live values;
  maps every linked packet to the stage node whose prebuilt block holds it; counts polygons, GPU drops
  (per triangle ≥ 1024 px across or ≥ 512 px down), vertices on the GTE clamp, and polygons touching 512×240.

Frame setup constants read live: **H = 384, OFX = 256, OFY = 120**, K = g_StageCullScale[5] = **0x240000**.

## 3. The path and its rejection points

```
Exe_FrameUpdateA 80013E18 → Camera_BuildView 80017A50 → g_CameraView 8005E4D0 (X row × 1.6)
Game Flow frame → Exe_FrameUpdateB 8002F1EC
  Stage_UpdateTimeline 8002FC80, SetBackColor(stage+0x9C), SetColorMatrix(stage+0x7C)
  g_StagePreDraw[5] = 801E2DCC → 801DB430 step dispatcher (+ exe 80022D48)        ← stage script: tunnel flag, node flags
  SetRotMatrix/SetTransMatrix(g_CameraView)
  per root object i < stage[1]:  RTPS(origin) ─ R1 depth window ─ R2 FLAG bit 31 ─ R3 box ±K/otz ─ vis[i]
  overrides: kind 5 && 801E67D8 → vis[4..7] = 1 (kind 6, 12: their own)
  per root object in list order: stage+0x0C[i] = vis[i]
     drawn:  Object_BuildMatrices 80013430 (world, light, screen per node)
             Stage_DrawNodeList 80029F04 → Stage_DrawNode 80029DBC ─ R4 node flag (stage+0x14) and type 1 ─
                 SetLight/Rot/TransMatrix(node) → Mesh_Draw 80029588:
                 transform every vertex (80035F60) → light every normal (8003602C) → seams out/in →
                 32 renderers (tunnel: type 27 80037D1C, 26 80037C68) ─ R5 back face (NCLIP on clamped xy) ─ OT link
     skipped: its node slots are skipped
  g_StagePostDraw[5] = 801E2DF4 → 801DB8EC (empty)
GPU: drops any triangle ≥ 1024 px across or ≥ 512 px down                         ─ R6 (hardware)
```

| Point | Instructions | Before it | After it (if rejected) |
|---|---|---|---|
| R1 depth | 8002F300..8002F308 `otz-0x60 <u 0x1000` (SZ3 384..16,767) | timeline, pre-draw, one RTPS of the origin | nothing of the object is transformed, lit, seam-copied or linked; node matrices keep their last values |
| R2 FLAG | 8002F310..8002F318 `bltz flag` | same | same |
| R3 box | 8002F320..8002F36C, r = K/otz (divu) | same | same |
| override | 8002F3D8 (kind 5) | the loop's vis[] | object drawn regardless of R1..R3 |
| R4 node | 80029E1C..80029E3C | object matrices built (all nodes) | that node not transformed/lit/drawn; its children still walk |
| R5 face | renderer NCLIP, e.g. 80037D7C..80037D9C | all vertices transformed, all normals lit, seams copied | packet untouched (cursor still advances) |
| R6 GPU | hardware | linked into the OT | not drawn |

**Mesh bounds:** retail reads none. No load from mesh offsets 0xF0..0x11F exists in Exe_FrameUpdateB,
Object_BuildMatrices, Stage_DrawNode(List), Mesh_Draw, the vertex transform, the lighting or any of the 32
renderers (scan of the listings). The only spatial test is the origin point (R1..R3).

**No near plane anywhere.** Vertices behind the camera get SZ 0 and a screen xy computed with the divide saturated,
then clamped to −1024..1023; NCLIP and the OT slot use those values. The OT slot (SZb+SZd)>>3 has no range check.

## 4. Live results (cold-booted retail, run1/run2; full data `runtime/out/run*/analysis.json`)

Model agreement: in all 24 captured frames of run1 and run2 (normal and forced) the retail re-run on the captured
RAM reproduced **every** live loop pass (otz, SXY, FLAG) and every result byte, after one model correction found by
this trace (SX/SY from the full-width MAC0 when MAC0 overflows; DuckStation behaviour, decisions unaffected).

Run1, frame 0 (step 11, first tunnel frame): 33 root objects; 31 drawn.
Rejected: objects 11 and 16 by **R2 (SX2: projected origin clamped at x = −1024)** although r = 0x240000/otz
(≈ 7,000-11,000 px) would have admitted them. Every other object passed; most accepted objects carry FLAG bit 12
(IR0 saturation), which is **not** part of bit 31.

| Run1 frame | step | rejected R1 depth | rejected R2 FLAG | kind-5 override drew |
|---|---|---|---|---|
| 0 | 11 | – | 11, 16 | – |
| 15 | 11 | – | 5, 6, 7, 12 | 5, 6, 7 |
| 30 | 11 | 5, 6, 12 | 7, 10, 17, 19, 22, 23, 29-32 | 5, 6, 7 |
| 60 | 11 | 5-7, 12, 17, 22, 23, 29, 30, 32 | 3, 8-10, 14, 15, 19-21, 25, 26, 28, 31 | 5, 6, 7 |
| 90 | 11 | 6, 7, 10, 12, 17, 19, 22, 23, 28-32 | 3, 8, 9, 14, 15, 20, 21, 25, 26 | 6, 7 |
| 120 | 11 | 1, 2, 4, 11, 13, 16, 24, 27 | 18, 20, 25, 26 | 4 |
| 180 | 12 | 2, 4, 11, 13, 16, 24, 27 | 1, 18, 25 | 4 |
| 240 | 12 | 4, 11, 13, 16, 27 | 1, 2, 18, 24 | 4 |

No object was rejected by R3 (the box) in any captured tunnel frame: with K = 0x240000 the box is wider than the
GTE's ±1024 clamp at every otz below ~2,300, so on this stage R2 does the screen test. In the tunnel phase
**g_CameraDistQuarter (8005E4C4) = 1** in every frame.

**Tunnel objects.** Objects 4, 5, 6, 7 are single-node objects (global nodes 16-19) whose meshes are the tunnel
walls: 55-67 primitives of types 26/27 (unlit GT3/GT4, baked RGB), boxes about ±10,000 units (e.g. object 5:
x −8,848..10,452, z −8,899..7,158). Their origins sit beside or behind the camera for most of the phase, so R1/R2
reject them, and the hand-written override at 8002F3D8 draws them anyway — **retail's own fix for "mesh in frame
while the origin is off-screen"**. Examples of what the override puts on screen (run1): frame 15 object 5 (R2, SX2)
11 polygons linked, 2 on screen, 4 with a clamped vertex; frame 60 object 5 (R1, otz 70) 24 linked, 3 on screen,
8 GPU-dropped, 14 clamped; frame 120 object 4 (R1, otz 0, behind) 7 linked, 6 GPU-dropped, 7 clamped.

**What the cull removed (forced frames).** At 8002F394 every object rejected by R1..R3 was admitted by writing its
stack byte (no code changed) on one frame, and the linked list examined. Run2, frames 1, 16, 31, 61, 91, 121, 241:
outside the override set 4..7 **no** force-admitted object linked a polygon that touches the 512×240 picture; the
only on-screen contributions came from objects 4/5, which the override draws anyway. So at 4:3, in these samples,
retail's origin cull removed nothing visible on Shorty's stage. (Run2's forced frames are the frame AFTER each
normal one; the same-moment comparison of run3 below found one lost edge sliver in 8 frames.)

**Projection saturation and GPU drops.** Every tunnel frame links polygons with a vertex on the ±1024 clamp; over
the 16 normal frames of run1/run2, 25 of the 33 objects did so at least once. GPU-dropped polygons came only from
objects 0 (up to 4 per frame), 4 (6), 5 (10), 6 (1) and 27 (1). They come from vertices beside or
behind the camera, which retail transforms like any other (no near plane): the same mechanism the CE widescreen notes
call H4. At 4:3 the dropped tunnel triangles lie mostly outside the picture.

Reproducibility: run1 and run2 follow the same cold-boot procedure, but the frames after the anchor differ
(anchor at emulator frame 6,470 vs 6,836; different camera): the moment step 11 starts relative to the camera shot
is not fixed across cold boots. Exact replay: section 5.

## 5. Exact replay (run3)

`trace_tunnel.py run3 0,15,30,60,90,120,180,240 --replay`: cold boot to the anchor (emulator frame 6,652), save
state slot 1 there (`C:/workspace/ds_vanilla_render_20261125/savestates`, made in this run from the untouched disc),
then three series from that state:

| Series | What | Result |
|---|---|---|
| A | normal capture of the 8 frames | – |
| B | the same again | **identical to A**: RAM at 8002F278 byte for byte, GTE registers, every loop pass, every result, the same emulator frame numbers (6,656 … 7,136) |
| C | the same frames, every rejected object admitted at 8002F394 | the loop passes equal A's in all 8 frames (forcing changes no later decision); RAM differs only through the extra draws |

What the cull removed at the same moment (A vs C): 8-28 objects rejected per frame (mostly R1 near the start of
the phase, then R2). Force-admitted, they linked 1-29 polygons each, almost all with a vertex on the GTE clamp and
off the picture. **One GPU-drawable polygon in the 512×240 picture was lost in the 8 frames**: frame 90, object 14
(a flat ground piece at y = −7, mesh box x −8,694..1,077, z −7,911..9,811, 10 type-26 triangles), rejected by R2
(origin SXY (1023, 234) clamped, FLAG 0x80005000 = SX2 + IR0, otz 552, r = 4,274), whose triangle
(531,181)-(484,164)-(733,189) reaches the right edge (x 484..511). Frame 0, object 27 (R1) had one triangle on the
picture, but the GPU drops it (oversized). This is the "mesh extends into frame while its origin is off-screen"
case on an object outside the override list: in retail at 4:3 it costs a sliver at the picture edge.

Every analysed frame of run3 also passed the retail re-run check (passes and results equal).

## 6. Verification status

| Routine | Read [I] | Differential [D] (tools/test_stage_render_retail.py) | Live [L] |
|---|---|---|---|
| Camera_BuildView 80017A50 | yes | D: conditions, call sequence, aspect (200 cases; kind-11 dancer branch excluded) | GTE rotation/translation used live |
| Exe_FrameUpdateB 8002F1EC | yes | A: 150 random worlds + edges + overrides + H variants; all four branches exercised (depth 2,725 / flag 674 / box 346 / accept 327) | every pass and result, 24+ frames |
| RotTransPers 800460AC | yes | via A | via the live passes |
| Object_BuildMatrices 80013430 | yes | G: 60 random trees (world/light/screen per node, call count); PsyQ CompMatrix/MulMatrix0 stubbed with the same maths. Found: Matrix_ScaleByVector scales COLUMNS | node screen matrices consumed by the live draw |
| Stage_DrawNodeList / Stage_DrawNode | yes | B: 120 random trees (flags, types, OT bias, GTE matrices at each Mesh_Draw) | node flags / OT bias read live |
| Mesh_Draw 80029588 | yes | C: 2 × 60 random meshes, real vertex transform, real type-5 and type-27 renderers, call order of all 32 | tunnel packets linked |
| Mesh_TransformVertices 80035F60 | yes | via C | – |
| Render_GT4 80036AAC / Render_GT4rgb 80037D1C | yes | C: packets, colours, OT links, culled packets untouched | type 27 = tunnel walls |
| all 32 renderers 80036230..8003804C | yes | E: layout inferred from marker runs (tools/renderer_spec.py), table model equal to retail on 25 random primitive sets per type (packets, OT links, cursor) | types 26/27 = tunnel walls |
| Mesh_LightNormals 8003602C | yes | F: 80 random group sets (diffuse NCDT/NCDS, specular MVMVA/SQR/CDP; GTE model extended) | – |
| StageEvent_Update 8002FC80 + StageEvent_QueueRequests 8002F6B0 (dependency) | interface | write set from 48 captured retail RAM states x 4 beat positions: cue flags only; no store through the stage record (listing scan) | – |
| Shorty overlay: callbacks, dispatcher step 11/15, node-flag writers | yes (listing) | – | flag set at 801DB5B8, steps 11/12 observed |

Corrections to earlier notes, from retail bytes: 8004603C is SetBackColor (not the far colour); vis[] is 0x60 bytes;
FLAG bit 12 (IR0) does not reject; the tunnel walls are types 26/27, not type 5; Shorty's post-draw calls an empty
routine; Camera_BuildView's ApplyMatrixLV writes 0x1F800000.

## 7. Link to the overlay lifecycle (`notes/vanilla_lifecycle_20261125`)

- The stage callbacks used here (80052F44[5] → 801E2DCC, 80052F78[5] → 801E2DF4) are initialised exe data; they are
  valid only while entry 242's overlay is installed at 801DB1B8 (installed by Scene_LoadStep sub-step 5, replaced by
  the next stage install). The tunnel flag lives in that overlay's BSS (801E67D8) and is cleared by the stage init,
  which Retry re-runs in place.
- Stage_DrawNodeList's 0x15068-byte work area (seam xy/z, lit colours) is on the stack just above the stage-overlay
  slot (static: 801EADA8..801FFDF8; the live check is in the lifecycle trace), and is not cleared between objects or
  frames.

## 8. Unresolved

- Exact-frame determinism from a cold boot (section 4); the save-state replay is the reproducible artefact.
- StageEvent_Update/QueueRequests: only the interface is verified (writes); their cue logic belongs to the camera /
  stage-event subsystem (notes/vanilla_camera_20261125).
- Exact byte matching: not claimed for any routine (all evidence is functional).
- MAC0-overflow SXY on real hardware (model follows DuckStation).
- Which Shorty overlay routines run during steps 11-14 besides the dispatcher (node flags 1..5, 24, 28, 30, 31 are
  written by overlay code; their live values were recorded but not interpreted per routine).
