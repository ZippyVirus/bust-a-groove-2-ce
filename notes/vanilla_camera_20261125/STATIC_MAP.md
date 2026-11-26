# Vanilla USA match camera: shot selection and blending (static map, pass 3, 2026-11-25)

Retail only. Every claim below cites retail instruction addresses; readable C with the same citations:

- `decomp/main_executable/readable/camera_shots_retail.c` (the director, pickers, playback, blending)
- `decomp/game_flow/readable/camera_events_retail.c` (the Game Flow events the director reacts to)
- `decomp/stage_overlays/readable/shorty_camera_retail.c`, `heat_camera_retail.c` (what the stage overlays add)
- proposed names: `annotations_proposed.json` (88 entries; nothing merged)
- live checks to run: `RUNTIME_CHECKS.md`

Confidence words follow AGENTS.md: **Confirmed** (read instruction by instruction; often also matched by the
retail RAM dumps of section 9), **Likely**, **Unknown**.

## 0. Inputs and choice of the ordinary stage

| Input | sha256 |
|---|---|
| `extracted/USA/SLUS_011.59` (load 0x80010000, file offset 0x800) | `9b30dfd0…5d22ab` |
| `extracted/USA/BUST2.BIN` | `e2d32cf5…be0cf5` |
| payloads used (`static/bin/`, extracted with `notes/vanilla_lifecycle_20261125/static/extract.py`) | `static/PAYLOADS.sha256` |

`static/bin/`: Game Flow `e4.ovl` (at 0x8008F6C0), stage overlays `e234_0.ovl` (Heat), `e242_0.ovl` (Shorty),
`e233_0.ovl` (Comet), camera path lists `e234_12.bin`, `e242_11.bin`, `e233_9.bin`, Fever package path lists
`e20_1.bin` (mode 1, character 0), `e38_1.bin` (mode 2, character 0), and `e8_0.bin` (entry 8 child 0: 4 zero bytes).
Listing of the whole exe camera range: `static/listings/exe_80013400_80018800.txt`. Path decoder: `static/paths.py`.
Global cross-reference: `static/xref_cam_globals.txt`.

**Ordinary stage = Heat (stage kind 0, entry 234).** Reasons:
1. Heat's camera list uses the same record layout and slot plan as Shorty's (both start with a 150-key intro, then
   three 30-key rails), so slot-by-slot comparison is direct.
2. Heat is the stage with the most exe-side special handling of an ordinary stage: per-slot scale tables
   (`8004F324`, `8004F3CC`, `8004F3EC`), a long-solo pool that its own overlay narrows (`801E71A0/A1`), and the
   Dance View shortcut in `Camera_InitMatch` (80013EAC). Comet (kind 2) has none of these.
3. Comet's slots 4..26 are byte-identical to Heat's (md5 per slot, `paths.py`), so Heat also covers Comet's
   solo/result shots; Comet only differs by having no scale table (all 0x100) and different intro/rails/27..29.

## 1. Who picks a shot

Only the exe. The director is `Exe_FrameUpdateA` 8001361C (one call per match frame, also while paused).
- Game Flow (entry 4) never calls a shot routine. It calls `Camera_InitMatch` once per match (800965AC, 80099CD4,
  8009DA18), raises flags the director polls (section turn, attack state, `g_ResultPosesStarted`,
  `g_FeverStarted`, winner, Fever mode), fills the shared list in Fever (via exe `FeverPackage_Load` 800313EC), and
  waits for the camera once (`g_CamMode == 0` at 80098F90).
- Stage overlays never call a camera routine (no `jal` into 80013E50..800187AC in entries 233/234/242). They fill
  the stage-event shot request (`8005FBA8/A1/AA`, `8005FBE0..E6`, `8005FC14`) in their pre-draw callback when the
  stage timeline cue changes, and write `8005E4C4`.

## 2. Where shots come from

**Shot = one camera path played by `Camera_PlaySlot` 80014328** (or `Camera_PlayPathWindow` 800166EC on Shorty's
Fever). Two tables:

| slot | table | built by | retail contents |
|---|---|---|---|
| `< 0x100` | stage record `+0xA4` (index), `+0xA0` (count) | `Stage_LoadItems` 80031740: item "model + 1" (80031798..800317F4), index at 80031AC4..80031AD0 | Heat `/234/12` 28 paths; Shorty `/242/11` 18 paths ([R] count 18) |
| `>= 0x100` | `*8005E668` = {count, index} | `8003227C` from BUST2.BIN entry 8 child 0 (`8001F8CC(buf,0)`): **4 bytes, empty**; appended by `FeverPackage_Load` (80031674..800316C8) with child 1 of the Fever package `0x80056704[character*2 + g_FeverMode-1]` (BUST2.BIN 0x13..0x32) | empty during the dance ([R] count 0); in Fever = the winner's package paths |

**Path record** (`CameraPath_ReadKey` 80014124): `u16 keys; u16 w` (w & 0xFFF = GTE H override, 0 in all retail
stage paths; w >> 14 = format); format bit 0 clear → fixed target `s16 x,y,z` at +4 and keys at +0xA; key =
`eye s16[3]` (+ `target s16[3]` if format & 1) (+ `roll s16` if format & 2). A list is `{u32 size; data}…{0}`
(`Blob_BuildIndex` 800140EC).

**Slot plan** (`paths.py`):

| use | Heat (kind 0) | Shorty (kind 5) | picked by |
|---|---|---|---|
| intro | 0 (150 keys) | 0 (150 keys) | `Camera_InitMatch` 80013EF4 |
| dance rails | 1..3 (30) | 1..3 (30) | `Camera_Track` start 80014B58, deck `Camera_NextRailSlot` 8001801C |
| long solo | 4..14 (120), never 9 | 4..10 (120) | `Camera_StartSectionShot` 8001717C / 80016FD4 |
| short solo (< 9 beats) | 15..20 (60) | 4..10 (same pool) | same |
| result, other dancer | 21..23 (60) | 11..12 (60) | `Camera_StartResultShot` 800152D4.. |
| result, winner | 24..26 (60) | 13..14 (60) | same |
| stage event | 27 (30, cue 2) | 15 (cue 0), 16 (cue 1), 17 (cue 2) | stage pre-draw + `Camera_StartStageEventShot` |
| Fever mode 1 | shared 0x101..0x106 (8 beats), finale 0x100 | windows of 4..10 (`8004F540`), finale shared 0x107/0x108 | `Camera_FeverShots` 800156E8 |
| Fever mode 2 | shared 0x100..0x107, finals 0x108..0x10A | shared 0x10B..0x112, finals 0x113..0x115 | `Camera_FeverMode2Shots` 80015BC0 |

Fever packages for character 0: mode 1 `e20_1.bin` 9 paths (0x100..0x108), mode 2 `e38_1.bin` 22 paths (0x100..0x115),
matching every shared index the pickers can form.

**Per-shot scale** `8005E49C` (applied to every key's eye and target, 800178CC/800178F0), set by `Camera_PlaySlot`
(800144CC) from per-kind tables: Heat stage slots `8004F324` (slots 0..3 0x100; 4: 0x19C … 17/18: 0x20F), Heat Fever
mode 1 `8004F3CC`, other shared `8004F3EC`; kind 3 and 7 have their own; Shorty and all other kinds 0x100. Rails and
the intro run at 0x100 (`Camera_StartTrack` 80014548, `Camera_PlayPathUnscaled` 80014314).

## 3. Playback and blending

Camera mode `g_CamMode` 8005E520, dispatched every frame at 80013D6C..80013DD8:

| mode | routine | what moves | how |
|---|---|---|---|
| 1 path | `Camera_PlayPath` 8001467C | eye, target, roll from keys | time `8005E428` (key<<12\|frac) += step `8005E42C` × `g_FrameStep`; keys k, k+1 interpolated linearly (`LoadAverage12` 800479DC; roll linear 8001485C); mode 0 when time passes the last key (800148C4) |
| 4 blend | `Camera_Blend` 80014F54 | eye, target | linear lerp from the pose at start to a goal over N ticks (`8005E398/8005E39C`); mode 0 at the end |
| 2 track | `Camera_Track` 80014A6C | goal eye/target | `Camera_EaseToGoal` 80016328: eye += (goal − eye)/8, target += (goal − target)/8 per frame (sub 1); sub 3 the same toward the event goal (80014E90..80014F28) |
| 0 hold | `Camera_HoldUpdate` 80014628 | nothing (event look target only) | — |

Angles come from `Camera_LookAt` 80017998 (eye → target) after every update; roll from path keys only.
Path offset `8005E438` (flags at `8005E444`): 0x02/0x04/0x08 eye xyz, 0x10/0x20/0x40 target xyz, 0x80 target.y +=
`8005E528`, 0x100 mirror X (80014744, 800142D0). Speed argument: `> 0` = the whole path lasts that many ticks;
`<= 0` = fixed step, `-0x400` = ¼ key per tick = ½ key per 30 fps frame (30 keys 2 s, 60 keys 4 s, 120 keys 8 s,
intro 150 keys 10 s). Solo/Fever durations are beat-time differences `g_BeatTimes[b-1+N] − g_BeatTimes[b-1]`, so the
path spans the section ([R] 120 keys at step 0x402 = 479 ticks = 16 beats of ~30 ticks).

**Between shots:**

| transition | kind | routine |
|---|---|---|
| any new path shot (solo, result, Fever, stage event type 0, intro) | **hard cut** to key 0 (or the window start) | `Camera_PlayPath` start 800146C0 |
| intro → dance | **30-tick linear blend** (15 frames) to the rail goal | `Camera_StartDance` 80016CEC → `Camera_Blend` |
| blend end → first both section | resume tracking: **1/8-per-frame ease** | `Camera_StartSectionShot` 80016ECC..80016ED8 |
| new both section (rail change) | goal jumps to the new rail; pose **snaps to the old goal** (80014BA0..80014BFC), then eases | `Camera_Track` start |
| score lean during a both section | goal slides along the rail (`g_CamLean` eased 1/8), pose eases 1/8 | `Camera_UpdateRailGoal` 80016830 |
| attack in a both section | goal switches to attacker framing for 30 frames, then wide; pose eases 1/8 | `Camera_UpdateAttackTarget` 800163DC |
| pre-solo (not Shorty) | **hard cut** to a random orbit 2 beats after arming; optional additive white flash | `Camera_RandomOrbitCut` 800160D4, `ScreenFlash_Start` 80018584 |
| stage event type 1..4 | eye eases 1/8 to home eye + (0,0,4×dist), target to look goal | `Camera_StartStageEventShot` → track 3 |
| stage event end | Heat: rail restarts from the current pose (ease); Shorty: snap to the old rail goal | `Camera_EndStageEvent` 80018434, `Camera_Track` 80014B74 |
| path end with no new shot | hold the last key | mode 0 |
| draw at song end | `Camera_Reset` to the home view (cut) | 800156B8 |

## 4. Phase by phase

**Intro** (Game Flow steps 0–2). `Camera_InitMatch` plays slot 0 at −0x400. `g_CamIntroState` (8005E4CC) = 0.
Ends at whichever comes first: path end (`g_CamMode == 0`) or `g_BeatAheadIndex >= g_ChartIntroBeats`
(80013654..8001368C) → `Camera_StartDance` (state 1): start the rail (track 1), lean-0 goal, 30-tick blend. When the
blend ends (state 1 and mode 0, 8001369C): state 2, home eye/target = current pose (800136C4..8001371C). Exception:
Dance View on Heat skips the flight (80013EAC..80013EDC; the state is then reset to 0 at 80013F70 and the
hand-over runs again from the director).

**Normal dance (both sections, `g_SectionTurn` 3, or 0).** On the first turn change `Camera_StartSectionShot`
resumes tracking (state 2→3, mode 2). Later both sections restart the rail with the next deck slot (1..3, shuffled
deck `8005E468`, Shorty `8005E478`; rail mirrored at random on ordinary stages when the pick is the third rail and
state 3, 80014B24..80014B54). The goal is the rail sampled at `(keys−1)·(0x1000 ± lean)/2`, lean quantised from
`(P2 − P1)/3·2` to {0, 0x3E8, 0x7D0, 0xBB8, 0xFA0} (`8004F5AC`) and eased 1/8.

**Pre-solo** (ordinary stages; not Shorty, not stage 11: 80013850..8001387C). On a beat with no attack shot, when the
coming solo starts in 5 beats (`g_SectionBeatsLeft == 5` in a both section with a solo next, or the chart look-ahead
80013984..80013A48) and `8004F2EC[kind][g_CamP1SoloCount]` (1 for kinds 0..11): save pose, arm
`g_CamPreSoloBeat` = beat; half the time also arm the flash (80013A90..80013AAC). In the rail update, 2 beats later:
`Camera_RandomOrbitCut(next soloist)` (80014CA8..80014CF8) and the rail is held; flash 1 beat after arming when
`8005FBF6`. At the solo's turn change the saved pose is restored (800138C8..80013918) and the solo shot cuts in.

**Solo** (`g_SectionTurn` 1 P1, 2 P2). `Camera_StartSectionShot` (turn change, or the same side's
`g_SectionBeatsLeft` grew, 80013C34..80013C74; not after `g_MatchFinished`, not in the last 3 beats). Target offset =
the soloist's camera target, flags 0x7E, P2 mirrored (0x17E). Duration 8 beats (< 9 left), else 16 (or 20 beats when
> 16 on non-Shorty stages). Slot pools in section 2. An active stage event is ended first (80016F54..80016F64).

**Attack / Jammer** (only in 0 or both sections, 80013740..80013770). MatchSide `attack_state` (`8005FC44` P1,
`8005FC76` P2): one side → owner 1/2, hold 30 frames (stage 11: 25 in two cases); both → owner 3, hold 0. While the
rail runs (mode 2 sub 1) `Camera_UpdateAttackTarget` makes the goal the attacker's camera target with the eye 0x708
behind (y ≥ 0x1F4) for the hold, then the wide default goal (0,0x1F5,0)/(0,0x1F5,0xA6A); owner clears when both
`attack_timer`s (`8005FC36`, `8005FC68`) reach 0. Attacks never start a path shot; during a solo's path the owner
can be set but has no effect until tracking resumes. An attack ends an active stage event (800183F4..80018414).

**Stage event** (not in results or Fever; in 0 sections, or both sections without an attack; not in the last 9
beats; 80013B68..80013C10). Frame N: `Stage_UpdateTimeline` 8002FC80 (in `Exe_FrameUpdateB`) sets
`g_StageEventCueChanged` when `8005FB46` changes; the stage pre-draw (also in UpdateB, after 8002FC80) fills the
request. Frame N+1: the director plays it (`Camera_StartStageEventShot` 800180E4); `8002FC80` clears the flag in
UpdateB. Ends at `end_beat` or on an attack; the end forces a section shot the same frame (`8005E41C = 0xFF`).

**Results** (Game Flow step 4→5: `g_FlowStep = 5` 8009CF10, `g_ResultPosesStarted = 1` 8009CF18). Rising edge →
`Camera_StartResultShot` (80013CB4..80013CD8): winner slot (24..26 Heat, 13/14 Shorty) or "other dancer" slot when
only the winner's actor byte +7 is set (21..23 / 11..12); draw → `Camera_Reset`. Game Flow step 5 then waits for the
result path to finish (`g_CamMode == 0`, 80098F90) before Fever (step 6), continue (8) or exit (9).

**Fever Time** (step 6: `FeverPackage_Load` 800990C8/800990D8 appends the package's paths to the shared list; XA
0x1C; step 7 starts with `g_FeverStarted = 1` at 80099168 after `Chart_Load(0xC)` at 80099150). Every frame
`Camera_FeverShots` (mode 1) or `Camera_FeverMode2Shots` (other modes). Mode 1: first frame initialises the picker and
the 1-in-4 finale strobe; one shot every 8 beats on beats with `beat & 7 == 1` after the Fever chart's intro beats;
no immediate repeat; beat ≥ 32 → finale shot; ordinary stages with the strobe: rapid `Camera_Reset` +
`Camera_RandomOrbitCut` on beat 32 (`Camera_FeverFinaleCuts` 800176C0).

**Practice / Dance View / ending** (`g_GameType` 3..5): the director's pickers are skipped (80013724); only the
intro, the hand-over (fixed 30-tick blends for types 3/4, 80016CFC..80016DE8) and mode playback run.

## 5. Shorty (kind 5) versus Heat (kind 0)

| aspect | Heat | Shorty | evidence |
|---|---|---|---|
| stage rig in the view | identity rig, always composed | composed only from `g_CamIntroState != 0` (and during events without `no_rig`) | `Camera_BuildView` 80017B50.. (stage_render_retail.c) |
| intro → dance | pose kept as is | eye/target converted into the rig frame first (TransposeMatrix of stage+0x34) | 80016BFC..80016C24 |
| shot scale | per slot (`8004F324`) | 0x100 | 80014384 |
| pre-solo orbit cut + flash | yes | none | 80013878 |
| rail mirror | random on the third rail | never | 80014B38 |
| solo pool | 4..14 minus 9 (minus 6, 11 when `801E71A0`), short 15..20 | 4..10; long solos may use eligibility rows `8004F5E1/8004F611` | 8001717C, 80016FD4 |
| result shot | 24..26 / 21..23, eye and target offset (0xFE) | 13/14 target-only offset (0xF0) / 11, 12 | 80015434, 80015370 |
| Fever mode 1 | Fever package 0x101..0x106 + finale 0x100, strobe 1 in 4 | windows of its own slots 4..10, finale 0x107/0x108, no strobe | 80015B3C, 80015A2C, 800158A0 |
| stage events | cue 0/1: orbit 0x12C 4 beats; cue 2: slot 27 4 beats | cue 0: slot 15 8 beats looking at moving object 801E4AB4; cue 1: slot 16 8 beats without the rig; cue 2: slot 17 4 beats | heat 801DC954.., shorty 801E25C4.. |
| after an event | rail restarts from the event pose (ease) | snap back to the old rail goal | 8001828C, 80014B74 |
| tunnel phase | — | waypoints 11..14 of object 801E4A94: `8005E4C4 = 1` and `8005E6B4 = 1` every frame | 801DB728..801DB734 |

**Tunnel phase and the camera.** The tunnel flag (`801E67D8`, set by step 11 at 801DB5B8, cleared by step 15 at
801DB638) changes no shot: no camera routine is called and no director global is written. Its only camera-side write
is `8005E4C4 = 1` (801DB734), which divides `g_CameraDistance` by 4 in `Camera_BuildView` (80017A98..80017AB8); that
distance is zeroed at 80013EA4 and never written again by retail code (Likely; [R] 0 in tunnel frames), so the
rendered view is unchanged. The step is the waypoint index of a moving stage object (Likely; `801DE8A8` advances it by
`+8 × g_FrameStep`), not a beat or Game Flow event. In practice it lands at a similar song position (all three
captured cold boots: step 11 at beat 90, during the same P2 solo section), but the shot it meets is a random pick
(slot 9, 10 and 6 in the three runs), so the tunnel is not tied to a particular shot.
Heat's overlay can also toggle `8005E4C4` (801DF8FC/801DF90C), with the same lack of effect.

## 6. Shot change → triggering event → routine / instruction

| shot change | event (stage or Game Flow) | detected at | routine (instruction) |
|---|---|---|---|
| intro flight (slot 0) | match prepared (`Match_Prepare` 800965AC, VS 80099CD4, practice 8009DA18) | — | `Camera_InitMatch` → `Camera_PlayPathUnscaled` (80013F00) |
| intro → rail, 30-tick blend | end of intro beats (`g_BeatAheadIndex >= g_ChartIntroBeats`, Game Flow step 2→3) or intro path end | 80013654..8001368C | `Camera_StartDance` (80013694; blend 80016CEC) |
| home pose recorded | blend finished | 8001369C..800136B4 | inline 800136C4 |
| rail resumes / new rail | `g_SectionTurn` → 0 or 3 (Match_UpdateFrame 8009A3F4..8009A658) | 80013C34..80013CA4 | `Camera_StartSectionShot` (80016ED8 resume, 80016EBC/80016EE4 new) |
| pre-solo arm (pose saved) | beat tick, solo begins in 5 beats | 80013920..80013A80 | inline 80013A94 |
| pre-solo orbit cut | 2 beats after arming | 80014CA8..80014CE8 | `Camera_RandomOrbitCut` (80014CF8) |
| pre-solo flash | 1 beat after arming, `8005FBF6` | 80014D04..80014D44 | `ScreenFlash_Start` (80014D4C) |
| solo shot | `g_SectionTurn` → 1/2, or longer solo of the same side | 80013C34..80013CA4 | `Camera_StartSectionShot` → `Camera_PlaySlot` (80017694) |
| attacker framing (goal) | MatchSide `attack_state` set in a 0/both section | 80013778..8001383C | `Camera_UpdateAttackTarget` (via 80014DA0) |
| wide framing (goal) | hold expired / both attacking | 80016444..80016460 | 80016624.. |
| attack over | both `attack_timer` 0 | 80016404..8001641C | 80016428 |
| stage-event shot | stage timeline cue change (`8002FC80` 8002FE6C) + stage pre-draw request | 80013BE4..80013C08 | `Camera_StartStageEventShot` (80013C10; type 0 → `Camera_PlaySlot` 8001818C) |
| stage-event end | `end_beat` passed or attack | 800183F4..80018414 | `Camera_EndStageEvent` (8001841C) → section shot same frame |
| result shot | `g_ResultPosesStarted` set (8009CF18, step 4→5) | 80013CB4..80013CCC | `Camera_StartResultShot` (80013CD8 → 800156A8) |
| result end → next step | path end (`g_CamMode` 0) | Game Flow 80098F90 | step 6/8/9 at 80099008 |
| Fever shot every 8 beats | `g_FeverStarted` (80099168, step 7) + `beat & 7 == 1` | 800158F0..80015928 | `Camera_FeverShots` (80015B78 Shorty window / 80015B90 shared) |
| Fever finale shot | beat ≥ 32 of the Fever chart | 80015A00 | 80015A4C / 80015A68 |
| Fever strobe cuts | 1 in 4 Fevers, beats 29..32 (ordinary stages) | 800158A0..800158E4 | `Camera_FeverFinaleCuts` (8001772C, 800177E4) |
| Fever mode-2 shots | script entry due (`8005E3B0`) | 80015D00..80015D44 | `Camera_FeverMode2Shots` (80015E70, 80016064) |
| draw at song end | `g_MatchWinner` 3 | 800152C0 | `Camera_Reset` (800156B8) |

## 7. Order of evaluation inside one `Exe_FrameUpdateA`

`Stage_RunUpdate` (80013644) → intro hand-over (a) → game-type gate → attack owner (b) → pre-solo arm/restore (c) →
flash cancel → stage-event start/update (d) → section shot (e) → result shot (f) → Fever (g) → edge-detector copies
(80013D4C..80013D5C) → `g_CamGoalDist = −1` → mode update → `ScreenFade_Update` → shake → H floor →
`Camera_BuildView`. So a shot started this frame is sampled (key 0) in the same frame.

## 8. Main globals (full list in annotations_proposed.json)

| address | name | meaning |
|---|---|---|
| 8005E520 | g_CamMode | 0 hold, 1 path, 2 track, 4 blend |
| 8005E4A0 / 8005E428 / 8005E42C | g_CamPath / Time / Step | current path, key<<12\|frac, step per tick |
| 8005E49C | g_CamPathScale | per-shot scale (0x100) |
| 8005E438 (+0xC flags) | g_CamPathOffset | offset vector and flag bits |
| 8005E4B8 | g_CamTrackSub | 1 rail, 2 close-up, 3 event orbit |
| 8005E414 / 8005E3C0 | g_CamRailPath / g_CamLean | rail path, lean |
| 8005E3C8 / 8005E3D8 | g_CamGoalEye / Target | easing goal |
| 8005E4CC | g_CamIntroState | 0 intro, 1 blending, 2 blended, 3 director |
| 8005E525 / 8005E44E | g_CamAttackOwner / Hold | attack framing |
| 8005E424 / 8005E338 | g_CamPreSoloBeat / saved pose | pre-solo cut |
| 8005E41C / 8005E420 / 8005E418 / 8005E419 | previous turn / section beats / Fever / results | edge detection |
| 8005E3E8 | g_StageEventCam | stage-event state |
| 8005E3A0..8005E3BA | Fever pickers | |
| 8005E458 | g_ScreenFade | flash |
| 8005E668 | shared path list | {count, index} |

## 9. Runtime corroboration already on disk (retail, cold-booted, Shorty)

`notes/vanilla_stage_render_20261125/runtime/out/run1`, `run2`, `run3/A` RAM dumps (taken at 8002F278 in tunnel
frames, from the earlier render trace), read with offsets only:

| field | values | agrees with |
|---|---|---|
| stage +0xA0 | 18 | Shorty list size |
| shared count `*(*8005E668)` | 0 | entry 8 child 0 empty |
| P2 solo (turn 2, beats 90..96) | mode 1, path = stage slot 9 / 10 / 6, step 0x402, scale 0x100, offset flags 0x17E | solo pool 4..10, 16 beats, P2 mirror, kind 5 unscaled |
| both section (turn 3, beat 98+) | mode 2, sub 1, rail slot 2→1, 2→3, 1→3 | rail deck 1..3 (`8005E478` = {2,1,0}, {1,0,2}) |
| `8005E3C0` | 993 → 1950..1993 | lean eased toward 0x3E8 / 0x7D0 |
| `8005E4CC`, `8005E426`, `8005E44D` | 3, 1, 1 | director state, one P1 solo so far, rail base |
| `8005E548`, `8005E4C4` | 0, 1 | tunnel quarter flag set, distance zero |
| `g_FrameStep`, H | 2, 384 | ticks, no H override |

These dumps cover only a solo → both transition inside the tunnel; intro, results, Fever and stage events still
need the checks in RUNTIME_CHECKS.md.

## 10. Unresolved

1. `g_StageEventCue` 8005FB46 / `Stage_UpdateTimeline` 8002FC80: what drives the cue sequence (the "group-2"
   timeline) and when cues 0/1/2 occur on Heat and Shorty in a normal match (no event was in the captured frames).
2. Meaning of actor byte +7 that selects the "other dancer" result shot (800152DC/80015300); the two
   `g_DancerObjects` stride (camera uses +side*8) is consistent with g_DancerObjects but +7 itself is Unknown.
3. Shorty long-solo eligibility rows `8004F5E1`/`8004F611` are indexed by `8005FBA0`, `8005FB5C`, `8005FC09` and
   bypassed by `8005FB72`; these Game Flow bytes are not named (written at 8009A524, 8009A5A0, 8009A470, 8009A910).
4. Heat script commands that set `801E71A0`/`801E71A1` (801DF8C4..801DF8F0): which stage moments narrow the solo pool.
5. `8005FBF6` (flash gate, set at 8009A394 with the beat-ahead index) — exact meaning.
6. Track submode 2 (dancer close-up, 80014DCC) has no retail caller of `Camera_StartTrack(2, …)`; possibly unused.
7. Whether `g_SectionTurn` stays 0 during the intro (if it changed to 3 before the hand-over, the section shot
   would cut the intro short via 80016EDC). To check live.
8. `8005E4BC` consumer at 8002FEE4 (goal distance) and `8005E4C0` roll shake (only zeroed in the exe) — no retail
   writer found besides init; Heat's overlay view-like code at 801E4FA4..801E5058 not traced.
9. Units: beat times `8005F7E0` assumed in g_FrameStep ticks (consistent with [R] 30 ticks per beat), not proven
   for every song.
10. Fever mode 2 meaning (Game Flow calls it "shared entry"); which character's package is loaded in mode 2 when
    `g_MatchWinner` is 3.
11. Stage 11 (Robo-Z) branches were read only as far as needed and are not reconstructed.
