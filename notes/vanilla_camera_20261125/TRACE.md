# Vanilla USA camera shots: live check (2026-11-25)

Static map and readable source: [`STATIC_MAP.md`](STATIC_MAP.md), [`RUNTIME_CHECKS.md`](RUNTIME_CHECKS.md),
[`camera_shots_retail.c`](../../decomp/main_executable/readable/camera_shots_retail.c),
[`camera_events_retail.c`](../../decomp/game_flow/readable/camera_events_retail.c),
[`shorty_camera_retail.c`](../../decomp/stage_overlays/readable/shorty_camera_retail.c),
[`heat_camera_retail.c`](../../decomp/stage_overlays/readable/heat_camera_retail.c).

## Procedure

Same pinned disc, task emulator and driver as the other passes (MCP 2525). `runtime/trace_camera.py <tag> shorty|heat`:
cold boot; breakpoints armed at the first stage init (80031E30), before Match_Prepare starts the intro.
- **camS, Shorty's stage:** 1P, route-table fixture (first opponent Shorty), Heat NORMAL, no input; at beat ≥ 290
  P1's score (8005FBE8) is written to 90,000 (controlled input, data only) so P1 wins into Fever Time.
- **camH, Heat's stage:** VS, P1 Heat vs P2 Kitty-N, stage HEAT, no input.
Every picker breakpoint of RUNTIME_CHECKS.md logs the frame, beat, section turn, flow step, camera mode and the
current shot id (path pointer 8005E4A0 mapped into the stage list or the shared list); a write watch sits on the
camera distance 8005E548. `runtime/analyze_camera.py <tag>` → `out/<tag>/SUMMARY.md` (full shot logs).

## Shorty's stage (camS)

| Frame | Beat | Event (trigger) | Shot | Static prediction |
|---|---|---|---|---|
| 3305 | 0 | Camera_InitMatch → intro (Match_Prepare step 3) | slot 0 intro flight, a1 −0x400 | ✔ C1 |
| 3931 | 5 | intro beats over → Camera_StartDance (C5), StartTrack sub 1 (ra 80016C94), Camera_Blend 30 ticks (ra 80014574) | rail hand-over, blended | ✔ C5/C8/C6 |
| 4287 | 16 | section turn 0 → 3 (both) | rail resumes | ✔ C14/C9 |
| 5722 | 64 | turn → 1 (P1 solo) | **solo id 7**, a1 0x1DF (16 beats) | pool 4..10 ✔ |
| 6200 | 80 | turn → 2 (P2 solo) | solo id 6 | ✔ |
| 6480-6488 | 90 | **tunnel on** (overlay 801DB5B8, step 11) during solo shot 6 | no shot change; 8005E4C4 = 1 | ✔ C26 |
| 6678 | 96 | turn → 3 | rail (StartTrack ra 80016EC4) | ✔ |
| 7612-7620 | 128 | **tunnel off** (801DB638, step 15) | no shot change | ✔ |
| 8114 / 8594 | 144 / 160 | P2 / P1 solos | ids 7, 4 | ✔ |
| 9072 | 176 | both | rail | ✔ |
| 10031 / 10508 | 208 / 224 | P1 / P2 solos | ids 7, 7 | ✔ |
| 10987 | 240 | both | rail | ✔ |
| 12546 | 290 | (fixture: P1 score 90,000) | – | – |
| 12547 | 293 | **stage event**: cue 0, type 0, slot 15, length 0x800 (C15) | shot 15 | ✔ Shorty cue 0 → slot 15, 0x800 |
| 12815 | 302 | stage event ends (C16) | back to the rail | ✔ ~8 beats |
| 13095 | 305 | result poses (step 5) → Camera_StartResultShot (C19) | **result id 13**, speed −0x400 | pool 11..14 ✔ |
| 13614 | 0 (Fever) | Fever starts (Game Flow 80099168, C23), Fever mode 1, winner P1 | – | ✔ |
| 13712, 13908, 14102, 14296 | 1, 9, 17, 25 | every 8 beats (beat & 7 == 1) | Camera_PlayPathWindow on Shorty's own slots (C4/C24) | ✔ |
| 14490 | 33 | Fever finale (C25) | **id 0x108** | Shorty 0x107/0x108 ✔ |

No pre-solo arm, orbit cut or flash on Shorty (C11/C12/C13: 0 hits), as predicted. Camera distance 8005E548:
one write per match (the store in the delay slot at 80013EA4; DuckStation reports the jump target 80014584 as the
PC), 0 in every logged frame, so the tunnel's quartering of it (8005E4C4) has no visible effect — this matches the
render trace, where g_CameraDistQuarter was 1 and the distance 0 in every tunnel frame.

## Heat's stage (camH)

| Frame | Beat | Event (trigger) | Shot | Static prediction |
|---|---|---|---|---|
| 4792 | 0 | intro (C1) | slot 0 flight | ✔ |
| 5419 | 19 | hand-over: StartDance, StartTrack ra 80016C94, 30-tick blend | rail | ✔ (no rig conversion on Heat) |
| 5849 | 32 | turn → 3 | rail | ✔ |
| 6704 | 60 | **pre-solo arm** (C11), 5 beats before the solo | – | ✔ Heat only |
| 6766 | 62 | **orbit cut** (C12, ra 80014D00), arm + 2 beats | orbit | ✔; the routine is also entered at beats 63 and 64 (same ra), not predicted |
| 6856 | 64 | turn → 1 | **solo id 10** (a1 0x1F7) | pool 4..14 without 9 ✔ |
| 7360 | 80 | turn → 2 | solo id 8 | ✔ |
| 7864 | 96 | turn → 3 | rail | ✔ |
| 9695 | 155 | **stage event** cue 0: type 2 (orbit), length 0x400, StartTrack sub 3 (ra 80018244) | orbit | ✔ Heat cue 0 → type 2, 0x400 |
| 9725 | 156 | pre-solo arm during the event | – | – |
| 9851 | 160 | event ends (C16); rail restarts from the event pose; orbit cut | – | ✔ no snap |
| 9879, 10383, 10887, 11390 | 160-208 | P1/P2 solos | ids 14, 10, 13, 5 | ✔ |
| 11894 | 224 | turn → 3 | rail | ✔ |
| 12124 | 232 | stage event cue 1: type 2, 0x400 | orbit | ✔ |
| 12276 | 237 | event ends | rail | ✔ |
| 13764 | 281 | result poses (C19) with g_MatchWinner 3 (draw, no input) | **draw reset to the home view (C20)**, no result slot | ✔ |

No screen flash in this run (C13 0 hits; static: "half the time"). Camera distance written once per match, 0
throughout. Heat's per-slot scale and the narrowed solo pool (801E71A0) were not logged.

## Shorty vs Heat, and the link to the rendering trace

Both stages share the director, the intro, the 30-tick hand-over blend, the rails and the solo picker; they differ
where the static map said: Heat gets pre-solo orbit cuts (and flashes), type-2 orbit stage events and a scale per
slot; Shorty gets none of those, type-0 slot shots for its stage events, and its own Fever windows. On Shorty's
stage the tunnel phase (beats 90-128 in camS, during a P2 solo shot) changes no shot; its only camera effect is
g_CameraDistQuarter, which multiplies a distance that is 0. So the tunnel visibility in the render trace is decided
entirely by the camera pose of whichever shot is running plus the object visibility rules, not by a tunnel shot.

## Unresolved

- STATIC_MAP §Unresolved items not answered here (cue sequence driver 8005FB46 in a normal match; the dancer byte
  +7; Shorty's long-solo pool gate; Fever mode 2).
- The C1 path pointer was not mapped to a slot by the logger (pointer vs index form); the intro is identified by
  its call site and length.
