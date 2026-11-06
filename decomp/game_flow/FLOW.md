<!-- MANUALLY MAINTAINED. Checked against the current workspace bytes on 2026-10-22. -->
# How a match runs: the Game Flow overlay

Game Flow is BUST2.BIN archive entry 4, loaded at `8008F6C0..8009EDFA` (with its BSS
just after, `8009EE00..8009F3BC`). Despite the workspace name it is the **match
overlay**: 1P story matches, VS matches, Practice, the in-match HUD, beat judging,
scoring, Fever Time, continue/retry and route progression. Names below are the
Studio names; addresses support them.

## Entry from the main executable

The executable's global state table (`0x8004F778`, state index in `g_GlobalState`
`0x8005E7B4`) calls into this overlay for:

| State | Entry | Mode |
| --- | --- | --- |
| 14 | `GameFlow_Init` `800972BC` (via the CE debug stub at exe `80018920`, `tools/build_debug_stage_select.py`) | 1P story init: `g_GameType = 1`, then state 15 |
| 15 | `GameFlow_Update` `80096E04` | 1P story, every frame |
| 18 | `VsMatch_Init` `8009D7B8` | VS init |
| 19 | `VsMatch_Update` `8009D65C` | VS, every frame |
| 22 | `Practice_Init` `8009E8AC` | Practice init |
| 23 | `Practice_Update` `8009E5D0` | Practice, every frame |

The executable also contains `jal`s into `8008F6C0..` that target **other** overlays
sharing this RAM window; they are not Game Flow entries (see `coverage.md`).

## Three levels of state

Every entry above switches on the same three words: `g_FlowPhase` (`0x8005E7B8`),
`g_FlowStep` (`0x8005E7BC`) and `g_FlowSubStep` (`0x8005E7C0`). Their meaning
depends on the current global state. In a 1P match:

```
GameFlow_Update (state 15), every frame:
  Xa_Update; Sound_UpdateVoiceSlots; Frame_Begin; LoopSfx_UpdateFade
  switch g_FlowPhase:
    0  Match_Prepare        scene/opponent setup (CE route + Frida sites), then phase 1
    1  Match_Update         -> Match_UpdateFrame (switch on g_FlowStep, table 8008F7D4)
                             + stage skip, challenger, pause, result skip -> phase 2
    2  GameFlow_FinishMatch  next opponent / VS / ending / retry / title
```

`Match_UpdateFrame` (`8009A058`, the 13.6 KB per-frame match routine) runs only
`Exe_FrameUpdateA/B` and `Pause_UpdateMenu` while `g_PauseActive` is set; otherwise:

| `g_FlowStep` | `MatchStep` | Handler | Meaning | Next |
| --- | --- | --- | --- | --- |
| 0 | START_MUSIC | `Match_StartMusic` | start the song (XA); rest of the frame waits for `g_MatchMusicStarted` | 1 |
| 1 | WAIT_FIRST_BEAT | `Match_WaitIntroTime` | wait for the chart's first beat frame | 2 |
| 2 | INTRO_BEATS | `Match_WaitBeatIndex` | intro beats | 3 |
| 3 | DANCE | `Match_WaitBeatPassed` | dancing until the song's beat count is passed | 4 |
| 4 | SONG_END | `MatchEnd_DecideWinner` + inline | winner `g_MatchWinner`, Fever mode `g_FeverMode`, result poses | 5 |
| 5 | WAIT_IDLE | `MatchEnd_WaitIdleAndBranch` | wait for idle dancers | 6 / 8 / 9 |
| 6 | FEVER_LOAD | `FeverTime_Begin` | load the Fever routine, XA 0x1C | 7 |
| 7 | FEVER_PLAY | `FeverTime_Update` + inline | Fever Time (steps in `g_FlowSubStep`) | 9 |
| 8 | CONTINUE | (in `Match_Update`) | CONTINUE countdown after a 1P loss | phase 2 |
| 9 | EXIT | `Match_SetExitPhase` | `g_FlowPhase = 2` | — |

During steps 2, 3 and 7 the same routine runs the beat engine (beats/bars from
`g_BeatTimes`, chart sections from `g_ChartSections`), judges each bar once per side
(pad via exe `PadJudge_*`, CPU via `Cpu_AdvanceCommandInput`; perfect/good windows
`g_JudgeWindowPerfect`/`g_JudgeWindowGood`), updates `g_Score`, streaks and the
special/attack system (`MatchSide`), queues announcer voices, and finally sends each
side's clip request to the dancer (`Actor_RequestClip`) and draws the HUD
(`Hud_DrawMatchOverlay`).

## Ways out of a 1P match (`GameFlow_FinishMatch`)

- **Challenger joined:** state 33, overlay mode 2, next state 16, `g_GameType = 2` (VS select).
- **Won on route node 7, 12 or 16:** `Campaign_RecordClearUnlocks`, then the ending
  (state 32, queued 33 / overlay 3 / state 26).
- **Other win:** advance the route node (branch table `Route_BranchTable` `0x8009EC80`,
  node-9 secret via `Route_SecretCharacterByRoute` `0x8009EC70`), stay in state 15.
- **Lost, retry/continue chosen:** stop voices, `Match_ReplayReset`, replay (phase 0).
- **Lost otherwise:** state 33, overlay mode 4, next state 30 if `g_TotalScore` beats the
  saved threshold, else state 6.

## Data the match shares with the rest of the game

| Address | Name | What |
| --- | --- | --- |
| `0x8005FC18` (+side*0x32) | `g_MatchSide[2]` | per-side command/judgement record (`MatchSide`) |
| `0x8005E2E8` (+side*0x24) | `g_SideAnim[2]` | per-side input timing and clip requests (`SideAnim`) |
| `0x8005FBE8` | `g_Score[2]` | dance score per side |
| `0x8005FB89` | `g_MatchWinner` | 1 P1, 2 P2, 3 draw |
| `0x8005FBB0` | `g_FeverMode` | 0 none, 1 Fever Time, 2 shared entry |
| `0x8005FB78` | `g_RouteNodeState[17]` | 1P route progress |
| `0x8008A318` | `g_PackedPlayer[2]` | `character + (costume << 5)` handed to the scene loader |
| `0x8008A354` | `g_XaClock` | XA frame clock the beat engine follows |

## CE changes inside this overlay

Everything else is retail code. Each site is noted in the function's comment.

| Site | Function | Change | Source |
| --- | --- | --- | --- |
| `80093E18` | `Hud_DrawNameLabel` | `jal 0x8004A9F8` CE_HudLabelOffset: FRIDA HUD label for costume >= 2 | `patches/experimental/frida/frida_slot_bin.patch` |
| `80096374`, `80096388` | `Match_Prepare` | `jal CE_RemapRouteMarker`: route marker 19 -> 0, secret ids -> base character | `patches/random_rivals_secret.patch` |
| `800963BC` | `Match_Prepare` | node-9 secret from `0x8009EC70[route]` | `patches/random_rivals_secret.patch` |
| `80096434` | `Match_Prepare` | `jal CE_FridaCpuCostumeJump` (CPU costume helper) | `patches/experimental/frida_cpu/frida_cpu_bin.patch` |
| `8009650C..80096530`, `80099C34..80099C58`, `8009D904..8009D93C` | `Match_Prepare`, `VsMatch_LoadScene`, `Practice_LoadScene` | packed player byte = id + `costume << 5` (retail: +0x20 only for costume 1) | `patches/experimental/frida/frida_slot_bin.patch` |
| `80096564` | `Match_Prepare` | `jal CE_SelectedStage` (Practice/debug stage choice) | Ghidra edit (`patches/ghidra/edits.json`) |

## Where to start reading

For the rules of the battle itself (what a press is, how bars are judged and scored,
turns, attacks, Fever), read [BATTLE.md](BATTLE.md) first.

1. `GameFlow_Update` and `Match_Update` (`readable/game_flow/flow_pause_sound_gauge.c`,
   `hud_score_and_match_setup.c`) for the frame loop.
2. `Match_UpdateFrame` (`readable/game_flow/match_update_frame.c`) section by section,
   with the table above.
3. `Match_Prepare` for how opponent, stage and costumes are chosen, then
   `GameFlow_FinishMatch` for what happens after.
4. HUD: `Hud_DrawMatchOverlay` -> `Hud_DrawBothSides` -> score panels, pop-up words,
   lamp meter (`hud_*.c`).
