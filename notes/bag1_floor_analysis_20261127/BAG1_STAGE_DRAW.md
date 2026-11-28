# How retail Bust a Groove 1 (USA, SCUS_942.63) draws and culls stage floors and scenery

Static study, 2026-11-27 (user: "how did bust a groove 1 handle drawing floors and the environment? ... analyze its
code in ghidra"). Retail BAG1 USA only; nothing in the game, the Studio project or any emulator was touched.
"Confirmed" = read off the decompile and the listing. "Likely" = inferred, not executed.

## Method and files (this folder)

- `build_images.py` builds flat RAM images (exe text at 80010000 + one stage overlay, STAGEE/ST_<stem>.DFS child 0,
  at 801E17B0, BSS zeroed) under `C:/workspace/bag1_floor_ghidra/img`.
- `BAG1FloorDump.java` + `run_dump.ps1`: Ghidra 12.1.4 headless, BinaryLoader `MIPS:LE:32:default` at 80010000, a
  throw-away project (`-deleteProject`), functions seeded from every `jal` target and overlay prologue, then the
  requested functions decompiled. The shared BAG1.gpr / Studio projects were not opened.
- Dumps: `exe_stage_draw.c` (stage draw and the four mode loops), `exe_mesh_draw.c`, `exe_mesh_prims.c` (mesh draw and
  its 24 primitive renderers), `exe_camera.c` (camera path decoder and director 80016B10..80019773),
  `ovl_HAM.c`, `ovl_KERY.c`, `ovl_HEAT.c`, `ovl_SYOW.c` (every function of those four stage overlays).
- `bag1_camera_paths.py` -> `camera_paths.txt`: every frame of BAG1's 21 shared camera paths and four stage intros,
  decoded with the exe's own path format.
- `runtime/` was created by another session (DuckStation driver); not used here.

Stage ids (index into the exe's 12-entry stage tables): 0 HEAT, 1 STRI, 2 FRIE, 3 HAM, 4 KERY, 5 SYOW, 6 PINK, 7 KITY,
8 HIRO, 9 GAS, 10 KAPO, 11 ROBO. DRAW = 80056D7C[id], INIT = 80058FC4[id].

## 1. Executable: stage draw path

### 1a. Stage_Draw 800379D8 (Confirmed)

Called first by each of the four per-mode frame routines 8001D5F0, 8001F3DC, 8002156C, 800326D4.

```c
SetFarColor(stage[0x60], stage[0x61], stage[0x62]);          /* 8004B1FC */
SetBackColor/ambient(stage + 0x40);                           /* 8004B05C */
g_StageDraw[stage->id]();                                     /* 80037A3C jalr 80056D7C[id]: the overlay's DRAW (floor etc.) */
SetRotMatrix(&g_WorldScreen); SetTransMatrix(&g_WorldScreen); /* 800613B8 */
K = g_StageCullK[stage->id];                                  /* 80037A84: table 80056D4C */
for (i = 0; i < stage->count; i++) {                          /* stage = *(800979D4) */
    vis[i] = 0;
    p = low halves of objmatrix[i].t (stage->+0x14 records, +0x14/+0x18/+0x1C);
    otz = RotTransPers(&p, &sxy, &p_, &flag);                 /* 80037AE8 -> 8004B47C, returns SZ/4 */
    if (otz - 0x60 < 0x1000 && flag >= 0) {                   /* 80037AF4..80037B0C */
        r = K / otz;                                          /* 80037B14 (divu) */
        if (-r < sx && sx < r + 0x200 && -r < sy && sy < r + 0xF0) vis[i] = 1;
    }
}
if (stage->id == 9)  for (k = 0; k < 10; k++) if (!vis[pair[k].a]) vis[pair[k].b] = 0;   /* 80056DAC */
if (stage->id == 11) g_OT += 0x90;                            /* 36 slots further back for every object */
for (i = 0, obj = stage->+0x0C; obj; obj = obj->next_root(+0xEC), i++)
    if (vis[i]) {
        g_LightBlock(80069368) = stage + 0x20;
        if (stage->id == 1) 8002DED0(obj, objmatrix[i], objscale[i]);     /* Strike's prison: per-node matrices built while drawing */
        else { 80016988(obj, objmatrix[i], objscale[i]); 8002DC18(obj); } /* matrices for the hierarchy, then draw it */
    }
if (stage->id == 11) g_OT -= 0x90;
```

- K table 80056D4C has 12 words, all 0x000C0000 (Confirmed; the next word is the DRAW table 80056D7C).
- The test is the object's ORIGIN only: no bounding radius from the model, no box, no per-node test.
  - Depth window: otz (= SZ/4) in 96..4191, i.e. SZ 384..16767. 384 is the projection distance H (H is 384 in
    every BAG1 camera path decoded, see 3).
  - `flag >= 0`: FLAG bit 31 clear. On the PS1 GTE bit 31 is the OR of bits 30..23 and 18..13 (hardware docs, not
    this code): SX2/SY2 saturated (origin projects beyond +-1024 px), SZ saturated (origin behind the camera),
    divide overflow, MAC/IR1-2 overflow. (BAG2's `stage_visibility.c` lists IR0, bit 12, as included; per the
    hardware docs it is not part of bit 31. Not runtime-checked.)
  - Screen box: x in (-r, 512 + r), y in (-r, 240 + r) with r = K/otz pixels. With H = 384 a world radius R at
    depth SZ projects to 96 R / otz pixels vertically (x has the 1.6 aspect, 80016CD4), so K = 0xC0000 is an
    allowance of about R = 8192 world units vertically, 5120 horizontally. The +-1024 saturation (flag) is the
    tighter limit for near origins: an object whose origin projects beyond +-1024 px is dropped whatever its size.
- Stage 9 (Gas-O): pairs (2,3)(3,4)...(10,11)(11,1): if one object of the chain is culled, every later one is too.
- Stage 11 (Robo): all objects sorted 36 OT slots further back.
- Dancers use the same scheme with their own allowance (800313C4: `r = 0x24000 / otz`, about R = 1536).

### 1b. Mesh drawing (Confirmed)

- 80016988 (recursive over sibling +0xE4 / child +0xE8): local->world (8001E0A8, CompMatrix 8004AB6C), light
  matrix into node+0x4C (8004AA5C with the light block), world-screen x node into node+0x6C. No visibility work.
- 8002DC18 -> 8002DB38 (recursive): when node+0xF0 == 1 (a mesh node): SetColorMatrix(node+0x4C),
  SetRot/TransMatrix(node+0x6C), then 8002D59C(mesh, packet cursor node+0xF8[buffer], ...). 0x15060-byte stack work
  area for shared seam vertices, as BAG2.
- 8002D59C Mesh_Draw: 8002E47C transforms every vertex (RTPT x3, RTPS for the rest; FLAG never read), 8002E548
  lights the normals (NCDT/NCDS depth-cue forms), seam copy-out/in, then 24 renderers (8002E74C..8002FFFF), each
  called with the OT base `g_OT - 0x180`.
- Each renderer, per polygon: NCLIP, drop when MAC0 <= 0 (back face); OT slot `(SZa + SZb) >> 3` on that base, i.e.
  slot = (average SZ of two corners)/4 - 96; then only xy/colour/link are written into a prebuilt packet.
  No depth-window check, no screen test, no near-plane test, no clipping or subdivision in any of the 24 (searched
  the decompile: every renderer has the NCLIP/MAC0 test and the `>> 3` slot, none has a compare against 0x60/0x1000
  or the screen size).
- OT: 4096 entries, `ClearOTagR(ot, 0x1000)` at 800347D0, drawing starts at ot + 0x3FFC (800347F0), so the highest
  slot is drawn first (far). Buffers: 800774D0[0] = 8006B4D0, [1] = 800714D0 (80034924). A polygon whose two-corner
  average lies outside SZ 384..16767 is linked outside the OT array (no range check). Likely it is then never drawn
  (DrawOTag never reaches it), but what those words are was not established.

So for scenery the only protections against near/behind-camera geometry are the per-OBJECT origin test and the
back-face test. A big object whose origin passes but which reaches behind the camera draws its polygons with
garbage GTE output; one whose origin fails disappears whole. BAG2 retail has the same design (below).

## 2. Stage overlays: the floor grid

The four overlays studied carry the same floor routine, instruction for instruction; only the tile pitch, the packet
base and the OT slot differ. Each DRAW calls a two-instruction entry stub that loads the camera eye Y:

| stage (id) | entry stub -> body | grid | tile pitch | extent (x, z) | packets (2 x 400 POLY_FT4) | OT slot |
|---|---|---|---|---|---|---|
| Hamm (3) | 801E1920 -> 801E1928 | 20 x 20 | 524 | -5240..+5240 | *(801E467C), INIT 801E1C14 | ot[4095 - k], k = 0..7 |
| Kelly (4) | 801E1A14 -> 801E1A1C | 20 x 20 | 640 | -6400..+6400 | *(801E3A30), INIT 801E1D08 | ot[4095 - k] |
| Heat (0) | 801E297C -> 801E2984 | 20 x 20 | 848 | -8480..+8480 | *(801E6940), INIT 801E2C70 | ot[4095 - k] |
| Shorty (5) | 801E1AE0 -> 801E1AE8 | 20 x 20 | 640 | -6400..+6400 | *(801E4FB4), INIT 801E1DBC | ot[4095] always |

The other stages (byte scan of every overlay for the `lui v0,0x8006; lw v0,0x141C(v0)` stub, then the listing's
start/pitch immediates, depth `sltiu 0x1000` and `0x3FFC` OT link; not decompiled): the same routine in Frida (stub
801E1914, start -6656, pitch 512), Pinky (801E18D0, -7360, 736), Kitty-N (801E19E0, -5760, 640), Hiro (801E18C8,
-3312, 552), Gas-O (801E1A74, -7360, 736), Capoeira (801E27E0, -5440, 544), Robo (801E1AD8, -4560, 480). Only
Strike's prison (id 1) has no such stub (its floor is drawn some other way; not examined). So 11 of 12 BAG1 stages
share this floor code.

```c
/* 801E1920 */  v0 = *(s32 *)0x8006141C;            /* camera EYE Y (see the naming note below) */
/* 801E1928 */
if (eyeY < 0) return;                                /* 801E1954 bltz: no floor at all while the eye is below y = 0 */
SetRotMatrix/SetTransMatrix(&g_WorldScreen); SetColorMatrix(g_LightBlock);
xs[i] = -5240 + 524 i  (i = 0..20)  in scratch 1F8001F8;  y = 0 for every point
ProjectRow(z = -5240): RTPT x7 -> SXY 1F8000A8[21], SZ 1F800150[21], IR0 1F800054[7]
for (row = 0; row < 20; row++) {
    b ^= 1; z += 524; ProjectRow(z) into buffer b (SXY 1F8000A8 + 0x54 b, SZ 1F800150 + 0x54 b);
    RowColours: NCDS of the stage's floor normal/colour with each triple's IR0 -> one flat colour per tile (fog)
    for (i = 0; i < 20; i++) {
        if ((SZ_buffer0[i] >> 2) - 0x60 >= 0x1000) continue;          /* 801E1A80: ONE corner, depth only */
        if (cur[i].x < 0 && cur[i+1].x < 0 && prev[i].x < 0 && prev[i+1].x < 0) continue;     /* all left */
        if (!(cur[i].x < 512 || cur[i+1].x < 512 || prev[i].x < 512 || prev[i+1].x < 512)) continue; /* all right */
        write the 4 SXY + colour into the prebuilt POLY_FT4; link at ot + 0x3FFC - 4 * pkt->pad1E;
    }
    prev = cur;
}
```

Per tile, exactly (Confirmed):
- Depth: one corner only, the one whose SZ is in scratch buffer 0, which is this row's corner i on even rows (b = 0)
  and the previous row's corner i on odd rows: alternately a far and a near corner. Window SZ 384..16767 (same 96..4191
  window as objects). A tile whose tested corner is nearer than SZ 384 (the projection plane) is dropped whole even
  if the rest of it is in view; a tile whose untested corner is behind the camera is drawn with that corner's
  saturated/garbage screen point.
- Screen: x only. Dropped when all four corners have x < 0 or all four have x >= 512. No y test (tiles above or
  below the picture are queued), no GTE FLAG test.
- Failing tiles are dropped whole. No clipping, no splitting, no subdivision, no back-face test (the floor is drawn
  from below too, but see the eye test).
- OT: every tile goes into the last 8 slots (pkt+0x1E holds the tile's texture variant 0..7, set by INIT; Shorty
  uses slot 4095 only). The floor is drawn before everything else and never depth-sorts against objects or dancers.
- "Camera below floor": yes. The whole floor is skipped while the camera eye Y (the path eye after the director's
  offset) is negative. The exe applies the same rule to the dancers' floor shadow (800314BC: `blez eyeY` skips
  8002E268). So BAG1's answer to an under-floor camera is "no floor, no shadows", all at once.

Naming note (Confirmed): 8006141C is the camera eye Y, not a "camera counter". 80016EA8 stores the decoded path eye
into 80061418/1C/20 and the target into 80061398/9C/A0; 80016C1C takes pitch = -atan2(targetY - eyeY, horizontal),
yaw, roll 0x800 (the 180-degree roll makes world Y point up); 80016CD4 builds the view matrix 800613E8 and the
world-screen matrix 800613B8 (x row x 1.6) from them. The label "camera counter" in
`decomp/hamm/readable/hamm_stage_floor.c` (g_CameraCounter) and `tools/frida_stage_ovl.py` REMAP should read
"camera eye Y"; the remap target 8005E53C is BAG2's eye Y (8005E538 = eye xyz), so the ports kept the right meaning.

Other environment code in the overlays (for contrast):
- Heat 801E3004 (flame/glyph panels, 2 x 8 blocks of 4 x 4 POLY_FT4): RotTransPers4 of each block's corners, block
  dropped when all four corners are beyond the same screen edge (all four sides tested); each sub-quad then sorted by
  `(SZ[a] + SZ[diag]) >> 3` with a 96..4191 range check (dropped outside). Still no clipping.
- Heat 801E18CC/801E2014 and the exe sprite routines 80035AC8..800376D7: billboards; RotTransPers of a centre, depth
  window + FLAG test, size = scale/otz.
- Hamm 801E2164 DRAW also uses RotTransPers3 (801E2918) for its own effects; no other depth window in his overlay.

## 3. BAG1's cameras

Path format (80016EA8, Confirmed): u16 frames; u16 at +2 low 12 bits = H (0 -> 384); top two bits of word 0 =
kind: 0 fixed target + per-frame eye; 1 per-frame eye + target; 2 fixed target + eye + roll; 3 eye + target + roll
(s16 each). 8001705C interpolates between frames, optionally mirrors x (mode bit 2, P2) and adds a dancer-relative
offset to eye and target (mode & 3 = 1, or 2 with an extra target-Y term 80061370); the offset is one dancer's
position (char+0x36F4.., sometimes y from char+0x43DC) or the midpoint of both (80016B80). The director 8001859C
picks solo shots from shared paths 13..20 (`rand % 8` into the common list at +0x34, 80018C0C..80018C60). BAG1
has no camera floor or collision anywhere in 80016B10..80019773 (Confirmed: eye Y 8006141C is only assigned there,
never compared; the home shot sets it to 0x2F0 = 752).

`camera_paths.txt` (every frame, raw path coordinates before the dancer offset; H = 384 in all):

| set | eye Y min..max | frames with eye Y < 0 | frames 0 <= eye Y < 384 | eye-target distance |
|---|---|---|---|---|
| 21 shared paths (G_COMM_E.DFS child 0) | -2548..3393 | 17 of 21 paths have some; path 17 all 240 | 0..65 per path | 1073..6881 |
| solo paths 13..20 | -2548..2508 | 9..240 per path | 0..51 | 1196..6881 |
| stage intros Hamm / Kelly / Heat / Shorty | 1337 / 1203 / 1538 / 594 minimum | 0 | 0 | 599..11412 |

- With H = 384 the picture's bottom edge is 17.4 degrees below the view axis. For a camera at height h, the nearest
  floor in view is at view depth about h / sin(pitch + 17.4 deg) x 0.95. The one-corner test drops visible tiles once
  that falls under 384 + one tile (524..848), i.e. only for low cameras (roughly h < 150..300 at moderate pitch).
  Raw frames where the bottom-edge floor point is nearer than 384: 0..33 per shared path (most during the few frames
  a path passes through the floor plane); none in the intros.
- Most BAG1 shots therefore sit well above the floor (stage intros 594+, home shot eye (0, 752, 4000) in the ported
  camera.c) and the near-tile drop is off screen; when a shared path dips below y = 0 the floor and shadows vanish
  together instead of breaking up. This is why BAG1's floors look whole.
- Not established: the dancer offset Y in BAG1 world units (char+0x36F8 / +0x43DC at run time). If it is about 0 (the
  Heat port notes record BAG1's floor as a literal 0), BAG1 itself goes under the floor in many shared-path frames,
  hiding the floor; the 2026-10-26 CE study (`notes/solo_camera_20261026/HANDOFF.md`) saw world eye Y down to -2020
  with these paths on BAG2. Not checked in retail BAG1 at run time.

## 4. Comparison with BAG2 and the CE ports

- BAG2 retail objects: the same origin test (Exe_FrameUpdateB 8002F1EC, `decomp/main_executable/readable/
  stage_visibility.c`): same 96..4191 window, FLAG, r = K/otz, 512 x 240 box; K = 0xC0000 except stage 5 (0x240000),
  plus per-stage force-visible overrides. BAG2 retail mesh renderer (`mesh_draw.c`): the same NCLIP +
  `(SZa + SZb) >> 3` scheme with no screen/near test (32 renderers instead of 24, OT[-1] extra entry, a per-node OT
  bias BAG1 lacks; meshes carry a bounding box retail never reads, which CE_MeshBoxCull now uses).
- CE ports: the BAG1 floor routine runs unchanged with its addresses remapped (eye Y -> BAG2 8005E53C). The ports'
  ordinary camera is BAG1's director and shared paths, but CE lifts the rendered eye to Y >= 128
  (`decomp/frida_stage/readable/bag1_camera_pose.h`), so BAG1's whole-floor skip rarely fires; native BAG2 result
  paths (22..27), attack/event cameras and shake bypass that boundary. Cameras that sit low but above the floor show
  BAG1's one-corner near drop as rows of missing tiles (Hamm handoff 2026-11-19: "shrinks row by row from ~250 units
  down"), which BAG1's own paths mostly avoid by being higher, by passing quickly through the plane, or by being
  below it (floor hidden). Objects keep BAG1's K with BAG2 camera angles, which BAG1's director never used on these
  sets (Hamm's walls/burger stack).
- Likely: for a port-wide floor rule equivalent to BAG1, key the floor on the rendered eye (CE_HammEyeAboveFloor
  derives it from the view matrix) so every camera source, not only the BAG1 director, hides the floor as a whole.

## Not established

- What lies just outside each 4096-entry OT (where out-of-window mesh polygons are linked) and whether any of them
  ever reaches the GPU.
- BAG1 dancer offset Y at run time, hence how often retail BAG1 actually puts the eye below the floor.
- Grid sizes and OT slots of the seven other stages with the same floor routine (identified from the listing only),
  and how Strike's prison draws its floor.
- Nothing here was run on retail BAG1; the whole-floor skip and the one-corner drop are read from code, not observed.
