# Runtime checks for the static jammer map (retail USA, cold boot)

Each row: where to stop or what to watch, and what `STATIC_MAP.md` predicts. Use execution breakpoints on the
listed PCs and read registers/memory there. Overlay PCs are valid only while that overlay is installed: check the
word at the PC first (expected words are in `static/*.lst`). Retail disc only (hashes in `STATIC_MAP.md` §0).

## 0. Setup

**Runs.** Two VS matches (g_GameType 8005E6A4 = 2; retail VS has no CPU side, both sides are "human"):

* **Run A:** P1 Heat (costume 1), P2 Kitty-N (costume 1) -> Heat P1 overlay (801CC510) and Kitty-N P2 overlay
  (801D3B64). Check the slots after loading: word at 801CFDE4 = `27BDFFE8` and at 801D690C = `27BDFFE8`;
  80056674[0] = 801CFDE4, 800566BC + 7*4 = 801D690C.
* **Run B:** P1 Kitty-N, P2 Heat -> Kitty-N P1 overlay and Heat P2 overlay (801D7438 wrapper).
* Optional **Run C:** 1P story (g_GameType 1) with P1 Heat for the CPU path (side 1 is CPU when g_ActiveSide
  8005FBB8 = 0), and **Run D:** Practice (type 3) as the negative check (no type-0x10 dispatch, J9 never hits).

**When an attack is possible ("attack window").** At the judgment of a bar: g_SectionTurn 8005FB4A = 3 (both dance;
both command rows are shown), g_SectionBeatsLeft 8005FB48 >= 4, the side's stock (P1 8005FC33 / P2 8005FC65) > 0,
both attack_state bytes 0 (P1 8005FC44, P2 8005FC76), sitout 0 (8005FC38 / 8005FC6A).

**Making a jammer happen.**

* *By hand (Normal command mode):* in the window, press **R1 alone** as the last button of the bar, within ±5 ticks
  (±83 ms) of the bar's 4th beat (`g_BeatTimes[g_BarBeat+3]` = s16 at 8005F7E0 + 2*(s16 8005FB74 + 3), XA clock
  8008A354). Only the newest final-button press counts. Easy mode uses Circle.
* *Deterministic (recommended):* execution breakpoint at **8009B2C4** (Game Flow, D6b, word `86620020`). There
  s5 = side, s3 = 8005FC18 + side*0x32, s4 = 8005E2E8 + side*0x24. For the wanted side write
  s16 [s4+0x08] = 0 (input_time), s16 [s4+0x14] = 0x006E (entered command), s16 [s4+0x0C] = 0 (timing = perfect),
  then continue. Same poke with 0x00AA = dodge, or 0x006E on the defending side in the next judged bar = counter
  (perfect 0x6E against an incoming attack). Leave the other side alone for a hit (no press / wrong command = hit).

**Frame of reference.** The jammer is judged at bar N (J1..J5), the clip starts the same frame (J6..J8), the
overlay effect starts during bar N+1's frames (J9, H1/K1), and the attack is resolved at the judgment of bar N+1
(J1 again, then V*/H4/K4 in the same frame).

## 1. Game Flow judgment and dispatch (both runs, both sides)

| # | Breakpoint / watch | Expect |
|---|---|---|
| J1 | 8009AF08 (`sb v0, -0x438(v1)`: g_JudgeTick = 1) | once per bar; the judged bar is g_BarBeat 8005FB74; on bar N+1 the Match_UpdateFrame frame bytes sp+0x30 (P1) / sp+0x31 (P2) hold incoming = 1 for the victim side |
| J2 | 8009B34C (`sh a0, 0x16(s4)`) | a0 = 0x6E, s5 = attacking side, s4 = 8005E2E8 / 8005E30C |
| J3 | 8009B61C (`sb fp, 0(v0)`) | fp = 1, v0 = sp+0x38+side (launch flag) |
| J4 | 8009BC14 (`sb t0, 0x2C(a2)`) | a2 = 8005FC18 (P1) / 8005FC4A (P2), t0 = 1; after the store: stock went 2 -> 1, power (+0x26) = 1, attack_timer (+0x1E) = Beat[bar+11] - Beat[bar+3] (two bars of ticks). In Practice this PC is not reached (8009BC08 branches away) |
| J5 | 8009C4F0 (`sw a0, 0x1C(s4)`) | for the attacker: a0 = Beat[bar+7] - Beat[bar+3] (one bar), s4 = its SideAnim |
| J6 | 8009D4B4 (`jal 80027B10`) | a0 = 80060CC8 (P1) / 80060D60 (P2), a1 = 1, a2 = 0x6E, a3 = 0x1000, word [sp+0x10] = J5's a0 |
| J7 | 800280A0 (after the table read at 80028098) | s0 = 0x4A (physical 74) |
| J8 | 8002B004 (`sw v0, 0x154C(s0)`) and 8002B00C | v0 = 74, s0 = *80060E30 (P1) / *80060E38 (P2); fp = clip_param; afterwards ctrl+0x20 (80060CE8 / 80060D80) = clip_param and counts down by g_FrameStep each frame |
| J9 | 8002AF60 (`jal 800306B4`, attack event) | a0 = attacker actor, a1 = 0, a2 = [ctrl+0x20] > 0; actor+0x1554 >= 38 (Heat) / >= 1 (Kitty-N) and s5 (old frame) < that; Heat: about 38/66 of a bar after J6, a2 about 0.42 bar of ticks; Kitty-N: 1-2 frames after J6, a2 about one bar. Hits exactly once per jammer clip. Never in Practice (8002AF50 branch) |
| J10 | 800306EC (`jalr v0`) | v0 = 801CFDE4 (Heat P1), 801D7438 (Heat P2), 801CFAF0 (Kitty-N P1), 801D690C (Kitty-N P2) |
| J11 | watch timer_0x24 (P1 8005FC3C / P2 8005FC6E) | set to one bar at every judgment while attack_state != 0 (D6f 8009C570 / 8009C5B8), decays to 0 between judgments |
| J12 | write-watch attack_state 8005FC44 / 8005FC76 | 0 -> 1 at J4 (bar N); -> 0 at 8009B820 (bar N+1, no counter) or -> 2 at 8009B738 (counter) |

## 2. Heat (Run A for P1, Run B for P2; P2 PC = P1 PC + 0x7654)

| # | P1 PC / P2 PC | Expect |
|---|---|---|
| H1 | 801CC730 / 801D3D84 (`sh t0, (s1)`: slot active = 1) | right after J10; t0 = 1, s1 = 801D1380 (P1) / 801D89D4 (P2) for slot 0 (+0x14 per busy slot), s2 = J9's a2 (ticks); after return slot +2 = 1, +8 = ticks, +0xA = 0 |
| H2 | 801CCCC4 / 801D4318 (stage 2) | the same or next frame (wait = 0); projectile moving flag 801D1414 (= 801D13C0+0x54) / 801D8A68 = 1 |
| H3 | 801CD0A8 / 801D46FC (stage 3, arrival) | before the next J1 (flight = 2/3 of ticks) |
| H4a | 801CC8FC / 801D3F50 (hit, stage++) | on the bar N+1 judgment frame, after J1 of that frame; victim's hit_flag_a (8005FC45 / 8005FC77) = 1; then sfx 0x1009 (8002D230 a0 = 0x1009 from 801CC9D4 / 801D4028) |
| H4b | 801CCAB0 / 801D4104 (counter: jal Heat_Relaunch) | only if the victim countered; slot +8 = attacker's timer_0x24, +0xA = 3/5 of it |
| H4c | 801CCB10 / 801D4164 (`sh zero, (a3)`: slot freed, not hit) | dodge / perfect dodge / big_move / cancelled counter |
| H5 | 801CE110 / 801D5764 (`sh zero, (v0)`: slot freed after a hit) | some frames after H4a, when the spark (801D26D0 / 801D8D24 + n*0x7A) phase +0x76 reaches 0x400; spark busy +0x78 = 0 |
| H6 | watch 801D1380 / 801D89D4 (slot 0 active) | 0 -> 1 at H1, -> 0 at H4c or H5; stays 0 after Retry (Heat_ResetAttacks 801CC5B4 / 801D3C08 called at 801D05DC / 801D7C30 from g_CharInit) |
| H7 | order inside the judgment frame | J1 (8009AF08) -> D6c victim stores (V1) -> J6 of side 0 -> Heat_CheckArrival 801CC860 (P1 Heat) or 801D3EB4 (P2 Heat) reading 8005FBC8 = 1 |

## 3. Kitty-N (Run B for P1, Run A for P2)

| # | P1 PC / P2 PC | Expect |
|---|---|---|
| K1 | 801CDD08 / 801D4B24 (claw active = 1) | 1-2 frames after J6 (event frame 1); a1+0x29B8 = 801D29B8 / 801D7C0C. Not reached if the inhibit byte 801D2CA8 / 801D7EFC is set (a hit within the last 5 beats) |
| K2 | after K1 | claw state 801D2974 / 801D7BC8: +0x2C wait = 3/4 of ticks; owner record 801D29C4 / 801D7C18 words = {attacker, 0, victim, 0}; sfx 0x170A started (8002D230 at 801CDD48 / 801D4B64) |
| K3 | 801CE014 / 801D4E30 (Kitty_ClawTick) | every frame while active; calls 801CE848 / 801D5664 only on frames with 8005FBC8 = 1 |
| K4a | 801CE8E0 / 801D56FC (rebound = 0) | bar N+1 judgment, victim hit (hit_flag_a = 1); inhibit = 1 |
| K4b | 801CE8C4 / 801D56E0 (rebound = 1) | victim dodged (or autohit, see V6) |
| K4c | 801CE950 / 801D576C (rebound = 2) | victim countered; owner words swapped (801CDA04 / 801D4820), claw phase (801D29B4 / 801D7C08) = -1 |
| K5 | 801CE5D0 / 801D53EC and 801CE750 / 801D556C (active = 0) | claw object ends: K4b/K4c path through phase 5, hit path through phase 6 after the hold |
| K6 | watch 801D29B8 / 801D7C0C | 0 -> 1 at K1, -> 0 at K5; 0 after Retry (Kitty_ClawReset 801CDA28 / 801D4844) |

## 4. Victim side (exe and Game Flow)

| # | Breakpoint / watch | Expect |
|---|---|---|
| V1 | 8009B894 (`sh v1, 0x18(s4)`) | hit by Heat: v1 = 0xCA; hit by Kitty-N: v1 = 0xCB; s4 = victim SideAnim |
| V2 | 8009B8C4 (`jal 80019AE0`) | only for a Heat attacker: a0 = victim actor, a1 = 1. Not reached for Kitty-N (800527D1[7] = 0) |
| V3 | 8001A640 then 8001B2EC (`sh zero, 0x184(s6)`) | effect id 1 starts on the victim (actor+0x1724 = 1; 8 particles at actor+0x15A0) and ends when byte actor+0x171F = 0; s6 = actor+0x15A0 |
| V4 | 80028160 (`sb v0, 0x40(s4)`) and 800281A0 | victim's next RequestClip: v0 = 2 (0xCA) / 3 (0xCB); ctrl+0x44 = 3 bars - 2*frames(90 or 93) = 3 bars - 92 / - 188 ticks (Heat model 90 = 46 frames, 93 = 91; Kitty-N model 93 = 94) |
| V5 | 8002883C and 8002884C | when ctrl+0x44 runs out: s0 = 90 (0xCA) / 93 (0xCB); for 93 the victim's actor+0x14BC is reset from +0x1528 at 8002884C (claw lift undone) |
| V6 | 8009B820 / 8009BAB8 | attacker attack_state -> 0 and power -> 0 on bar N+1 (no counter). Autohit check: hit a victim with Kitty-N, then attack it again next bar: the classification stores autohit at 8009B58C, D6c runs 8009B8E0.. and, with Kitty-N as attacker, does **not** set hit_flag_a, so K4b fires although the score drops |
| V7 | counter: 8009B738 and 8009B7D8 | attacker attack_state = 2; defender actor+0x1726 = one bar; Actor_StartEffect(defender, 0x15) |
| V8 | sound/vibration from clip 89: 8002AD60 (type-1 event) with a1 = 0x385 | victim handler -> 800976AC (Heat 801CFCD8 / 801D732C, Kitty-N 801CF9F4 / 801D6810) when the victim side is human (actor[7] = 0) in game type 1/2 |

## 5. Expected order for one Heat jammer from P1 (Run A, Kitty-N P2 does nothing)

1. bar N judgment frame: J1 -> J2 (side 0, 0x6E) -> J3 -> J4 -> J5 -> J6 (a0 80060CC8) -> J7 -> J8.
2. ~0.58 bar later: J9 (actor = *80060E30, frame crosses 38) -> J10 (801CFDE4) -> H1 -> H2.
3. ~0.28 bar later: H3.
4. bar N+1 judgment frame: J1 (incoming[1] = 1) -> J12 (8009B820: 8005FC44 -> 0) -> V1 (side 1, v1 = 0xCA) ->
   V2 (a1 = 1) -> J6 of side 0 (P1's own next clip of that bar, e.g. clip 0) -> H7 -> H4a -> J6 of side 1
   (a2 = 0xCA, then V4).
5. Later frames: H5 (slot free), V3 end (8001B2EC on the victim), V5 after ~3 bars minus 92 ticks.

For **P2 Heat** (Run B) the same with side 1: J6 a0 = 80060D60, J10 v0 = 801D7438, H* at P2 PCs, victim = P1 (Kitty-N).
For **Kitty-N** the J9 step comes 1-2 frames after J6, then K1..K6; the victim gets V1 = 0xCB and no V2/V3.
