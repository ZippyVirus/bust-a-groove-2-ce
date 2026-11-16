# Stage-kind-11 test sites: can the rider rules be redirected to stage 25?

Static read only (2026-11-14): retail USA `SLUS_011.59` and `BUST2.BIN`, no Ghidra, no emulator, no build.
Tool: `notes/robo_giant_20261114/scan_stage11_sites.py` (capstone; `python scan_stage11_sites.py` prints every
site, `--json f` writes them, `--arms "row93 "` prints both arms of every side compare in one overlay).
**C** = Confirmed (read in the listing), **L** = Likely. Companion note: `STAGE11_SIDE.md`.

## Method and limits

A kind-11 test = `lw rP, -0x5D38(r0x8009)` (g_StageObject 8008A2C8) → `lbu/lb rK, 0(rP)` → `beq/bne rK, r11`.
From every such `lw` the tool walks both branch successors (delay slots executed, `jal` clobbers caller-saved
registers, stops at `jr ra`), so it sees every reachable reuse of `rP` or `rK`. The kind-11 branch (45
instructions deep) is checked for 801EA08C reads, `jal` or data references into the stage-overlay window
801DB1B8..801EC000, `lw +0xA4` (stage camera paths), `jalr`, magic divisors and shifts.
Checks: every one of the 28 exe, 2 Game Flow and 132 dancer-overlay g_Stage11Side reads (P1+P2) falls in a
detected kind-11 branch, except three that run unconditionally (Comet 801CF4F0, Sushi Boy 801CF948,
Heat 801CD528; listed below) **C**. Limits: the 11 can sit in a register set outside the 40-word look-back
(two such tests reported as `K==reg?`, both checked by hand below); the "uses" lists are path-bounded, not a
full liveness proof; a `jal` with the pointer still in an a-register is listed but not treated as a use.

Row → character (first body word = 9 + id on P1, 28 + id on P2; names from tools/bag2_moves.py) **C**:
87 Bi-O, 89 Capoeira, 91 Comet, 93 Heat, 95 Hiro, 97 Kelly, 99 Kitty-N, 101 Pander, 103 Robo-Z Gold,
105 Shorty, 107 Strike, 109 Tsutomu, 111 Chichi & Sally, 113 Columbo, 115 Hustle Kong, 117 McLoad,
119 Michael Doi, 121 Sushi Boy (odd row P1 body at 801CC510, even row P2 at 801D3B64). Rows 159..194 hold
byte-identical DBI_ children (costume 2) **C**, so they are the same sites. Each P2 overlay has the same sites
as its P1 (same counts and groups, relinked addresses; the tool prints both).

## Counts

| Code | tests | (a) swap the `lw` | (b) other small patch | (c) do not redirect |
|---|---|---|---|---|
| Executable | 43 | 15 | 0 | 28 |
| Game Flow (row 4) | 7 | 3 | 4 | 0 (but see below) |
| Dancer overlays, P1 (18 rows) | 109 | 68 | 9 | 32 |
| Dancer overlays, P2 | 109 | 68 | 9 | 32 |

Of the 68 (a) per side, 30 also read `+4` (the stage scale, s16) through the same pointer **C**: the swap works
only if the view object mirrors `+4` too, i.e. `g_Stage11View` → an 8-byte copy of the real stage header with
byte 0 = 11. No site reads any other field through a swapped pointer **C** (the tool flags them as (b)).
After hand checks, 2 of the (b) are really (a): Heat 801CD710 (`11` in t8 from 801CD4BC) and Tsutomu
801CDF34 (a3 = 11 at 801CD95C **L**) both just read `+4` and byte 0.

## Executable (43)

(c) 28, all keep the real stage:
- Clip_RootOffset 800128CC: 8001299C. Actor_RequestClip: 80027BFC. Actor_BindData: 800290E8, 800292AC, 80029438.
- Camera (all of 8001361C..80017F20): Exe_FrameUpdateA 800137D0, 80013820, 80013858 (kind also used as a
  table index at 80013A68), 80013D28; Camera_PlaySlot 80014414 and 80014A6C 80014B00 (both read the path table
  +0xA4); Camera_StartResultShot 80015328, 80015424, 800154F0; Camera_FeverShots 80015768 (reads 801EA093 in the
  stage overlay), 8001587C, 800158A8, 800159BC; 800160D4 80016150; Camera_UpdateAttackTarget 800164E0,
  800165B4, 8001664C, 8001681C; 80016BA8 80016CB0, 80016D10; 80016E14 80016FA4; Camera_BuildView 80017B64
  (rider frame through actor+0x14C4); 80017F20 80017F4C.

(a) 15. Each swap is a single `lw` (its address in brackets):
- 80019E0C (hit effect B): 8001A108 [8001A0F8], 8001A1DC [8001A1CC, +4], 8001A2BC [8001A294, +4].
- Effect_StartHitA 8001A640: 8001A7B0 [8001A79C]. 8001A8AC: 8001AAF0 [8001AADC], 8001ADB0 [8001AD88, +4].
- Effect_StartBurst 8001B320: 8001B4CC [8001B494], 8001B590 [8001B568], 8001B674 [8001B648],
  8001B748 [8001B71C], 8001B81C [8001B7F0] (all +4).
- 8001D028: 8001D250, 8001D338 [8001D240, 8001D328] (no side read; the kind-11 branch calls the
  8004ACFC..8004AF6C primitive helpers, **L** a stage-11 draw variant). 8001D408: 8001D450 [8001D418].
- 8002EFFC: 8002F020 [8002F004] (no side read; called from Bi-O's overlay).

## Game Flow (row 4, RAM 8008F6C0)

These are not attack sites. **Recommendation: leave them unswapped.**
- 80098C3C, 80098C64, 80098CA4 (MatchEnd_DecideWinner 800988D4): the Fever loser's result clip. The kind is
  compared twice and the third test compares the kind with an earlier kind read (b).
- 8009CED0 (Match_UpdateFrame): the kind is tested against {0, t5, t4, 11} together. Stage 25 is kind 0, so it
  takes that branch either way (b; harmless).
- 8009D064: the Fever loser's Robo-Z Gold defeat event 0x852 (needs id 11); 800971B8, 8009D410 (a).
  8009D094 compares the loser's id with the register that holds the kind (an id == 11 test, not a kind test) **C**.

## Dancer overlays (P1 addresses; `[lw]` = the word to swap; `+4` = also reads the scale)

| Row | (a) | (b) | (c): call into the stage-11 overlay |
|---|---|---|---|
| 87 Bi-O | 801CDE1C [DE0C], 801CDF98 [DF88], 801CEC28 [EC10] (no side read) | | |
| 89 Capoeira | 801CE6B4 [E644 +4], 801CE87C [E810 +4] | | 801CC7C8 → 801E3C1C, 801CD444 → 801E3C78 |
| 91 Comet | 801CCEEC [CEDC], 801CF594 [F4EC]* | | 801CC6DC → 3C1C, 801CC850 → 3C78 |
| 93 Heat | 801CC990 [C980], 801CCF2C [CEEC +4], 801CD588/D608/D68C [D524, D5E0, D65C +4], 801CDE94 [DE24 +4], 801CDFBC [DF84 +4], 801CE664 [E62C +4], 801CEF84 [EF58 +4] | 801CD710 [D6E0 +4] (really a) | 801CC77C → 3C1C |
| 95 Hiro | 801CCBB0 [CB54 +4], 801CDD7C [DD6C] | | 801CD6FC → 3C1C, 801CD7E0 → 3C78 |
| 97 Kelly | 801CE53C [E52C] | | 801CCB44 → 3C1C, 801CD2D8 → 3C78 |
| 99 Kitty-N | 801CDAB0 [DA94], 801CDBC0 [DBA4], 801CDEA0 [DE90], 801CEBC4 [EBB0 +4] | 801CE598 [E580], 801CE6D8 [E6BC], 801CE72C [E71C] | 801CDD1C → 3C1C, 801CDFE0 → 3C1C, 801CE794 → 3C78 (claw hand-off) |
| 101 Pander | 801CCF30 [CF20] | | 801CC768 → 3C1C, 801CC874 → 3C78 |
| 103 Robo-Z Gold | 801CD33C, 801CEE48, 801CEE90, 801CEED0, 801CEF10, 801CF60C (+4), 801CFA94, 801CFBB8 (+4), 801CFC10 (+4), 801CFE3C (+4), 801D011C | | 801CC770 → 3C1C, 801CC9A4 → 3C78 |
| 105 Shorty | 801CCC14, 801CCCC8 (+4), 801CD160, 801CD290, 801CD354, 801CE1F8, 801CE270, 801CEA48 (+4), 801CEABC (+4) | | 801CC7F8, 801CC88C → 3C1C |
| 107 Strike | 801CCA68 [CA58] | | 801CC688 → 3C1C, 801CC7AC → 3C78 |
| 109 Tsutomu | 801CD14C (+4), 801CD6A4, 801CDBE4 (+4), 801CDCB8, 801CE014, 801CE52C (+4), 801CEBC8 (+4) | 801CDF34 [DF1C +4] (really a, **L**) | |
| 111 Chichi & Sally | 801CE6F8 (+4), 801CE8C0 (+4) | | 801CC80C → 3C1C, 801CD488 → 3C78 |
| 113 Columbo | 801CC7C8, 801CC910, 801CC9F0 (+4), 801CCCA4, 801CCDD4, 801CCE98 | 801CC704 [C654] | 801CC66C → 3C1C |
| 115 Hustle Kong | 801CCD6C [CD5C] | | 801CC6EC → 3C1C, 801CC7D0 → 3C78 |
| 117 McLoad | 801CE388 [E378] | | 801CC9B4 → 3C1C, 801CD0E8 → 3C78 |
| 119 Michael Doi | 801CC688, 801CC798, 801CCA78, 801CD79C (+4) | 801CD170 [D158], 801CD2B0 [D294], 801CD304 [D2F4] | 801CC8F4, 801CCBB8 → 3C1C, 801CD36C → 3C78 |
| 121 Sushi Boy | 801CD344 [D334], 801CF9EC [F944]* | | 801CCB34 → 3C1C, 801CCCA8 → 3C78 |

The full `[lw]` address list for every row and both sides is in the tool output.
- **(c)** Almost every dancer has the same pair: `801E3C1C(event)` when an attack starts (sets helicopter timers
  in the stage overlay) and `801E3C78(event, pos, ...)` (helicopter or claw event). On stage 25 those addresses
  are inside stage 25's own overlay, so the kind-11 branch must keep seeing the real stage **C** (address) /
  **L** (consequence: a call into unrelated code).
- **(b) shared loads:** for Kitty-N 801CE598/6D8/72C, Michael Doi 801CD170/2B0/304 and Columbo 801CC704, the
  `lw` also feeds a (c) test (the claw hand-off 801CE794/801CD36C, Columbo's 801E3C1C call). For these, patch
  the `lbu` kind read instead. Where a register still holds 0x80090000 at the read (Kitty 801CE72C,
  Michael 801CD304, Columbo 801CC704), that is one word: `lbu rK, lo(g_Stage11ViewKind)(r8009)`. The others
  need the swap moved to a separate `lw` or a two-word edit **C** (registers per the tool).
- **(\*) Unconditional `actor[side]`:** Comet 801CF4F0 and Sushi Boy 801CF948 compute `&actor[side]`
  (`sll 3`) before their kind test and dereference it only in the kind-11 branch (Comet 801CF59C) **C**.
  With g_Stage11Side = -1 that reads 80060E28, outside the actor table. The executable's 80017C38 and Game
  Flow 80098C74 also index by side, but they are in (c) or only reached on equality. **So a "-1 = both tiny"
  encoding is unsafe once Comet's or Sushi Boy's site is swapped. Write 0/1 there, or leave those two sites
  out.**
- 801EA08C is a byte in whatever overlay is loaded at 801DB1B8: on stage 25 it is inside stage 25's overlay
  image or bss. Stage 25 must own that byte (or keep it free) before writing g_Stage11Side every frame **L**.

## What the rider branch changes (attack effects, attack cameras, projectiles)

Each side compare reads `slot (+5) == g_Stage11Side` ("giant") vs `!=` ("rider"). Some sites test the victim
(`slot ^ 1`), so "rider" means the compared actor. From `--arms` (**C** for the constants, **L** for their
on-screen meaning):
- **Executable effects:**
  - Effect_StartHitA: size 0x12C (giant) vs 0x40 (rider).
  - Effect_StartBurst: giant fixed sizes vs `scale * table / 6`.
  - 80019E0C: speeds; `scale / 14` with `>>3` in the rider arm.
  - 8001A8AC: `/6` and `/10` of scale.
  - 8001D408: offsets 0x258 / −0x104 (giant) vs 0 / −0x10 (rider).
- **Heat:**
  - Fixed giant sizes (radius 0x320, height 0xBB8 at 801CCF38; 0x2D0/0x3E8/0x4B0 at 801CDEA8; 0xA00 at
    801CE674) become `stage scale × k / 10` (`×0x66666667 >>2`). 801CEF94 is `/14`.
  - 801CC9A4: the rider arm sets a private flag (801D2936).
  - These are the sites that should make tiny Heat's effects tiny and at rooftop height.
- **Capoeira, Chichi & Sally:** the giant anchors the effect on a node position (80013430 / 80045E0C). The rider
  uses fixed offsets `scale × 6 / 8` and `scale × 16 / 8`.
- **Hiro:** the effect offset is `>>2` for the rider before the same node lookup (801CCBC0). 801CDD88 sets
  flag 801D1748.
- **Kelly, McLoad:** the giant gets the ring-particle loop (801CE588 / 801CE3D4); the rider only draws a random
  number (no ring).
- **Kitty-N, Michael Doi:** the claw size is `6 × scale` (giant) vs `3 × scale` (rider) (801CEBD0 / 801CD7A8).
  The claw-hold heights (3000/7000 caps) live in the (c)/(b) claw code.
- **Robo-Z Gold:** the giant sets 801D23D1 = 100 and 801D23D4 = 0x30, and calls 801D03C0 (three sites); the rider
  returns early. `scale / 14 >>3` sizes (801CF618, 801CFBC4, 801CFC1C, 801CFE4C). Offset −0x64 (giant) vs −8
  (rider) at 801D0128. 801CD348 sets flag 801D23D0 for the rider.
- **Shorty, Columbo:**
  - The giant sets the projectile height `+0x48` / `+0x5A` = 0x2800 (801CC808, 801CCC28 / 801CC718, 801CC924).
  - Giant sizes 0x960 / 0x3A9 / 0x258 vs `scale / 14 >>3` (801CCCD8, 801CEA58, 801CEACC / 801CCA04).
  - The rider arm also sets a private flag (Shorty 801D1A56; Columbo flag at −0x15FD off the base register).
  - Sound 0x1503 / 0x1509 / 0x1C07 is the same in both arms.
- **Tsutomu attack camera:** distance `3/2 × H × scale >> 8` (giant) vs `2H / 14` (rider) (801CD158). Sizes
  `scale × k >> 10` and `/14` (801CEBF0, 801CEC8C, 801CE538). 801CD6B8 sets flag 801D265A.
- **Comet, Pander, Strike, Sushi Boy, Hustle Kong:** the only side test sets a one-byte "rider" flag (Comet
  801D2EF4, Pander 801D0AE4, Strike 801D0F78, Sushi Boy 801D22A0, Hustle Kong −4 off its base). Comet and Sushi
  Boy also aim particles at `actor[side]`. **L**: the flag picks the small variant later; not traced.
- **Bi-O:** kind-11 tests only (no side read); the branches call his own 801CE64C, 801CE7A0, 801CEC4C.
