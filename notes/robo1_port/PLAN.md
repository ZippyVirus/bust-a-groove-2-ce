# Robo-Z (BAG1) / "Robo-Z (1G)" port: plan and decisions (2026-11-13)

User request 2026-11-13: "Port Robo-z from BAG1 to BAG2CE along with his stage. In regards to his stage, ensure that the
stage replicates its behavior from single player and 2 player versus. Ensure that Robo-Z's 2nd groove stage in stage
select maintains its same behavior as in 2 player versus." A stage picture was attached (night city seen from above):
`tools/assets/robo1/stage_preview_source.png` (to be cropped to the 500x320 preview format, as Kitty-N's).
Song (user answer 2026-11-13): **US only** ("FLY'N TO YOUR SOUL", BAG1 USA DANCEXA2 ch 3).

Worktree `C:/workspace/robo1-port-20261113`, branch `claude/robo1-port-20261113`, base `candidate-20261110` 6795ecb
(= origin/candidate-20261110). Recipe: docs/PORTING_BAG1.md s7a and the Kitty-N (1G) port (notes/kittyn1_port/).
A Capoeira (1G) port runs in parallel (`C:/workspace/capoeira1-port-20261113`): roster id 37, rows 616..623, stage 24,
BUST2E19 ch 3/6, SFX 0x2Cxx, SOUNDTRACK bit 8. This port takes the next values.

## Identity (Confirmed from tables)

| | value | source |
|---|---|---|
| BAG1 id | 11 (file stem ROBO) | USA 800594B8[11] = `PLAYER1E\P_ROBOA1.DFS` |
| roster id / template | 38 / BAG2 Robo-Z Gold id 11 | after Capoeira (1G) 37 |
| select | Robo-Z Gold's variants 03/04 (declared, `requires port:Robo-Z (BAG1)`) | `select_variants.json` object 11 |
| rows | tex1 624, tex2 625, model 626, alt_tex1 627, alt_tex2 628, alt_model 629, fever 630, stage 631 | 8 per character |
| stage id | 25 (roster stage of id 38), ring slot after BAG2 Robo-Z Gold's stage 11 | s7a |
| BAG1 actor scale | 800558FC[11] = 128 (Heat 128) | USA |
| BAG1 winner voice | 80054E3C[11] = 0x1B01 -> 0x2D01 | USA |
| BAG1 victim | 80054E78[11] = (200, 255) (Capoeira's too) | USA; look at it in BAG1 before use |
| BAG1 name calls | 80059B78[11] = 0x20B0 / 0x20B1 | USA |
| BAG2 Robo-Z Gold rows | overlay/tex P1 103 / P2 104 (costume 2: 175 / 176), model 139, Fever CharAnimBlock[11][0] = 28 (five 32-beat routines) | retail 80056778 / 80056850 / 80056704 |
| SFX renumber | BAG1 0x1Bxx -> 0x2Dxx (Capoeira 0x2C) | collision rule s7 |
| files | P_ROBOA1 (8 children, no JP PLAYER1E copy extracted), A2 = [model 45692, 84 clips] (no prop; USA = JP), A3 = A1 with child 4 (model TIM) changed, A4 = [costume-2 model 45892, same clips] | byte comparison |

## Song (US only)

BAG1 song 11 = `DANCEXA2.XA` channel 3, USA 2479 audio sectors (132.2 s; JP differs, 57 equal sectors). Chart USA
800513DC[11] = 8005128C (JP 8004D830 equal): first beat 818, 6768 frames, 264 beats, 15 sections
(32,0)(16,1)(16,2)(8,1)(8,2)(8,1)(8,2)(64,0)(8,2)(8,1)(8,2)(8,1)(32,0)(16,1)(16,2) (+ tail 8). Placement:
`BUST2E21.XA` channel 6 = track 198, already extended to 3000 rows per channel by Kitty-N (1G): zero disc growth.
Duration ceil(2479/18.75) = 133 s (7980 > 818+6768 = 7586).

## Stage 11 behavior (research: research/STAGE11_BAG1.md, BAG1 runtime research/../runtime/bag1)

BAG1: the predicate is "a main dancer with id 11 and CPU flag (+5) set" (1P boss). Giant at the origin at full scale,
rising clip; humans on node-12 points at scale/8 with root motion /8; boss camera (lean spline, mirrored when the boss
is side 0), light preset B when side 0 is a CPU, crowd walkers/explosions near the giant, a second draw pass for the
giant. VS (both human): nobody giant, both tiny on the points, default camera with stage-11 shot lists, preset A.
Runtime evidence (BAG1 USA, task DuckStation 2386, `runtime/bag1/b1r.py`):
- 1P stage 1: human P1 +5 = 0, CPU P2 +5 = 1.
- 1P boss round (breakpoint at the round-stage function 8001F4E0, round counter 8006870B set to 11 so the route's
  own table picks stage 0x0B and the CPU Robo-Z): stage byte 0x0B, game type 1; P1 Heat +5 = 0, scale 16 (128/8)
  on a rooftop at about (-1495, 1096, -1489); P2 Robo-Z (id 0x0B) +5 = 1, scale 128, dancing in the street
  (`runtime/bag1/shots/b2.png`, `b4.png`, `b7.png`; samples `runtime/bag1/boss_1p_actors.json`).
- VS proxy (Robo-Z is locked on a fresh BAG1 card, so no real 2P match): the same boss route with P2 Robo-Z's +5
  cleared at the first 800307AC placement call, so every "CPU Robo-Z" test takes its VS branch: no giant, P1 scale
  16 at about (-1490, 1095, -1490), P2 scale 16 at about (+1450, 1096, -1460), two tiny dancers on opposite
  rooftops, street traffic, a street-level camera (`runtime/bag1/shots/v1..v4.png`, `vs_proxy_actors.json`).

BAG2 Robo-Z Gold's own stage (row 241, Studio component "Robo-Z Gold", INIT 801DB290): g_Stage11Side 801EA08C
(the giant side; the other side is /14) = 1, then game type 2 (VS): 0 when P1 is id 11 and P2 is not; type 1 (1P):
0 when g_ActiveSide != 0; types 3/4: g_ActiveSide. **Debug Stage Select matches run as game type 1**
(select_flow.c SelectState_ExitFade, marker 3), so P2 is always the giant there, even when P1 picked Robo-Z Gold;
in 2P VS the giant is the Robo-Z side. Fix: in a debug match use VS's rule (guarded edit of the Studio component).
Every other stage-11 use in BAG2 keys on g_Stage11Side or treats types 1/2 alike.

Decision for the 1G stage in Debug Stage Select: VS behavior too (consistent with the user's rule for the BAG2 stage).

## Work split

- Overlay (BAG1 USA Robo-Z overlay in C on BAG2 Robo-Z Gold's layout, attack + victim + parry reflect): subagent;
  `decomp/robo1/overlay`, `tools/robo1_overlay.py`, `tools/test_robo1_overlay.py`, `OVERLAY.md`.
- Stage (USA ST_ROBO relocated + the stage-11 1P/VS behavior in the port's own stage code): subagent;
  `tools/robo1_stage.py`, `decomp/robo1/stage`, `tools/test_robo1_stage.py`, `STAGE.md`.
- Main session: assets, song, registry, select/preview, Studio edits (durations/levels/titles, BAG2 stage-11 debug
  fix), gate, build, runtime.
