# Jammer inventory: how each attack is made, and where light vs heavy can choose its look

Written 2026-11-23 as read-only research for the light/heavy presentation split (combat rebalance). Nothing was
built, run or edited for it. Evidence tags: **[S]** a repo source states it (path given); **[R]** read from the
vanilla exe bytes (`BAG2_build/generated/vanilla_inventory_20261102/binaries/main.bin`) during this research and
consistent with the sources cited; **[I]** inference. Counts and ids that no source gives are written "unknown".

Goal (user): a light attack (1 circle) gets a recognisable, less elaborate version of the character's own Jammer
built from existing assets (fewer objects, shorter, fewer effects); a heavy (2 circles) keeps the full original.

## 1. How a Jammer plays (shared path)

### 1.1 Timeline of one attack

| When | What runs | Fields | Source |
| --- | --- | --- | --- |
| Bar N judged (4th beat + Good window) | Game Flow `Match_JudgeBar` (D6, compiled C, entered from the stub at 8009AD30) | `PadJudge_FinishBar` gives the entered command; a CPU picks 0x6E in `cpu_judge` | `decomp/game_flow/match_judge/match_judge.c` |
| D6b | Result 0x6E with nothing incoming and `big_move` 0: `launch[s] = Combat_Intent(s, human)` = 1 light or 2 heavy (heavy needs both circles; a human enters every arrow of the offered 3+ button command, then R1; a CPU rolls level/128, doubled while behind on the groove bar) | `CE_Combat[s].meter`, `SideAnim.steps_entered`, `MatchSide.command_len` | `match_judge.c:236-237`, `combat.c:107-116` |
| D6d | Launch accepted when the section has 4+ beats left, stock > 0, no own attack out, opponent not knocked down: `Combat_Spend` sets **`CE_Combat[s].flight = 1 + heavy`**, pays 1 or 2 circles (Just refunds 15), a heavy plays Sfx 0x0F (the finisher flash); then `attack_state = 1`, `attack_power = 1`, `attack_timer = beat[b+11] - beat[b+3]` (two bars). Refused: clip 0x7B | `MatchSide` +0x2C/+0x26/+0x1E, `CombatSide.flight` (+7) | `match_judge.c:326-348`, `combat.c:120-138` |
| D6e | The launcher's `SideAnim.next_clip` = 0x6E, `clip_param` = 1 bar | | `match_judge.c:215-217, 469` |
| D6f | While `attack_state != 0`: `timer_0x24` = one bar of frames (overlays use it to time a reflect) | `MatchSide` +0x24 | `match_judge.c:473-475` |
| Next frames | Exe clip request: state 0x6E (110) -> clip slot 80052BF8[110-100] = **74** [R], "native attack clip74" [S] | | `docs/PORTING_BAG1.md:530-531`, `notes/attack_camera_20261026/HANDOFF.md:50` |
| Clip frame F | A **type-0x10 clip event** in clip 74: the clip-event loop 8002AF60 -> dispatch 800306B4 -> `CharOverlay_HandlerC` table 80056674[side][id] with a1 = event value, a2 = frames of the request (skipped in game types 3/4) | | `notes/heat1_port/OVERLAY.md:33,38-40` |
| Flight | The overlay's own effect code (launch routine + per-frame hook HandlerB 80052D78[side][id]) draws the projectile and times its arrival from a2 | | `decomp/heat/readable/heat_attack_result.c` |
| Camera | `Exe_FrameUpdateA` 8001361C: attack camera owner byte 8005E525 from `attack_state` (1 P1, 2 P2, hold 30; 3 both); `Camera_UpdateAttackTarget` 800163DC; giant on stage kind 11 holds 25. Only Tsutomu adds an attack camera of his own | | `decomp/main_executable/readable/battle_support.c:94-106`, `decomp/tsutomu/readable/tsutomu_attack_camera.c` |
| Bar N+1 judged | D6c: `Combat_Resolve(side, owner, ...)` decides the outcome (below) **on the same frame** as `g_JudgeTick` (8005FBC8) = 1 | | `match_judge.c:248-258`, `combat.c:249-336` |
| Same frame | Each overlay's arrival check: target `hit_flag_a` (+0x2D) == 1 -> hit visuals; else own `attack_state` == 2 -> swap the pair, hide `timer_0x24/5*3`, fly `timer_0x24/5` (reflect); else "dodged" visuals. Every native overlay has exactly one such test; every port uses `port_result` | | `heat_attack_result.c:111-130`, `decomp/ports/port_reflect.h`, `docs/PORTING_BAG1.md:574-617` |

### 1.2 Resolution and the victim's reaction are rules, not animation length

- `Combat_Resolve` (`combat.c:249-336`) classifies: downed -> whiff; second bar of a two-bar move -> whiff (light) or
  guard break (heavy); R2 Just Dodge / Good Block; R1 Just Reflect / Good Counter (light) / hit (heavy); else hit.
  A Reflect returns 0 and the vanilla D6c code sends it back: owner `attack_state = 2`, power +1, the parrier plays
  0xAC and effect 0x15 (`match_judge.c:259-276`). **`flight` is kept on a reflect and cleared (0) by every other
  outcome** (`combat.c:270-275`).
- On a hit the knockdown T comes from the attacker's profile row `kd[heavy]` (effect module's row or the pool's):
  `recover_bars = sitout_bars = kd_bars = T + 1`, `bars[side] = T + 1`, so D6e stretches the reaction clip to
  `clip_param = (T+1) bars` (`combat.c:303-311`, `match_judge.c:469`). T = 0 would play stagger 0x7C; T >= 1
  plays `g_HitReactionClip[attacker][0]` and `Actor_StartEffect(victim, g_HitReactionClip[attacker][1])`
  (`combat.c:312-320`). The length is decided by the rules, the clip only fills it.
- Since the user amendment of 2026-11-23 every light has kd 1 (`tools/combat/combat_tuning.json`
  `_doc_profiles_20261123`). Current kd {light, heavy}: {1,2} for Hamm 20, Pander 6, Robo-Z Gold 11, Robo-Z (1G) 38,
  Strike 1/24, Kitty-N 7/15; {1,1} for everyone else. So **for most characters the victim's reaction clip, its
  length and its effect are identical for light and heavy today**; only the transfer, status strength, the solo
  steal and the groove-lamp knock differ.
- The module `hit(victim, heavy, sender)` callback (`combat.c:321-322`) is the only existing per-character code
  that learns the strength, and only when a hit lands (too late for launch visuals).

### 1.3 Where strength is known, and candidate hook points

| # | Place | Strength available | Reaches | Cost / risk |
| --- | --- | --- | --- | --- |
| A | **The overlay's attack handler (HandlerC target), reading `CE_Combat[actor[5]].flight`** at the type-0x10 event and latching it per projectile | yes: set in D6d before the clip starts [S `combat.c:132`, `match_judge.c:337` vs D6e] | every character, each in its own code | Ports: C edit + guard-tested rebuild. Natives: patch native MIPS in Studio, needs RE of each launch routine first. Address: `CE_Combat` = 0x8009E5B0 in the pool receipt (`decomp/timing_display/imported.json`, prelink layout; `fx_modules.py` binds pool symbols the same way). Whether ports linked at relinked addresses need a moved address was not checked |
| B | **A new CombatFx callback** (e.g. `launch(side, heavy)`) called from `Combat_Spend` | yes, before the clip | characters with a module (all but Robo-Z Gold 11, Robo-Z (1G) 38, Hamm 20, Hustle Kong 17) | Header 40 -> 44 bytes in every module, pool dispatch bytes (pool about 250 B free, `FX_MODULES.md`); the module would still need the overlay's own parameter addresses, so it only moves A's patch, it does not replace it |
| C | The exe type-0x10 dispatch 800306B4 (one shared site) | via `CE_Combat` | all | Sees only (actor, value, frames): can drop or thin events (e.g. Strike (1G)'s five), cannot change what one event draws. Frames must not change (arrival timing) |
| D | A different launch state/clip for a light | yes (D6e `next_clip`) | all | The attack event lives in clip 74; a different clip has no event (no projectile). The state->slot table 80052BF8 is shared by all characters, so a new state needs a free slot in every clip set. Not recommended |
| E | Victim side in `Combat_Resolve` (skip `Actor_StartEffect` for a light, or another clip) | yes | all, one place | Cheap and shared, but it changes the reaction, not the Jammer; Gas-O's `pose_lend` and Hamm/Burger Dog squash logic watch the reaction clip / `recover_bars` |

**Recommendation [I]:** A is the single correct place: the strength is final before the clip starts, the per-character
presentation lives there, and each overlay already owns its own reflect and cleanup. Read the byte once at the first
attack event of a launch, store it in the projectile's own record, and never read it again (see risks 3.1-3.3).
Treat `flight == 0` as full presentation (Classic rules and Practice never set it, `combat.c:126-130`,
`match_judge.c:336`). B is worth it only if a shared "strength byte in the overlay" is wanted for undecompiled
natives; C is a fallback for multi-event attacks.

## 2. Per-character table

Overlay rows: BUST2.BIN P1 odd / P2 even rows 87..121 (costume 2 = row + 72, byte-identical code) per
`notes/robo_giant_20261114/STAGE11_SITES.md:21-26`; port rows from the port notes. HandlerC = the attack entry
(P1 address, +offset from 801CC510) [R]. Reaction = `g_HitReactionClip` {state, effect} [R], effects: 1 dizzy
stars, 2 pink hearts, 0 none (`docs/PORTING_BAG1.md:486-489`). Free = bytes left in the 0x7654 window
(`FX_MODULES.md`, `logs/build_pushed_20261122.log`).

**Ids 12-17 are not shared overlays.** Each has its own rows (111 Chichi & Sally, 113 Columbo, 115 Hustle Kong, 117
McLoad, 119 Michael Doi, 121 Sushi Boy) and its own HandlerC. They are the clone pairs of a base character
(BaseCharacter 80052684 [R]: 12->5 Shorty, 13->2 Comet, 14->10 Capoeira, 15->7 Kitty-N, 16->4 Kelly, 17->8 Hiro;
same in `decomp/game_flow/annotations.json`, `notes/RANDOM_OPPONENTS_RESEARCH.md:88-89`), share the base's reaction
row and CE profile, and their code has the base's shapes at the stage-11 sites [S STAGE11_SITES.md]. Whether each
Jammer *looks* like its base's is not established (Michael Doi's claw is, [S] STAGE11_SITES.md:137).

### 2.1 Native BAG2 characters (overlay code in the Studio components; mostly not reverse engineered)

| Character | What the Jammer looks like | Code / data | How to read strength there | Candidate light treatment | Confidence / unknowns |
| --- | --- | --- | --- | --- | --- |
| Heat (0) | Fire column coiled around Heat: projectile slots of 0x14 bytes x3 at 801D1380, 8 trail points on a radius `stage scale*400/256` circle (32 trail points per slot stored), phases 1 wait / 2 fly (Sfx 0x1008) / 3 impact (Sfx 0x100A, at elapsed >= duration 801CD8D0) / 4 fade; hit: Sfx 0x1009, spark 801D26D0+n*0x7A, ring 801D2840+n*0x52; flight time `duration/3*2`; stage kind 11: 801E3C1C(4) | Rows 93/94 (165/166). HandlerC 801CFDE4 (+0x38D4) swaps a1/a2 -> `Heat_LaunchAttack` 801CC69C; CheckArrival 801CC860, UpdateAttacks 801CCB34, StepAttack 801CCC10, Draw 801CEB74 | Wrapper at +0x38D4 reads `CE_Combat[self[5]].flight`; store in the slot's 4 pad bytes (`AttackSlot.pad`, +0xC) | Fewer trail points or no impact sparks/ring on a light (skip `Heat_HitBurst`/`Heat_HitRing` calls), smaller radius | Launch/arrival decompiled (`decomp/heat/readable/heat_attack_result.c`, annotations); step and draw only summarised; trail count drawn per frame vs stored needs a disassembly read. Free 4,148 after the burn/drain module |
| Strike (1) | Design concept "feet shot" (`BATTLE.md:465`); draws its own billboards/polygons, not BAG1's tracers (`tools/test_strike1_overlay.py:584`). Objects, count, phases, sounds unknown | Rows 107/108. HandlerC 801CED50 (+0x2840); stage-11 rider flag 801D0F78 | At HandlerC | unknown until RE | Addresses only. Trap module, 8,756 left |
| Comet (2) | Unknown; aims particles at `actor[side]` unconditionally (801CF4F0) | Rows 91/92. HandlerC 801D0CD4 (+0x47C4); stage calls 801CC6DC/801CC850 | At HandlerC | unknown | Addresses only. Transform module, 1,432 left (tight) |
| Tsutomu (3) | Projectile undescribed. Own attack camera framing the victim: distance table s16[18] at 801D14BC (P2 801D6E38), `steps = frames/4`, Stage_Event(4) on kind 11 | Rows 109/110. HandlerC 801CF59C -> `Tsutomu_AttackCamera_Start` 801CCA74; Reframe 801CCF44; P2 code 0x408 earlier. CE `tools/victim_framing.py` for added ids | At HandlerC (before the camera start) | Skip the dedicated attack camera for a light (keep the director's) [I] | Camera decompiled (`decomp/tsutomu/readable/tsutomu_attack_camera.c`); the attack object not. Trap module, P1 2,544 / P2 9,928 left |
| Kelly (4) | Concept "noise cue"; on kind 11 the giant gets a ring-particle loop (801CE588), the rider only a random number | Rows 97/98. Attack/effect code +0x1E4..+0x3DBC; HandlerC 801D0F80 (+0x4A70) -> 801CC810; HandlerB +0x4D24 (`notes/pinky_port/PORTING_LOG.md:145-155`) | At HandlerC | unknown | Range only. Interference module, 1,264 left (tight) |
| Shorty (5) | Candy plus cake [I from "Shorty (1G): candy, no cake", `combat_tuning.json` shorty1 `_doc`]; projectile height +0x48/+0x5A; sounds 0x1503/0x1509/0x1C07 at the stage-11 sites; companion actor = Columbo | Rows 105/106. HandlerC 801CF6A8 (+0x3198); code +0x184..+0x4408 (`notes/shorty1_port/OVERLAY.md:88`) | At HandlerC | Candy only, no cake, for a light [I] (if the two are separate objects) | Addresses only. Trap module, 5,936 left |
| Pander (6) | Unknown; has a companion actor (801CF6B0); retail `autohit` quirk unused under Revised | Rows 101/102. HandlerC 801CF8D8 (+0x33C8); rider flag 801D0AE4 | At HandlerC | unknown | Addresses only. Gravity module, 10,988 left |
| Kitty-N (7) | A claw descends on the victim (and its companion) from victim y+1500 (+3000 on kind 11), waits 3/4 of the duration, then down/hold/close/after; nine phases at 801D29B4 (0,1,2,3,6 seen at runtime); phase 6 lifts the victim (Y cap 3000, 7000 on kind 11); Sfx 0x170A start, 0x170C stop; claw 6x scale (giant) / 3x (rider) | Rows 99/100. `Kitty_AttackEvent` 801CFAF0 (+0x35E0; P2 +0x2DA8) -> `Kitty_ClawStart` 801CDAD8; Advance 801CE068, SyncAttack 801CE848, frame hook 801CFDA4; CE hold policy 801CE6AC/801D54C8 (`tools/kitty_claw_visibility.py`) | At `Kitty_AttackEvent`, store in the claw record | Claw drops and closes but skips the phase-6 lift [I] | Start + phase 6 decompiled (`decomp/kitty/readable/kitty_claw.c`, `claw_hold_excerpt.c`); other phases "Likely". Interference module, P1 1,548 / P2 10,764 left |
| Hiro (8) | Concept "spotlight"; offset >>2 for the rider; `hiro_smoke.c` is his idle cigarette, not the Jammer | Rows 95/96. HandlerC 801D0238 (+0x3D28); code +0x4..+0x4378 (`notes/hiro1_port/OVERLAY.md:79`) | At HandlerC | unknown | Addresses only. Siphon module, 8,652 left |
| Bi-O (9) | Unknown; kind-11 branches call 801CE64C, 801CE7A0, 801CEC4C | Rows 87/88. HandlerC 801CF55C (+0x304C; P2 +0x24C4) | At HandlerC | unknown | Addresses only. Interference module, P1 3,036 / P2 13,544 left |
| Capoeira (10) | UFO abduction (BAG2 only); 15-colour CLUT cycle 801D626C; model package holds two aliens + a 1-node spaceship; counter ring sits between both bodies | Rows 89/90 (costume-2 rows 161/162 now hold Strike (1G)). P2: HandlerC 801D66B8 swaps value/frames -> `Capoeira_UfoAttack` 801D3CB8, `UfoFrame` 801D3E48, `UfoReset` 801D3C68 (P1 = P2 - 0x7654) | At HandlerC | No abduction beam/palette cycle for a light, UFO pass only [I] | Wrappers decompiled (`decomp/capoeira1/overlay/bag2_capoeira_readable.c`), UFO routines named only (`notes/capoeira1_port/OVERLAY.md:33,164-166`). Transform module, 12,112 left |
| Robo-Z Gold (11) | "Missiles" / missile cannon (`BATTLE.md:363`); hand code 0x834 -> camera shake 0x18 (801D0ED0); his stage is the kind-11 giant/helicopter stage; giant sets 801D23D1=100, 801D23D4=0x30, calls 801D03C0. Missile count unknown | Rows 103/104. HandlerC 801D0F58 (+0x4A48); code +0x4..+0x4C54; not BAG1-derived | At HandlerC, but **2 bytes free, no module**: any change must reuse space inside his code | Fewer missiles [I] | Addresses only. Overlay full: biggest space risk |
| Columbo (12) | Unknown; same shapes as Shorty at the stage-11 sites (projectile height 0x2800 at 801CC718/801CC924); his attack shared Heat's rider-scale defect (`HANDOFF.md:679`) | Rows 113/114. HandlerC 801CDA5C (+0x154C) | At HandlerC | unknown | Addresses only. Copy module, 20,360 left (most room) |
| Sushi Boy (13) | Unknown; mirrors Comet (unconditional `actor[side]` at 801CF948) | Rows 121/122. HandlerC 801D07FC (+0x42EC) | At HandlerC | as Comet | Addresses only. Transform module, 4,588 left |
| Chichi & Sally (14) | Unknown; Capoeira's node-anchor arms (801CE6F8/801CE8C0), two-body pair, counter ring between bodies | Rows 111/112. HandlerC 801CF4DC (+0x2FCC) | At HandlerC | as Capoeira | Addresses only. Transform module, 9,812 left |
| Michael Doi (15) | Claw, as Kitty-N (claw size 801CD7A8, hand-off 801CD36C) | Rows 119/120. HandlerC 801CE41C (+0x1F0C) | At HandlerC | as Kitty-N | Addresses only. Interference module, 15,076 left |
| McLoad (16) | Unknown; Kelly's giant ring loop at 801CE3D4 | Rows 117/118. HandlerC 801CF0C4 (+0x2BB4) | At HandlerC | as Kelly | Addresses only. Interference module, 11,508 left |
| Hustle Kong (17) | Unknown | Rows 115/116. HandlerC 801CEE98 (+0x2988) | At HandlerC | as Hiro | Addresses only. No module (generic by design); free bytes not measured |

### 2.2 Ported and CE characters (CE C source; well understood)

All ports use `decomp/ports/port_reflect.h` (`port_pair_arm`, `port_result` once per frame, reflect wait/flight).
None reads `CE_Combat`/`flight` today. "Read at" = the attack entry; latch into the effect's own state.

| Character | What the Jammer looks like | Code / data | How to read strength there | Candidate light treatment | Confidence / unknowns |
| --- | --- | --- | --- | --- | --- |
| Frida (19) | One wolf-head billboard (POLY_GT4): painting grows above her (~32 frames, `phase1`), leaps 50 frames later (`phase3`, frames = a2-50 clamped 8..120, sine ease-out, size 0x80->0x100, Sfx 0x1C06), arrival two-pass fade (~33 frames). Hit and dodge look the same | Generated assembly `tools/frida_fx.py` (fx_attack, fx_frame, draw; lines 144-505), installed as Studio edits by `tools/frida_reflect.py`; code +0x18C, attack +0x38D4, frame +0x3B88 | `fx_attack` entry; spare state bytes from 0x5C (STATE_REFLECT 0x60) | Skip `phase1` (phase3 already handles "phase 1 never ran", line 237); smaller grow value; one fade pass | High. Any length change moves `draw`: `FRIDA_REFLECT_SHIFT` 0xFC (`tools/native_tables.py:344`) and `test_port_reflect.py:285-291` must follow |
| Hamm (20) | One burger prop: value 1 (frame 15) burger spins in hand; value 2 (frame 34) rises over duration-16 frames to sin*5>>5, falls 16 frames onto the target growing to 0x180, wobbles 5 half cycles of 32 frames; Sfx 0x1D06 one frame after the judge; hit squashes the victim (both pair actors) until `recover_bars < 2` | `decomp/hamm/hamm_burger.c` (attack 151-172, rise 252-267, fall 270-278, wobble 281-295), `tools/hamm_burger.py` blocks A +0x18C / B +0x307C; jumps +0x38D4, +0x3B88 | `hamm_attack` value 1 | Smaller landing scale (0x180 and the wobble's 0x182000 together), 1-2 wobbles, lower rise; squash already shorter on a light (kd 1 vs 2) | High. No module (pool row). Landing frame = duration-16 |
| Pinky (21) | Tarot cards `card[2][3]`: event 0 (frame 18) one card in hand; event 2 (frame 71) Sfx 0x2303, after 4 frames splits into 3 cards that fall with delays {0,12,22}, Sfx 0x2309 per landing, rest 0x20, fade ~32 frames | `decomp/pinky/overlay/pinky_tarot.c` (deal 496-520, throw 523-538, rise 319-379, fall 395-417); attack +0x4A70, frame +0x4D24, in Kelly's dead range | `tarot_attack` | One card: skip the k1/k2 copies in `card_rise`; shorter rest | High. Links at runtime addresses, outside the Studio manifest |
| Gas-O (22) | Jar per target (`jar[2]`): starts 16 frames before the request ends, hovers at 0xA00 until the hit is judged, then falls ~13 frames; gas burst 8 additive quads (16 ring points); head smoke 4 puffs, cough Sfx 0x240A; hit Sfx 0x2406; `pose_lend` lends BAG1 clip 70 to the victim (state 0x6C) | `decomp/gaso/overlay/gaso_attack.c` (aim 928-956, attack 961-969, jar 424-453, gas 495-550, smoke 405-421, 602-678, pose 695-777) | `gas_attack` (value 1) | Skip smoke/cough loop, or skip the gas burst; keep `pose_lend` | High. **Effect block 8398/8428 B, state `G` may not grow** (`notes/gaso_jar_timing_20261117/HANDOFF.md:50-51`) |
| Heat (1G) (23) | `fire[3]`, `ring[3]`, `spark[72]`: column grows F/4, burns F/4+F/8, dies F/16, flame shoots up F/8, falls ~F/4 (lands ~17F/16); landing: 1 ring (8 quads) + up to `SPARK_BURST` 24 sparks; Sfx 0x2505 | `decomp/heat1/overlay/heat1_attack.c` (160-163, fire_start 326-361, update 491-584, lands 425-450); the wrapper drops the event value | `heat1_attack`/`fire_launch` | Lower `SPARK_BURST`, no ring, smaller column (`len` sizes) | High. Keep the 17F/16 total |
| Strike (1G) (24) | Five attack events (frames 26/31/36/41/46), each fires both guns (loop of 2): 10 tracers (20-slot pool), each impact 20 frames later with Sfx 0x2608 and 3 sparks (30 sparks, 40-slot pool) | `decomp/strike1/overlay/strike1_attack.c` (shots_both 364-371, shot_impact 407-432); `strike1_attack` 240-245 ignores value/frames | Latch at the first event so all five agree | One gun per event (`gun < 2` -> 1): 5 tracers, 15 sparks; or fire on alternate events | High. Impacts are not tied to the judgement |
| Burger Dog (32) | Hamm's machine: value 1 (frame 15) burger out, value 2 (frame 34) rise to 1600, 16-frame fall to 0x180, 5 wobbles; Sfx 0x2704; squash/thin/inflate | `decomp/bdog/overlay/bdog_burger.c` (164-325); state in `.bss.bdog` | `burger_attack` value 1 | As Hamm | High. kd [1,1]: squash hold does not shorten. Do not grow NOLOAD bss (module follows it) |
| Kelly (1G) (33) | `SPARKLES` 6 star billboards (48x48, `STAR_SCALE` 0xB3): event 0 (frame 10) spawn round her hand, shown 1..6 over ~74 frames; event 2 (frame 66) all home onto the target, vanish on arrival; no sound | `decomp/kelly1/overlay/kelly1_attack.c` (157-163, spawn 289-320, send 360-384) | `kelly1_effect_attack` | 3 sparkles (cap spawn loop and `K.shown` together) | High. Paused draw shows every spawned sparkle |
| Shorty (1G) (34) | Candy rain: `WAVES` 3 x `CANDIES` 8 slots; 64x26 rotating sprites on a radius-256 circle above the target, start 24 frames before the request ends, gap 4->14 frames, Sfx 0x2907, up to 4 bounces | `decomp/shorty1/overlay/shorty1_attack.c` (180-186, wave_start 563-589, candy 372-511) | `shorty1_effect_attack`; the 0x18-byte `Wave` is `_Static_assert`ed | Fewer live slots in `candy_next`, wider gap, fewer bounces | High; total candies per wave not fixed by the code (unknown) |
| Hiro (1G) (35) | `CARDS` 3: event 0 white card in hand; event 2 (frame 60) thrown at the camera over `CARD_FLIGHT` 30 frames, Sfx 0x2A03, becomes a 224x128 screen portrait (pop ~5 frames, hold to `CARD_HOLD` 40, falls) | `decomp/hiro1/overlay/hiro1_attack.c` (181, 308-548) | `hiro1_attack` wrapper (684 B room) | No portrait (end after the flight), or a short hold, no pop | High. Card stays in hand if the clip is cut before frame 60 |
| Kitty-N (1G) (36) | One boomerang prop: event at frame 76; half circle to the target over `frames`, returns on the other half (gone at 2x frames); spin 256/frame; glow fan of 16 POLY_G3 | `decomp/kittyn1/overlay/kittyn1_attack.c` (180-501) | `kittyn1_effect_attack` | One-way throw (end at arrival as the reflect does), no glow | High. P2 effect room tight (1,844/2,536 B) |
| Capoeira (1G) (37) | `BEAMS` 3 records, one per attack: light column on the victim from `frames*11/12` to `frames*3/2`, 112 rows of DR_MOVE heat haze + grey LINE per frame (frame-buffer copy), Sfx 0x2C05; closes on a dodge | `decomp/capoeira1/overlay/capoeira1_beam.c` (115, 176-343) | `capoeira1_effect_attack` after the companion return | Narrower column (0x1000 -> 0x800), shorter life, no ripple | High |
| Robo-Z (1G) (38) | `RINGS` 8 additive 128x128 rings, 4 frames apart (Sfx 0x2D02); then an 8-wall cylinder per target over 32 frames (Sfx 0x2D03); then 5 lightning bursts x 9 frames (Sfx 0x2D0A); a dodge ends all | `decomp/robo1/overlay/robo1_attack.c` (184-185, 381-863) | `robo1_effect_attack`; `RoboState` `_Static_assert`ed to BAG1's layout, new fields after `pad_cb` | Fewer rings (change `S.launched < RINGS`, `S.first == RINGS` and `volley_reflect`'s formula together), skip phases 2-3 | High. Window has 2 B free, no module (overlay effect block 9016/18068 itself has room) |

Sources for 2.2: the files named plus `notes/*_port/OVERLAY.md`, `notes/bdog_port/OVERLAY_DIFF.md`,
`notes/FRIDA_PORT_RESEARCH.md`, `tools/bag1_ports.json` (`attack` entries). Port rows: Frida 34/36 + 44/45, Hamm 46/47 +
134/136, Pinky 124/126 + 140/142, Gas-O 196/198 + 202/204, Heat (1G) 214/216 + 222/224, Strike (1G) 161/162 + 154/158,
Burger Dog 568/569 + 571/572, Kelly (1G) 584/585 + 587/588, Shorty (1G) 592/593 + 595/596, Hiro (1G) 600/601 +
603/604, Kitty-N (1G) 608/609 + 611/612, Capoeira (1G) 616/617 + 619/620, Robo-Z (1G) 624/625 + 627/628 (as the port
notes state; not re-checked against the current archive).

### 2.3 What is understood and what needs fresh reverse engineering

- **Ready to design now (C source):** Frida, Hamm, Pinky, Gas-O, Heat (1G), Strike (1G), Burger Dog, Kelly (1G),
  Shorty (1G), Hiro (1G), Kitty-N (1G), Capoeira (1G), Robo-Z (1G).
- **Partly understood (decompiled launch/arrival or camera; the drawing not):** Heat (0), Kitty-N (7), Tsutomu (3,
  camera only), Capoeira (10, wrappers only).
- **Fresh RE needed (only addresses / stage-11 site shapes known):** Strike (1), Comet (2), Kelly (4), Shorty (5),
  Pander (6), Hiro (8), Bi-O (9), Robo-Z Gold (11), Columbo (12), Sushi Boy (13), Chichi & Sally (14), Michael Doi
  (15), McLoad (16), Hustle Kong (17). For each: decompile from HandlerC down to the spawn loop(s), find the counts
  that a light could lower. A cheap way to see what each looks like first: `runtime/heat_attack_probe.py` (per-frame
  slots + screenshots) and `runtime/defence_gif.py` adapted to clip 74, with the forced-launch trick of
  `HANDOFF.md:673-675`.

## 3. Timing coupling risks

1. **`flight` is gone by the arrival frame.** `Combat_Resolve` clears it in D6c, which runs before the overlays read
   `hit_flag_a` on the same `g_JudgeTick` frame (that order is what makes the vanilla arrival check work). Anything
   that decides the look at arrival (impact sparks, rings, Hamm's wobble) must use the value latched at launch.
2. **A side can resolve one attack and launch the next in the same judgement.** D6c sets the owner's
   `attack_state = 0`, D6d recomputes `idle` and can launch again, so `flight` is overwritten that frame while the
   old projectile is still in its impact/fade stage. Latch per projectile/slot (Heat 3 slots, Heat (1G) 3 fires,
   Capoeira (1G) 3 beams, Strike (1G) pools), not per overlay. Single-record effects (Frida, Hamm, Burger Dog,
   Kitty-N (1G)) already restart in that case.
3. **Reflect keeps strength and owner.** A Just R1 reflect keeps `flight`; the owner's overlay replays the effect
   from the parrier (`port_reflect_wait/flight`: `timer_0x24*3/5` hidden, `timer_0x24/5` flying). The light version
   must replay as light; a re-counter swaps again. A Good Counter of a light cancels it (reads as "dodged").
4. **Arrival is tied to the event's `frames` (a2) and the clip request length.** Shortening a light must keep the
   arrival frame: Heat (1G) 17F/16, Hamm/Burger Dog rise = duration-16, Frida a2-50, Pinky/Shorty (1G) landing from
   `frames`, Gas-O jar start frames-16 and hover until the judge. Remove objects or phases, never the travel time.
   Do not change the launch clip's length or `clip_param` (1 bar).
5. **Victim holds follow `recover_bars`, not the effect.** Hamm/Burger Dog squash, Robo-Z (1G) hit hold, Gas-O's
   lent pose (held while the victim plays it, `pose_watch`), the Kitty claw's hold policy. These already shorten
   for profiles with kd {1,2}. If a light ever went back to kd 0, the stagger 0x7C would replace the reaction
   clip and Gas-O's lent pose would never play.
6. **Clip events drive sounds and multi-event attacks.** Type-2 sound events in clip 74 still play for a light
   (Kelly (1G), Kitty-N (1G) have no overlay sounds at all). Strike (1G) fires on five events; Hamm, Burger Dog,
   Pinky, Hiro (1G), Kelly (1G) on two (hold, then throw). The strength must be read at the first event and reused.
7. **Camera.** The director frames the attacker from `attack_state` for both strengths (`battle_support.c:94-106`);
   only Tsutomu's own camera is per-character. Robo-Z Gold's camera shake is a hand code in a clip.
8. **Stage kind 11 (Robo-Z stages, giant rider).** 456 rider/giant sites in 70 dancer overlays are redirected by
   `tools/stage11_view.py`; light variants must keep using the rider-scaled sizes (`port_rider.h` for Hamm, Burger
   Dog, Frida; base scale elsewhere), and must not reintroduce the scale-read defect fixed in `HANDOFF.md:669-681`.
9. **Cleanup and retry.** Setup runs on every overlay load and every retry (exe 80030A4C, 80031EB8); effects reset
   there (`Heat_ResetAttacks` 801CC5B4, `tarot_reset`, `hamm_reset`). A latched strength must be cleared with the
   slot. The fx module stub is spliced into Setup's first two words (`FX_MODULES.md`), so Setup edits must keep it.
10. **Space.** Robo-Z Gold (11) and Robo-Z (1G) (38) windows have 2 B free; Gas-O's effect block ~30 B; Kitty-N
    (1G) P2 effect block, Comet (1,432 left), Kelly (1,264), Kitty-N P1 (1,548) are tight. Growing NOLOAD bss
    (Gas-O, Heat (1G), Strike (1G), Burger Dog) collides with the fx module placed after it; re-run
    `tools/combat/fx_modules.py` or keep new state inside existing padding.
11. **Classic, Practice and game types 3/4.** `flight` is 0 under Classic and in Practice; type-0x10 events are
    skipped in game types 3/4 (`notes/heat1_port/OVERLAY.md:38-40`). Treat 0 as heavy/full so Classic stays vanilla.
12. **Gates.** Port builds must still pass `check_port_compatibility.py` (attack declaration, `attack_state == 2`
    reflect test, `g_JudgeTick` read) and `tools/test_port_reflect.py` (Frida's layout shift).

## 4. Open items

- Native Jammer visuals for 14 of the 18 native ids: not described anywhere in the repo (counts, phases, sounds).
- Whether `CE_Combat`'s address must be relinked for ports linked at runtime addresses (Pinky, Gas-O, the 1G ports).
- Hustle Kong's free bytes; whether Robo-Z Gold's code has a removable path to host a strength test.
- Runtime check of the ordering claim in 3.1 (D6 before the overlay HandlerB on the judge frame) with a watchpoint on
  `CE_Combat[side].flight` (+7) and the overlay's arrival branch; `runtime/attack_report.py` already logs `flight`.
