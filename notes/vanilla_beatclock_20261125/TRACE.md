# Vanilla USA beat clock: live check (2026-11-25)

Static map and readable source: [`STATIC_MAP.md`](STATIC_MAP.md), [`RUNTIME_CHECKS.md`](RUNTIME_CHECKS.md),
[`xa_beatclock_retail.c`](../../decomp/main_executable/readable/xa_beatclock_retail.c),
[`beat_engine_retail.c`](../../decomp/game_flow/readable/beat_engine_retail.c).

## Procedure

Same pinned disc, task emulator and driver as the render and lifecycle traces (MCP 2525, `roms/Bust A Groove 2
(USA).bin` MD5 a91343a9…1587). `runtime/trace_beatclock.py beat1`: cold boot, 1P, route-table fixture (first
opponent Shorty: stage 5, XA track 5 = BUST2_01.XA channel 5), Heat NORMAL, no input. Match 1 plays to its end;
the 1P loss gives the CONTINUE countdown, START → match 2; pause during the dance, hold > 3 s, try Triangle /
Circle / Square / Select, RETRY → match 3; then pause → QUIT. Execution breakpoints from RUNTIME_CHECKS.md log a
snapshot of the clock, beat/bar/judge variables, XA state and pause/retry flags at every hit
(`runtime/out/beat1/events.jsonl`); `runtime/analyze_beat.py` writes `out/beat1/SUMMARY.md`.

## Results

| Check | Static prediction (Shorty) | Live (match 1 / after CONTINUE / after RETRY) | |
|---|---|---|---|
| X1 Xa_Play | a0 = 5 = stage id 8008A308 | 5 / 5 / 5 | ✔ |
| X14 | CdlGetlocL only while waiting for the drive (8005F7C4 = 1) | 3 hits, all with wait = 1, clock 1, track 5 | ✔ |
| X3 tick 0 | clock 0 when the drive passes the file start | 0 / 0 / 0 | ✔ |
| X5 step 1→2 | clock 482 or 483 (BeatTimes[0]) | 482 / 482 / 482 | ✔ |
| X8 step 2→3 | clock 927 or 928, ahead index 16 | **929 / 930 / 930**, ahead 16 | 2-tick difference, unresolved |
| X9 first FinishBar | clock 577 or 578, bar 0 | 578 / 578 / 578 | ✔ |
| X9 cadence | once per bar | spacing 117-122 ticks; bars 0, 4, …, 300 | ✔ |
| X9 P2 | never for a CPU side | 0 hits in every match | ✔ |
| bars | 77 opened (X7), 76 judged: bar 304 never judged | 77 / 76 | ✔ |
| X11 step 3→4 | beat index 305, clock ≥ 9575 | clock 9577, beat 305 | ✔ |
| X12 length stop | clock ≥ 10200 by the length test (ra 80035B4C) | **10200** | ✔ |
| X13 match finished | after X12 | hit | ✔ |
| CONTINUE | 80096768 → 80096D70 → Xa_Stop → Chart_Load → prepare done; no scene load | C1 frame 14336, C2 14338, R2 14340, R4 14341, R6 14341; Scene_LoadStep request (80096574) 0 hits | ✔ |
| P1 pause | fade requested at 800974C0 during the dance | clock 1727, beat 42, bar 40, step 3 | ✔ |
| P2 while paused | beat, bar, step, judged unchanged; fade counts down; clock keeps rising | beat 42, bar 40, step 3 in all 9 samples; fade 47 → 5 → 0 | ✔ |
| P3 fade end | Xa_StopNow on the 61st update: track −1, clock 0 then rising | hit at clock 1849, then track −1 and the clock restarted from 0 (samples 1730 → 496) | ✔ |
| P4 other buttons | Triangle/Circle/Square/Select do nothing; no resume exists | pause 1, beat 42 unchanged after all four | ✔ |
| R1-R6 RETRY | 8009761C, then Xa_Stop, Chart_Load, prepare done; no scene load | R1 frame 17177 (pause 1), R2 17179, R4 17180, R6 17180; no Scene_LoadStep | ✔ |
| judgement resumes | bar 0 at BeatTimes[3] + 5 after the new tick 0 | 578 after every restart | ✔ |
| early RETRY (fade still running) | Xa_Stop at step 0 also cancels a running fade | not exercised: the Cross 0.3 s after pausing did not register; the run then quit | open |
| Practice replay | PR1-PR7 | not run | open |

Clock source: the VSync callback increments g_XaClock (8001ED48); every restart above re-zeroes it from Game Flow
(step 0) and the length test stops the song, never the CD. The pause freezes the beat engine (Match_UpdateFrame
returns early) while the clock and the fade keep running, so no resume is possible; RETRY/CONTINUE restart the song
from its first sector and judgement restarts at bar 0.

## Unresolved

- X8: step 2→3 observed 2 ticks later than predicted (929/930 vs 927/928). The ahead-index rule needs re-reading.
- Early RETRY during the fade, and Practice replay (PR1-PR7): not exercised live.
- The other STATIC_MAP §6 items (CdlGetlocL sector semantics, per-section scoring, Match_Prepare route head on
  Retry, 8005E6CC meaning) remain as listed there.
