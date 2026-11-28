# Vanilla USA BAG2: the JAMMER path, judgment to cleanup (static, 2026-11-25)

Retail only. Everything below was read from the untouched USA bytes; **nothing was observed at run time yet**
(`RUNTIME_CHECKS.md` lists what to confirm live). "Jammer" = BAG2's attack command, logical command/clip id
**0x6E** (retail HUD word; CE renamed it JAMMER). Heat (id 0) is the baseline, Kitty-N (id 7) the
character-specific path.

## 0. Inputs and evidence files

| Input | sha256 |
|---|---|
| SLUS_011.59 (load 80010000, file +0x800) | `9b30dfd0b3a9c1caf30397d83ea718b2638931004dd12c1518aeaea68a5d22ab` |
| BUST2.BIN | `e2d32cf59ea7b911d18ec945000f58378b01852ba89b90745dab34aeb1be0cf5` |
| entry 4 (Game Flow, DBI_) / payload @8008F6C0, body 0xF73B | `2eef43bb…13da` / `31cc154083a65698beea50d2ac790dcb9aecf9a3f75d3052aa9ea26efdc70650` |
| entry 93 (Heat P1 package) / child 1 payload @801CC510, 0x4E40 + BSS 0x15FE | `9d9791e3…bbf` / `675c1daf5d9e3bde27dd3c67f11a46fbe4a49167cdc975a59c447d81766f6f9f` |
| entry 94 (Heat P2 package) / child 0 payload @801D3B64, 0x4E40 + BSS 0x15FE | `390d76d9…c883` / `2226957d85626c3c3db489912ddf55850c05b901998984425a6af8da56796622` |
| entry 99 (Kitty-N P1 package) / child 1 payload @801CC510, 0x63D4 + BSS 0x3CC | `c7879a35…05c9` / `7b7de944161939158d1f5b38d0e3780a7b403b6323b7054970c8923179048eb6` |
| entry 100 (Kitty-N P2 package) / child 0 payload @801D3B64, 0x3FD4 + BSS 0x3CC | `79bb29ac…b736` / `d4b10628d09e1866142500ccf19874e14d4aa88a27b81e54492d0ee486acf45f` |
| entry 129 = 130 (Heat model, P1/P2 identical) | `cd56a55c52e6e4b30febb369b69b014a1d9ddf6959534e510d16d8344f389ecf` |
| entry 135 = 136 (Kitty-N model, P1/P2 identical) | `936713e85eb300a44ecfa41adfadb848664f0b5ff66904741ea7d62ac484180d` |

Full hashes: `static/extract.log`, `static/clip_events.log`. Scripts: `static/extract_jammer.py <outdir>` (payloads
to `ovl/`, git-ignored), `static/dump_listings.py` (all listings cited here), `static/char_tables.py` (exe
per-character tables), `static/clip_events.py` (clip event records and frame counts), `static/findref.py`
(raw/jal/lui-pair references). The four character payloads are byte-identical to the Studio baselines
`BAG2_build/generated/ghidra/baseline/overlay_93_1/94_0/99_1/100_0.bin`, so `decomp/heat` and `decomp/kitty`
were read off retail bytes; they were re-checked here where cited. CharOverlay_InstallP1/P2 copy the DBI body
unchanged (the 800548CC walk at 800323B8..80032448 patches exe texture records 80052FAC.., not overlay code).

Readable C: `decomp/game_flow/readable/jammer_retail.c`, `decomp/main_executable/readable/jammer_actor_retail.c`,
`decomp/character_overlays/readable/heat_jammer_retail.c`, `.../kittyn_jammer_retail.c`.
Proposed names: `annotations_proposed.json`.

## 1. The path in one picture

```
bar N, frame of judgment (4th beat + good window)            [Game Flow e4, Match_UpdateFrame 8009A058]
  PadJudge_FinishBar 80011F00 (human) / D6b CPU block           entered_cmd = 0x6E
  D6b 8009B318..8009B4F4  judged_cmd = next_clip = 0x6E          (miss/timing/both-section filters)
  D6b 8009B540..8009B61C  launch[s] = 1 (no incoming attack, not big_move)
  D6d 8009BB88..8009BC2C  stock--, attack_state 1, power 1, attack_timer = 2 bars
  D6e 8009C4B0..8009C4F0  clip_param = 1 bar
  D6f 8009C52C..8009C5B8  timer_0x24 = 1 bar (every judged bar while attack_state != 0)
  J   8009D4B4            Actor_RequestClip(ctrl[s], 1, 0x6E, 0x1000, clip_param)      [exe]
        80028090..80028098  0x6E -> physical clip 74 (byte table 80052B94[0x6E])
        800288C4 -> Anim_StepClip 8002ABA8: 8002B004 actor+0x154C = 74, 8002B00C ctrl+0x20 = clip_param
bar N+1 (frames after)                                         [exe, every frame from J]
  Anim_StepClip event loop 8002ACB8..8002AF80, record {type 0x10, frame F, value 0}
     Heat F = 38 of 66, Kitty-N F = 1 of 68
  8002AF60 -> Actor_SendAttackEvent 800306B4 -> 80056674[side*18 + char](actor, 0, ctrl+0x20)
     Heat  P1 801CFDE4 / P2 801D7438 -> Heat_LaunchAttack 801CC69C / 801D3CF0  (projectile slot)
     Kitty P1 801CFAF0 / P2 801D690C -> Kitty_ClawStart  801CDAD8 / 801D48F4  (claw)
  Anim_StepClip -> 8002BEB4 -> post table 80052D78[side*19+char] every frame:
     Heat 801D0098 / 801D76EC -> Heat_UpdateAttacks 801CCB34 / 801D4188
     Kitty 801CFDA4 / 801D6BC0 -> Kitty_ClawTick 801CE014 / 801D4E30
bar N+1, frame of judgment                                     [Game Flow, then exe in J of the same frame]
  D6a incoming[victim] = 1; D6b classify victim's response; D6c resolve:
     hit:     victim hit_flag_a/b, sitout/recover 3, next_clip = 800527D0[attacker] (Heat 0xCA, Kitty 0xCB),
              Actor_StartEffect(victim, 800527D1[attacker]) (Heat 1, Kitty none), score -(1000+200(p-1))
     counter: attacker attack_state 2, power+1, victim clip 0xAC, Actor_StartEffect(victim, 0x15)
     dodge:   0xAB / nothing
     always (no counter): attack_state(attacker) = 0, power = 0
  J: character overlay sees g_JudgeTick = 1 and the flags:
     Heat_CheckArrival 801CC860: hit -> impact stage + spark/ring; counter -> swap + relaunch; else slot freed
     Kitty_ClawSyncAttack 801CE848: hit -> keep victim (rebound 0); miss -> rebound 1; counter -> swap + rearm
cleanup: Heat slot freed by the spark (801CE110) or at once (801CCB10); Kitty active cleared in claw phases
  (801CE5D0 / 801CE750); victim effect id cleared by its update (8001B2EC); g_CharInit resets on load/Retry.
```

## 2. Game Flow: judgment and dispatch (entry 4, `Match_UpdateFrame` 8009A058)

Runs once per frame while the match runs; the bar is judged once (g_BarJudged 8005FC01) when
`g_XaClock (8008A354) >= g_BeatTimes[g_BarBeat+3] + g_JudgeWindowGood` and `g_FlowStep < 4`
(gate 8009AD30..8009AD8C). Sides are processed in loops s = 0 (P1), 1 (P2) with the same code.

| Step | Instructions | What happens (retail) | Confidence |
|---|---|---|---|
| Input, human | 8009ADA4 (P1), 8009ADBC (P2) `PadJudge_FinishBar(side, command_id)` | Newest final press; `PadJudge_RecognizeCommand` 80011A04 tries {0x6E, 0xAA} (bytes 8004F26C) against the mode's Jammer/Dodge masks (8004F24C -> 8004EDBC R1 / 8004EDC0 R2 for modes 0/1; 8004F25C -> 8004EDC4 Circle / 8004EDC8 Cross for Easy, selected by 8005FBBC+side at 80011A28..80011A68). Stores entered_cmd (SideAnim+0x14, 80011FFC) and timing (+0x0C, 8001200C). | Confirmed (tables), routine body Confirmed earlier by differential test (BATTLE.md) |
| Input, CPU | 8009AFB4..8009B2AC | Retail CPU test: `g_GameType == 0 || (g_GameType == 1 && s != g_ActiveSide 8005FBB8)`, sitout 0. Respond to incoming (`rand%200 < g_CpuLevel+60`, 8009B140..8009B188): 0xAA if `g_CpuLevel+50 < rand%280` else 0x6E (8009B190..8009B1EC). Spontaneous (8009B1F0..8009B2A4): `g_SectionTurn 8005FB4A == 3`, stock != 0, `(rand&31)==0`, `rand%90 < g_CpuLevel+30`, not (char 6 with actor[0]==0). `g_CpuLevel` = 8005FB51. | Confirmed |
| D6a | 8009AE14..8009AEE0 | idle[s] (sp+0x28) = attack_state==0; incoming[s] (sp+0x30) = 1 if the other side's attack_state != 0 and power odd, 2 if own attack_state != 0 and power even; launch/counter/dodge/autohit (sp+0x38/0x40/0x48/0x50) = 0. Then g_BarJudged = 1 (8009AF04), g_JudgeTick 8005FBC8 = 1 (8009AF08). | Confirmed |
| D6b clear | 8009AF60..8009AFB0 | per side: hit_flag_b cleared if recover 0; last_attacker 0xFF if recover < 2; hit_flag_a, result_kind, perfect = 0; next_clip = -1 (0 if recover 0). | Confirmed |
| D6b judge | 8009B2C4..8009B3BC | If sitout 0 and input_time >= 0: entered 0 or |timing| > good -> miss; else judged_cmd = entered (8009B34C), result_kind 2 for 0x6E/0xAA (8009B364), perfect if |timing| <= perfect window 8005FB4B (8009B394). | Confirmed |
| D6b clip | 8009B444..8009B4F4 | result[s] (sp+0x18+4s) = judged; sitout < 1 -> next_clip = result (8009B4F4). | Confirmed |
| D6b both-only | 8009B4F8..8009B52C | not a both section (g_SectionTurn != 3): 0x6E/0xAA -> result 0, judged 0, next_clip 0x7B. | Confirmed |
| D6b classify | 8009B530..8009B61C | big_move (+0x28) set -> skip. incoming 0: result 0x6E -> launch = 1 (8009B61C). incoming != 0: last_attacker in {7, 15, 6} -> autohit 2 (8009B588); 0x6E && perfect -> counter 1; 0xAA && !perfect -> dodge 1; 0xAA && perfect -> nothing; else dodge 2. | Confirmed |
| D6c | 8009B648..8009BAE0 | see section 5 (victim, counter, dodge). | Confirmed |
| D6d launch | 8009BB3C..8009BC40 | per side with launch: cancel (result 0, judged 0, next_clip 0x7B, 8009BBEC..8009BBFC) when `g_SectionBeatsLeft 8005FB48 < 4`, stock (+0x1B) == 0, or attack_state != 0. Otherwise, unless Practice (g_GameType 3, 8009BC00..8009BC08: no stock use, no state, clip kept): stock-- (8009BC10), attack_state = 1 (8009BC14), power = 1 (8009BC24), attack_timer (+0x1E) = Beat[bar+11] - Beat[bar+3] (8009BC2C). | Confirmed |
| D6e | 8009BC44..8009C4F4 | 0x6E scores 0 and keeps the streak unless steps_latched < 0; clip length `clip_param` (SideAnim+0x1C) = Beat[bar + 4*bars + 3] - Beat[bar+3] (8009C4B0..8009C4F0; bars = 1 for a jammer, 3 for a hit victim). | Confirmed |
| D6f | 8009C524..8009C5B8 | attack_state != 0 -> timer_0x24 (+0x24) = Beat[bar+7] - Beat[bar+3] (P1 8009C570, P2 8009C5B8). | Confirmed |
| Per-frame decay | 8009ACDC..8009AD2C (and D0) | attack_timer and timer_0x24 -= g_FrameStep, clamped at 0. | Confirmed |
| J flush | 8009D398..8009D514 | Exe_FrameUpdateA 8001361C, Exe_FrameUpdateB 8002F1EC, then for s = 0, 1: force_clip >= 0 -> RequestClip mode 5; else next_clip >= 0 -> `Actor_RequestClip(80060CC8 + s*0x98, 1, next_clip, 0x1000, clip_param)` (8009D4B4), cur_clip = next_clip, next_clip = -1, pending_event sent via Actor_SendEvent (8009D4D0); else mode 0 (8009D4F0). | Confirmed |

**Lifetimes in Game Flow.** Launch at the judgment of bar N. The attack is "incoming" for the opponent at the
judgment of bar N+1, where D6c always clears it (state 0, power 0) unless it is countered (state 2, power+1,
attack_timer two more bars, it then travels back and is resolved one bar later, and so on). attack_timer (+0x1E)
is two bars and is read by the camera director (`Exe_FrameUpdateA` reads attack_state 8005FC44/8005FC76; BATTLE.md
§7). timer_0x24 is refreshed every judged bar while attack_state != 0; its readers are the character overlays
(Heat 801CC804, Kitty-N 801CE978) on a counter - this resolves the "no reader" note in the types header.

## 3. Exe: actor dispatch and animation

| Routine | Address | Role on this path | Confidence |
|---|---|---|---|
| `Actor_RequestClip` | 80027B10 | ctrl = 80060CC8 (P1) / 80060D60 (P2), stride 0x98; *ctrl = actor; companion ctrl = ctrl+0x4C (s5 = 80060D14 + side*0x98, 80027B84). Mode 1 maps logical -> physical: <43 via 80052B84 (80027CA0), 43..99 via 80052BA6+id (80027D30), 100..199 via 80052B94+id (80028090..80028098) except 0x6A, 0xA0..0xA4, 0xB4..0xB9, 0xBE..0xC3, and 200..299 via 80052C5C[id-200] (80028150..800281B0). For 0x6E nothing else applies for Heat/Kitty (walk-in list 8002830C..80028368 and char 10/14 paths skip), so it calls `Anim_StepClip(ctrl, 1, 74, 0x1000, clip_param)` at 800288C4. | Confirmed for these branches |
| `Anim_StepClip` (name ours) | 8002ABA8 | Per frame (any mode): advance frame actor+0x1554 by ctrl+0x10 += ctrl+0x14 (4.28 fixed point, 8002AC20..8002AC78); ctrl+0x20 -= g_FrameStep (8002AC80..8002AC90). **Event loop** 8002ACB8..8002AF80 over the current clip's record (actor+0x82C[actor+0x154C] -> {u16 ?, u16 n, n u16, then 6-byte events}) for main actors (actor[5] < 2) or game type 5; an event fires when `old_frame < ev.frame <= actor+0x1554`. Types: 1 Actor_SendEvent(value) (8002AD60), 2 sound via 8002D230 with variant (8002AD70..8002AE68), 3 sound 8002D050 slot side+0x11 (8002AE70..8002AF10), **0x10 Actor_SendAttackEvent(actor, value, ctrl+0x20)** unless g_GameType is 3 or 4 (8002AF18..8002AF64), else 8004B64C(0x50, 0x18B). Then (mode != 0) new clip: actor+0x154C = phys (8002B004), ctrl+0x1C = ctrl+0x20 = clip_param (8002B008/8002B00C), frame 0 on mode 1 (8002B1EC); clip_param <= 0 means natural rate (ctrl+0x14 = -param, frames-left -1, 8002B238..8002B250), else 8002AA5C fits the clip into clip_param ticks. Ends in 8002BEB4 (8002B3D4). | Confirmed (event loop, new-clip stores); step computation Likely |
| `Actor_PoseAndCallbacks` (name ours) | 8002BEB4 | unless paused (8005E7C4): pre table 80052CE0[(side)*19 + char](actor) (8002C07C..8002C0A8), pose/draw, post table 80052D78[side*19 + char](actor) (8002C738..8002C768), then `Actor_UpdateEffect` 80019BA4 (8002C7B8). Main actors only (actor[5] < 2). | Confirmed (calls); draw details not read |
| `Actor_SendAttackEvent` (name ours) | 800306B4 | `80056674[actor[5]*18 + actor[4]](actor, a1, a2)` (800306B8..800306EC). Table rows of 18 words (0x48), P2 row at 800566BC; only caller 8002AF60. Heat P1 801CFDE4, P2 801D7438; Kitty-N P1 801CFAF0, P2 801D690C. | Confirmed |
| `Actor_SendEvent` | 80030600 | per-character event table 800565DC[(side&1)*19 + char]. Used here by clip type-1 events (hand swaps 1..5, vibration 0x385/0x386/0x387). | Confirmed (existing) |
| `Actor_StartEffect` | 80019AE0 | actor+0x1724 = id; jump table 80010198: 1 -> Effect_StartHitA 8001A640; 0x15 -> Effect_StartCounterRing 80018BE0. | Confirmed |
| `Actor_UpdateEffect` (name ours) | 80019BA4 | each frame, if actor+0x1724 != 0: jump table 800101F0[id-1]; id 1 -> `Effect_UpdateHitA` 8001A8AC, id 0x15 -> 80018DD8. | Confirmed (dispatch) |
| `Effect_StartHitA` | 8001A640 | 8 particles of 0x30 at actor+0x15A0 (loop 8001A79C..8001A898) placed from the actor's node matrices (+0x80A/+0x28) and the companion if present; clears +0x1720 (sfx handle) and +0x1723 (8001A89C/8001A8A0). | Likely (particle meaning) |
| `Effect_UpdateHitA` (name ours) | 8001A8AC | steps/draws the 8 particles; starts looping sfx 0x0E once (8001B164..8001B180, handle in +0x1720, flag +0x1723); **ends the effect** with `actor+0x1724 = 0` when the live byte actor+0x171F is 0 (8001B2DC..8001B2EC). | Likely |
| `Actor_ClearEffect` (name ours) | 80019D18 | actor+0x1724 = 0; called by Match_ReplayReset (Retry). | Confirmed |
| `Dancer_StartVibration` (Game Flow) | 800976AC | 80022BE4(1, actor[5], 8). Callers: D6c 8009B968 (autohit path) **and** the character event handlers on clip event 0x385 (Heat P1 801CFCD8 / P2 801D732C, Kitty-N P1 801CF9F4 / P2 801D6810, each gated by actor[7] == 0 and game type 1..2 in Heat's handler 801CFCB0..801CFCD8). 800976D4 / 800976DC (events 0x386 / 0x387) are empty `jr ra` stubs in retail. | Confirmed |

**Clip data (model package child 1, P1 and P2 identical)** - `static/clip_events.log`. Frame counts are u16 at
clip+4 (exe 80012464 fills actor+0x828[]):

| Physical clip (logical) | Heat events | Kitty-N events |
|---|---|---|
| 74 (0x6E jammer), 66 / 68 frames | **type 0x10 at frame 38, value 0**; sfx 0x1005 (type 3) f8; sfx 1 f46; actor events 2,5 f10 and 1,4 f45 (hand swaps) | **type 0x10 at frame 1, value 0**; sfx 0x1706 f18, 5 f24, 6 f35 |
| 75 (0xAA dodge) | sfx 0x10, 0x1001, 0x1000 | sfx 0x10, 0x1701, 0x1700 |
| 76 (0xAB imperfect dodge) | events 2,5,1,4, 0x386 (vibration stub) | same, 0x386 |
| 77 (0xAC counter) | sfx 0x1005, 0xB, events 2,5,1,4, 0x387 | sfx 0x1706, 0xB, events, 0x387 |
| 89 (0xCA, hit by Heat etc.) 44 frames | sfx 0x1004 f2, 0xA f14, **event 0x385 f1 (pad vibration)** | sfx 0x1705, 0xA, 0x385 |
| 90 (tail of 0xCA) 46 frames | - | - |
| 91 (0xCB, hit by Kitty-N) 26 frames | - | - |
| 93 (tail of 0xCB) 91 / 94 frames | sfx 0x1004, 0xA, 0x385 f15 | sfx 0x1705, 0xA, events 0xCA f1, 0xC9 f15, 0x385 f15 |

Only clip 74 carries a type-0x10 record, so **the jammer effect is launched by the animation, not by Game Flow**.
The counter clip 77 has none; a counter is re-launched by the overlays on the judgment frame (section 4).

**Hit-reaction clips (victim).** Logical 0xCA/0xCB go through 80028150..800281B0: ctrl+0x40 = id-200 (2 / 3),
physical = 80052C5C[i] (89 / 91), ctrl+0x44 = clip_param - 2*frames[80052C64[i]] (tail 90 / 93), clip played at
natural rate (param 0xF8000000). Mode-0 calls count ctrl+0x44 down (800287B0..800287D0) and then start the tail
80052C64[ctrl+0x40] (80028820..80028834) at natural rate, so the tail ends at the end of the 3-bar sit-out. When
the tail is physical 93 (0x5D, the Kitty-N reaction tail) the root word actor+0x14BC is restored from +0x1528 for the
actor and its companion (8002883C..80028858) - this is where a claw-lifted victim's vertical root is reset (Likely).

## 4. Character overlays

### Heat (id 0) - projectile, `decomp/character_overlays/readable/heat_jammer_retail.c`

P2 is the P1 overlay relocated by **+0x7654** for code and data (verified: 801D7438 -> 801D3CF0, pair 801D89C4,
slots 801D89D4, 801D76EC -> 801D4188). P1 addresses below; add 0x7654 for P2.

| Routine / data | P1 address | Role | Confidence |
|---|---|---|---|
| `Heat_AttackEvent` | 801CFDE4 | (actor, value, ticks) -> Heat_LaunchAttack(actor, ticks, value) | Confirmed |
| `Heat_LoadPair` | 801CC514 | pair 801D1370 = {own actor, own companion, opponent, opponent companion} from 80060E30 | Confirmed |
| `Heat_LaunchAttack` | 801CC69C | 801D2938 = 800548CC[side*19] (Unknown use); first free slot of 3 at 801D1380 (0x14): active 1, result 0, stage 1, elapsed 0, duration = ticks, wait 0, sfx flags 0; `Heat_ProjectileSetup(i, ticks/3*2)` (801CC6D8..801CC744); stage kind 11 -> stage overlay 801E3C1C(4) | Confirmed |
| `Heat_ProjectileSetup` | 801CCE3C | projectile 801D13C0 + i*0x55 from pair.src +0x810/+0x818 (midpoint with src2 if its byte 0 == 1), angle step 0x800/frames, moving flag +0x54 = 0 | Likely |
| `Heat_UpdateAttacks` | 801CCB34 | from post-pose handler 801D0098 (801D0160), every frame: for each active slot `Heat_CheckArrival`, `Heat_StepAttack` unless paused, then draw 801CEB74 | Confirmed |
| `Heat_StepAttack` | 801CCC10 | elapsed += step; stage 1: wait -= step, <= 0 -> stage 2, +0x54 = 1 (801CCCA0..801CCCDC); stage 2: sfx 0x1008 once, `Heat_FlyProjectile` 801CD008 (progress +0x4C += speed*step; at 0x800: +0x54 = 0, 801CD4AC, **stage 3** at 801CD0A8); stage 3: sfx 0x100A once, 801CD8D0 while elapsed <= duration; stage 4: trail fade (801D14D0 + i*0x600, 32 x 0x30), sparks 801CE0B4, rings 801CE6D8 | Confirmed (stage machine), visuals Likely |
| `Heat_CheckArrival` | 801CC860 | only when g_JudgeTick: **hit** (MatchSide[pair.dst side].hit_flag_a == 1) -> result 2, elapsed 0, stage+1 (-> 4), free spark (801D26D0 + n*0x7A, busy +0x78) via 801CDDA0, ring (801D2840 + n*0x52, busy +0x50) via 801CE620, stage 11 flags 801D2936/7, sfx 0x1009; **counter** (own attack_state == 2) -> Heat_SwapPair, clear sparks and trail, `Heat_Relaunch`; **otherwise** (dodged or cancelled) clear sparks and trail, active 0, result 10, stage 0 (801CCB0C..801CCB18) | Confirmed |
| `Heat_Relaunch` | 801CC7A4 | stage 1, duration = own timer_0x24 (801CC804), wait = bar/5*3, flight bar/5 | Confirmed |
| `Heat_UpdateSpark` (name ours) | 801CE0B4 | when the spark phase +0x76 reaches 0x400: spark busy 0, **slot[i].active = 0** (801CE110), 801D2936 = 0 | Confirmed |
| `Heat_ResetAttacks` | 801CC5B4 | clears 801D2936, slot actives, trail, projectile flags, sparks, rings; from g_CharInit 801D0190 (801D05DC), i.e. on load and on Retry (Match_ReplayReset 800321D8) | Confirmed |

Timing: the event fires 38/66 into a one-bar clip, so `ticks` ~ 0.42 bar and the projectile reaches the target
(stage 3) about 0.28 bar later, before the next judgment frame.

### Kitty-N (id 7) - claw, `decomp/character_overlays/readable/kittyn_jammer_retail.c`

**The P1 overlay is not a relocated P2 overlay**: P1 (e99/1) is 0x63D4 bytes, P2 (e100/0) 0x3FD4; P1 has 0x838
more bytes before the claw code and 0x2400 more in total. Map per slot:

| Routine / data | P1 | P2 | Confidence |
|---|---|---|---|
| attack event (80056674 entry) | 801CFAF0 | 801D690C | Confirmed |
| `Kitty_ClawStart` | 801CDAD8 | 801D48F4 | Confirmed |
| `Kitty_ClawInitOwner` | 801CD988 | 801D47A4 | Confirmed |
| `Kitty_ClawSwapOwner` (name ours) | 801CDA04 | 801D4820 | Confirmed |
| `Kitty_ClawReset` (name ours) | 801CDA28 | 801D4844 | Confirmed |
| `Kitty_ClawTick` | 801CE014 | 801D4E30 | Confirmed |
| `Kitty_ClawAdvance` (9-way phase switch, table) | 801CE068 (801CC6C8) | 801D4E84 (801D3CF8) | Likely |
| `Kitty_ClawSyncAttack` | 801CE848 | 801D5664 | Confirmed |
| `Kitty_ClawInitTargetEffects` | 801CEE68 | 801D5C84 | Likely |
| post-pose handler (80052D78) | 801CFDA4 | 801D6BC0 | Confirmed |
| event handler (800565DC) | 801CF3E4 | 801D6200 | Confirmed (table) |
| g_CharInit (800549FC) -> reset call | 801CFE94 -> 801D0014 | 801D6CB0 -> 801D6E30 | Confirmed |
| claw state (0x48) / phase +0x40 / active +0x44 / rebound +0x45 | 801D2974 / 801D29B4 / 801D29B8 / 801D29B9 | 801D7BC8 / 801D7C08 / 801D7C0C / 801D7C0D | Confirmed |
| owner record (0x14): generation +0x10, duration +0x12 | 801D29C4 / 801D29D4 / 801D29D6 | 801D7C18 / 801D7C28 / 801D7C2A | Confirmed |
| counter / inhibit / last beat / sound slot / target Y offset | 801D2CA4 / 801D2CA8 / 801D2CAA / 801D2CAC / 801D2CAE | 801D7EF8 / 801D7EFC / 801D7EFE / 801D7F00 / 801D7F02 | Confirmed |

Flow: the event fires on frame 1 of clip 74, so `ticks` ~ one bar. `Kitty_ClawStart` returns at once while the
inhibit byte is set (it clears when g_BeatIndex 8005F7C0 moved 5+ beats since the last start); else owner record,
duration, claw origin 1500 above the target (3000 on stage 11 vs Robo-Z), wait = 3/4 ticks, down/hold/close/after
from the remaining quarter, phase 0, rebound -1, generation 0, **active 1** (801CDD08), target effects, sfx
0x170A, stop slot if it plays 0x170C. Each frame `Kitty_ClawTick` (from 801CFE6C): if active, on g_JudgeTick
`Kitty_ClawSyncAttack`, then `Kitty_ClawAdvance(owner)`. Sync: target hit_flag_a != 1 -> rebound 1 (claw misses
and retracts), inhibit 0; == 1 -> rebound 0 (victim is carried), inhibit 1. If own power (+0x26) > generation and
own attack_state == 2 (countered): swap owner/target, rebound 2, phase -1, duration = own timer_0x24, wait =
(timer_0x24 >> 2)*3, beat inhibit reset after 7 beats; generation = power (stored only when power rose,
801CE91C). Active is cleared in phase 5
(801CE5D0, claw back up at Y 0xAF0) and phase 6 (801CE750, end of the hold that writes the victim anchors), and on
stage 11 at 801CE824; P2 801D53EC / 801D556C / 801D5640. Reset (`Kitty_ClawReset`) zeroes the claw, generation,
counter, active, inhibit, last beat and sets the target Y offset 0x235 (0x4EA stage 11, 0x15A stage 5).

## 5. Victim side and how parry/dodge delimit the path (D6c, 8009B648..8009BAE0)

tgt = side holding the attack (s^1 for incoming 1, s for incoming 2).

| Victim response (bar N+1) | Game Flow effect | Overlay effect (same frame, J) |
|---|---|---|
| none / move / imperfect 0x6E -> dodge 2 | attacker state 0 (8009B820); victim hit_flag_a/b = 1 (8009B860/64), result 0, last_attacker = attacker char, next_clip = 800527D0[ch] (8009B894: Heat 0xCA, Kitty-N 0xCB), Actor_StartEffect(victim, 800527D1[ch]) if nonzero (8009B8C4: Heat 1, Kitty-N 0 = none), bars 3, recover 3, sitout 3, bonus bars 0, score -(1000 + 200*(power-1)) moved to the attacker, flash/shake requests, voice 0x107/0x10A; power 0 (8009BAB8) | Heat: impact (stage 4, spark, ring, sfx 0x1009). Kitty-N: rebound 0, victim carried and held (phase 6 writes victim anchors), clip 0xCB on the victim |
| perfect 0x6E -> counter | if beats left < 4: cancel (state 0, power 0, victim clip 0x7B). Else attacker state 2 (8009B738), power+1, victim next_clip/result 0xAC, attack_timer = 2 bars, victim actor+0x1726 = 1 bar, Actor_StartEffect(victim, 0x15) (8009B7D8) | Heat: swap pair + relaunch back (wait 3/5, fly 1/5 bar). Kitty-N: swap owner, rebound 2, rearm with timer_0x24 |
| imperfect 0xAA -> dodge 1 | state 0, victim clip 0xAB, score -(200 + 40*(power-1)) | not hit: Heat slot freed at once; Kitty rebound 1 |
| perfect 0xAA | state 0, nothing lost | as above |
| victim big_move (2nd bar of a two-bar move) | not classified, dodge 0: resolves like a full dodge | as above |
| last_attacker in {6, 7, 15} -> autohit | state 0; hit flags + effect only if the attacker is not 6/7/15; vibration (8009B968); sitout 3, score loss as a hit; **no** reaction clip, no recover | for a Kitty-N attacker hit_flag_a stays 0, so the claw rebounds as a miss although points are lost (Likely, follows from 801CE8A4 + 8009B8E0..8009B90C) |

## 6. P1 / P2 differences

Game Flow and exe code is shared; only the records differ. Strides verified in the retail loops: MatchSide
8005FC18 + side*0x32 (8009AEA0, 8009B634, 8009BAC4), SideAnim 8005E2E8 + side*0x24 (8009B638, 8009BAD0, 8009D500),
anim ctrl 80060CC8 + side*0x98 (8009D3AC, 8009D4F8), actor pointer 80060E30 + side*8 (8009AF54..8009AF64).

| Item | P1 | P2 |
|---|---|---|
| MatchSide (0x32) | 8005FC18: stock 8005FC33, attack_timer 8005FC36, sitout 8005FC38, recover 8005FC3A, timer_0x24 8005FC3C, power 8005FC3E, big_move 8005FC40, perfect 8005FC43, attack_state 8005FC44, hit_flag_a 8005FC45, hit_flag_b 8005FC46, last_attacker 8005FC47 | 8005FC4A: +0x32 (8005FC65, 8005FC68, 8005FC6A, 8005FC6C, 8005FC6E, 8005FC70, 8005FC72, 8005FC75, 8005FC76, 8005FC77, 8005FC78, 8005FC79) |
| SideAnim (0x24) | 8005E2E8: input_time 8005E2F0, timing 8005E2F4, entered 8005E2FC, judged 8005E2FE, next_clip 8005E300, cur_clip 8005E302, clip_param 8005E304, pending_event 8005E308 | 8005E30C (+0x24): 8005E314, 8005E318, 8005E320, 8005E322, 8005E324, 8005E326, 8005E328, 8005E32C |
| anim ctrl (0x4C, pair 0x98) | 80060CC8 (+0x20 remaining 80060CE8), companion 80060D14 | 80060D60 (80060D80), companion 80060DAC |
| actor pointer | *80060E30 | *80060E38 |
| score / bonus / flash / shake | 8005FBE8 / 8005FBDC / 8005FBC6 / 8005FC12 | 8005FBEC / 8005FBDD / 8005FBC7 / 8005FC13 |
| attack-event entry | 80056674 + char*4 | 800566BC + char*4 |
| event / pre / post / init tables | 800565DC / 80052CE0 / 80052D78 / 800549FC + char*4 | same + 0x4C |
| Heat overlay | 801CC510.. (slots 801D1380) | +0x7654 (slots 801D89D4) |
| Kitty-N overlay | 801CC510.. (claw 801D2974) | different layout (claw 801D7BC8), table in §4 |
| human input | PadJudge_FinishBar(0) 8009ADA4 | PadJudge_FinishBar(1) 8009ADBC |
| CPU in 1P (type 1) | only if s != g_ActiveSide | usually the CPU side |

Order inside a frame: D6 handles side 0 then side 1 in every sub-loop; J requests P1's clip (and so runs P1's
character callbacks and effect update) before P2's.

## 7. Heat vs Kitty-N

| | Heat | Kitty-N |
|---|---|---|
| Attack event in clip 74 | frame 38 of 66 | frame 1 of 68 |
| Object | up to 3 projectile slots (801D1380), projectile, trail, 3 sparks, 3 rings | one claw (801D2974), owner record, target effects |
| Flight | 2/3 of the remaining clip ticks, wait 0 | wait 3/4 bar, then descend/hold/close |
| Hit reaction on victim | clip 0xCA (89 -> 90), exe effect 1 (8 particles + sfx 0x0E on the victim actor) | clip 0xCB (91 -> 93), no exe effect; claw carries the victim; root restored when 93 starts |
| Judgment reaction | CheckArrival: impact / relaunch / free | ClawSyncAttack: rebound 0 / 2 (rearm) / 1 |
| Freed | spark end (801CE110) after a hit, at once otherwise | claw phases 5/6 (801CE5D0/801CE750) |
| Re-launch guard | none (3 slots) | inhibit byte after a hit, cleared after 5 beats (start) / 7 beats (counter) |
| Battle-rule quirk | - | last_attacker 7 -> victim's next defence auto-fails for one bar (autohit) |

## 8. Unresolved

1. Runtime confirmation of every row above (RUNTIME_CHECKS.md J1..J9). Nothing was observed live.
2. `Anim_StepClip`'s frame-step fit (8002AA5C) was not decompiled, so the exact tick at which the type-0x10 event
   fires is only estimated (38/66 resp. 1/68 of one bar). End-of-clip behaviour is read (8002AF88..8002AFF0: loop
   unless byte +5 of the clip's event record is set, then hold): clip 89 holds, 74/90/91/93 loop
   (`static/clip_events.py` data); not yet seen live.
3. `Heat_ProjectileSetup`, 801CD4AC, 801CD8D0 (stage-3 impact animation) and the draw routines 801CEB74/801CECFC were
   not decompiled; the meaning of 801D2938 (= 800548CC[side*19]) is unknown.
4. Kitty-N phases 0..7 of `Kitty_ClawAdvance` (only the active-clear sites and phase 6 were located) and
   `Kitty_ClawInitTargetEffects` 801CEE68 / 801D5C84 are not decompiled. Why the P1 overlay is 0x2400 bytes larger
   than P2 is not known (only the claw block was mapped).
5. What the victim actor's byte +0x171F counts (Effect_UpdateHitA ends the effect when it is 0), and the counter
   ring's exact end condition (80019470, reached from the ring update at 80018FAC, clears +0x1724 at 80019660 when
   a particle-derived count reaches actor+0x1726; Likely).
6. Game type 4: the type-0x10 event is suppressed in game types 3 and 4 (8002AF40..8002AF50); which mode type 4 is
   was not checked here.
7. PadJudge_FinishBar / RecognizeCommand were only re-read for the candidate tables (8004F24C..8004F270); their
   bodies rely on the earlier differential test.
