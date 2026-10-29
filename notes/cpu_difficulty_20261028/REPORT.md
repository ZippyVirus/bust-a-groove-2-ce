# BAG2 CPU difficulty values

Investigated 2026-10-28 using live Ghidra BAG2CE_Studio. No emulator connection,
runtime test, build, game-byte edit, or memory-card change was made.
Scope: the USA-based BAG2CE workspace and its preserved retail decompilation.
Japanese and other regional releases were not checked.

## Finding

The campaign CPU skill parameter is the byte at **0x8005FB51**, called
`g_CpuLevel` in the research symbols. It is separate from both sides' score-based
command tiers. Ordinary campaign fights use:

| Fight in run (one-based) | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
|---|---|---|---|---|---|---|---|---|---|
| CPU skill (decimal) | 0 | 10 | 20 | 30 | 40 | 50 | 60 | 70 | 80 |

This is a raw numeric parameter, not an identified player-facing difficulty scale.
Values are derived exactly from executable initialization, increment instructions,
and the route graph. They are statically verified, not measurements of complete
playthroughs. No character lookup supplies a separate value for this byte.

`Campaign_InitNewRun` (Main 0x8001FE24) writes zero at 0x8001FE80.
Title and Options calls it at 0x80099A80, in the single-player menu branch of
0x8009996C. `GameFlow_FinishMatch` (Game Flow 0x80096A94) increments the byte
only after a nonfinal victory. The live instructions are:

```
80096C1C  ori   v0,v0,0xFB51     ; high half already 0x8005
80096C20  lbu   v1,0(v0)
80096C24  nop
80096C28  addiu v1,v1,10
80096C2C  sb    v1,0(v0)
```

Final nodes 7, 12 and 16 enter the ending before this increment. The loss/retry
branch does not change the byte. `Match_ResetState` (0x80099748) resets score and
per-side state, but not this campaign skill. A fresh campaign resets it to zero,
including after a previous clear. The stage-skip path in `GameFlow_Update`
(0x80096E04) synthesizes a victory, so it also passes through normal progression.

## Opponent, route node and skill

The live Main table at **0x800526AC** contains four rows of 17 opponent IDs.
The route byte is 0x8005FB50; the zero-based route node is 0x8005FC7C.
The following table combines those bytes with the verified progression rule.
Route A/B/C/D means row 0/1/2/3, respectively. Skill is the value during that fight.

| Node | Fight | Skill | Route A | Route B | Route C | Route D |
|---|---|---|---|---|---|---|
| 0 | 1 | 0 | Comet | Kitty-N | Hiro | Strike |
| 1 | 2 | 10 | Strike | Kelly | Comet | Kitty-N |
| 2 | 3 | 20 | Hiro | Strike | Kelly | Comet |
| 3 | 4 | 30 | Bi-O | Tsutomu | Heat | Shorty |
| 4 | 5 | 40 | Kelly | Comet | Kitty-N | Hiro |
| 5 | 6 | 50 | Tsutomu | Bi-O | Shorty | Capoeira |
| 6 | 7 | 60 | Kitty-N | Hiro | Strike | Kelly |
| 7 | 8 | 70 | Robo-Z Gold | Robo-Z Gold | Robo-Z Gold | Robo-Z Gold |
| 8 | 4 | 30 | Shorty | Capoeira | Bi-O | Heat |
| 9 | 5 | 40 | Kelly | Comet | Kitty-N | Hiro |
| 10 | 6 | 50 | Heat | Shorty | Capoeira | Tsutomu |
| 11 | 7 | 60 | Kitty-N | Hiro | Strike | Kelly |
| 12 | 8 | 70 | Robo-Z Gold | Robo-Z Gold | Robo-Z Gold | Robo-Z Gold |
| 13 | 6 | 50 | Capoeira | Heat | Tsutomu | Bi-O |
| 14 | 7 | 60 | Kitty-N | Hiro | Strike | Kelly |
| 15 | 8 | 70 | Robo-Z Gold | Robo-Z Gold | Robo-Z Gold | Robo-Z Gold |
| 16 | 9 | 80 | Pander | Pander | Pander | Pander |

Original character IDs used above: 0 Heat, 1 Strike, 2 Comet, 3 Tsutomu,
4 Kelly, 5 Shorty, 6 Pander, 7 Kitty-N, 8 Hiro, 9 Bi-O, 10 Capoeira,
11 Robo-Z Gold. Some older project notes abbreviate ID 11 to Robo-Z.

The branch table at **Game Flow 0x8009EC80**, three eight-byte records, reads:

```
02 03 08 00 00 01 00 00
04 05 0A 01 00 01 00 00
09 0A 0D 01 01 02 00 00
```

The four possible node paths are:

```
0 1 2 3 4 5 6 7
0 1 2 3 4 10 11 12
0 1 2 8 9 10 11 12
0 1 2 8 9 13 14 15 16
```

Consequently, node 13 is fight 6 at skill 50, not skill 130. The node graph
and row selection are separate: new-run initialization chooses row rand()%4.
At each branch, flag A=0 and flag B!=0 selects the first successor; otherwise
the second. A is 0x8005FBD8, B is 0x8005FBBE. FinishMatch sets A when
g_LampMatchPlayers (0x8005FBC5) is negative and B when g_FeverMode
(0x8005FBB0) is zero. These flags accumulate until a branch clears them.
This identifies the actual tests without assuming that they mean a particular
named performance grade.

## Secret opponents and CE differences

The node-9 secret encounter is still fight 5 at skill **40**. It substitutes
the character, not the skill. Eligibility requires the selected route's cleared
flag at 0x8004F681+route and that secret's unlock byte at 0x8004F65D+ID still
being zero. The node is then marked secret in 0x8005FB81.

The per-route table at Game Flow **0x8009EC70** is {16,13,15,17}:
A McLoad, B Sushi Boy, C Michael Doi, D Hustle Kong. The original character-based
secret table at 0x8009EC74 yields the same substitutions for the original routes.
CE's per-route helper avoids invalid substitutions when rivals are randomized.

CE's character pool and stage selection can change the opponents and arenas in
the table above. They do not supply a different CPU skill increment. The table
describes original route identities, not every possible CE pool configuration.
Difficulty follows campaign progression even when CE changes the opponent or stage.

## Other modes

| Mode | Verified result |
|---|---|
| New one-player campaign | Skill 0, then +10 per nonfinal victory |
| Continue/retry | Retains the current skill; no decrement in retry/progression code |
| Attract/demo | Main 0x8001E7B4 stores 0x5A = **90** at 0x8001E80C |
| CE Debug Stage Select | Launch calls 0x8001FE24 at packed Options 0x8009E47C, therefore skill **0**; standalone completion returns to Options before incrementing |
| Ordinary VS | Game type 2; both sides use pad input, so there is no active opponent CPU skill schedule |
| Practice | Game type 3; no separate difficulty initializer or campaign progression schedule; CPU final-judgement branch is gated to types 0/1 |
| Dance View | No campaign opponent skill schedule established; do not assign a numeric AI difficulty |

Game Flow 0x800972BC sets campaign game type 1, 0x8009D7B8 sets VS type 2,
and 0x8009E8AC sets Practice type 3. `Match_UpdateFrame` selects pad input for
both sides in VS. In type 1 it selects pad input for the active human and CPU
input for the other side; type 0 uses CPU input on both sides. Demo loading
at Main 0x8001DFE8 sets up both dancers, and 0x8001E484 calls the same match
update. Main's state-table entries at 0x8004F7A0/4 are 0x8001E7B4/0x8001E70C.

Practice may run preliminary CPU-input code for the inactive side, but that is
not evidence of a competing CPU at a separately assigned difficulty. An inherited
byte value in a mode that does not use CPU judgement is not a mode difficulty.

## Dance/command level is separate

`Score_UpdateTier` at **0x800986A8** writes a per-side halfword at
**0x8005FC34 + side*0x32**. Its internal values are **0..4**, computed from
each side's score at 0x8005FBE8+side*4. It counts thresholds reached:

```
threshold = trunc(T * chart_scoring_beats / 256)
T = {4500, 9300, 14100, 18900} at Main 0x80052794
```

`Command_SelectNext` at 0x80099280 uses this tier to choose commands. This is
not g_CpuLevel. Both sides can change tier during the song. Normal/Mix/Easy
command modes select different input-sequence lists; no skill-byte write was
found in their selector overlay. No unverified mapping to on-screen level labels
is asserted here.

## Evidence that 0x8005FB51 controls AI

`Cpu_AdvanceCommandInput` at **0x80099DC0** reads it at 0x80099E70 and sets
preliminary input progress to -1 when:

```
rand() % ((L + 50) * 8) < 1
```

This check runs once per elapsed game frame while the routine is called. It is
not the probability of missing an entire command. Its denominator is 400 at L=0,
960 at L=70, 1040 at L=80, and 1120 at L=90.

`Match_UpdateFrame` at **0x8009A058** has skill reads at 0x8009B0BC,
0x8009B178, 0x8009B1CC and 0x8009B26C. After preliminary input completion:

* Good timing if rand()%((L>>2)+90)<71; otherwise the narrow/Just timing window.
* Incoming-attack response threshold: rand()%200 < L+60.
* Spontaneous attack gate: (rand()&31)==0, then rand()%90 < L+30,
  additionally gated by section, attack stock and character conditions.
* Response choice compares rand()%280 against L+50.

These are exact code conditions, not measured probabilities or win rates.
The same code contains Pander-specific checks, including character ID 6,
actor state byte 0, and beat-ahead index >55. Therefore equal L does not imply
identical character behavior, command lists, timing demands or match outcomes.

## Verification and limitations

Raw tool evidence is saved beside this report in `ghidra_evidence.json`:
program identities, decompiled routines, memory bytes, references and increment
instructions. Direct references to 0x8005FB51 were also checked in Title/Options,
Character Select, Mode 1, Stage Play, Select Extension, CE menu/select additions,
and 109 character/stage/ending programs. None of those added another direct
reference. This does not prove the absence of every possible indirect/bulk write.

The current CE FinishMatch decompiler warns of bad instruction data on its retry
tail. The skill increment and branch instructions are readable and were checked
directly. Retry retention is also supported by the preserved pre-replacement raw
Ghidra export at `decomp/game_flow/raw/studio/80096A94_GameFlow_FinishMatch.c`
and the enabled CE source `decomp/game_flow/c_build/debug_match.c`. Some live
packed CE helper names/comments have become stale after byte edits; conclusions
above use their actual calls and instructions, not their names alone.

No fresh retail disc import, Japanese executable comparison, complete runtime
campaign, or emulator RAM trace was performed. The evidence establishes the USA
project's static CPU parameter selection, not a universal regional claim or the
probability of defeating each character. A regional executable or a conflicting
indirect writer would warrant revising that scope.
