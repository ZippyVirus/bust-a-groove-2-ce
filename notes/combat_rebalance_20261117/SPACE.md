# Combat rebalance: compiled Game Flow space

Measured from `BAG2_build/generated/timing_display/timing.linked` (the linked slots of
`tools/timing_display.py`). Compiler: PSn00bSDK GCC 12.3 `-Oz`; the HUD unit (`timing_display.c`) is
unchanged; rebuilt units add `-fno-ipa-ra -fschedule-insns -fno-aggressive-loop-optimizations
-fno-strict-aliasing -fno-jump-tables` (`REBUILT`).

## Result (2026-11-18)

| Step | Pool capacity | Used | Free |
| --- | --- | --- | --- |
| Before (HUD pool only) | 16,164 | 16,016 | 148 |
| Phase 0: D6 as C (commit b9f83a6) | 22,492 | 22,008 | 484 |
| Base-pointer globals + Command_SelectNext (4298a14) | 23,716 | 22,148 | 1,568 |
| + LampMeter pair, Practice screens, letter jitter, two dead switch tables (109954d) | 31,708 | 27,636 | 4,072 |
| + LampMeter_Init (a53dbe0) | 32,180 | 28,020 | 4,160 |
| + judgement-word pop-ups and match HUD dispatcher (hud_popups.c) | 37,800 | 32,200 | 5,600 |
| + match flow, match end, Fever Time update, Practice update, loop-sound envelope (match_flow.c) | 43,676 | 36,856 | 6,820 |
| + pause menu, RETRY/QUIT shared with Practice's result screen (retry_menu.c) | **44,484** | **37,484** | **7,000** |
| Phase 1 rules (combat.c) + meter display (meter_hud.c; the stock circles moved there from the HUD unit) | | | |
| + second flow batch (match_flow.c) and the lamp's rotated quad folded in (Phase 1 commit) | **47,688** | **45,028** | **2,660** |
| + the rest of Match_UpdateFrame (match_frame.c) and its switch table | 54,900 | 51,216 | 3,684 |
| + Match_ResetState, Chart_Load, Cpu_AdvanceCommandInput (match_setup.c) and its switch table | **56,632** | **52,004** | **4,628** |
| Phase 2 rules, profiles, statuses, CPU policy, cues (combat.c and friends) | 56,632 | 56,176 | 456 |
| + VsMatch_LoadScene and Practice_LoadScene as one body (match_load.c), then the three HUD cues | **57,980** | **57,476** | **504** |
| PARRY shown against a heavy (2026-11-19), then Phase 3 groove level; combat.c / meter_hud.c inlining flags (-36) | **57,980** | **57,724** | **256** |
| Groove bar (lamp_meter.c, about +1,600 as first written); `-mno-check-zero-division` on every rebuilt unit (−532); per-file `-fno-expensive-optimizations` / `-fno-thread-jumps` / `-fno-move-loop-invariants` / `-fno-tree-loop-im -fno-tree-sink` where each measured smaller (about −880); OnePlayer_Load (`800962F4`, the Match_Prepare slot, 944 bytes) as compiled C in match_load.c (2026-11-19) | **58,924** | **58,632** | **292** |
| Robo-Z and Pander attack rows (a sixth profile row and its identity lookup, 2026-11-19) | **58,924** | **58,652** | **272** |
| Groove deadline, owner palettes; then roulette sounds, column-first lighting, CPU lamp preference, shrink-out (trimmed: single-pass lamp search, knock guards, per-file options) | **58,924** | **58,864** | **60** |
| P4 groups A and B (trap and transformation hooks: `Combat_Row`, `Combat_Pick`, the status colours), 2026-11-22 | **58,924** | **58,856** | **68** |
| P4 group C (one status colour; the family is module code) | 58,924 | 58,860 | 64 |
| P4 space round: Gravity's row rewrite and CPU slip moved into Pander's module (`gravity_row`, the `steps_entered` save/restore and the `match_setup.c` slip leave the pool) | 58,924 | 58,608 | 316 |
| P4 space round: per-unit option search over 24 more optimisation switches (`tools/timing_display.py` `_E` and per-unit lists) | 58,924 | 58,248 | 676 |
| Glow round and candidate merge, 2026-11-22: JAMMER R1's glow (`meter_hud.c` `Meter_HintLabel`, 900 bytes, with the hint's drawing moved out of the full HUD unit), Gravity's green band moved into Pander's module, candidate's VERSUS pad rule in `retry_menu.c`, `meter_hud.c` `-fno-tree-loop-im` | **58,924** | **58,684** | **240** |
| Without `-fno-optimize-sibling-calls` (the relink could not follow a returned register; about 190 bytes back), the `end_pose` zero-count guard (+8) and `load_step` with real calls (+32; see below) | **58,924** | **58,472** | **452** |
| Rebel's Guard swirl round, 2026-11-22: the Counter's floor swirl and a defence's bar without the blue aura (`meter_hud.c`, `combat.c`; the crimson bubble's code went), the aura fan on `sn` instead of the `Ring` table, one more switch per unit from the same search (`-fno-tree-loop-optimize` on `match_judge.c` -96, `combat.c`, `match_flow.c`; `-fno-thread-jumps` on `match_load.c`). With 56 bytes free the pool did not pack: best fit left four 28-32 byte sections over with no free piece above 24; then the WIDESCREEN centring in `project()` (+56) | 58,924 | 58,836 | 88 |
| Plan: Phases 1 to 3 need (before 2026-11-18) | | | 3,700 to 4,900 |
| Plan: Phases 1 to 3 with the liquid fill, orbs, shake, aura and blue Block (plan 4.6, 2026-11-18) | | | 5,150 to 7,050 (with a procedural aura on the collecting dancer) |
| Plan: Phase 0 target | | | 5,000 |

## Per rebuilt routine

| Native routine | Native bytes | C bytes (+8 veneer if an entry) | Saved |
| --- | --- | --- | --- |
| Match_UpdateFrame D6 (`8009AD30`) | 6,348 | 5,300 + 20 stub | 1,028 |
| Command_SelectNext (`80099280`) | 1,224 | 752 + 8 | 464 |
| LampMeter_Update + LampMeter_UpdateMatchFinale (`8008FA3C`, `800905B8`) | 5,228 | 3,816 + 16 | 1,396 |
| Practice_DrawHud + PracticeResult_DrawAndInput (`8009DB04`, `8009DDE0`) | 1,812 | 1,220 + 16 | 576 |
| HudPopup_JitterGlyph (`80091C00`) | 824 | 484 + 8 | 332 |
| LampMeter_Init (`8008F864`) | 472 | 376 + 8 | 88 |
| Switch tables of the lamp and jitter code (`8008F6C4`, `8008F744`) | 128 | 0 | 128 |
| 14 pop-up / match-HUD routines + their state table `8008F72C` (hud_popups.c; 2 entries) | 5,620 | 4,164 + 16 | 1,440 |
| 8 flow routines + DecideWinner's table `8008F7A4` (match_flow.c; 6 entries; FeverTime_Begin stays native, see HANDOFF) | 5,816 | about 4,600 + 48 | about 1,160 |
| Pause routines (retry_menu.c; 2 entries) and the shared RETRY/QUIT in practice_screens.c | 808 + 1,220 | 788 + 16 + 1,044 | 180 |
| Match_UpdateFrame outside D6 (`8009A058`) + its switch table `8008F7D4` (match_frame.c; 1 entry) | 7,280 + 40 | 5,776 + 8 | about 1,540 |
| Match_ResetState, Chart_Load, Cpu_AdvanceCommandInput (match_setup.c; 3 entries) + table `8008F7BC` | 1,708 + 24 | 1,166 + 24 | about 540 |
| **Total** | **38,884** | | **8,880** |

What worked: (1) one base pointer for the match globals, which the relink moves by one uniform
shift (`decomp/game_flow/match_judge/match_bss.h`); (2) helpers for repeated many-argument calls
(the lamp sprite, labels and numbers, the letter jitter): the largest savings; PolyFT4_DrawRotScaledCentered
was measured and skipped (multiply-heavy, under 100 bytes to gain); (3) `-fschedule-insns`
fills more delay slots. What did not: compiler flags on the HUD unit, removing its per-function
`optimize` pins, the base pointer in the HUD unit (all within 12 bytes).

Whole clusters gave more than single routines: when every caller of a routine is compiled C, its entry
needs no veneer and calls between the routines stay inside the unit (14 pop-up routines need 2 entries).
Shared code that the original duplicated inline (the RETRY / QUIT branches of the pause menu and the
Practice result screen) is now one NEW CE helper (retry_menu.c).

Free space after 2026-11-18 by slot: 2,932 bytes in the LampMeter_Update slot, 816 in HudPopup_JitterGlyph's,
596 in the pop-up room at 80091F40, the rest in pieces under 60 bytes. New code is placed per compiled
function, so a function larger than the largest free piece does not fit even when the total does.

## P4 space round (2026-11-22)

- Status code that only draws on the row belongs in the attacker's effect module (overlay window space), not in the
  pool: Gravity's row rewrite went there (252 bytes), and group C added no pool code at all.
- Option search: `flag_search` (greedy, one switch at a time, keep while the unit's `.text`/`.rodata`/`.data`
  shrink) over `-fno-caller-saves`, `-fno-tree-ter`, `-fno-tree-tail-merge`, `-fno-optimize-sibling-calls`,
  `-fno-ivopts`, `-fno-gcse`, `-fno-tree-vrp`, `-fno-ipa-cp`, `-fno-tree-dominator-opts` and 15 others. Gains per
  unit: match_frame.c, match_judge.c, lamp_meter.c, match_flow.c, meter_hud.c, hud_popups.c; 360 bytes in the
  packed pool. All are pure optimisation switches; the differential and unit tests pin the behaviour.
- Two relink pitfalls found while building it (`tools/relayout.py`):
  - `-fno-optimize-sibling-calls` is not usable: it left a returned register live where the relink's data flow
    needs it dead ("Game Flow lui 8009D62C: unexplained use", FeverTime_Update).
  - A routine made only of tail calls (`j`) has no `jr ra`, and `Program.return_sites` scans back to the previous
    `jr ra`: when the packer put `load_step` (match_load.c) right before FeverTime_Update, `load_step`'s callers
    became FeverTime_Update's return sites. `load_step` now makes real calls. Stopping the scan at `j` too would
    have changed one relinked word in Pinky's overlay (801CC79C `addiu v0, v1, 0xBB0`, relinked today to 0x2050
    through a `lui v1, 0x8007` at 801D11F0); that word looks like a mislink in every current build and is left
    for its own check.

## Remaining candidates (no CE edits, no references into the body)

None left without CE edits: VsMatch_Update, Hiro_PlayVoice, Continue_DrawCountdown, VsMatch_Exit, the LoopSfx
setters and PolyFT4_DrawRotScaledCentered were rebuilt in the second flow batch; Campaign_RecordClearUnlocks and
GameFlow_Init stay native (save block). Not candidates without more work: Hud_DrawNameLabel (Frida label hook in its bytes), GameFlow_FinishMatch (CE
edits; 880 bytes; Match_Prepare / OnePlayer_Load was rebuilt on 2026-11-19 with its CE helpers reproduced in C), Practice_Init / Practice_LoadScene (one CE word each),
VsMatch_LoadScene (CE costume packing and the song-title hook). The TimingGauge_* trio (352 bytes) is already
compact native code.

There is no free RAM outside the overlay during a match (canary fill, notes/native_ids/RELAYOUT.md)
and no executable cave left (hamm_studio.CAVES all used).

2026-11-23 (`notes/code_space_20261123/HANDOFF.md`): the 58,924 is the sum of `SLOTS`, not a RAM region, and the
overlay cannot grow in place (its globals and then the stage arena, which Tsutomu's stage fills to 0x800DDF88,
follow it). Per-stage canaries found one block never written during matches, 0x801F7A40..0x801FF000 (the unused top
of the per-frame draw work area on the stack). A binary proof of concept carries 24 KB of code in a grown Game Flow
overlay, copies it there before the first scene load and runs it every frame in VS, 1P, Practice and the demo. It is
not in the pipeline yet and depends on a model-size invariant (HANDOFF section 7).
