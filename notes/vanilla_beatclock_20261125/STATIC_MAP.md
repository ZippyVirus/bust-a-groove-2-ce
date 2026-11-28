# Vanilla USA BAG2: XA music and the beat clock (static, 2026-11-25)

Retail only, read from untouched bytes; **nothing here was observed at run time** (`RUNTIME_CHECKS.md` lists
what to confirm). Readable C: `decomp/main_executable/readable/xa_beatclock_retail.c` (clock source, XA player)
and `decomp/game_flow/readable/beat_engine_retail.c` (song start, beats, judgement, pause, Retry, song end,
Fever, Practice replay). Proposed names: `annotations_proposed.json`.

## 0. Inputs

| Input | sha256 |
|---|---|
| `extracted/USA/SLUS_011.59` | `9b30dfd0b3a9c1caf30397d83ea718b2638931004dd12c1518aeaea68a5d22ab` |
| `extracted/USA/BUST2.BIN` | `e2d32cf59ea7b911d18ec945000f58378b01852ba89b90745dab34aeb1be0cf5` |
| entry 4 Game Flow, DBI_ entry | `2eef43bbc8144db2db8afac7280aeedf777f872d1e7544eb9ad5d10cbe2f13da` |
| entry 4 installed body (0xF73B bytes at 8008F6C0) | `31cc154083a65698beea50d2ac790dcb9aecf9a3f75d3052aa9ea26efdc70650` |
| entry 242 (Shorty stage package) / child 0 DBI_ | `0468265d..3980d` / `4f911a04..4854` |
| entry 242/0 installed body (0x91AB at 801DB1B8) | `072796043ebc87a13f107fd39d8b344f07ca4ab9d48a9aa20d75aab187838800` |
| `XA/BUST2_01.XA` .. `BUST2_04.XA` | in `static/xa_chart_facts.log` |

Entries 2, 3, 5, 6 were scanned for XA calls only (hashes in `static/extract.log`). Payloads are not kept in the
repository; regenerate with
`python notes/vanilla_lifecycle_20261125/static/extract.py <dir> 242`, then
`python -I static/xa_chart_facts.py <dir>`. Listings in `static/`: `exe_8003564C_xa.lst`,
`e4_800962F4_flow_pause_loopsfx.lst`, `e4_80098740_Match_StartMusic_waits.lst`,
`e4_800988CC_end_fever_reset_chart.lst`, `e4_8009A058_Match_UpdateFrame.lst`, `e4_8009D594_vs_practice.lst`
(made with `notes/vanilla_stage_render_20261125/static/rdis.py`; `static/rng.py` prints a range).

Ticks below are vertical blanks (60 per second, NTSC). With `g_VSyncInterval` 2 the dance runs at 30 game
frames per second, so `g_XaClock` normally rises by 2 per game frame.

## 1. The clock chain

```
boot   Xa_Init 8003564C: CdInit; CdSearchFile x4 -> g_XaFilePos 8008A338[4] (BUST2_01..04.XA CdlLOC)
                    |
setup  prepare step 0 (1P 8009649C / VS 80099BC8 / Practice 8009D890): Xa_Stop -> clock 0, track -1, cur/start -1
       g_XaWaitStart 8005F7C4 = 1  (800964B4 / 80099BE0 / 8009D8A8)
       prepare step 3: Chart_Load(stage kind) 8009999C -> g_BeatTimes 8005F7E0[0x1B0] = h0 + round(i*h1/h2)
                    |
start  step 0 Match_StartMusic 80098740, every frame:  g_XaClock = 0 (800987A0)
         first call: Xa_ApplyTrackVolume + Xa_Play(g_SceneStageId 8008A308, loop 0)   (800987B8, 800987C4)
                     -> CdlSetfilter(file 1, chan = track & 7), CdlSetmode 0xC8, CdlReadS(file start of track/8)
         each frame: GameFlow_Update -> Xa_Update(g_XaWaitStart = 1) -> Xa_PollPosition 800359F8
                     -> CdlGetlocL -> g_XaCurPos 8008A34C
         when g_XaStartSnapshot 8005F7D4 < g_XaCurPos: g_XaWaitStart = 0, g_FlowStep = 1, g_VSyncInterval = 2
                    |                                  (80098800..80098820)  == tick 0 of the song
clock  VSync interrupt Game_VSyncCallback 8001ED0C: Pad_Read; PadHistory_Record; g_XaClock++ (8001ED48)
       (registered 8001E8A8 with VSyncCallback 800403AC; never frozen, never re-synced to the CD)
                    |
beats  Match_UpdateFrame 8009A058, once per game frame, after the step handler, only for steps 2, 3, 7 and
       g_BeatIndex <= total:
         on-time:  g_XaClock >= g_BeatTimes[g_BeatIndex] && g_XaWaitStart == 0 -> g_BeatIndex++ (8009A2C0)
                   old index % 4 == 0 -> bar start: g_BarBeat, g_BarStartFrame, g_BarFrames, g_BarJudgeOffset,
                   g_BarJudged = 0 (8009A308)
         early:    g_XaClock + 4 >= g_BeatTimes[g_BeatAheadIndex] -> g_BeatAheadIndex++ (8009A38C), sections
         8.8 beat position g_BeatPosition 8005FBB4 (8009AB30)
                    |
judge  steps 2/3 only (step 7 jumps over at 8009AB38):
         pad window end s1 = BeatTimes[bar+3] - Good (or bar+7)    PadJudge_ReadBar 8009AC6C/8009ACA4 (humans)
         g_FlowStep < 4 && !g_BarJudged && g_XaClock >= BeatTimes[bar+3] + Good (Good = 5)
           -> PadJudge_FinishBar 8009ADA4/8009ADBC, g_BarJudged = 1 (8009AF04), g_JudgeTick = 1 (8009AF08)
         Perfect = |offset| <= 1, miss = |offset| > 5 (windows set by Chart_Load 80099ADC/80099AEC)
                    |
end    step 3 -> 4 when g_BeatIndex > total (Match_WaitBeatPassed 800988C0); the XA outro plays on until
       Xa_Update: g_XaClock/60 >= g_XaTrackSeconds[track] (80035AF8..80035B14) -> Xa_StopNow (80035B44)
       step 5 waits g_XaTrackPlaying == -1 (80098F18) -> g_MatchFinished = 1 (80098F28)
```

Step names (g_FlowStep 8005E7BC, table 8008F7D4): 0 START_MUSIC 80098740, 1 WAIT_FIRST_BEAT 80098834,
2 INTRO_BEATS 80098864, 3 DANCE 80098894, 4 SONG_END 800988CC, 5 WAIT_IDLE 80098F04, 6 FEVER_BEGIN 8009901C,
7 FEVER 80099190, 8 CONTINUE (Match_Update 800966D0..), 9 EXIT 80099270.

## 2. Who writes the clock and XA state (exe + entries 2..6 scanned, `xref.py 8008A328 8008A368`)

| Variable | Writers (instruction) | Readers that matter |
|---|---|---|
| g_XaClock 8008A354 | **+1** 8001ED48 (VSync IRQ); **0**: Xa_Stop 80035730, Xa_Play 80035888, Xa_StopNow 80035914, Match_StartMusic 800987A0, FeverTime_Begin sub 2 80099130, PracticeResult_StartReplayMusic 8009DD18, ending e3 80092B60 | Xa_Update 80035ADC; beat code 8009A290, 8009A35C, 8009AA6C..8009AA8C, 8009AC34, 8009AD80; WaitIntroTime 80098840; Fever 80099204; READY/GO 8009C91C; Practice record 8009E6F0, replay 8009E49C; PadJudge 80011728, 80011C6C, 80011F10 |
| g_XaTrackPlaying 8008A350 | Xa_Stop 80035714 (-1), Xa_Play 80035850, Xa_StopNow 8003590C (-1), Xa_Update loop 80035B30 (-1) | Match_StartMusic 80098798, WaitIdle 80098F0C, Fever 8009906C/80099244, replay 8009DD10/8009DDAC |
| g_XaCurPos 8008A34C | Xa_Stop 8003574C (-1), Xa_Play 8003589C (= start), Xa_PollPosition 80035A20 (-1 idle) / 80035A68 | start detection 800987E8, 80099128, 8009DD74 |
| g_XaStartPos 8008A358 | Xa_Stop 80035738 (-1), Xa_Play 80035874/80035898 | copied to g_XaStartSnapshot 800987D0, 80099108, 8009DD58 |
| g_XaFlags 8008A348 | Xa_Stop 8003571C, Xa_Play 80035854 (loop & 1), Xa_StopNow 8003591C (0), Xa_RequestFade 80035AA4 (\|= 2) | Xa_Update 80035B1C, 80035B4C |
| g_XaWaitStart 8005F7C4 | 1: prepare step 0 800964B4 / 80099BE0 / 8009D8A8, Fever 80099100, replay 8009DD3C, demo exe 8001E224; 0: GameFlow_Init 80097304, VsMatch_Init 8009D7EC, Practice_Init 8009E8E4, Match_StartMusic 80098800, Fever 80099148, replay 8009DD8C, demo exe 8001E7E4 | Xa_Update arg (80096E08, 8009D660, 8009E5DC, exe 8001E710); beat gate 8009A2A8; Practice record 8009E6A4 |

## 3. Song -> XA mapping (retail)

`Xa_Play(track)`: file = `track / 8` -> `BUST2_0(file+1).XA` (CdlLOC from `Xa_Init`), channel = `track & 7`,
CdlSetfilter file byte 1, mode 0xC8, refused when `track >= 32` (80035774) or a track is playing. Each read
starts at the file's first sector; the channel filter selects the song. The `BUST2E01..E24.XA` files are not
opened by the retail executable (only the four names at 80056B78 are searched).

| Caller | Track |
|---|---|
| 1P / VS match (800987C4) | `g_SceneStageId` 8008A308 = `g_StageId` 8005FB56 (80096578, 80099CA0) |
| Practice match and replay (800987C4, 8009DD4C) | 8008A308 = stage, or `80052E14[stage-12]` = 5, 2, 10, 7 for stages 12..15 (8009D95C..8009D980) |
| Fever (800990F4) | 28 = BUST2_04 channel 4, 43 s |
| Attract demo (exe 8001E2D0 sets 8008A308) | stage id |
| Select / Title / Options / ending / Dance View (e5 8009296C, e2 80092630/8009305C/8009309C/800988FC, e3 80092B1C, e6 8009212C) | not traced here |

Stage 5 (Shorty, chart kind 5) -> track 5 = BUST2_01.XA channel 5, play length 170 s (10200 ticks); the channel
holds about 176 s of audio. Every listed length is 4..12 s shorter than its channel (`static/xa_chart_facts.log`),
so the drive is paused by the length test, not by the end-of-file bit.

## 4. State table per transition

"Reset" = written at that transition (instruction); "persists" = deliberately not touched.

### 4.1 Pause (Pause_CheckOpen 8009747C; 1P: steps 0..3 and no challenger; VS: steps 0..3 after the song
started; Practice: any step after the song started)

| Reset / changed | Instruction |
|---|---|
| XA fade requested, 60 Xa_Update calls (~2 s at 30 fps), then Xa_StopNow: CdlMute, CdlPause, g_XaTrackPlaying = -1, g_XaClock = 0, g_XaFlags = 0, volume restored | 800974C0 -> 80035B78 |
| all SFX stopped, pause sound 0x10B | 800974C8, 800974DC |
| g_BeatTick, g_BeatAheadTick, g_JudgeTick, g_BarTick = 0 | 800974EC..80097504 |
| g_FlowSubStep = 0 (menu timer), g_PauseActive = 1, g_PauseChoice = 0 | 8009750C..80097518 |

Persists while paused: g_FlowStep, g_BeatIndex, g_BeatAheadIndex, g_BarBeat, g_BarJudged, scores, section state
(Match_UpdateFrame returns at 8009A0A8 before any of it runs). **g_XaClock keeps counting** (VSync IRQ); it is
zeroed once by the fade's Xa_StopNow and then counts again. Nobody reads it until the next song start.

### 4.2 Resume

**There is no resume.** Pause_UpdateMenu reads only Up 0x1000, Down 0x4000 and Cross/Start 0x840 (80097570..
800975D8) and offers RETRY (choice 0) or QUIT (choice 1). The song was faded out and the drive paused, and no
code path restarts XA mid-song or re-syncs the clock to a CD position. (Confirmed statically.)

### 4.3 Pause -> RETRY (8009761C), CONTINUE (80096768 -> FinishMatch 80096D70), Practice result RETRY (8009E264)

| Order | Reset | Instruction |
|---|---|---|
| confirm | Sfx_StopAll, Sfx 0x17, g_RetryRequested = 1 | 800975F8, 8009760C, 80097620 |
| confirm | Match_ReplayReset: dancers, char init, camera, stage record, stage init callback; g_VSyncInterval = 0; g_MatchMusicStarted = 0 | 80031E70; 8003226C; 80032270 |
| confirm | g_FlowPhase = g_FlowStep = g_FlowSubStep = 0 | 8009768C..80097694 |
| prepare head | g_FlowSubStep == 0, so the route head 80096320..80096444 runs again (opponent/stage from the route, then g_FlowSubStep = 1); it does not write 8008A308 | 80096318, 80096444 |
| prepare step 0 | Xa_Stop: CdlMute + CdlPause, track -1, flags 0 (a fade still running is cancelled), channel 0, clock 0, start/cur pos -1, CdlMute | 8009649C -> 800356F8 |
| prepare step 0 | g_XaWaitStart = 1; g_RetryRequested -> g_FlowStep = 3 (no Sfx_StopAll, no scene load) | 800964B4, 800964B8..800964C0 |
| prepare step 3 | 8008EE78 = 0, g_MatchMusicStarted = 0, g_VSyncInterval = 0 | 800965A0..800965B0 |
| prepare step 3 | Chart_Load: g_BeatTimes, all beat/bar/section variables 0, g_JudgeWindowPerfect = 1, Good = 5, ticks 0 | 80096604 -> 8009999C (80099A34..80099B50) |
| prepare step 3 | Match_ResetState: g_PauseActive = 0, g_QueuedBeatSound = -1, g_MatchFinished = 0, Fever flags 0, scores 8005FBE8[2] = 0, side records 8005FC18 reset, winner 0, PadJudge_ResetSides | 80096630 -> 80099748 (800997E0, 800997E8, 8009980C, 80099844, 80099960) |
| prepare step 3 | g_RetryRequested = 0, g_FlowPhase = 1, step 0 | 80096668..80096680 |
| Practice only | record count +0x800 = 0 (Practice_LoadScene step 3) | 8009DA1C |

Persists: g_SceneStageId 8008A308 (the song: only Match_Prepare step 1 writes it, and Retry skips step 1, so
the same track restarts from its first sector even if the route head rewrote g_StageId), every loaded overlay, model
and the stage heap (match_lifecycle_retail.c), campaign route and score, g_XaFilePos, g_XaMasterVolume, the pad
history ring 8005FDB8 / index 800606F8 (sampled continuously by the VSync IRQ).
VS RETRY is identical through VsMatch_LoadScene (Xa_Stop 80099BC8, g_XaWaitStart 80099BE0, retry 80099BD4,
Chart_Load 80099D2C, Match_ResetState 80099D58).

### 4.4 Song end (1P / VS / Practice)

| When | What | Instruction |
|---|---|---|
| g_XaClock >= BeatTimes[total] | g_BeatIndex = total + 1; a bar opens at old index = total (g_BarJudged = 0) | 8009A2C0, 8009A308 |
| next frame | step 3 -> 4, g_FlowSubStep = 0; beat path skipped from now on; FramesSince* and section bytes zeroed each frame | 800988B8/800988C0; 8009A248; 8009C614..8009C640 |
| step 4 | winner from g_Score when both dancers idle | 80098A00..80098A2C |
| step 4 -> 5 | Match_UpdateFrame inline | 8009CF10 (Practice 8009CE58) |
| clock/60 >= length | Xa_StopNow: track -1, clock 0 | 80035B44 |
| step 5 | g_MatchFinished = 1 once track == -1; then step 6 (Fever) / 8 (1P loss) / 9 | 80098F28; 80098FBC / 80099000 / 80099004 |
| Fever | Xa_Play(28); g_XaWaitStart = 1; clock zeroed until the CD moves; Chart_Load(12) resets the beat engine; step 7 runs beats without pad judge | 800990F4, 80099100, 80099130, 80099150, 8009AB38 |
| Practice | !paused and g_MatchFinished -> replay cursor 0, phase 2 | 8009E844..8009E878 |

### 4.5 Practice replay (PracticeResult, g_FlowPhase 2)

| Step | Behaviour | Instruction |
|---|---|---|
| 0 | g_XaClock = 0 every frame; Xa_Play(8008A308, 0), g_XaWaitStart = 1; when the CD moves: g_XaWaitStart = 0, step 1 | 8009DD18, 8009DD3C..8009DD4C, 8009DD8C/8009DD94 |
| 1 | one record entry per frame whose tick <= g_XaClock is replayed on the active dancer | 8009E478..8009E4BC, 80027B10 at 8009E4F8 |
| 1 | song stopped by length -> cursor 0, step 0 (the replay loops) | 8009DDC4/8009DDC8 |

No Match_UpdateFrame call in phase 2: no beat advance, no judgement, no pause (Pause_CheckOpen is only called
from phase 1). Recording (phase 1, 8009E6A4..8009E754) stores `{u16 g_XaClock, s16 move, u32 arg}` per move
request, only after g_XaWaitStart is 0, so record ticks and replay ticks share the same origin (first CD movement).

## 5. Where judgement resumes

| After | First judged bar | Condition at 8009AD34..8009AD8C |
|---|---|---|
| match start, RETRY, CONTINUE, Practice RETRY | bar 0 (beats 0..3) | g_FlowStep in {2,3}, !g_BarJudged, g_XaClock >= BeatTimes[3] + 5. Shorty: tick 577 after the CD was seen moving; FinishBar at 8009ADA4 |
| pause | never in that song (only RETRY/QUIT) | - |
| song end | never (step >= 4) | - |
| Fever | no pad judgement in step 7 (8009AB38) | - |
| Practice replay | none (no Match_UpdateFrame) | - |

Pad reading (PadJudge_ReadBar 8009AC6C/8009ACA4) starts on the same frame as the first beat: step 1 -> 2 at
g_XaClock >= h0 (80098848), then in that frame g_BeatIndex 0 -> 1 and bar 0 opens. The intro section (Shorty:
type 0, 16 beats) is read and judged like any bar; whether type-0 bars score is decided in the result code
(8009AF0C..) and was not traced.

## 6. Unresolved

1. Exactly which sector CdlGetlocL reports right after CdlReadS with the channel filter (the first sector of
   the file, or of the channel), hence the delay between Xa_Play and tick 0. Runtime: log 8008A358 and 8008A34C
   at the step 0 -> 1 write 80098818 (RUNTIME_CHECKS X3).
2. Whether CdControlB(CdlGetlocL) at 80035A34 can return 0 (refused) and leave g_XaGetlocResult stale for
   several frames; the code ignores the return value.
3. Scoring of bars per section type (g_SectionTurn tests at 8009B1F0, 8009B498, 8009B4F8) and the per-side
   result code 8009AF0C..8009C5F4 (in readable/game_flow/match_update_frame.c, CE bytes; not re-read here).
4. The Match_StartMusic 120-tick fallback (80098764) starts drawing but keeps step 0 and the clock at 0; what the
   player sees when the CD never moves was not traced.
5. g_BeatPosition with g_BeatAheadIndex = 0 divides by BeatTimes[0] - halfword 8005F7DE (below the table).
6. 8005E6CC as the VSync interval is Likely (Game_Main 8001EA30 passes it to VSync); not checked how Frame_Begin
   turns 8005E6BC into g_FrameStep.
7. Section-word side effects 8009A3AC..8009AA40 and MatchEnd_DecideWinner sub-steps 1..5 (table 8008F7A4) were
   summarised, not decompiled.
8. The attract demo driver in the exe (8001E1xx..8001E7xx) uses the same flags, Chart_Load and Xa_Update; not
   traced. Other screens' XA use (select, title, options, ending, Dance View) not traced.
9. The 1P "skip on START" path when 801CC4D4 is set (80096EAC..80096F4C, g_FlowPhase 2 with 8005FB89 = side+1)
   bypasses song end; role of 801CC4D4 (annotation g_StageSkipEnabled) not re-checked here.
10. CdMix 8004431C is a shared stub (CdMix or DsMix per the signature table).
11. Match_Prepare's route head (80096320..80096444) re-runs on every Retry because g_FlowSubStep is 0; whether it
    can pick a different stage or opponent for the same node (randomness) was not re-read. The song cannot change
    (8008A308 is not rewritten), but the stage/opponent globals could diverge from the loaded scene.
