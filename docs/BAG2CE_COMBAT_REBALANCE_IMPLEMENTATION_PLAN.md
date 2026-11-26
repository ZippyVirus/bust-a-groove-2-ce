# BAG2CE Combat Rebalance: Implementation Plan

| | |
| --- | --- |
| Branch | `experiment/combat-rebalance` |
| Worktree | `C:/workspace/combat-rebalance-20261117` |
| Base commit | `cf3d5c4` (tip of local `candidate-20261110`, the integrated candidate) |
| Written | 2026-11-17, planning phase. No gameplay code, game data, Studio bytes or disc image was changed. |
| Executor | Claude Opus 5.5, following section 17 |
| Design decisions | All ten answered by the user on 2026-11-17; see section 16.2. |
| Execution status | 2026-11-18: Phase 0 done (D6 and further Game Flow routines are compiled C, differential-tested; sources in `decomp/game_flow/match_judge/`, not `c_build/`). Phase 1 implemented: meter rules (`combat.c`, `tools/combat/combat_tuning.json`), the meter display of 5.7 (`meter_hud.c`), DEBUG COMBAT RULES, `tools/combat_sim.py`, `tools/test_combat_rules.py`; Phase 1 measured about 4,800 bytes (estimate 700 to 900 plus 5.7), paid for by rebuilding more native code; pool free 2,660 bytes for Phase 2 (estimate about 2,900 to 3,900: more space is needed). Branch `experiment/combat-rebalance-phase1-20261118`. See `notes/combat_rebalance_20261117/HANDOFF.md`. |

**Evidence labels used throughout**

| Label | Meaning |
| --- | --- |
| **[C]** | Confirmed: instructions read or differential-tested against retail bytes (source named). |
| **[S]** | Static: read from the project's readable C or from decompiler output. Not runtime-tested. |
| **[R]** | Runtime-observed: recorded in an existing project note from an emulator run. |
| **[I]** | Inference. Must be validated before code depends on it; the validation is named. |

Addresses are Studio (prelink) addresses unless marked "linked". The final link moves BSS at
`0x8005E2E0` and above by `+0x14A0` (`tools/relayout.py`), so C must bind globals through
address-marked externs, never literals.

---

## 1. Executive technical summary

1. **The redesign fits the engine's existing attack model.** One attack per side can be in flight; it
   is launched at one bar's judgement and resolved at the next. Three of the four requested defences
   already exist under other names: Block is the imperfect Dodge, Dodge is the Just Dodge, Reflect is
   the Just Jammer. Only **Counter** (normal-timed R1, today a full hit) is a new outcome. [S]
2. **All rules live in one block.** Attack launch, defence, hit, score transfer and dance scoring are
   section D6 of `Match_UpdateFrame` (`0x8009A058`), about 6.3 KB of native code with no existing CE
   edits in its resolution and scoring parts. [S]
3. **Code space is the binding constraint.** The relinked data area has 16 bytes free, the freed
   archive RAM is full, and the compiled Game Flow slots have about 148 bytes free. The rebalance
   needs an estimated 4.5 to 5.5 KB. The plan therefore adds a **Phase 0**: reconstruct D6 as
   compiled C in place (which the project's decompile-while-adding rule requires anyway), and rebuild
   further native Game Flow routines compactly until a measured byte budget is met.
4. **The blue circles can show the meter with no new art.** `attack_stock` stays the count of full
   circles, so the HUD, the JAMMER hint, the CPU gate and every character overlay keep working. The
   circle animation only counts down today and reads out of bounds if the count rises; that must be
   fixed in Phase 1. Partial fill is one extra clipped sprite from the existing sheet.
5. **Heavy attacks use the command-completion input (Candidate B), chosen by the user.** It needs no
   change to the pad judge, works for the CPU and at 30 fps, and ties heavy attacks to rhythm skill.
   Hold-and-release (Candidate A) was found technically viable (release edges are recorded at 60 Hz)
   but is not built.
6. **Knockdown length is configurable.** Clips are time-fitted to a duration in ticks, so 1, 2 or 3
   bar knockdowns are supported by the animation system [S]; the look at 1.5x and 3x speed needs an
   emulator check. No knockdown in the plan is longer than vanilla's.
7. **Chaining is closed by two rules:** a launch is refused while the opponent is knocked down, and an
   attack that resolves on a knocked-down side whiffs.
8. **Attract mode needs no legacy rules.** The title demo is an ordinary match with two CPU sides and
   live `rand()`; nothing is recorded or scripted. It will play under the new rules.
9. **Hamm is not a character id in a match.** He dances as Heat's id 0 with costume 4 or 5, and roster
   characters (id 32 and up) dance in slots 25/26. Character profiles must be looked up through one
   identity function, not `actor[4]`.
10. **Recharge values:** at the proposed +12/+18, two accurate players would each earn about 7 light
    attacks on Heat's stage against vanilla's 2, and exchanges would touch about 37% of the shared
    bars. The values stay as the starting default; section 8 gives the table and the tuning target.

---

## 2. Repository and existing-system inventory

### 2.1 Repository state (2026-11-17)

| Item | State |
| --- | --- |
| Remote | `origin` = `github.com/ZippyVirus/bust-a-groove-2-ce` |
| Primary checkout `C:/Bust a Groove 2 CE` | `main` at `cb358d6`, 98 commits behind `origin/main` (`5ffe876`), 339 uncommitted or untracked paths. **Not touched.** |
| Integrated candidate | local `candidate-20261110` = `cf3d5c4`, 3 commits ahead of `origin/candidate-20261110` (`f861399`). Worktree `C:/workspace/candidate-build-20261112` has uncommitted generated patch files. **Not touched.** |
| `origin/main` vs candidate | candidate has 12 commits `origin/main` lacks; `origin/main` has 4 the candidate lacks (merge commits). |
| Other work | About 60 worktrees. 15 local branches are not merged into the candidate (for example `claude/banbi-slot-20261116`, `claude/ws-shorty-sky-20261116`). **None merged, none touched.** |
| This branch | created with `git worktree add -b experiment/combat-rebalance C:/workspace/combat-rebalance-20261117 cf3d5c4`. No `experiment/*` branch existed locally or on `origin`. |

The base is the candidate tip because it holds every finished port, stage and HUD feature. Branches
that are not in the candidate (Banbi id 39, the WIDESCREEN Shorty work) are absent here by design.

### 2.2 Where the battle lives

| Part | Location | Readable C |
| --- | --- | --- |
| Per-frame match, bar judgement, attacks, scoring | Game Flow overlay (BUST2.BIN entry 4, RAM `0x8008F6C0..0x8009EDFA`), `Match_UpdateFrame` `0x8009A058..0x8009D593` | `decomp/game_flow/readable/game_flow/match_update_frame.c` |
| Next command, tier, reset, chart, CPU input | Game Flow | `match_end_vs_practice.c`, `flow_pause_sound_gauge.c` |
| Pad command recognition | Main executable `0x80011700..0x800120BC` | `decomp/main_executable/readable/pad_input.c` |
| Pad sampling (VSync callback) | Main executable `0x8001ED0C`, `0x80022940`, `0x800229FC` | none yet (read for this plan, section 3.6) |
| HUD stock circles, hints, command row, score panels | Game Flow, already **compiled CE C** | `decomp/timing_display/timing_display.c` |
| Rule reference | | `decomp/game_flow/BATTLE.md` |
| Attack visuals | each character overlay (`DBI_`, P1 `0x801CC510`, P2 `0x801D3B64`) | `decomp/ports/port_reflect.h`, `decomp/hamm/hamm_burger.c` |
| Select-screen profile card | Character Select | `decomp/character_select/readable/character_select/select_panels.c` |

### 2.3 Existing CE edits near the work (collision map)

| Site | Owner | What |
| --- | --- | --- |
| `8009AB40..8009ABA3` (D5), `8009AD94..8009ADC3` (D6), `8009AFB4..8009AFDF` (D6b) | `tools/options_menus/cpu_level.py` | Per-side human/CPU flags; uses stack bytes `sp+0x94/0x95` |
| `8009B0BC`, `8009B178`, `8009B1CC`, `8009B26C`, `80099E70` | same | CPU reads `MatchSide.cpu_level` (+0x30) |
| `800998E0..80099947` (`Match_ResetState` per-side loop tail) | same | cpu_level init; ends with 3 `nop`s, with `$at`, `$a1`, `$a3` live |
| `8009AC6C/8009ACA4`, `8009AC88/8009ACC0`, `8009C5EC`, `80099B20` | `tools/timing_display.py` `CALLS` | `CE_TimingRead`, `CE_TimingCpu`, `CE_TimingNext`, `CE_TimingScale` |
| `8009CCEC..8009CD7B` | same | intro banner block, rest reclaimed as a slot |
| 26 native HUD routine ranges plus one reclaimed block | same, `SLOTS` | compiled C pool, 16,164 bytes capacity, about 16,016 used at the last recorded build |
| D6c, D6d, D6e (about `8009B2B0..8009C5E8`) | none | **no Studio edits**; only relink retargeting [S] |

Three of the `cpu_level.py` ranges and four of its single-instruction sites lie inside D6. Phase 0
absorbs them into the C reconstruction and must retire those guards in the same change.

### 2.4 Build, gate and test tooling

- Compiler: PSn00bSDK GCC 12.3 `mipsel-none-elf`, `-march=r3000 -mabi=32 -msoft-float -G0 -Oz`,
  `-ffunction-sections`, `-Werror` (`tools/timing_display.py compile_code`).
- Game Flow C path: edit C, `python tools/timing_display.py --apply` (guarded Studio import with the
  receipt `decomp/timing_display/imported.json`), `BAG2CE_ExportEdits`, then
  `python tools/ce_build.py build --experiment community`. The build refuses stale receipts.
- Mandatory gate: `tools/check_port_compatibility.py` (run by `ce_build.py`). It includes a scan that
  every port overlay tests `attack_state == 2` and reads `g_JudgeTick`.
- Differential harness precedent: `tools/test_pad_judge_decomp.py` (unicorn, compiled readable C
  against retail MIPS, about 7,000 randomized states), `tools/test_timing_display.py` (GPU packet
  equality with retail).
- Emulator automation: `tools/duckstation_http.py` (`NativeMCP`). Own instance and port, cold boots
  only, no save states, never reset the completed memory card (`AGENTS.md`).
- Balance harness: `C:/workspace/battle-balance-20261108/notes/battle_balance_20261108/harness.py`
  (cold boot, menu navigation, frame stepping, per-frame snapshots, scripted skill profiles and
  attack tactics). It asserts a disc hash and is hard-wired to the primary checkout's candidate.

### 2.5 Roster and identity

| Id | Character | In a match |
| --- | --- | --- |
| 0..17 | retail cast (6 Pander, 8 Hiro) | own id in `actor[4]` |
| 19 / 20 | Frida / Hamm (campaign ids) | **Heat id 0, costumes 2,3 / 4,5** |
| 21 | Pinky (template Kelly 4) | own id |
| 22, 23, 24 | Gas-O, Heat (1G), Strike (1G) | own id |
| 25 / 26 | loaded slots P1 / P2 | every roster character dances as 25 or 26 |
| 32..38 | Burger Dog, Kelly (1G), Shorty (1G), Hiro (1G), Kitty-N (1G), Capoeira (1G), Robo-Z (1G) | slot id; real id in `g_Roster[side]` |

Source: `tools/bag1_ports.json`, `tools/native_tables.py`, `notes/character_capacity/DESIGN.md`.
Native code that tests raw ids (the 6/7/15 `autohit` group, Hiro 8, Capoeira 10, Robo-Z 11) does not
match slot ids; `BaseCharacter[id]` (`0x80052684`, relocated) gives the template.

---

## 3. Verified mechanics and reverse-engineering findings

### 3.1 Time and judgement

- `g_XaClock` (`0x8008A354`) advances once per VSync in the callback `0x8001ED0C`, which also samples
  both pads. [S, Ghidra decompile read for this plan] So the clock and the pad history are 60 Hz
  even on stages that render at 30 fps.
- A bar is judged once, at its 4th beat plus the Good window. Good is 5 ticks either side, Just is
  1 tick either side; both are set by `Chart_Load`. [S; pad side C]
- The judged press is the **newest final-button press** since the input window opened.
  `PadJudge_RecognizeCommand` tries Jammer, then Dodge, then the offered command. [C]
- A bar with no final press is not judged at all (no miss, no points). [C]

### 3.2 The attack state machine (vanilla)

Per side (`MatchSide`, `0x8005FC18 + side*0x32`, 0x32 bytes, **no spare bytes**): `attack_stock`
+0x1B, `attack_timer` +0x1E, `sitout_bars` +0x20, `recover_bars` +0x22, `timer_0x24`, `attack_power`
+0x26, `big_move` +0x28, `attack_state` +0x2C, `hit_flag_a` +0x2D, `hit_flag_b` +0x2E,
`last_attacker` +0x2F. [S]

| Step | Vanilla behaviour [S] |
| --- | --- |
| Launch (D6d) | Result `0x6E` with nothing incoming, in a "both" section with more than 3 beats left, stock above 0, no own attack in flight: stock minus 1, `attack_state = 1`, `attack_power = 1`. Otherwise the bar is wasted (clip `0x7B`). Practice never spends stock. |
| Travel | The attack reaches the opponent at the **next** judged bar. Odd power targets the opponent, even power has been reflected and targets its owner. |
| Just Jammer | Reflect: power +1, `attack_state = 2`, clip `0xAC`, effect `0x15`. With fewer than 4 beats left in the section it only cancels. Needs no stock. |
| Just Dodge | Nothing lost. |
| Imperfect Dodge | Clip `0xAB`; `200 + 40*(power-1)` points pass to the attacker. |
| Anything else, including an imperfect Jammer | **Hit:** `1000 + 200*(power-1)` points pass to the attacker; reaction clip and effect from `g_HitReactionClip[attacker]` (`0x800527D0`); `sitout_bars = recover_bars = 3`; bonus bars lost; `hit_flag_a = hit_flag_b = 1`. |
| Score floor | A negative score is set to 0 and the shortfall is taken back from the other side. |

- **What a hit costs in bars.** The move entered in the resolution bar is voided, and the two
  following bars are not judged. This plan calls that a **2-turn knockdown**: a turn is one unjudged
  bar after the resolution bar.
- **Chaining exists.** A side that sits out produces result 0, which classifies as "no defence", so a
  second attack launched in the resolution bar lands on a downed opponent unavoidably. With 2 stocks
  this is a guaranteed double hit. [S]
- **`autohit` quirk.** While `last_attacker` is Pander, Kitty-N or Michael Doi (6, 7, 15), a further
  incoming attack skips defence classification. Purpose unknown. [S]
- **Pose immunity already exists.** In the second bar of a two-bar move `big_move` is still set, the
  response is not classified, and the attack is spent with no effect. In the bar where the two-bar
  move is entered there is no protection: the move is voided by a hit. [S]
- **Attacking does not break the dance chain.** A Jammer, Dodge or Reflect result leaves `streak` and
  `last_result` alone when `steps_latched >= 0`. [S]
- **Overlay contract.** All 36 native character overlays and every port drive their attack visuals
  from `g_JudgeTick`, `attack_state` (2 means reflected), `hit_flag_a` (hit this bar) and
  `timer_0x24`. [S, `notes/port_parry_reflect_20261112/HANDOFF.md`] These semantics must not change.

### 3.3 Solo ownership and stealing [S]

- Chart sections are words `beats | type << 8`: 0 rest, 1 P1 solo, 2 P2 solo, 3 both. Attack and
  Dodge commands count for nothing outside type 3.
- At the first solo section after a rest or "both" section, a side with `hit_flag_b` set (and the
  other side clear) loses the turn. The thief's turn absorbs the next section if the total stays at
  16 beats or less. Later solo sections alternate from the thief.
- `hit_flag_b` clears at the first judged bar where `recover_bars` is 0. With a 2-turn knockdown the
  flag survives three judgements, so **a hit resolved in any of the last three bars of a "both"
  section steals the solo.** The last bar cannot launch (launch needs more than 3 beats left), so
  the stealing launches are those in the 4th, 3rd and 2nd bars from the end.

### 3.4 Scoring and the tier [S]

- Points per judged command: `g_CommandPoints[cmd]` (`0x800526F0`): 300 to 600 for ordinary moves,
  900 to 2,850 for the eight two-bar moves, 600 to 870 for solo specials. Just adds 30 (or 60 for a
  special). Bonus bars double the award.
- `Score_UpdateTier` (`0x800986A8`) recomputes a level 0..4 from the current score against
  `{4500, 9300, 14100, 18900} * N / 256` (N = scoring beats). It keeps no history, so **the level
  falls when score is lost.** Its only callers are in D6 (twice after transfers, once per side after
  scoring).
- The level is read only at a chain start in a "both" section (`g_CmdByLevel` = ids 1, 5, 11, 17, 23)
  and when picking solo specials. Inside a chain, `Cmd_BothTurnPairTable` (`0x8009EC98`) picks the
  next id; a Just on some steps jumps one chain up. Every chain ends on a two-bar move.
- Baseline research (`REPORT.md`, Heat stage, scripted players): a side that played badly for the
  first half and expertly afterwards beat a steady accurate player in 0 of 30 matches, because the
  score-derived level offered it about 2,600 fewer points in the second half. Leads of 5,000 or more
  at the midpoint held in 51 of 51 matches. [R]

### 3.5 HUD stock circles [S; the code is CE C]

- `Hud_DrawAttackStockP1/P2` and `Hud_AnimateAttackStock` are compiled C in
  `timing_display.c` (`attack_stock()`, lines 726 to 746 and 786 to 804), packet-identical to retail
  by test.
- One 23x14 sprite per side holds both circles: HUD sheet 0, `v = g_HudSprites[0].v - 84`,
  `u = Stock_U[shown]` with frames at about u 2, 30 and 56 for two, one and no circles. P1 is a
  sprite at (24, 205); P2 is a mirrored quad at x 465..489.
- State is shown only by palette row: rows 0..3 idle with two, 4..7 idle with one, 15 with none,
  8..10 and 11..14 for the two losing animations.
- **`Hud_AnimateAttackStock` only counts down.** If the stock is above the shown value it takes the
  "losing" branch, reads `CE_StockTables[19 + shown]` and `[23 + shown]` for the wrong direction and
  decrements `shown`; from 0 that underflows to 255. Any recharge reaches this path.
- Practice does not draw the stock. WIDESCREEN behaviour of these two primitives was not examined.

### 3.6 Pad history: what press and release data exists

Read from the Studio Main Executable for this plan [S, decompiler level]:

- `0x80022940` builds, per controller, `{held, pressed, released, previous}` 16-bit words at
  `0x80060700`: `pressed = held & (held ^ previous)`, `released = previous & (held ^ previous)`.
- `0x800229FC` appends `{held, pressed, released}` to the 148-entry ring (`g_PadHistory`
  `0x8005FDB8 + side*0x4A0`, 8 bytes per sample: **+0 held, +2 pressed, +4 released**).
- In the CE build `CE_RemapHistory` (`tools/options_menus/remap_input.c`) replaces the writer and
  remaps all three words in gameplay states 15, 19 and 23. The attract state 11 is not remapped.

So a release-edge recogniser needs no new sampling. Only the readers would change.

### 3.7 Clip duration [S, decompiler level]

`Actor_RequestClip` (`0x80027B10`) passes its 5th argument to `0x8002ABA8`. A positive value is stored
as the clip's duration in ticks and the playback rate is derived from it (`0x8002AA5C`); a
non-positive value is a fixed rate. `Match_UpdateFrame` passes `nbars` bars of ticks for every move
and 3 bars for a hit reaction. This is why one clip serves every tempo. **[I]** It follows that a hit
reaction requested with 1 or 2 bars plays 3x or 1.5x faster and still ends on the bar. Validate by
writing `bars`, `recover_bars` and `sitout_bars` in RAM during a hit and watching the result.

### 3.8 Command tables and Mix [S]

- Tables are `[character][mode][side]` pointers to 43 short and 31 long sequences, stored final
  button first, in the character's code overlay. Modes: 0 Normal, 1 Mix, 2 Easy. In the candidate
  the pointer tables are relocated to `0x8005E970` and `0x8005ECD0`; `tools/bag2_moves.py` fails on
  the candidate for that reason.
- Longest command is 7 steps (Normal and Mix) and 6 (Easy). 7 is a hard cap: the CPU timing tables
  cover lengths 2 to 7 only and the HUD row holds 7 icons.
- Retail Mix samples (73 commands each): Pander 184 face buttons of 357 steps, 9 commands of 7 steps;
  Robo-Z Gold 248 of 431, 38 commands of 7 steps; Hiro 76 of 347, one of 7 steps; Heat 78 of 346, two
  of 7 steps. Heat has one 1-step command and Hiro one 2-step command.
- Pop-up words are `streak - 3`. Types 3, 4 and 5 (streak 6, 7, 8) feed the lamp meter. **[I]** From
  their glyph patterns they are COOL, CHILLIN' and FREEZE; types 0..2 are unidentified. Only 8-step
  chains reach streak 7 and 8.

### 3.9 Songs (decoded from retail charts) [S]

| Stage | BPM | N | Both / solo beats | Bars per side (both + own solo) |
| --- | --- | --- | --- | --- |
| Kelly | 100 | 224 | 128 / 96 | 32 + 12 |
| Heat | 114 | 248 | 152 / 96 | 38 + 12 |
| Strike | 114 | 224 | 160 / 64 | 40 + 8 |
| Shorty | 120 | 288 | 192 / 96 | 48 + 12 |
| Hiro | 123 | 248 | 160 / 64 | 40 + 8 |
| Comet | 125 | 288 | 192 / 96 | 48 + 12 |
| Robo-Z | 140 | 304 | 208 / 96 | 52 + 12 |
| Pander | 160 | 384 | 256 / 128 | 64 + 16 |

Port charts have no intro beats; their BPMs are only in the build scripts.

### 3.10 Attract mode [S, with one runtime note]

- Title idle timer `0x8005E7BC` (22 s or 14 s, 4 s once the title music has ended) leads to state 10
  (`0x8001E7B4`) and state 11 (`0x8001E70C`: setup `0x8001DFE8`, play `0x8001E484`, exit
  `0x8001E64C`).
- State 10 sets `g_GameType = 0` and `g_CpuLevel = 90`. Type 0 makes both sides CPU, so both run
  `Cpu_AdvanceCommandInput` and the D6b CPU block with live `rand()`. The game never calls `srand`.
- Cast: two different picks from the ten retail starters (`0x8004F76C`); stage is P2's; command mode
  Normal. Setup calls `Chart_Load` and `Match_ResetState`.
- Play calls `Match_UpdateFrame` directly, draws DEMONSTRATION, and ends on Start (either pad) or at
  3,600 ticks, so the song end, winner and Fever are normally never reached.
- A cold boot confirmed state 11, type 0, both sides CPU. [R, `notes/timing_display_20261030`]
- One note (`CHARACTER_POOL.md:184`) says the demo "no longer randomizes". It contradicts the code
  and later observations and was not resolved.

### 3.11 Things this plan could not establish

| Unknown | How to settle it |
| --- | --- |
| Reader of `timer_0x24` beyond the overlays' flight timing | xrefs in two character overlays |
| Whether retry and CONTINUE always pass through `Match_ResetState` | breakpoint at `0x80099748` on RETRY and CONTINUE |
| Which circle (left or right) disappears first in the sprite frames | VRAM dump of HUD sheet 0 at v = base - 84 |
| Free rows left in the HUD sheet for new lettering | `tools/hud_hints.py` and the sheet's rows 224+ |
| Normal-mode command lengths for every character | fix `bag2_moves.py` for the relocated tables, then dump |
| BAG1's rule for choosing among its solo chains | decompile the reader of BAG1 table `0x80056D10` in `SCUS_942.63` |
| Dance View (states 24/25) internals | not needed for this work |

---

## 4. Proposed architecture

### 4.1 Principles

- **One C home for the rules.** D6 becomes `Match_JudgeBar` in compiled C, first proven
  behaviour-identical to the current bytes, then extended. No scattered assembly hooks.
- **Native fields stay authoritative for what other code reads.** `attack_stock`, `attack_state`,
  `attack_power`, `hit_flag_a`, `hit_flag_b`, `sitout_bars`, `recover_bars`, `timer_0x24`, `level`.
- **New state is CE state**, in initialised data inside the compiled unit (the pattern
  `CE_TimingState` already uses), because `MatchSide` is full and the data area has 16 bytes.
- **Rules read a tuning table; characters are rows.** No per-character branches in the rules, apart
  from native quirks that are kept as they are.
- **A Classic rule set stays compiled in**, selected by one byte, so every change can be regression
  tested against retail behaviour in the same build.

### 4.2 New state

```c
/* NEW CE (combat rebalance). 16 bytes per side, in the compiled unit's .data. */
typedef struct CombatSide {
    u16 meter;          /* Q8 meter points, 0..51200 (200.0). 25600 = one circle.          */
    u16 progress;       /* Phase 3: groove points that set the command level.              */
    u16 status_budget;  /* points the active status may still move or remove (cap left).   */
    u8  profile;        /* row of CombatProfiles[], resolved once at match reset.          */
    u8  flight;         /* strength of this side's attack in flight: 0 none, 1 light, 2 heavy */
    u8  flight_just;    /* the launch was Just                                             */
    u8  kd_bars;        /* unjudged bars left from a knockdown (own counter)               */
    u8  status;         /* 0 none, 1 siphon (Hiro), 2 curse (Pinky), 3 gravity (Pander)    */
    u8  status_level;   /* 1 light, 2 heavy                                                */
    u8  status_bars;    /* judged bars the status still lasts                              */
    u8  purify;         /* Justs still needed to cleanse (curse)                           */
    u8  status_owner;   /* side that receives diverted points (siphon)                     */
    u8  hud_fill;       /* last drawn partial fill, for the fill animation                 */
} CombatSide;
extern CombatSide CE_Combat[2];
extern u8 CE_CombatRules;   /* 0 = Rebalance (default on this branch), 1 = Classic */
```

`attack_stock` is derived after every meter change: `attack_stock = meter / 25600`.

### 4.3 Tuning data (single source)

`tools/combat/combat_tuning.json` is the only place values are typed. `tools/combat/gen_tuning.py`
emits `decomp/game_flow/c_build/combat_tuning.h`; the offline simulator and the emulator harness load
the same JSON. A value change is: edit JSON, regenerate, re-import, rebuild. No rule code changes.

```c
typedef struct CombatProfile {      /* 12 bytes */
    u8  rate_q8;        /* recharge rate / 256 scaled by 2: 128 = 1.00x (0.85 -> 109)      */
    u8  category;       /* primary | secondary << 4 (section 11)                           */
    u8  kd[2];          /* knockdown turns: [0] light, [1] heavy (0..2)                    */
    u16 transfer[2];    /* points moved to the attacker on a hit                           */
    u8  effect;         /* 0 none, 1 siphon, 2 curse, 3 gravity                            */
    u8  effect_arg[2];  /* effect strength per attack strength (meaning per effect)        */
    u8  flags;          /* bit0 light hit arms a solo steal, bit1 heavy does               */
} CombatProfile;
```

Global values (`CombatGlobals`): base rewards, comeback slope and deficit, solo gain factor,
start meter, defence rewards and penalties, CPU probabilities, Phase 3 thresholds. Defaults are in
sections 5 to 10.

### 4.4 Identity

```c
/* NEW CE. Returns the row of CombatProfiles[] for a side. */
int Combat_ProfileFor(int side);
```

Order of tests: bound roster id (`g_RosterBound[side]`, `g_Roster[side]`) first; then `actor[4]`
with `g_PlayerCostume[side]` for id 0 (costumes 4 and 5 are Hamm, 2 and 3 Frida); then the plain id.
Phase 2 maps Hiro 8, Hamm, Pinky 21 and Pander 6 to their rows and everything else to row 0
(generic).

**Alternate versions are separate identities (user decision).** Hiro (1G), roster id 35, does not
use Hiro's row, and no 1st Groove variant inherits its counterpart's effects. In the prototype every
alternate version uses the generic row; each gets its own row and effects in Phase 4. The lookup
must therefore never fall back to `BaseCharacter[id]` for a profile. Costumes of one character
(Hamm's 4 and 5, a native character's second costume) are the same identity.

### 4.5 Event flow inside `Match_JudgeBar`

```
D6a  situation per side (incoming, idle)            unchanged
D6b  judge each side; CPU decisions                 + CPU light/heavy and defence policy
     classify response                              + Counter; knocked-down and pose rules
D6c  resolve incoming                               -> Combat_Resolve(side, outcome)
D6d  launch                                         -> Combat_TryLaunch(side, strength)
D6e  streak, score                                  + Combat_OnAward(side, cmd, points)
                                                      (meter gain, siphon, curse, purify, progress)
D6f  timers, next command                           + Combat_EndBar(side) (status and kd countdown)
```

Outside D6 there are three touch points: match reset, the stock HUD, and (Phase 2, Pander) the
command row drawing. All three are already CE C or have a prepared hook.

### 4.6 Code and data budget

| Piece | Estimate (bytes, `-Oz`) |
| --- | --- |
| Phase 1: meter, reset, identity, HUD gain and fill, CPU gate | 700 to 900 |
| Phase 2: strengths, defence matrix, knockdown rules, four effects, cues, CPU policy | 2,600 to 3,400 |
| Phase 3: progress and level | 250 to 400 |
| Data: 5 profiles, globals, 2 state records | about 180 |
| **Total through Phase 3** | **3,700 to 4,900** |
| Added 2026-11-18 (5.7): liquid fill, orbs, shake, aura on the collecting dancer (Phase 1; procedural aura) | 1,250 to 1,900 |
| Added 2026-11-18 (5.8): blue Block tint (Phase 2) | 150 to 250 |
| **New total through Phase 3** | **5,150 to 7,050** |

Available today: about 148 bytes. Phase 0 must produce the rest (section 14).

### 4.7 PlayStation constraints

| Resource | Use | Note |
| --- | --- | --- |
| RAM | 32 bytes of state, about 180 bytes of tables, code inside reclaimed Game Flow ranges | no new allocation, no heap, nothing outside the overlay's existing footprint |
| CPU | a few dozen instructions per side per judged bar; one division per side per bar | the per-frame path gains only the HUD work below |
| GPU packets | at most 10 words per side for the fill, about 10 for a status marker, none extra for the command row transforms | measure against the primitive buffer on the busiest stage |
| Timing | all rules run at the existing judgement point; timers use `g_FrameStep` | identical at 60 and 30 fps |
| Portability | integer arithmetic only, no host-side data, no emulator-only behaviour | real-hardware check in Phase 5 |
| Disc | no new assets through Phase 3 | single-disc budget unaffected |

### 4.8 Save and configuration compatibility

- Phases 0 to 3 write nothing to the memory card. The rule switch is a RAM-only byte, like the DEBUG
  CPU LEVEL override, and resets to Rebalance on boot.
- If the switch later becomes a saved TWEAKS option, it needs one bit in the expanded save block
  (`notes/native_ids/SAVE_BLOCK.md`); which bits are still free was not mapped for this plan.
- Controller remapping needs no change: Jammer and Dodge already follow each player's mapping, and
  the history words used by either heavy input are remapped together.

---

## 5. Universal combat-system changes

These apply to every side in every match type, through the generic profile unless a prototype row
says otherwise.

### 5.1 Resource

| Rule | Value | Where |
| --- | --- | --- |
| Meter per circle | 100 points (25,600 in Q8) | `CombatGlobals.circle` |
| Capacity | 200 points | clamp in `Combat_AddMeter` |
| Start | 100 points: exactly one filled circle | `CombatGlobals.start`; `Combat_Reset` |
| Light cost | 100 | `Combat_TryLaunch` |
| Heavy cost | 200 | same |
| Practice | never spends, never draws (as vanilla) | unchanged test `g_GameType != 3` |

`Match_ResetState` still writes `attack_stock = 2` in its per-side loop; `Combat_Reset`, called
right after that loop (section 13, Phase 1), overwrites it with the derived value. In Classic rules the meter starts at 200 and never gains, which reproduces
vanilla stock exactly.

### 5.2 Recharge event

Meter is awarded in D6e, once per judged bar, only when the judged result is a completed dance
command (ids 1..42 or 50..80). This is the "successful finishing command" the brief asks about, and
it is the right event: preliminary inputs earn nothing, so a 7-step Mix command earns the same as a
3-step one.

| Result | Base reward |
| --- | --- |
| Completed move, Good | +12 |
| Completed move, Just | +18 |
| Miss, wrong command, no press, Jammer, Dodge | 0 |
| Two-bar move (ids 4, 10, 16, 22, 30, 36, 40, 42) | twice the reward (it occupies two bars) |
| Streak word bonus: streak 6, 7, 8 | +4, +6, +8 on top |
| Solo bars | reward times 0.5 (`solo_gain`) |

`MeterGain = Base * CharacterRate * ComebackMultiplier * SectionFactor`, in Q8 (section 8).

### 5.3 Blue-circle display

- Keep the sprite, positions, palettes and losing animations.
- `Hud_AnimateAttackStock`: when `stock > shown`, set `shown = stock`, reset the idle frame and start
  a short gain flash (reuse idle palette rows in reverse; no new palette data). This also removes the
  out-of-bounds read.
- Partial progress: after the base sprite, draw one extra clipped copy of the frame that has one more
  circle, covering only the next circle and only its lowest `h` rows, `h = 14 * partial / 100`
  rounded down. The circle fills from the bottom. P1 uses a sprite, P2 the mirrored quad. Cost: 5 or
  10 packet words per side.
- When the meter is full, nothing extra is drawn. No new permanent HUD element is added.
- ~~If the fill reads poorly at 14 pixels, the fallback is to speed the idle palette cycle with
  progress.~~ Superseded by the user's decision of 2026-11-18 (5.7): the fill is a liquid.

### 5.7 Meter feedback: liquid fill, orbs, shake (user decision, 2026-11-18)

The user asked for three things on top of 5.3; they replace its plain bottom-up clip.

1. **Start with one circle** (as 5.1) and **fill like a liquid.** The partial circle is drawn as a
   liquid surface, not a straight edge: the top row of the clipped copy follows a small sine wave
   (amplitude 1 px, two crests across the 10 px circle, phase advancing each frame), and the level
   eases toward its target (`hud_fill` approaches the real fill by about a quarter of the gap per
   frame) instead of jumping. A gain makes the surface slosh: the amplitude rises to 2 px and decays
   over about 20 frames. Implementation: one clipped sprite per column pair (5 strips of 2 px) or
   per column (10 strips) with a per-strip height; choose the cheaper that still reads as a wave in
   the emulator. Same P1 sprite / P2 mirrored-quad split as 5.3.
   **Look of a filling circle (user, 2026-11-18):** while a circle is filling it is drawn slightly
   darker and does not glow; a circle glows only once it is completely full. Mechanism: the liquid
   strips use a fixed idle palette row (no palette cycling) and a reduced texture modulation (about
   0x60 instead of the neutral 0x80, tuned in the emulator); the full circles keep the native idle
   glow cycle of 3.5.
   **Second circle full (user, 2026-11-18):** when the meter reaches two full circles, play the flash
   sound the combo finisher uses: `g_SfxSide = side; Sfx_Play(0x0F, -1, -1, -1)` (the call D6 makes
   for a two-bar finisher, match_judge.c). Once per crossing of the 200 mark, not every frame at full;
   played when the drawn level reaches full (after the orbs arrive), not when the rules add the meter.
2. **Orbs from the source of every meter change.** Modelled on the blue power orbs of the user's
   reference clip (a Kirby Super Star Ultra Meta Knightmare recording, measured frame by frame at
   30 fps; no asset or code is taken from that game):
   - spawn at the screen position of whatever caused the change (the dancer whose bar earned meter,
     the attacker refunded by a Block, the defender rewarded for a Dodge or Counter); project the
     actor's root to screen with the GTE, as the pop-up words do;
   - **pop**: initial velocity away from the target with a little upward kick, decelerating over
     about 6 frames, one orb per 6 meter points (1 to 4 orbs), staggered by 2 frames;
   - **home**: then accelerate along a gentle curve to the side's stock circles, arriving in about
     12 to 16 frames;
   - **look (user, 2026-11-18): the same blue glow and colour as the attack stock circles.** Each orb
     is one circle cut from the stock sprite (HUD sheet 0, the 23x14 frame of 3.5, one circle's
     half), drawn with the stock's own palette rows so it glows and cycles like the circles; no new
     art. From the clip only the motion and a flicker are kept: every third frame the orb is drawn
     at a brighter idle palette row or skipped, which reads as the sparkle;
   - the meter value changes at once (rules never wait for the animation); the drawn liquid level
     only starts rising when the first orb of that gain arrives;
   - spends, losses and Classic rules spawn no orbs. Practice does not draw the stock, so no orbs.
3. **Shake on arrival.** Each arriving orb shakes that side's circles: offset 1 px, alternating
   direction every frame, for 6 frames (restarted, not stacked, by later orbs).
4. **Aura on the dancer collecting the orbs (user, 2026-11-18).** While a side gains meter, its dancer
   is wrapped in a blue, magical aura in the style of Joker's Rebel's Guard in Smash Ultimate (look
   reference only; nothing is taken from it): a shimmering blue glow hugging the body with a brighter
   rim and a few rising sparks.
   - on: when the first orb of a gain leaves its source; off: fades out over about 8 frames after the
     last orb of that gain arrives (a new gain during the fade brings it back to full);
   - drawn by the CE HUD code in screen space, centred on the dancer's projected root (GTE projection,
     as the orb source) and sized from the dancer's on-screen height; additive blend (semi-transparency
     mode 1) so it glows over the stage; a soft body glow plus a thinner rim, pulsing in size and
     brightness;
   - optionally a light blue tint of the dancer itself through the colour matrix and back colour
     (the 5.8 mechanism), so body and aura read together; decide from the capture;
   - art (user, 2026-11-18: new effects may be created, with Rebel's Guard's aura as inspiration):
     an original CE effect is allowed and preferred over a poor reuse. **Chosen by the user: the
     procedural aura** (needs no VRAM): additive gouraud polygons forming 8 to 12 pointed flame wisps
     (thin triangles, like candle-flame tips) spaced around the dancer's outline, bright blue-white at the
     body and fading to transparent at the tip; each wisp sways sideways on its own sine phase and its
     tip flickers upward (grows and shrinks a little), so the outline looks like soft blue fire; plus a
     soft oval glow behind the body;
     sparks are small additive diamonds in the orb colour drifting up and fading. Second choice: a
     small new CE glow texture (it needs a free VRAM/CLUT area, which must be found and recorded
     first). Third: existing glow art (the stock circle's blue glow, scaled) or a native effect. Only
     the impression of Rebel's Guard is borrowed (blue, shimmering, wrapping the body); no shape,
     texture or animation is copied from it;
   - must not cover the HUD, the pop-up words or the opponent's attack effects; draw it in the
     ordering-table slot just behind the dancers if the HUD slot covers too much;
   - same rules as the orbs: no aura for spends, losses, Classic rules or Practice.
   Show the user a capture before building further on it.

State: one small orb pool in the compiled unit (8 orbs x 8 bytes) plus a shake counter, the
surface phase and an aura level per side.

### 5.8 Block shows a blue guard (user decision, 2026-11-18)

When a defence resolves as **Block** (R2 on a Good, not the Just **Dodge**), the defender plays its
blocking animation (clip `0xAB`, 7.2) **and is tinted blue for the duration**, like Joker's Rebel's
Guard in Smash Ultimate. Dodge, Counter and Reflect are not tinted.

- Mechanism found for this: every dancer draw loads its own colour matrix and back colour from the
  character record (`char + 0x157C` colour matrix, `+ 0x159C` back colour; `SetColorMatrix` then
  `SetBackColor`, call site `8002C454`, see `notes/pinky_port/PINKY_PORT_TECHNICAL_ANALYSIS.md` and the
  port overlays that reuse it). The tint saves those 0x23 bytes, writes a blue-weighted colour matrix
  (red and green rows scaled down, blue row kept) and a blue back colour, and restores the saved
  bytes when the block clip ends or the match resets. A slow pulse of the back colour (a few steps
  per frame) gives the shimmer.
- Pitfalls to check first: other code that rewrites those bytes during the clip (hype/Fever lighting
  changes are suspected by the Pinky notes), the port overlays that copy them for props, and the
  restore on retry/CONTINUE and on a match ending mid-clip.
- Rebel's Guard is the look reference only; no asset is taken from it.

### 5.4 Strengths for the whole roster (generic profile)

| | Light | Heavy |
| --- | --- | --- |
| Cost | 1 circle | 2 circles |
| Knockdown | 0 turns (the resolution bar's move is voided) | 1 turn |
| Points to attacker | 250 | 700 |
| Arms a solo steal | no | yes |
| Effect | none | none |
| Attacker animation | the character's own Jammer clip and overlay effect, unchanged | same |
| Victim animation | the victim's own one-foot miss stagger (see 9.2) | the attacker's reaction clip, time-fitted to 2 bars |

Generic recharge rate is 1.00x. The 1-turn generic heavy is the user's choice over vanilla's 2 turns,
so that only Power characters knock down for two.

### 5.5 Compatibility rules

- Reflects never cost meter (as vanilla).
- Every outcome maps onto a state pattern the overlays already handle: hit (`hit_flag_a = 1`, state
  0), not hit (state 0), reflect (state 2, power +1). Counter uses "not hit" plus effect `0x15`.
- The JAMMER hint keeps reading `attack_stock`. It must also hide while the opponent is knocked down.
- Easy mode needs nothing special: Jammer is O and Dodge is X through the mode tables.

### 5.6 Attract mode (title-screen demonstration)

**Finding.** The demo is not a recording. It is a normal match with both sides driven by the CPU
code and live random numbers (section 3.10). There is nothing to desynchronise and nothing to
regenerate.

| Question from the brief | Answer |
| --- | --- |
| Initiation, playback | Idle timer on the title, states 10 and 11, `Match_UpdateFrame` called directly. |
| Prerecorded input or script? | Neither. CPU level 90 on both sides. |
| Does one starting circle break scripted attacks? | There are no scripted attacks. The CPU launches only when its stock test passes, which follows the meter. |
| Do recharge, strengths or knockdown lengths affect synchronisation? | No. Animation and judgement are driven by the music clock in every mode. |
| Do scoring and comeback changes make it diverge? | Every demo already differs; there is no reference run. |
| Do Mix command changes matter? | The demo uses Normal mode. Normal lists change only if Phase 3 revises them, and the CPU handles any list of 2 to 7 steps. |
| Does it assume attack animations, invulnerability or solo outcomes? | No demo-specific logic was found. It ends by timer before the song ends. |

**Strategy.** Run the demo under the active rule set. Do not add a legacy configuration for it and do
not disable anything globally.

**Risks to cover in testing.**

- The stock animation fault of 3.5 would show in the demo as soon as a CPU side recharges. Phase 1
  fixes it for every mode.
- A CPU at level 90 with a rechargeable meter attacks more often than before. That is acceptable in a
  demonstration, and the CPU rates are tunable (7.3).
- The demo's two CE edits (`0x8001E244` song-title load, `0x8001E264..0x8001E288` costume packing)
  are outside the battle code and are not touched.

**Acceptance.** Test T22: the demo starts from idle, plays without crash, softlock or an invalid
stock frame, ends on Start and on timeout, and returns to the title or the opening movie, in 10 cold
boots.

---

## 6. Four-character prototype specifications

All numbers are provisional defaults in `combat_tuning.json`.

| | Hiro (8) | Hamm (id 0, costume 4/5) | Pinky (21) | Pander (6) |
| --- | --- | --- | --- | --- |
| Recharge | 1.10x | 0.85x | 0.95x | 0.90x |
| Light knockdown | 0 | 1 | 0 | 1 |
| Heavy knockdown | 1 | 2 | 1 | 2 |
| Light transfer | 450 | 200 | 150 | 200 |
| Heavy transfer | 500 | 600 | 400 | 500 |
| Effect | Siphon (heavy only) | none | Curse | Gravity |
| Light arms steal | no | no | no | no |
| Heavy arms steal | yes | yes | yes | yes |
| Native reaction clip | `0xC9` | Heat's row (`0xCA`, burger effect in his overlay) | her own table row (template Kelly) | `0xCC` |

### 6.1 Hiro: Spotlight Theft

- **Light.** No knockdown. 450 points move from the victim to Hiro at once (a 900-point swing). This
  is the largest light transfer in the game and Hiro's whole light effect.
- **Heavy.** 1-turn knockdown, 500 points at once, then **Siphon**: for the victim's next 6 judged,
  successful bars, 25% of each award (after bonus doubling) goes to Hiro instead. Total diverted is
  capped at 1,200 (`status_budget`). The status ends at the cap, after 6 awards, or at song end.
- **Caps.** Worst case 1,700 points moved for two circles (a 3,400 swing). Solo specials are siphoned
  at the same 25% and count against the same cap, so a solo cannot be drained.
- **Hooks.** Immediate transfer in `Combat_Resolve`; siphon in `Combat_OnAward`.

### 6.2 Hamm: Crushing Power

- **Light.** 1-turn knockdown, 200 points.
- **Heavy.** 2-turn knockdown, identical in length to a vanilla hit, so the burger and the flattened
  reaction play at native speed. 600 points. Arms the steal with the widest window (section 9.4).
- **No status.** Row has `effect = 0`.
- **Loop check.** At 0.85x and all Justs he earns about 15 points per bar: a light every 7.5 bars at
  best, against 2 bars of lockout. The launch and resolution rules of 9.1 forbid any follow-up.

### 6.3 Pinky: Tarot Curse

- **Light.** No knockdown, 150 points, **Curse 1**: awards reduced by 10%.
- **Heavy.** 1-turn knockdown, 400 points, **Curse 2**: awards reduced by 25%.
- **Purification.** Each Just on a completed move lowers `purify` by one. Curse 1 starts at 2,
  Curse 2 at 4. At zero the curse ends. One Just can never cleanse.
- **Limits.** Curse 1 removes at most 600 points and lasts at most 8 judged bars; Curse 2 at most
  1,500 points and 16 judged bars. Unjudged bars (knockdown, sitting out a solo) do not count.
- **What it touches.** Only the points added to the score. Command recognition, timing, streak,
  pop-up words, lamp meter, meter gain and (after Phase 3) the command level are unaffected. Removed
  points are not given to Pinky.
- **Solos.** The curse persists into a solo and applies to specials. It ends with the song.
- **Stacking.** One status per side. A new status replaces a weaker or equal one and restarts its
  counters; a weaker one is ignored while a stronger is active. Phase 4 revisits this for the full
  roster.

### 6.4 Pander: Gravity Shift

- **Light.** 1-turn knockdown, 350 points (200 until 2026-11-19), **Gravity 1**: the victim's next 2 offered
  commands are drawn **mirrored** (the row reads right to left).
- **Heavy.** 2-turn knockdown, 850 points (500 until 2026-11-19), **Gravity 2**: the next 3 offered commands are drawn
  **rotated 180 degrees** (order reversed and each arrow drawn as its opposite), and the four-beat
  guidance is hidden for those commands.
- **The valid inputs never change.** Only the drawing changes, so there is no mismatch between what
  is accepted and what the command is.
- **Communication.** The command frame is tinted and pulses for the last beat before the first
  affected command; the tint stays while the effect lasts. The effect starts only at a command
  boundary after the victim is back up, never inside a bar.
- **Implementation.** `Hud_DrawCommandRow` is already CE C (slot `0x800981D4`). Mirroring reverses
  the x step. Rotation also swaps each arrow's sprite for its opposite (each direction has its own
  sprite); circle, cross and square are symmetric; triangle stays upright.
- **CPU victims** cannot see the HUD. For them Gravity gives the affected commands an extra slip
  chance (`steps_entered = -1` with probability `gravity_cpu_slip`, default 35% and 60%).
- These transforms (mirror for light, rotation with hidden guidance for heavy) are confirmed by the
  user.
- **Stronger, because his commands stay the hardest (user, 2026-11-19):** "Robo-Z and Pander's commands can
  still be the most difficult, their attack powers can just be stronger to account for that". Pander's
  meter rate is 1.00 (was 0.90) and his transfers 350 / 850 (generic 250 / 700). Robo-Z Gold (11) and
  Robo-Z (1G) (38), whose Mix lists are the other reference, get a row of their own: rate 1.00, knockdown
  1 / 2 turns, transfers 350 / 900, no status effect.

---

## 7. Attack input and defensive interaction design

### 7.1 Light and heavy input: evaluation

| | Candidate A: tap, or hold and release | Candidate B: command completion |
| --- | --- | --- |
| Light | R1 pressed inside the Good window | R1 pressed inside the Good window |
| Heavy | R1 pressed before the window opens, **released** inside it; timing judged at the release | The offered command's preliminary steps entered, then R1 instead of its final button |
| Data needed | released word at history +4 (exists, 60 Hz) | `SideAnim.steps_entered` and `MatchSide.command_len` (exist) |
| Code touched | a CE wrapper around `PadJudge_FinishBar` that scans for a release; about 200 to 300 bytes; a new unicorn test | none in the pad judge; about 40 bytes in D6b |
| High tempo | a bar is 90 ticks at 160 BPM; hold must begin at least 6 ticks before the beat; viable | viable; difficulty equals the offered command's |
| Accidental heavy | an early press that happens to be released in the window spends both circles | entering the arrows and then deciding to attack gives a heavy |
| Choosing light with two circles | tap | press R1 without completing the arrows |
| Easy mode | hold O | arrows, then O |
| CPU | synthetic flag | synthetic flag |
| Fit with the design goal | a pure execution test, independent of the dance | a heavy attack requires dancing the command: rhythm skill gates combat power |

**Decided by the user: Candidate B.** Candidate A is not built; the table above stays as the record
of why, and of what A would need if it is ever wanted. Reasons for B: it has no pad-judge risk, is
testable with the existing harness, and expresses the project's hybrid goal. Its known costs:

- Heavy difficulty differs by character and level (Robo-Z's 7-step commands against Heat's 3-step
  ones). This is consistent with Mix identity but must be watched in balance testing.
- A bar whose offered command has fewer than 2 preliminary steps cannot produce a heavy. The hint
  shows only JAMMER on those bars. (Heat has one such Mix command, Hiro one.)

**Further rules.** A heavy input with only one circle becomes a light. Any R1 input while an attack
is incoming is a defence; strength does not apply. No button is added.

**Just launch.** If the launching R1 is Just, 15 meter points are refunded at once. A Good launch
gets nothing extra and is otherwise identical, so normal timing stays fully usable.

**Telegraph.** The defender has one full bar. A heavy drains both circles at launch, plays sound
`0x0F`, and shows a warning band at the defender's hints. A Good R1 (Counter) fails against a heavy and
a Just R1 (Reflect) beats it, so PARRY stays offered (decision 17, 2026-11-19).

### 7.2 Defence matrix

| Defender input | Name | Against light | Against heavy |
| --- | --- | --- | --- |
| R2, Good | **Block** | No hit, no knockdown, no effect. Clip `0xAB`. Attacker refunded 25 meter. | Same, and 200 points pass to the attacker. |
| R2, Just | **Dodge** | Nothing lost, no refund to the attacker. Defender +10 meter. | Same. |
| R1, Good | **Counter** | No hit, no knockdown, no effect. Defender -250, attacker -150 (points are removed, not moved). Defender +20 meter. Effect `0x15` clash. | **Fails:** full heavy hit. |
| R1, Just | **Reflect** | Sent back at the same strength, power +1 (vanilla path). | Same. |
| Dance move, nothing, wrong | none | Light hit. | Heavy hit. |
| Second bar of a two-bar move | Pose Guard | Whiff (vanilla). | Reduced (section 9.5). |
| Knocked down | Wake-up | Whiff. | Whiff. |

Why Block is never strictly worse than Counter:

- Against a heavy, Block works and Counter fails.
- Against a light, Block costs the defender no score and gives the attacker 25 meter back; Counter
  costs the defender a net 100 points (and 250 absolute) for a 45-point meter swing in the defender's
  favour. That is a trade, not a dominance.
- Just inputs beat Good inputs on both buttons, so timing is rewarded. A mistimed Reflect becomes a
  Counter (risky against heavy); a mistimed Dodge becomes a Block (always safe). R1 stays the
  high-risk side and R2 the safe side, as in vanilla.

Other rules:

- **Counter is terminal.** The attack ends (`attack_state = 0`, power 0); nothing is put in flight,
  so it cannot be countered or reflected.
- **Reflect** keeps vanilla limits: with fewer than 4 beats left in the section it only cancels.
- **A reflected attack carries its owner's profile.** If it lands on its owner, the owner takes
  their own effect and the reflector receives any transfer. Each reflect adds 100 to the transfer
  (vanilla added 200 to a 1,000 base).
- **Leader's defensive edge.** The side that leads earns up to 1.5x the Dodge and Counter meter
  rewards, scaled by the same deficit fraction as the comeback multiplier. No timing window changes.
- **Classic rules** use the vanilla column for every cell.

### 7.3 CPU behaviour

Vanilla [S]: a CPU side attacks only in a shared section with stock, on a 1 in 32 roll per bar and
then `rand % 90 < level + 30`. Over 38 shared bars that is about one attempt per match, so the CPU
rarely spends even its two vanilla attacks. It answers an incoming attack when
`rand % 200 < level + 60`, choosing Dodge or Jammer by `rand % 280` against `level + 50`; whether
that answer is Just comes from its ordinary timing roll.

Rebalance defaults (all in the tuning data, per level through the existing formulas):

| Decision | Rule |
| --- | --- |
| Launch chance | the 1 in 32 roll becomes `(1 + full circles)` in 32, doubled while the CPU trails by more than half the comeback deficit |
| Strength | with two circles: heavy with probability `level / 128`, otherwise light |
| No launch | while the opponent is knocked down (it would be refused) |
| Defence against heavy | if the roll chose Jammer and the timing roll is not Just, switch to Dodge with probability `level / 128` (a Good Jammer would be a failed Counter) |
| Gravity | extra slip chance on affected commands (6.4) |
| Pander as campaign boss (`actor[0] == 0`) | native special cases kept: no spontaneous attacks, forced failure after ahead beat 55 |

Outcomes need no CPU-specific code: a CPU Dodge or Jammer resolves through the same matrix.

---

## 8. Scoring and meter mathematics

### 8.1 Fixed point

```
deficit   = max(0, score[opponent] - score[side])
full      = comeback_deficit * N / 256            /* default 10000, scaled like the game's own thresholds */
f_q8      = min(256, deficit * 256 / full)
comeback  = 256 + (comeback_slope_q8 * f_q8 >> 8)  /* slope 102 -> 1.00x .. 1.40x */
gain_q8   = base_points * 256
gain_q8   = gain_q8 * rate_q8 >> 7                 /* rate 128 = 1.00x */
gain_q8   = gain_q8 * comeback >> 8
gain_q8   = gain_q8 * section_q8 >> 8              /* 256 in "both", 128 in solo */
meter     = min(51200, meter + gain_q8)
```

All 32-bit; the largest intermediate is under 2^24. One division per side per judged bar.

**Scaling the deficit by N/256** is a change from the brief's flat 10,000, and is recommended: every
native threshold scales this way, and final scores range from about 27,000 (Hamm's stage) to 52,000
(Pander's). At N = 248 the full bonus arrives at 9,688; at N = 384 at 15,000. The user accepted
the scaled form.

| Deficit (N = 256) | Multiplier |
| --- | --- |
| 0 | 1.00x |
| 2,500 | 1.10x |
| 5,000 | 1.20x |
| 7,500 | 1.30x |
| 10,000 and above | 1.40x |

### 8.2 What the proposed rewards produce

Method: expected-value walk over each chart's bars (both and own-solo bars interleaved in
proportion), 0.9 judged commands per bar to allow for two-bar moves, the side spends a circle as
soon as it has one in a "both" bar. Solo factor 1.0 and no finisher bonuses, so these are slightly
conservative for skilled play and generous for solos. Player models are the baseline harness
profiles (Expert 99% Just, Accurate 87% Just, Good 0% Just, Beginner about 45% success). **This is
arithmetic, not a measurement.**

Light attacks per match per side (heavy-only count in brackets):

| Stage | +8 / +12 | +10 / +15 | **+12 / +18** | Accurate at 1.40x, +12/+18 |
| --- | --- | --- | --- | --- |
| Kelly (44 bars) | Accurate 4 (2), Good 3 (1) | 5 (3), 4 (2) | **6 (3), 5 (2)** | 8 |
| Heat (50) | 5 (2), 4 (2) | 6 (3), 4 (2) | **7 (3), 5 (2)** | 9 |
| Shorty (60) | 6 (3), 4 (2) | 7 (3), 5 (2) | **8 (4), 6 (3)** | 11 |
| Robo-Z (64) | 6 (3), 5 (2) | 7 (4), 5 (2) | **9 (4), 6 (3)** | 11 |
| Pander (80) | 8 (4), 6 (3) | 9 (5), 7 (3) | **11 (5), 8 (4)** | 14 |
| Beginner, any stage | 2 to 3 | 2 to 4 | **3 to 5** | |

Reading:

- Vanilla allows 2 attacks per side. +12/+18 gives an accurate player about 3.5 times that on Heat.
- If both accurate players spend everything as light attacks on Heat, 14 exchanges each occupy one
  bar of each player: about 37% of the 38 shared bars. At +8/+12 it is about 26%.
- A light attack is far weaker than a vanilla hit (250 points and no lockout against 1,000 points
  and two bars), so total disruption is closer to vanilla than the count suggests.
- Song length matters: the per-bar rate is constant, so Pander's stage has 11 where Kelly's has 6.
  Scores scale the same way, so the ratio of attack value to score stays roughly constant.

**Default and target.** Ship +12/+18 as specified. The Phase 5 target is that two Accurate players
spending freely put exchanges in 20% to 35% of shared bars. If measurement lands above that, the
first lever is the base pair (to +10/+15), not the cost.

### 8.3 Exploit review

| Risk | Assessment | Guard |
| --- | --- | --- |
| Falling behind on purpose | At 1.40x the extra is 5 to 7 points per bar: one extra circle per 15 to 20 bars. A light attack is worth a few hundred points; a 10,000 deficit costs far more. Not profitable. | none needed; verify in simulation |
| Score swings before a solo | The multiplier is recomputed every bar and is continuous. | none |
| Attacks giving outsized comeback | A transfer of X narrows the gap by 2X, which lowers the attacker's own multiplier. Self-limiting. | none |
| High- versus low-scoring songs | Without scaling, a 10,000 gap is 37% of a Hamm-stage score and 19% of a Pander-stage score. | `full` scaled by N/256 |
| Farming meter while defending | Dodge +10, Counter +20, each only when an attack was actually incoming, which cost the attacker 100. | rewards below cost |
| Colluding refunds | Block refunds 25 of 100. | refund below cost |
| Over-filling | Gains above 200 are lost. | clamp |
| Solo snowball | A stolen 12-bar solo is worth up to 216 points of meter at full rate. | `solo_gain` 0.5 |
| Launch and gain in the same bar | Impossible: a launch bar's result is `0x6E`, which earns nothing; launch is decided before D6e. | ordering |
| Two-bar moves under-earning | They are judged once for two bars. | double reward |
| Tier loss from theft and curses | Real in Phases 1 and 2: stolen points still lower the score-derived level. | Phase 3 removes it; note in Phase 2 test reports |

### 8.4 Score-changing effects, order of operations in D6e

```
points  = CommandPoints[cmd] (+30 or +60 if Just)        native
points  = points * 2 if bonus bars                       native
points -= curse share   (capped by status_budget)        NEW, victim side
divert  = siphon share  (capped by status_budget)        NEW, victim side
score[side]  += points - divert
score[owner] += divert
```

Meter gain uses the base reward table, never `points`, so curses and siphons do not slow the
victim's recharge.

---

## 9. Knockdown and solo interactions

### 9.1 Knockdown model

- A hit of `T` turns sets `bars = recover_bars = sitout_bars = T + 1` and `kd_bars = T + 1`
  (vanilla is T = 2). `kd_bars` counts down in `Combat_EndBar`.
- **Launch rule.** `Combat_TryLaunch` refuses while the opponent's `kd_bars > 0`. Refusal is the
  vanilla refusal: no cost, clip `0x7B`, the bar is spent. The JAMMER hint is hidden in that state so
  the refusal is not a surprise.
- **Resolution rule.** An attack that resolves on a side with `kd_bars > 0` whiffs: it is cleared
  with no effect. This covers a reflected attack returning while its owner is down.
- **Result.** After a knockdown ends the victim always gets one judged bar that cannot be attacked,
  and can defend the earliest possible next attack. A knockdown can never be extended.
- **`autohit` (ids 6, 7, 15).** Under Rebalance rules the special case is removed, since the two
  rules above supersede it. Classic keeps it. (Accepted by the user.)
- **Cost of a refused or whiffed attack.** A refusal costs nothing but the bar. A whiff on a downed
  side has already been paid for at launch and is not refunded.

### 9.2 Animation

| Turns | Victim clip | Length | Status |
| --- | --- | --- | --- |
| 2 | attacker's reaction clip | 3 bars | native |
| 1 | attacker's reaction clip | 2 bars (1.5x speed) | [I] validate visually |
| 0 | the victim's own miss animation in which the dancer staggers on one foot (user decision), with the hit flash, shake, vibration and voice | 1 bar | **clip `0x7C`** (user's pick from the captures, 2026-11-18) |

- The attacker's Jammer clip, projectile and impact effect are unchanged at every strength; the
  overlays key off `hit_flag_a`, which is set for every hit.
- For a 0-turn hit the reaction **effect** (`HitReaction[attacker]`, for example Hamm's flattening)
  is skipped unless the visual check shows it works on a standing dancer.
- **The 0-turn stagger is clip `0x7C`** (2026-11-18: the user picked it from captures of all six on Heat and
  Shorty, `notes/combat_rebalance_20261117/miss_heat_7C.gif`). The miss animations are the chain of logical
  clips `0x7C..0x81`, one step further per consecutive miss. Before the captures this plan had not identified
  which of the six is the one-foot stagger;
  no project note describes them. Opus views all six on two characters and records the id (the
  first, `0x7C`, is the starting assumption). Requirements when using it for a hit:
  - set only `next_clip`; leave the bar's result at 0, so `last_result`, `streak` and the miss chain
    do not advance and the next real miss still starts at `0x7C`;
  - leave `MatchSide.miss` at 0, so no MISS pop-up and no grey command row appear;
  - it is the **victim's** clip, so it works for every attacker with no per-attacker table;
  - check it on a port and on a paired character (Capoeira or Chichi & Sally), whose miss clips go
    through the same logical ids but different physical clips.

### 9.3 Solos

- No attack or defence is possible in a solo (vanilla; unchanged).
- Statuses persist into solos and are processed in D6e like any other bar. That is all a curse needs
  to work in a solo; no solo code changes for it.
- Meter gain in solos is halved by default.

### 9.4 Solo stealing

- The steal stays. It is armed by `hit_flag_b`, which the native section code reads.
- **A light hit sets `hit_flag_a` only; a heavy hit sets both** (profile flags allow exceptions).
  So only heavy hits steal by default.
- The window follows knockdown length without further code: a 1-turn heavy steals if it resolves in
  the last 2 bars of the shared section, a 2-turn heavy (Hamm, Pander) in the last 3.
- Why this is not one universal best moment:
  - it costs both circles, so it is not available every section;
  - it is telegraphed for a full bar and **Block stops it**, the easiest defence;
  - the defender who expects it can also bait it and Reflect;
  - spending both circles before a solo leaves the attacker without defence-side pressure after it.
- `hit_flag_b` also suppresses the MISS pop-up (`hud_lamp_meter_and_popups.c:490`). A light hit
  voids the bar with result 0, so no MISS is raised. Verify in the emulator.

### 9.5 Finisher protection (Pose Guard)

Existing states: the entering bar of a two-bar move is unprotected; its second bar is fully immune.

| Attack arrives | Light | Heavy |
| --- | --- | --- |
| In the entering bar | Normal resolution (the player chose a finisher over defending). | Same. |
| In the second bar | Whiff (vanilla). | **Guard break:** no knockdown, no status, the transfer is halved, the pose continues. |

- This keeps finishers safe from cheap interruption, removes the "free total immunity" a heavy would
  otherwise waste two circles on, and never punishes a dancer who cannot act.
- Finishers are offered by the chain, not chosen freely, so they cannot be used as an on-demand dodge.
- `pose_guard_heavy` in the tuning data: 0 = vanilla whiff, 1 = guard break (default).

### 9.6 Special solo branches (future; interfaces only)

- Goal: two visible command rows in a solo, a standard route and a higher-scoring, riskier route.
- What the engine needs:
  - a second offered id per side (`CombatSide`, not `MatchSide`), chosen in `Command_SelectNext`'s
    own-turn branch;
  - a second step counter, computed in the existing `CE_TimingRead` wrapper by calling
    `PadJudge_CountCommandSteps` for the second sequence;
  - recognition in `Match_JudgeBar`: if the entered command is 0 and the second sequence is complete
    with its own final button, the result is the second id;
  - a second `Hud_DrawCommandRow` call 22 pixels lower.
- No main-executable pad code changes. The static candidate table at `0x8004F24C` has exactly three
  usable entries and is left alone.
- BAG1 reference: its per-character solo table at `0x80056D10[id]` holds 12 entries
  `{type, score, command}` in chains A, B and C (`tools/bag1_commands.py`). How BAG1 chooses and
  scores among them has not been decompiled; that is the first Phase 4 task.
- Not needed for curses in solos (9.3).

---

## 10. Mix Mode redesign plan

### 10.1 What is true today

- Modes change inputs only; ids, clips and points are shared.
- Access to harder commands comes only from the score-derived level at chain starts and from Just
  jumps inside a chain. Level 4 (ids 23+) needs `18900 * N / 256` points: 18,309 on Heat's stage.
  Dividing that by the scripted players' final scores puts it at about 47% of the song for Expert,
  60% for Accurate and 74% for Good; the real points are later, because scoring speeds up as the
  level rises.
- Losing score lowers the level. Theft and curses would therefore lock players out of harder
  commands, which is the dependency the brief identifies.
- Command lengths: 7 is the hard maximum. Character identity is strong: Robo-Z and Pander use face
  buttons throughout; Heat and Hiro are almost entirely arrows plus one final.

### 10.2 Progression decoupled from score

Replace the body of `Score_UpdateTier` (`0x800986A8`, 0x98 bytes, called only from D6) with a level
computed from **groove points** in `CombatSide.progress`.

| Event | Groove points |
| --- | --- |
| Completed move, Good | +2 |
| Completed move, Just | +3 |
| Two-bar chain finisher completed | +4 more |
| Miss | -1 (not below 0) |
| Hit, theft, curse, Block, Counter | 0 |

- Level thresholds `{16, 32, 48, 64} * N / 256` (the planned `{19, 38, 57, 76}` measured late on
  2026-11-19: a scripted Accurate side reached level 4 at 54 to 57% of the song without attacks and 55 to 70%
  with them; `notes/combat_rebalance_20261117/HANDOFF.md`), in the same form as the native table. The level
  never falls.
- Expected arrival at level 4 on Heat's stage: Expert about 40% of the song, Accurate about 45%,
  Good about 60%; a Beginner tops out at level 1 to 3. (Arithmetic from the profile models; confirm
  with the harness.)
- Score still decides the winner, Fever, hype and panel colours. Only command access changes.
- Classic rules keep the score-derived level.

### 10.3 Command difficulty

1. **Audit first.** Repair `tools/bag2_moves.py` for the relocated pointer tables, then write a table
   of every character, mode and id: step count, face-button share, repeated inputs, and inputs per
   second at that character's own tempo. Only four characters were sampled for this plan.
2. **Budget by tempo.** Preliminary steps must fit between the window opening (previous judgement
   plus 5 ticks) and the final window (4th beat minus 5 ticks): roughly `3 beats - 15 ticks`.

   | BPM | Ticks available | Ticks per input, 6 preliminary steps |
   | --- | --- | --- |
   | 100 | 93 | 15.5 |
   | 125 | 71 | 11.9 |
   | 140 | 62 | 10.3 |
   | 160 | 52 | 8.7 |
   | 180 | 45 | 7.5 |

   Proposal: 7 steps allowed up to 140 BPM, 6 up to 165, 5 above. Pander and Robo-Z keep their
   7-step identity on their own stages by exception.
3. **Raise the floor, keep the shape.** For characters whose Mix lists are arrows plus one final,
   add face buttons to preliminary steps at levels 2 to 4 in that character's own button pair, and
   avoid making any two characters' lists converge.
4. **Tempo cap without new tables.** If a song is faster than the list was written for (future Dance
   Summit 2001 tracks), cap the level by ticks per beat rather than shortening sequences at run time.
5. **Ports and variants.** List changes go through `tools/bag1_commands.py`, each port's
   `install_commands`, the fixed list region in `repack()`, Frida's separate path, and the gates
   `tools/test_port_identity.py` and `check_port_compatibility.py`. 1G variants keep inheriting their
   counterpart's Mix lists.

### 10.4 Staging

Progression (10.2) is small and is the first Phase 3 task, because Phase 2's theft and curse make the
score-derived level worse. Command-table revisions (10.3) are data work across 36 overlays and all
ports and come after the combat prototype is stable.

### 10.5 Groove bar (lamp meter) redesign (user decisions, 2026-11-19)

Harder Mix lists make FREEZE (an 8-move streak) rarer, and the retail lottery already depended on luck: three
shared columns that both players push and that wrap, a random start, and whoever's word lands last. Only 4 of 11
scripted Accurate matches reached the bonus, at 64 to 90% of the song. Under REBALANCE (Classic keeps the retail
lottery):

| Decision | Rule |
| --- | --- |
| Owned lamps + weighted draw | One shared bar of 9 lamps, each in its owner's colour. A full bar opens a roulette over the lamps: each lamp is one ticket, so your odds are your share of the bar. |
| Words worth 1 / 2 / 3 lamps | COOL 1, CHILLIN' 2, FREEZE 3. A word that finds the bar full repaints the opponent's oldest lamps. |
| Once per song, never super early | The draw opens when the bar is full and the song has passed `earliest_q8` / 256 of its beats (40%), or, because FREEZE and the other streak words come late in a song (user, 2026-11-19), from `deadline_q8` / 256 (65%) on a bar of 3 or more lamps, with the roulette over the lit lamps. The prize is the native one: 8 double-point bars, the hype voice, the stage event and the campaign route. |
| A heavy knocks a lamp | A landed heavy turns the victim's newest lamp off (not after the draw has started). |

Rules in full: `decomp/game_flow/BATTLE.md` section 11; implementation, space and evidence:
`notes/combat_rebalance_20261117/HANDOFF.md` ("Groove bar"). Tuning: `combat_tuning.json` `groove`.

---

## 11. Future roster effect architecture

- **Profile row per identity.** Phase 2 has 5 rows; the full roster needs about 40 (480 bytes).
  Alternate versions count as identities of their own (Hiro and Hiro (1G) get different rows and
  different effects), so the row count follows the roster, not the number of character families.
- **Categories** are two nibbles per row, for display and for CPU policy only: 1 Power, 2 Trickster,
  3 Disruptor, 4 Control, 5 Rushdown, 6 Balanced. No rule reads a category to scale an outcome; there
  are no hidden type multipliers.
- **Effects are a small closed set with arguments,** not per-character code:

  | Kind | Hook | Used by |
  | --- | --- | --- |
  | Transfer | resolve | all |
  | Knockdown turns | resolve | all |
  | Siphon (divert share of awards) | award | Hiro |
  | Curse (remove share of awards, Just-cleansed) | award | Pinky |
  | Presentation (command row transform, cue hiding) | HUD draw, next command | Pander |
  | Meter burn or meter gain suppression (future) | resolve, award | Control types |
  | Tempo of recovery (future) | end of bar | Rushdown types |

- **One status slot per side** in the prototype. The roster phase must decide between one slot with
  priorities and two slots (score-type and presentation-type); the struct has room for neither yet.
- **Matchups emerge from numbers:** slow rechargers are pressured by frequent light attacks; curse
  characters are answered by Just accuracy; knockdown characters deny meter by denying bars; meter
  suppression hurts characters that depend on heavies.
- **Character overlays stay visual.** Effect logic lives in Game Flow; an overlay only needs the
  existing flags to play its attack.

---

## 12. UI integration

### 12.1 In-match

| Element | Change | Phase |
| --- | --- | --- |
| Blue circles | gain handling, bottom-up fill of the next circle | 1 |
| JAMMER hint | hidden while the opponent is down; tinted when a heavy is available | 2 |
| PARRY / DODGE hints | a warning band while the incoming attack is heavy; PARRY stays (only a Just one works) | 2 |
| Status marker | small glyph by the score panel while a siphon, curse or gravity is active, with the purify count for a curse | 2 |
| Command row | mirror and rotate transforms, frame tint | 2 |
| Lettering | reuse existing hint words where possible; new words go through `tools/hud_hints.py` into free HUD sheet rows (free rows not yet counted) | 2 |

All of it is drawn by the compiled C in `timing_display.c`, in the pool that Phase 0 enlarges.
Changing the stock packets breaks the retail-equality assertion at `tools/test_timing_display.py:122`
by design; replace it with an equality test under Classic rules plus new expectations under Rebalance.

### 12.2 Character information card (Phase 4)

- Today: `Profile_Draw` (`0x80093FB0`) shows AGE, HGT, WGT, B, W, H and MALE/FEMALE from
  `Select_Profiles[24]` (`0x800A3000`, 12 bytes, keyed by select object). It shows only in 1P select
  and on the idle side. There is no page mechanism. 1G variants and roster ids show their family's
  card.
- Free buttons on the select screen appear to be Square, L2 and R2 (no tests found in the readable
  select C).
- Plan: a page byte per side toggled by Square; a second draw path in `Profile_Draw` for the combat
  page; a combat text table keyed by **combat identity**, not select object, so variants can differ.
- Content per character: primary and secondary category, light effect, heavy effect, recharge (three
  steps: SLOW, MID, FAST), knockdown turns, one strength, one weakness, one line of advice.
- Constraints: font 1 has capitals, digits and a few symbols only, 60 characters per draw call; the
  select package had 236 bytes free at the last measured build; the Studio C receipt and
  `tools/test_select_stats_labels.py` / `test_select_variants.py` must be updated.
- The text table can be generated from `combat_tuning.json` so the card cannot drift from the rules.

---

## 13. Exact file-by-file implementation steps

New files are marked NEW. Paths are relative to the worktree.

### Phase 0 files

| File | Change |
| --- | --- |
| `decomp/game_flow/c_build/match_judge.c` NEW | Compilable reconstruction of D6 as `void Match_JudgeBar(int human0, int human1)`, from `match_update_frame.c` lines 383 to 770 and the current Studio instructions, including the `cpu_level` reads. Mark it "original logic, reconstructed". |
| `tools/timing_display.py` | Compile `match_judge.c` (and later `combat.c`) into the same unit or link set; add a slot `(None, <D6 start>, <D6 size>)` after the call stub; write the stub (`jal Match_JudgeBar` with the two human flags, then jump to the instruction after the native `jal Command_SelectNext` at `0x8009C5EC`); move the `CE_TimingNext` call inside the C. Add the new sources to `inputs()`. |
| `tools/options_menus/cpu_level.py` | Remove the guards and blocks for `8009AD94..8009ADC3`, `8009AFB4..8009AFDF`, `8009B0BC`, `8009B178`, `8009B1CC`, `8009B26C`; keep the D5, `Match_ResetState` and `80099E70` ones. |
| `tools/test_match_judge_decomp.py` NEW | Unicorn differential: native D6 bytes against compiled `Match_JudgeBar` on randomized `MatchSide`, `SideAnim` and globals, with stubbed callees and a scripted `rand()`. Compare all written RAM and the ordered list of calls. Include mutation checks, as `test_pad_judge_decomp.py` does. |
| `decomp/game_flow/annotations.json`, `symbols.csv`, `BATTLE.md`, `coverage.md` | Record the reconstruction and its evidence. |
| `notes/combat_rebalance_20261117/SPACE.md` NEW | Measured bytes freed and remaining, per slot. |

If D6 alone frees too little, rebuild further native routines as compact C with their own equality
tests, in this order of expected yield: `LampMeter_Update` (`0x8008FA3C`, 2,940 bytes),
`LampMeter_UpdateMatchFinale` (`0x800905B8`, 2,288), the `HudPopup_*` group (`0x80091128..0x80091F38`
and `0x80091F40..0x80092818`, about 5,000), then sections D2 and F to J of `Match_UpdateFrame`.

### Phase 1 files

| File | Change |
| --- | --- |
| `tools/combat/combat_tuning.json` NEW | All defaults of sections 5 to 10. |
| `tools/combat/gen_tuning.py` NEW | Emits `combat_tuning.h`; fails if a value is out of range. |
| `decomp/game_flow/c_build/combat.h`, `combat.c` NEW | `CombatSide`, `CE_Combat`, `CE_CombatRules`, `Combat_Reset`, `Combat_ProfileFor`, `Combat_AddMeter`, `Combat_OnAward` (meter part), `Combat_TryLaunch` (cost part). Marked NEW CE. |
| `match_judge.c` | D6d: stock test and decrement go through `Combat_TryLaunch`. D6e: call `Combat_OnAward`. CPU launch gate reads the derived stock. |
| `tools/timing_display.py` | Add one `CALLS` entry: retarget `Match_ResetState`'s own `jal Command_SelectNext` (after the per-side loop; read its address in Studio) to a C wrapper `Combat_ResetThenSelect`, which calls `Combat_Reset` and then `Command_SelectNext`. Do **not** put a call in the three `nop`s at the end of `800998E0..80099947`: they are inside the per-side loop, where `$at`, `$a1` and `$a3` are live (`cpu_level.py:36-62`). |
| `decomp/timing_display/timing_display.c` | `Hud_AnimateAttackStock`: gain branch. `attack_stock()`: partial-fill primitive. |
| `tools/test_timing_display.py` | Classic equality test; Rebalance packet expectations. |
| `tools/test_combat_rules.py` NEW | Unicorn unit tests of compiled `combat.c`: start value, clamp, gain table, rate, comeback curve at 0, 2,500, 5,000, 7,500, 10,000 and 20,000, solo factor, Classic equivalence. |
| `tools/combat_sim.py` NEW | Offline bar-level simulator over real chart data and the JSON. |
| `tools/options_menus/` (DEBUG page) | RAM-only `COMBAT RULES: REBALANCE / CLASSIC`, following the CPU LEVEL override pattern (`notes/OPTIONS_TWEAKS_IMPLEMENTATION.md`). No save change. |

### Phase 2 files

| File | Change |
| --- | --- |
| `combat.c` | `Combat_Resolve` (defence matrix, transfers, knockdown, Counter, pose guard, wake-up), `Combat_OnAward` (siphon, curse, purify), `Combat_EndBar`, CPU policy helpers. |
| `match_judge.c` | D6b: strength intent (B: `steps_entered >= command_len - 1 && command_len >= 3`), CPU strength and defence choice, Counter classification, knocked-down and pose rules. D6c: call `Combat_Resolve`; set `hit_flag_b` only when the steal is armed. D6d: knocked-down refusal, Just refund. |
| `timing_display.c` | Hints, heavy cue, status marker, command row transforms, guidance hiding. |
| `tools/hud_hints.py` | Any new lettering. |
| `decomp/game_flow/BATTLE.md` | A "Rebalance rules" section beside the vanilla rules. |
| `tools/port_reflect_check.py`, `check_port_compatibility.py` | No weakening. Add a check that `hit_flag_a` is set on every hit strength. |
| `notes/combat_rebalance_20261117/harness/` NEW | Fork of the balance harness: new disc hash, `CE_Combat` addresses from `symbols.json`, light/heavy tactics, the four defences, new CSV columns. |

### Phase 3 files

| File | Change |
| --- | --- |
| `combat.c`, `match_judge.c` | Groove points; `Score_UpdateTier` body replaced by `Combat_Level` under Rebalance. |
| `tools/bag2_moves.py` | Read the relocated command tables. |
| `notes/combat_rebalance_20261117/mix_audit.csv` NEW | Full command audit. |
| character overlays, `tools/bag1_commands.py`, port asset scripts | Command list revisions, after the audit and a user-approved per-character proposal. |

### Phase 4 files

| File | Change |
| --- | --- |
| `decomp/character_select/readable/character_select/select_panels.c`, `select_variants.c`/`.h` | Card page toggle and combat page. |
| `combat.c`, `timing_display.c`, `match_end_vs_practice.c` reconstruction of `Command_SelectNext` | Second solo route (9.6). |
| `combat_tuning.json` | Rows for the remaining roster. |

---

## 14. Implementation phases and dependency ordering

The brief's five phases are kept. **Phase 0 is added in front** because nothing else can be placed
without space, and because the rules cannot be edited safely as assembly.

| Phase | Content | Depends on | Acceptance (measurable) |
| --- | --- | --- | --- |
| **0** | D6 as compiled C; space reclaimed; harness fork boots | none | 1. `test_match_judge_decomp.py` passes at least 20,000 randomized states and its mutation checks. 2. A build with only this change passes the port gate and all existing tests. 3. `SPACE.md` shows at least 5,000 free bytes in the pool, or lists the further routines rebuilt to reach it. 4. Cold boot: one 1P match, one VS match, one Practice session and one attract demo run to completion with no visible difference. |
| **1** | Shared meter, one circle at start, recharge, comeback, HUD, Classic switch, whole roster | 0 | 1. Every tested identity starts with `attack_stock == 1` and meter 100. 2. Meter never exceeds 200 and never changes in Practice. 3. Unit tests match the tables of 5.2 and 8.1 exactly. 4. A recharge from 0 to 1 and 1 to 2 circles animates with no garbage frame on both sides. 5. Classic rules reproduce the retail packets and the differential test. 6. Attack behaviour is still vanilla (one strength), so the port gate and parry-reflect checks pass unchanged. |
| **2** | Light and heavy, defence matrix, knockdown safety, pose guard, four characters, CPU policy, cues | 1 | 1. Every cell of the 7.2 matrix is reproduced in the emulator and logged. 2. No sequence in 200 scripted "attack as often as possible" matches hits a side whose `kd_bars > 0`. 3. Each prototype effect meets its caps in unit tests and in at least 10 logged matches. 4. Solo steal occurs for a heavy in the window and never for a light. 5. All 36 native overlays and all ports show their attack and reflect visuals (gate plus a visual pass per port). 6. Attract demo runs 10 times from cold boot without softlock. |
| **3** | Level from groove points; command audit; list revisions | 2 for the level; audit can start any time | 1. With Rebalance rules the level never decreases in logged matches. 2. Scripted Accurate reaches level 4 between 40% and 55% of the song on three stages. 3. The audit CSV covers every character, mode and id. 4. Every revised list passes `test_port_identity.py` and the CPU can complete it. |
| **4** | Special solo routes, info card page, remaining roster rows | 2, 3 | 1. BAG1's solo selection rule is decompiled and documented. 2. Card page toggles on both sides and survives variant cycling. 3. Every roster identity has a reviewed profile row. |
| **5** | Measurement, tuning, stabilisation | 2 at least | 1. Exchange density for two Accurate players is 20% to 35% of shared bars on three stages. 2. No profile pair has a win rate outside 40% to 60% for equal scripted skill over at least 50 matches per pair. 3. A recovering player's win rate against a steady Accurate player is above 0 and below 50%. 4. Real-hardware or accuracy-core check passes. |

Ordering notes:

- Phase 1 deliberately keeps one attack strength so that the resource economy can be measured alone.
- The Phase 3 level change should follow Phase 2 closely; until then theft and curses also cost the
  victim command access, which inflates their measured strength.
- Phase 4's solo routes need `Command_SelectNext` in C; do that reconstruction when Phase 3 touches
  the level, since both edit the same routine's inputs.

---

## 15. Test cases and acceptance criteria

Instrumentation: the forked harness reads `CE_Combat[2]` each frame (addresses from the build's
`symbols.json`, passed through `relayout.linked()` if they move) and writes one row per judged bar:
scores, meter, stock, strength in flight, outcome, transfer, knockdown bars, status, level, tier
inputs. `tools/combat_sim.py` produces the same columns offline so the two can be compared.

| Id | Case | Method | Pass |
| --- | --- | --- | --- |
| T01 | One filled circle at start, all characters | Cold boot per identity group: 18 retail ids, Frida, Hamm, Pinky, Gas-O, two 1G natives, one roster character per template | `attack_stock == 1`, meter 100, one circle drawn |
| T02 | Capacity and partial recharge | Unit test; emulator with a scripted all-Just side | never above 200; fill height matches `partial` |
| T03 | Light and heavy eligibility and cost | Unit matrix: meter 0, 99, 100, 199, 200 by strength | refused, refused, light, light, light or heavy; exact costs |
| T04 | Good and Just gain | Unit; emulator with Good-only and Just-only scripts | +12 and +18 per judged command, two-bar and solo factors |
| T05 | Character rate | Unit over the 5 profiles | Q8 results equal the JSON |
| T06 | Comeback scaling | Unit at six deficits and three N values | section 8.1 table within 1 Q8 unit |
| T07 | Block, Dodge, Counter, Reflect against light and heavy | Emulator, scripted defender, both sides as attacker | each cell of 7.2 |
| T08 | Counter against heavy | same | full heavy hit, no crash, state returns to idle |
| T09 | Reflect exchanges | Up to three reflects each way | power increments, strength preserved, final outcome applies the owner's profile |
| T10 | Knockdown chaining | 200 scripted spam matches | no hit, transfer or status applied to a side with `kd_bars > 0` |
| T11 | Solo steal | Heavy and light resolved in each of the last four bars of a shared section | steal only for armed hits inside the window; merged-turn length as vanilla |
| T12 | Status into solo | Curse and siphon applied in the bar before a solo | status still active and applied to specials |
| T13 | Curse purification | Unit and emulator | cleansed on the 2nd or 4th Just, never the 1st; caps and bar limits hold |
| T14 | Theft caps | Unit and emulator, including a victim near 0 points | transfer and siphon never exceed caps; score floor behaves as vanilla |
| T15 | Command row transforms | Emulator screenshots per mode and side | inputs unchanged; transform starts at a command boundary; tint visible |
| T16 | Finisher protection | Attack timed into each bar of a two-bar move | table of 9.5 |
| T17 | High-tempo responsiveness | Pander's stage, scripted light and heavy inputs at tick offsets -6..+6; heavy with 2 to 6 preliminary steps | accepted window equals the Good window; Just equals 1 tick; a heavy needs every preliminary step |
| T18 | Non-prototype characters | Five generic identities attack and are attacked | generic row values; native reaction clips |
| T19 | Alternate and imported characters | One match per port and per 1G variant, as attacker and as victim | attack, hit and reflect visuals as before; port gate passes; every alternate version, Hiro (1G) included, shows the generic row's values and none of its counterpart's effects |
| T20 | 1P CPU | Campaign stages 1, 4 and 8, DEBUG levels 0, 40, 90 | CPU launches both strengths, defends, never launches at a downed player; campaign completes |
| T21 | 2P | Two scripted humans, all four command-mode pairs | independent meters; simultaneous launches resolve |
| T22 | Attract mode | 10 cold boots idle to demo; Start interrupt; timeout path | starts, plays, ends, returns to title or movie; no invalid stock frame |
| T23 | Practice | Launch repeatedly | no cost, no HUD, no meter change |
| T24 | Retry and CONTINUE | Retry a VS match; lose and continue in 1P | state fully reset |
| T25 | Classic regression | Differential test and one emulator match under Classic | equal to retail behaviour |
| T26 | DuckStation | Recompiler and interpreter, 60 and 30 fps stages (Comet) | same bar-level log for a fixed script |
| T27 | Real PS1 | Burned disc or an accuracy-focused core, one match per prototype character | no hang; HUD correct; single-disc budget unchanged |
| T28 | Existing systems | Lamp meter bonus, Fever, shared dance, hype voice, widescreen HUD, timing display, JAMMER hint, song title, controller remap | unchanged apart from intended changes |
| T29 | Performance | Frame timers (`tools/frame_profile.py`) on Comet's stage before and after | no measurable frame cost; primitive count rise at most 20 words per side |

Balance work (Phase 5) uses the simulator first, then harness cohorts of at least 30 matches per
cell, never pooled with the 2026-11-08 baseline (different disc and rules).

---

## 16. Technical risks and unresolved decisions

### 16.1 Risks

| Risk | Likelihood | Effect | Mitigation |
| --- | --- | --- | --- |
| D6 in C frees too little space | medium | Phase 2 cannot fit | Measured gate in Phase 0; ordered list of further routines |
| The D6 reconstruction differs subtly from native | medium | silent rule drift | randomized differential with mutation checks before any rule edit; Classic mode kept forever |
| Register or stack assumptions at the D6 boundary | medium | crashes | exact instruction boundaries read in Studio; the stub passes the two human flags explicitly; test the surrounding native code in the differential harness |
| Short knockdown clips look wrong | medium | visual, not functional | emulator check early in Phase 2; per-profile fallback to 2 turns. The 0-turn hit avoids the problem by using the miss stagger. |
| An overlay effect misbehaves on a 0-turn hit | medium | visual glitch for some attackers | per-attacker visual pass; skip the reaction effect on 0-turn hits |
| Shared Studio export pulls in other sessions' edits | high | wrong bytes in `edits.json` | own Studio project copy and own Ghidra window and port, per `docs/MULTI_LLM_WORKFLOW.md`; reconcile under the locking rules |
| Receipt hashing and line endings | high | build refuses | keep the documented CRLF/LF state of each hashed file; verify with a byte count, not `grep` |
| Shared `lui` defeats the relink | medium | wrong address at run time | address-marked externs, `-fno-ipa-ra`, relink reproducibility check in the gate |
| Tier loss inflates theft and curse before Phase 3 | certain | misleading Phase 2 balance numbers | note in reports; do Phase 3 level change immediately after |
| CPU becomes oppressive or passive | medium | 1P difficulty shift | CPU probabilities in the tuning data; campaign tests T20 |
| Balance harness assumptions break | certain | no measurements | fork and re-baseline in Phase 0 |
| Dead-bar and hint logic disagree with new refusals | low | misleading hints | hint reads the same predicates as `Combat_TryLaunch` |

### 16.2 Design decisions (answered by the user, 2026-11-17)

The numbers are decision numbers only; they are unrelated to the code sections D1..D6 of
`Match_UpdateFrame`.

| No. | Question | Decision | Whose choice |
| --- | --- | --- | --- |
| 1 | Heavy input: command completion (B) or hold and release (A)? | **B.** A is not built. | user |
| 2 | Generic roster: heavy knockdown 1 turn, or vanilla's 2? | **1 turn.** | user, as recommended |
| 3 | Animation of a hit with no knockdown | **The victim's miss animation where the dancer staggers on one foot.** The clip id is still to be identified (9.2). | user's own choice, replacing both options the plan offered |
| 4 | Do Hiro (1G) and other alternate versions use their counterpart's effects? | **No. Alternate versions get their own effects.** Generic row in the prototype, own rows in Phase 4. | user, against the plan's recommendation |
| 5 | Deficit threshold flat 10,000, or scaled by song length? | **Scaled by N/256.** | user, as recommended |
| 6 | Pander: mirror for light, 180-degree rotation with hidden guidance for heavy? | **Yes.** Display only; accepted inputs never change. | user, as recommended |
| 7 | Rule switch: DEBUG RAM-only now, saved TWEAKS option later? | **Yes.** No save change during the experiment. | user, as recommended |
| 8 | Remove the Pander / Kitty-N / Michael Doi `autohit` quirk under Rebalance? | **Yes.** Classic keeps it. | user, as recommended |
| 9 | Meter in solos: half rate, full, or none? | **Half.** | user, as recommended |
| 10 | Counter values (-250 / -150 / +20) and Block refund (25) | **Keep as starting values;** tune in Phase 5. | user, as recommended |
| 11 | Partial circle display (2026-11-18) | **Start with one circle; the fill moves like a liquid** (5.7). | user |
| 12 | Feedback for meter changes (2026-11-18) | **Orbs fly from the source to the circles with the motion of the user's Meta Knightmare Ultra clip, in the same blue glow and colour as the attack stock circles; each arrival shakes the circles slightly** (5.7). | user |
| 13 | Look of a Block (2026-11-18) | **The blocking animation, tinted blue like Rebel's Guard** (5.8); a Just Dodge is not tinted. | user |
| 14 | Filling circle and full meter (2026-11-18) | **A filling circle is slightly darker and does not glow; only a full circle glows. Reaching two full circles plays the combo finisher's flash sound (Sfx 0x0F)** (5.7). | user |
| 16 | Which miss clip is the one-foot stagger (2026-11-18) | **`0x7C`**, picked from captures of the six on Heat and Shorty (9.2). | user |
| 17 | Is PARRY offered against a heavy? (2026-11-19) | **Yes. A heavy fails against a normal (Good) parry and is reflected by a Just parry**, so the PARRY hint stays shown; the matrix is unchanged. | user |
| 15 | Aura (2026-11-18) | **A blue magical aura like Rebel's Guard on the dancer collecting the orbs, while they fly in; an original CE effect: blue flame wisps drawn from glowing polygons, chosen by the user** (5.7 item 4); not on the Block. | user |

Still open, but technical rather than design: the items of section 3.11.

### 16.3 Baselines and remaining binary dependencies

- Retail baseline: USA `SLUS_011.59` and `BUST2.BIN` in `extracted/USA`; the differential tests
  compare against these bytes.
- CE baseline: the candidate at `cf3d5c4` (image hash recorded in the candidate worktree's records;
  re-record for this branch at the first build).
- After Phase 0 the D6 block is source-built. Still binary: the rest of `Match_UpdateFrame`,
  `Command_SelectNext`, `Cpu_AdvanceCommandInput`, the lamp meter and pop-ups, the pad judge
  (readable and tested, not source-built), the animation system, and every native character overlay.

---

## 17. Opus 5.5 execution instructions

Work only in `C:/workspace/combat-rebalance-20261117` on `experiment/combat-rebalance`. Do not merge,
rebase onto, or push to any other branch. Read `AGENTS.md`, `docs/BUILD_WORKFLOW.md`,
`docs/C_SOURCE_WORKFLOW.md`, `docs/GHIDRA_WORKFLOW.md`, `docs/MULTI_LLM_WORKFLOW.md` and
`decomp/game_flow/BATTLE.md` first. Use your own Ghidra window and port, a project copy for
independent edits, your own DuckStation instance, cold boots only, and never reset the memory card.
Stop and report if a guard, receipt or gate fails; do not weaken it.

The design decisions are answered (section 16.2), so no phase waits on the user except the two
approval stops named below (command lists in Phase 3, remaining roster rows in Phase 4).

### Phase 0: enable

1. Record the baseline: build this branch unchanged with `ce_build.py`, confirm the gate passes,
   record the image hash in `notes/combat_rebalance_20261117/BASELINE.md`.
2. In Studio (Game Flow), read and record the exact first and last instruction of D6: the test that
   begins `if (g_FlowStep < 4 && g_BarJudged == 0 && ...)` through the `jal` at `0x8009C5EC` and its
   delay slot. Record which registers are live across the block.
3. Write `decomp/game_flow/c_build/match_judge.c` from the readable C and the instructions. Include
   the CE `cpu_level` reads and the `human[]` flags as parameters.
4. Write `tools/test_match_judge_decomp.py`. Do not continue until it passes with mutation checks.
5. Extend `tools/timing_display.py`: new sources, the D6 slot, the call stub. Retire the absorbed
   `cpu_level.py` guards in the same commit.
6. Import, export, build, gate. Cold-boot the four checks in the Phase 0 acceptance row.
7. Measure free bytes; write `SPACE.md`. If under 5,000, rebuild the next routine from the list in
   section 13 with a packet or RAM equality test, and repeat.
8. Fork the balance harness into `notes/combat_rebalance_20261117/harness/` and make one scripted
   match run against the new image.
9. Commit. Update `BATTLE.md`, `coverage.md`, annotations and Ghidra names.

### Phase 1: shared resource, whole roster

10. Create `combat_tuning.json` and `gen_tuning.py` with every default from sections 5 and 8.
11. Write `combat.h` and `combat.c`: state, reset, identity (generic row only), meter, comeback.
12. Hook reset, D6d cost and D6e award in `match_judge.c`. Keep a single attack strength.
13. Fix `Hud_AnimateAttackStock` for gains; add the partial fill. Dump the HUD sheet first to learn
    which circle each frame removes.
14. Add `CE_CombatRules` and the DEBUG row. Verify Classic equals retail (T25).
15. Write `test_combat_rules.py` and `combat_sim.py`; reproduce the table in 8.2 from real charts.
16. Run T01 to T06, T22 to T26, T28. Build, gate, cold boot. Commit with a handoff in
    `notes/combat_rebalance_20261117/HANDOFF.md`.

### Phase 2: strengths, defence, safety, four characters

17. Validate first: clip time-fitting of hit reactions at 2 bars (and 3 for reference), and identify
    which of the miss clips `0x7C..0x81` is the one-foot stagger. Record the id and a capture in the
    handoff, and show the capture to the user before building on it.
18. Implement strengths and costs, then the defence matrix, then knockdown and wake-up rules, then
    pose guard. Run T03, T07 to T11, T16 after each.
19. Implement profile rows and identity for Hiro, Hamm, Pinky and Pander, then siphon, curse and
    gravity, one at a time, each with its unit tests (T12 to T15).
20. Implement the CPU policy (strength choice, no Counter against heavy at higher levels, Gravity
    slip). Run T20.
21. Implement cues and the status marker. Check widescreen.
22. Run the full list T01 to T29 except T27. Update `BATTLE.md`. Commit and hand off.

### Phase 3: Mix progression and command difficulty

23. Implement groove points and the level under Rebalance; run the Phase 3 acceptance rows 1 and 2.
24. Repair `bag2_moves.py`; produce `mix_audit.csv`. (Done 2026-11-19: `bag2_moves.py --audit`; findings and the
    step 25 proposal in `notes/combat_rebalance_20261117/MIX_PROPOSAL.md`.)
25. Write a per-character command proposal from the audit and the tempo budget. **Stop for user
    approval before changing any command list.**
    (2026-11-19: the user asked for a broader rebalance instead; built, see
    `notes/combat_rebalance_20261117/MIX_REBALANCE.md` and `mix_chart.html`.)
26. Apply approved lists through the Move Studio pipeline and port scripts; run the port gate.

### Phase 4: solo routes, card page, roster

27. Decompile BAG1's solo chain selection and scoring; document it.
28. Reconstruct `Command_SelectNext` in C with a differential test; add the second route behind a
    tuning flag.
29. Add the card page.
30. Draft profile rows for the remaining roster as a proposal. **Stop for user approval.**

### Phase 5: balance and stabilisation

31. Run simulator sweeps, then harness cohorts for the acceptance rows of Phase 5.
32. Tune only through `combat_tuning.json`. Record each change and its measured effect.
33. Run T27. Record runtime evidence and limits in the handoff. Publication is a separate, explicit
    user request and is out of scope here.

### Standing rules

- Decompile what you touch; mark new CE code as new; keep shared behaviour in one implementation.
- Never change the meaning of `attack_state`, `hit_flag_a`, `timer_0x24` or `g_JudgeTick`.
- Never bind a relinked global by literal address.
- Do not regenerate or replace any demonstration content; there is none to regenerate.
- Do not extend character-specific effects beyond Hiro, Hamm, Pinky and Pander before Phase 4.
- Report failures with their output. A skipped test is reported as skipped.
