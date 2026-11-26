# Runtime checks for the static beat-clock map (retail USA, cold boot)

What to log on a cold-booted, untouched USA disc in DuckStation, and what `STATIC_MAP.md` predicts. Game Flow PCs
(8008F6C0..) are valid only while entry 4 is installed: check that the word at 8009A058 is `0x3C028006` and the
word at 80098740 is `0x3C058006` before arming them. Suggested run: 1P on Shorty's stage (stage 5, chart kind 5,
track 5), let one match play to the end; second match: pause during the dance, wait > 3 s, RETRY; third: pause
and RETRY within 1 s (fade still running); then a Practice session (play, watch the replay loop once, RETRY);
optionally VS for the pause gate.

Static numbers for Shorty (from `static/xa_chart_facts.log`): BeatTimes[0..4] = 482 512 542 572 602, BeatTimes[15]
= 931, BeatTimes[303] = 9545, BeatTimes[304] = 9575; total beats 304, intro beats 16; play length 170 s = 10200
ticks. A "tick" is one vertical blank. During the dance `g_VSyncInterval` is 2, so expect the clock to step by 2
per game frame and every "clock >= X" event to fire with lateness 0 or 1 tick.

## Sample every game frame

Take one sample per game frame at an execute breakpoint on 80096E04 (GameFlow_Update entry; VsMatch_Update
8009D65C, Practice_Update 8009E5D0) before Xa_Update runs, plus a second sample at 8009A188 when you need
post-step-handler values.

| Address | Size | Name | Notes |
|---|---|---|---|
| 8008A354 | s32 | g_XaClock | +1 per vblank, zeroed only at the writers in STATIC_MAP s2 |
| 8005E7B0 | u32 | g_VblankCount | +1 per vblank, Game_Main zeroes it; gives wall time between samples |
| 8006EE8C | s32 | g_FrameStep | expect 2 during the dance |
| 8005E6CC | s32 | g_VSyncInterval | 0 at setup, 2 from song start |
| 8008A350 | s16 | g_XaTrackPlaying | 5 while Shorty's song streams, -1 idle |
| 8008A34C / 8008A358 | u32 | g_XaCurPos / g_XaStartPos | packed BCD mm:ss:ff |
| 8008A348 | u16 | g_XaFlags | bit0 loop, bit1 fade |
| 8008A331 / 8008A330 / 8008A35C | u8 | fade left / fade length / track volume | |
| 8005F7C4 | s32 | g_XaWaitStart | 1 between song request and first CD movement |
| 8005F7D4 | u32 | g_XaStartSnapshot | |
| 8005F7C8 | u8 | g_MatchMusicStarted | |
| 8005E7B8 / 8005E7BC / 8005E7C0 | s32 | g_FlowPhase / g_FlowStep / g_FlowSubStep | |
| 8005F7C0 | s16 | g_BeatIndex | |
| 8005FBDA | s16 | g_BeatAheadIndex | |
| 8005FB74 | s16 | g_BarBeat | |
| 8005FC0E | u16 | g_BarStartFrame | |
| 8005FC01 / 8005FBC8 / 8005FB40 / 8005FBC9 | u8 | g_BarJudged / g_JudgeTick / g_BeatTick / g_BarTick | |
| 8005FB4B / 8005FBF1 | s8 | perfect / good window | 1 / 5 after every Chart_Load |
| 8005FBB4 | s32 | g_BeatPosition | 8.8: (ahead index << 8) + fraction |
| 8005FC07 / 8005FC08 / 8005FC92 | s8 | g_PauseActive / g_PauseChoice / g_RetryRequested | |
| 8005FC02 | u8 | g_MatchFinished | |
| 801CC500 -> +0x800 / +0x804 | s32 | Practice record count / replay cursor | Practice only |

## Execute breakpoints

| # | PC | Expect |
|---|---|---|
| X1 | 80035760 (Xa_Play) | from 800987C4 (ra 800987CC): a0 = 5 (= byte 8008A308), a1 = 0. After return: v0 = 0, 8008A350 = 5, 8008A35D = 5, 8008A348 = 0, 8008A354 = 0, 8008A358 = 8008A34C = (b0<<16)+(b1<<8)+b2 of the 4 bytes at 8008A338 (BUST2_01.XA) |
| X2 | 8003582C (CdlReadS) | a0 = 0x1B, a1 = 8008A338; loops here only while CdControlB returns 0 |
| X3 | 80098818 (step 0 -> 1) | 8008A34C > 8005F7D4 (unsigned); 8008A354 = 0 (rarely 1); 8005F7C4 = 0 just stored. **Log** the vblanks (8005E7B0) and game frames between X1 and X3 and the value of 8008A34C - 8008A358 (Unresolved 1) |
| X4 | 8001ED48 (clock ++) | fires 60 times per emulated second, also during pause, loading and menus (sample its rate once; do not keep it armed) |
| X5 | 80098858 (step 1 -> 2) | 8008A354 >= 482 (Shorty), 482 or 483 |
| X6 | 8009A2C0 (g_BeatIndex++) | first hit: t3 (old index) = 0, step 2, clock - BeatTimes[old] in {0, 1}; then one hit per beat, never two in one frame; old = 15 near clock 931; last hit in the song old = 304 at clock 9575/9576; no hits while 8005F7C4 = 1 or paused |
| X7 | 8009A308 (bar start, g_BarJudged = 0) | only when old % 4 == 0; 8005FC0E becomes BeatTimes[old] |
| X8 | 80098888 (step 2 -> 3) | 8005FBDA = 16, clock 927 or 928 |
| X9 | 8009ADA4 / 8009ADBC (PadJudge_FinishBar P1 / P2) | only for human sides (1P: P1 when 8005FBB8 = 0); first hit: 8005FB74 = 0, clock = 577 or 578 (= BeatTimes[3] + 5); afterwards once per bar at BeatTimes[bar+3] + 5 (+0/1); never in steps 0, 1, >= 4 or 7 |
| X10 | 8009AF04 | 8005FC01 0 -> 1, 8005FBC8 = 1 in the same frame |
| X11 | 800988C0 (step 3 -> 4) | 8005F7C0 = 305, clock >= 9575; X9 never hits for bar 304 |
| X12 | 80035B44 (Xa_StopNow by length) | ra 80035B4C, 8008A350 = 5, clock >= 10200 (about 625 ticks after X11); afterwards 8008A350 = -1, clock restarts from 0 |
| X13 | 80098F28 (g_MatchFinished = 1) | first frame after X12 that reaches step 5 |
| X14 | 80035A34 (CdlGetlocL) | only while 8005F7C4 = 1 (song start, Fever start, replay start); never during the dance |

## Pause -> (no) resume

| # | Check | Expect |
|---|---|---|
| P1 | 800974C0 (Xa_RequestFade(0x3C) in Pause_CheckOpen) | step 0..3 in 1P/VS; record step, 8005F7C0, 8005FB74, 8005FC01, clock |
| P2 | per-frame samples while paused | 8005F7C0, 8005FBDA, 8005FB74, 8005FC01, 8005E7BC unchanged; 8008A331 counts 60 -> 0 one per game frame; clock keeps rising ~2 per frame |
| P3 | 80035B78 (fade-end Xa_StopNow) | on the 61st Xa_Update call after P1; then 8008A350 = -1, 8008A348 = 0, clock 0 and rising again; CdMix re-applied with 8008A35C (80035918) |
| P4 | press Triangle / Circle / Square / Select in the pause menu | nothing happens (only Up, Down, Cross/Start are read); there is no way back into the song |
| P5 | breakpoint 80098740 while paused | never hit (Match_UpdateFrame returns at 8009A0A8) |
| P6 | 1P with step >= 4 (outro) press START | Pause_CheckOpen not called (80097208 path); in Practice it is (8009E69C) |

## Pause -> RETRY (also CONTINUE and Practice result RETRY)

Expected order, with the frame it happens in (F0 = confirm frame):

| # | Frame | PC | Expect |
|---|---|---|---|
| R1 | F0 | 80097620 / 8009761C | g_RetryRequested = 1; Match_ReplayReset called; afterwards 8005E6CC = 0, 8005F7C8 = 0, 8005E7B8 = 8005E7BC = 8005E7C0 = 0; 8005FC07 still 1 |
| R2 | F1 | 8009649C (Xa_Stop) | after return: 8008A350 = -1, 8008A354 = 0, 8008A348 = 0 (also when the fade was still running: early-RETRY case), 8008A34C = 8008A358 = 0xFFFFFFFF |
| R3 | F1 | 800964B8 | taken (step = 3); 800964C4 (Sfx_StopAll) and 80096574 (Scene_LoadStep) NOT hit |
| R4 | F2 | 80096604 (Chart_Load) | a0 = 5; after return BeatTimes 8005F7E0.. identical to the first match, 8005F7C0 = 8005FBDA = 8005FB74 = 0, 8005FC01 = 0, 8005FB4B = 1, 8005FBF1 = 5 |
| R5 | F2 | 800997E0 / 8009980C | 8005FC07 = 0, 8005FC02 = 0; scores 8005FBE8/8005FBEC = 0 |
| R6 | F2 | 80096680 | 8005E7B8 = 1, 8005E7BC = 0, 8005FC92 = 0 |
| R7 | F3.. | X1 .. X9 | X1 again with a0 = 5 (same song from its first sector); X3; first FinishBar again at clock 577/578 after the new tick 0 |
| R8 | - | 8009A2C0 between R1 and X3 | no hits |

CONTINUE: lose a 1P match, press START during the countdown: 80096768 (g_RetryRequested = 1), then 80096D70
(Match_ReplayReset) in phase 2, then R2..R7. Practice result RETRY: 8009E268 / 8009E264, then Practice_LoadScene
8009D890 (Xa_Stop, the replay song stops at once), 8009DA1C (record count 0), 8009DA70 (Chart_Load), then R7.

## Song end

| # | Check | Expect |
|---|---|---|
| E1 | X11 then per-frame samples | step 4; 8005FB5E = 8005FC7E = 0 every frame; 8005F7C0 stays 305; X6 and X9 silent |
| E2 | X12 | XA stopped by the length test, not by an end-of-file sector (~10200 ticks; the channel has ~176 s) |
| E3 | 80098F18..80098F28 | step 5 waits until 8008A350 = -1, then 8005FC02 = 1 |
| E4 | branch | 1P win -> step 9 (80099004) -> phase 2; 1P loss -> step 8 (80099000) and the CONTINUE countdown; Fever if 8005FBB0 != 0 -> step 6 |
| E5 | Fever (if reached) | 800990F4 Xa_Play a0 = 28; 80099130 zeroes the clock until the CD moves; 80099150 Chart_Load a0 = 12; then X6 hits with step 7 from clock 98, X9 never in step 7; 80099220 Xa_RequestFade(0x50) |

## Practice replay

| # | Check | Expect |
|---|---|---|
| PR1 | 8009E6FC during the dance | entries written only when 8005F7C4 = 0; entry tick = clock at that frame; count +0x800 rises by one per move request |
| PR2 | 8009E858 | entered when 8005FC02 = 1 and not paused; +0x804 = 0; 8005E7B8 = 2 |
| PR3 | 8009DD4C (Xa_Play) | a0 = 8008A308 (5 for Shorty; for stages 12..15 the remapped 5/2/10/7), 8005F7C4 = 1 |
| PR4 | 8009DD94 | step 1 when 8008A34C > 8005F7D4; clock was 0 until then |
| PR5 | 8009E4BC (cursor++) | at most one per frame; record[cursor].tick <= clock at every hit; ticks replayed in the same order and with the same spacing as PR1 (lateness 0/1 tick unless two entries fall in one frame, then one frame later each) |
| PR6 | 8009DDC8 | after ~10200 ticks the song stops, cursor 0, step 0 -> PR3 again (loop) |
| PR7 | 8009A058 during phase 2 | never hit: no beat advance, no judgement |

## VS and challenger

| # | Check | Expect |
|---|---|---|
| V1 | 8009D718 | Pause_CheckOpen only after 8005F7C8 = 1 and step < 4 |
| V2 | 800971F4 (1P, second pad START, stage kind != 11) | Xa_RequestFade(0x43), 8005FB71 = 1; no pause opens that frame |
