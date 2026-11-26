# Vanilla USA campaign clear → ending → Title: live check (2026-11-25)

Static map and readable source: [`STATIC_MAP.md`](STATIC_MAP.md), [`RUNTIME_CHECKS.md`](RUNTIME_CHECKS.md),
[`ending_flow_retail.c`](../../decomp/main_executable/readable/ending_flow_retail.c),
[`ending_host_retail.c`](../../decomp/endings/readable/ending_host_retail.c). "Stage Play" is this project's name
for entry 3 (the post-clear stage-12 dance with the credits); retail has no such string.

## Procedure

Same pinned disc, task emulator and driver as the other passes (MCP 2525). `runtime/trace_ending.py end1`: cold
boot, 1P, Heat NORMAL, no input. This run's route was 2 (rand), first opponent Hiro (stage 8). **Fixture B (data
only):** at GameFlow_FinishMatch entry 80096A94 after the first match, node 8005FC7C = 7, winner 8005FB89 =
active side + 1, challenger 8005FB71 = 0, card byte 8004F6D0 = 0 (no card I/O); it stands in for winning node 7
(Robo-Z). Entry-3 breakpoints were armed only once entry 3 was installed (the same PCs are Game Flow code before).
The START skip after the first event did not register, so the ending ran to its natural end (which also covers
E15); at the exit routine the score 8005FBA4 is 0, so the exit goes to Title.

## Results (frames are emulator frames of this run)

| Check | Static prediction | Live | |
|---|---|---|---|
| E1 (80096BB0) | final-win branch: node 7, winner = active + 1 | frame 12940: node 7, winner 1, active 0 | ✔ |
| E2 (80096DF0) | state 32; queue 80060A40/44/48 = 0x21 / 0x1A / 3 | state 32; queue 21 / 1A / 03 | ✔ |
| E3/E4 | with 8004F6D0 = 0 state 32 runs phases 0, 1, 100 (3 frames), no card I/O, then (33, mode 3, next 26) | by frame 12968 (28 frames later, polled) state 33, mode 3, next 26; card byte 0; phases not logged (breakpoints armed after state 32 began) | ✔ (phases not observed) |
| E5/E8 | entry 3 → 801EAF58 → 8008F6C0, header +4 0xAC71, +8 0x12FB73 | install frame 12988, header `DBI_ 71AC0000 73FB1200` | ✔ |
| E6/E7 | state 26: entry 8 → 8009C7A8; state 27 reads 93, 320, 245, 338 → 8009C7A8 and 321 → 80113A44 | 8 → 8009C7A8 (state 26); 93 → 8009C7A8, 320 → 8009C7A8, 245 → 8009C7A8, 338 → 8009C7A8, 321 → 80113A44 (state 27), in that order | ✔ |
| E8 slot installs | 801CC510 (winner), 801D3B64 (host, +4 0x578C, +8 0x53), 801DB1B8 (stage 12, +4 0xDCF3, +8 0x675) | 801CC510 (Heat, `404E0000 FE150000`), 801D3B64 (`8C570000 53000000`), 801DB1B8 (`F3DC0000 75060000`) | ✔ |
| E9 | g_StageInit[12] 801DDFF0 with the record in the ending's stage heap (8018ACE0..), kind 12; host g_CharInit 801D6958 | 801DDFF0: g_StageObject **801A3EF4**, kind 12; 801D6958 a0 8014A270 (both frame 13322) | ✔ |
| E10 | load-complete frame: Ending_PrepareScene, winner handler, entry 246 (two TIMs) via Archive_LoadEntry with a1 on the stack | 80092878 (timer 0), 800928A4, entry 246 (4,336 B) → **801EAEB8** (frame 13322) | ✔ (handler target not readable at the jalr: load delay) |
| E11 | first director event 80092994: record 801D9214, timer 0, kind 4; same frame stage commands 4, 14, 15 (22), three cmd-12s | frame 13333: records 801D9214, 801D921C, … 801D924C all at timer 0, kind 4; stage commands 4, 14, 15; cmd-12 hit three times | ✔ (22 not seen within the logged hits) |
| E12 | Xa_Play(0x1F, 0) in the E11 frame | frame 13333, a0 31, a1 0, timer 0 | ✔ |
| E15 | end at timer 10320 (command 25) | 8009242C at timer **10325** (frame 23698; the timer steps by 2 per frame) | ✔ |
| E16 | exit 80095258 → state 33, mode 4, next 6 (score ≤ ranking floor) → entry 2 → Title | frame 23990 exit; 23992 state 33 mode 4 next 6; entry 2 → 8008F6C0 (frame 24043); state 6 at 24054 | ✔ |
| E17 | stage-12 and host overlays, ending variables and g_StageObject stay in RAM after the exit | g_StageObject still 801A3EF4; stage-12 slot and host slot still hold their overlays | ✔ |

So the campaign-clear path is: Game Flow final win → state 32 (save step, skipped here) → state 33 loads entry 3 →
state 26 sets game type 5, winner on P1, host 0x12 on P2, stage 12 → state 27 loads 93/320/245/338/321 into the
same three slots the match used → load-complete frame runs the host director's first record (kind 4, timer 0)
and starts XA 0x1F → credits until timer 10320 → outro → state 33, entry 2 → Title, leaving the ending overlays
resident but unreferenced. Callbacks: g_StageInit/Update/PreDraw/PostDraw[12] point into the stage-12 overlay,
valid from its install (frame 13211) until the next stage install; the host's g_CharSetup/Init[37] likewise for
the P2 slot (installed frame 13151).

## Unresolved

- State 32's phases (E3) were not observed (armed late); the card path (8004F6D0 = 1) was not run.
- START skip (pad of side 8005FBB8) did not register in this run; not investigated.
- Stage command 22 and the per-character handler routines (STATIC_MAP §Unresolved), VRAM/SPU destinations for
  game type 5 (E18), the slot-4 ring bound (E19).
- Fixture B stands in for the Robo-Z node-7 win; a natural 8-match clear was not played.
