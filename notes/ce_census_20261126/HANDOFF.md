# Decompilation proof: every CE feature on vanilla C plus a marked CE diff (handoff)

Started 2026-11-26 on branch `claude/decomp-proof-20261126` (worktree `.claude/worktrees/decomp-proof-3b2856`, base
8ba1490f = census commit on the combat line). Goal (user, 2026-11-26): every CE feature in BAG2CE has decompiled vanilla
BAG2 code under it, and each feature is PROVEN to be that vanilla code plus a CE diff. Denominator: the census of disc
`combat-rebalance-af` (`census.json`, `tools/ce_census.py`): 548 rows = retail routines CE changed or CE code calls
(470 unique when a character's P1/P2 copies count once). Ports' shipped BAG1 code is not in the census yet.

## Proof standard and how it is run

Per routine, one C source with the CE changes as `#if BAG2CE` blocks (NEW CE / CE comments, the retail code in `#else`
where CE replaced it; `decomp/game_flow/match_judge/bag2ce.h`, default 1):

1. **vanilla**: the source compiled with `-DBAG2CE=0`, placed in the untouched USA Game Flow by the real pool link,
   run in unicorn beside the USA bytes on randomized states: all RAM outside the stack, callee-saved registers, the
   ordered callee list with arguments must be equal;
2. **CE**: the same source as CE builds it (BAG2CE 1), beside the routine as shipped in the CE prelink image (disc af:
   BUST2.BIN entry 4 with the Game Flow Extension mapped at 801FA000, SLUS_011.59), with COMBAT RULES drawn from CLASSIC
   and REBALANCE.

`python tools/prove_game_flow.py [--states N] [--units ...] [--out notes/ce_census_20261126/proof_game_flow.json]`
(machinery and state generators from `tools/test_match_judge_decomp.py`). Stubs exist only where the reference image
has code (retail: retail function entries; a CE-only routine has no retail address, so a call to it is a difference);
a stubbed routine is stubbed at every address the image keeps it (pool symbol, extension entry, `--wrap` wrapper).
In retail mode the COMBAT RULES byte (800527FF, retail executable data) takes any value: a C routine that still
reads it outside `#if BAG2CE` then differs. (The 2026-11-26 first pass with it pinned to CLASSIC passed routines whose
CE branches were still live: Score_UpdateTier, the lamp meter.)

**CE bytes unchanged.** The `#if BAG2CE` conversion keeps the CE preprocessed text verbatim, so the CE pool compiles to
the same bytes: checked after every edit (pool blobs + veneers sha256 `b68e55a4...` = `decomp/timing_display/
imported.json` regions and symbols). Only the receipt's input digests change; refresh them with
`python tools/timing_display.py --offline` at integration (it rewrites the receipt; regions must stay identical).

`tools/ce_census.py` now reads `proof_*.json` and reports `proven` (both), `vanilla proven`, `CE proven` before the
loose levels (C + test = any test mentioning the address).

## Batch 1 (2026-11-26): the Game Flow C pool, combat routines first

Converted to vanilla + marked CE (CE bytes unchanged):

| Source | Routines (retail entry) | CE diffs now marked |
|---|---|---|
| match_flow.c | Score_UpdateTier 800986A8 (Tier_Update) | groove source under REBALANCE, never-falling level, CE_LevelUp |
| match_setup.c | Match_ResetState 80099748, Chart_Load 8009999C, Cpu_AdvanceCommandInput 80099DC0 | DEBUG CPU LEVEL override, Combat_ResetThenSelect, ChartFor (song charts), CE_TimingScale, per-side CPU level |
| lamp_meter.c | LampMeter_Init 8008F864, _Update 8008FA3C, _UpdateMatchFinale 800905B8 | groove bar (REBALANCE), owner tint |
| retry_menu.c | Pause_UpdateMenu 8009752C (Pad_PressedConnected) | VERSUS CPU pad lock |
| match_frame.c | Match_UpdateFrame 8009A058 | CPU LEVEL human flags, CE_TimingRead/Cpu, CE_IntroHud, Groove_Latch, command-row Gravity/Combat_Row |
| match_load.c | Match_Prepare 800962F4, VsMatch_LoadScene 80099B5C, Practice_LoadScene 8009D824 | CE_SongTitle_Load, costume << 5 packing, CE_SelectedStage, CE_DebugScene_LoadStep, stage alias 12..18 only, the random-rivals / roster opponent pick, CPU costume helper (retail: Retail_SecretOf[stage], costume 0) |
| match_judge.c | Match_UpdateFrame D6 (Match_JudgeBar) | Combat_Classic switch, per-side CPU level, end-pose guard, knockdown launch block, Combat_Spend/Points/OnAward/EndBar, CE_TimingNext |

Not converted yet (deliberately): `hud_popups.c` and `meter_hud.c` (the originating session holds uncommitted
SHOW STEALER! edits there; convert after it commits): Hud_DrawMatchOverlay 80093AD4 (CE_TimingNext call) and
Hud_ResetMatchState 80093954 (CE attack-stock init) differ from retail as expected.

Results (`proof_game_flow.json`, 2,000 random states per entry and reference; 2026-11-26): **vanilla 36 of 38 pass, CE 38 of 38 pass.** The two vanilla failures are the unconverted hud_popups.c routines above.

| Entry | Routine | Unit (source) | vanilla (USA) | CE (disc af) |
|---|---|---|---|---|
| 8008F864 | LampMeter_Init | LampMeter | pass | pass |
| 8008FA3C | LampMeter_Update | LampMeter | pass | pass |
| 800905B8 | LampMeter_UpdateMatchFinale | LampMeter | pass | pass |
| 80091C00 | HudPopup_JitterGlyph | HudPopup | pass | pass |
| 80093954 | Hud_ResetMatchState | HudPopups | fail | pass |
| 80093AD4 | Hud_DrawMatchOverlay | HudPopups | fail | pass |
| 800962F4 | Match_Prepare | SceneLoad | pass | pass |
| 80096A58 | Match_StopAudio | MatchFlow | pass | pass |
| 80096E04 | GameFlow_Update | MatchFlow | pass | pass |
| 8009747C | Pause_CheckOpen | RetryMenu | pass | pass |
| 8009752C | Pause_UpdateMenu | RetryMenu | pass | pass |
| 800976E4 | LoopSfx_StartPair | MatchFlow | pass | pass |
| 80097778 | LoopSfx_FadeSwell | MatchFlow | pass | pass |
| 800977B4 | LoopSfx_FadeUp | MatchFlow | pass | pass |
| 800977F4 | LoopSfx_FadeDown | MatchFlow | pass | pass |
| 80097834 | LoopSfx_UpdateFade | MatchFlow | pass | pass |
| 80097AAC | Sfx_PlayQueuedOnBeat | MatchFlow | pass | pass |
| 80097B14 | Hiro_PlayVoice | MatchFlow | pass | pass |
| 800986A8 | Score_UpdateTier | MatchFlow | pass | pass |
| 80098740 | Match_StartMusic | MatchFlow | pass | pass |
| 80098834 | Match_WaitIntroTime | MatchFlow | pass | pass |
| 80098864 | Match_WaitBeatIndex | MatchFlow | pass | pass |
| 80098894 | Match_WaitBeatPassed | MatchFlow | pass | pass |
| 800988CC | MatchEnd_DecideWinner | MatchFlow | pass | pass |
| 80098F04 | MatchEnd_WaitIdleAndBranch | MatchFlow | pass | pass |
| 80099190 | FeverTime_Update | MatchFlow | pass | pass |
| 80099280 | Command_SelectNext | CommandSelect | pass | pass |
| 80099748 | Match_ResetState | MatchSetup | pass | pass |
| 8009999C | Chart_Load | ChartLoad | pass | pass |
| 80099B5C | VsMatch_LoadScene | SceneLoad | pass | pass |
| 80099DC0 | Cpu_AdvanceCommandInput | MatchSetup | pass | pass |
| 8009A058 | Match_UpdateFrame | MatchFrame | pass | pass |
| 8009D65C | VsMatch_Update | MatchFlow | pass | pass |
| 8009D7B8 | VsMatch_Init | MatchFlow | pass | pass |
| 8009D824 | Practice_LoadScene | SceneLoad | pass | pass |
| 8009DB04 | Practice_DrawHud | PracticeScreens | pass | pass |
| 8009DDE0 | PracticeResult_DrawAndInput | PracticeScreens | pass | pass |
| 8009E5D0 | Practice_Update | MatchFlow | pass | pass |

State realism fixes found by the proof (both recorded in the runner): MatchSide.cpu_variant only 0..4 in retail mode (a random 0x80 indexes the CPU timing table 1.3 KB back into code bytes that differ between the two images); Sound_CloseBanksFrom records one argument (it has one; a1 was a leftover register). In vanilla mode the reference really runs routines the CE hooks bypassed, so Command_SelectNext (own unit), TimingGauge_ScaleToPixels and the CD loader Match_LoadSharedArchive are stubs on both sides in the units that call them.

## Progress against the census (updated 2026-11-27 after batch 10, candidate image 5d9497bc pinned as BAG2_build/tests/candidate-20261126, 683 rows)

| Component | Rows | proven | vanilla proven | CE proven | C + test (loose) | C, no test | annotated only | nothing | SDK | SDK space reused | retail space reused |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Game Flow | 97 | 96 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| Main Executable | 245 | 134 | 0 | 0 | 0 | 0 | 0 | 0 | 64 | 27 | 20 |
| Character Select | 54 | 0 | 0 | 0 | 8 | 46 | 0 | 0 | 0 | 0 | 0 |
| Title and Options | 24 | 0 | 0 | 0 | 4 | 11 | 1 | 8 | 0 | 0 | 0 |
| Character overlays (P1/P2 copies) | 240 | 98 | 0 | 0 | 2 | 17 | 2 | 121 | 0 | 0 | 0 |
| Stage Play | 3 | 0 | 0 | 0 | 0 | 2 | 0 | 1 | 0 | 0 | 0 |
| Mode 1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| Stage overlays, endings, other | 19 | 1 | 0 | 0 | 9 | 3 | 0 | 6 | 0 | 0 | 0 |
| **All** | 683 | 329 | 1 | 0 | 23 | 79 | 3 | 137 | 64 | 27 | 20 |

Every Main Executable row is now classified: proven, PsyQ SDK code CE leaves alone (a documented dependency), or
retail space CE overwrote with its own code (47 rows: those need a CE source owner, not vanilla C). The Game Flow row
left is HudPopup_DrawMissText 800916F8 (retail harness pass; its CE pool entry is stubbed on both sides of the
HudPopups unit, so its CE text needs its own unit).

The denominator grew from 548 to 614 rows (user, 2026-11-26: "it should also be from routines and functions patched or
hook on to from the vanilla BAG2"): ce_census.py now also counts the retail call/jump target of every CE-changed word
(the routine a CE hook took the call away from or wraps) and every retail function address held by a CE-changed data
word, old or new value (state, handler and overlay tables). 66 rows are reached only that way, all executable routines
without C (the pointer group 80036D90..80037F98 and several original call targets, e.g. 80035CFC, 80038A30).

Proven = vanilla and CE differentials both pass. The 'C + test' column is still the loose address-mention match of the first census; each of those rows needs the two-reference run before it counts.

## Batch 2 (2026-11-26): combat executable routines (tools/prove_exe.py)

`python tools/prove_exe.py [--units ...] [--states N] [--out notes/ce_census_20261126/proof_exe.json]`: a readable C
source compiled alone at a free RAM range (BLOB 801A0000; externs from the address comments of their declarations),
run beside the USA executable (BAG2CE 0) and the shipped af prelink executable (BAG2CE 1) on randomized states: RAM,
v0, callee-saved registers, the ordered stub calls with argument widths (`('mem', n)` records what a pointer argument
points at; arguments into the stack compare as one token, since frame layouts differ). BIOS calls (strlen, memcpy)
and decompression can be modelled stubs. Unit modules go in tools/proof_units/ (one file per family).

| Entry | Routine | Source | vanilla | CE | CE change |
|---|---|---|---|---|---|
| 8002D050 | Sfx_PlayInSlot | readable/sfx_lookup.c | pass | pass | hand asm 8002D868 (j hook): now `#if BAG2CE` C |
| 8002D230 | Sfx_Play | readable/sfx_lookup.c | pass | pass | none |
| 8001F970 | Font_DrawText | readable/font_text.c | pass | pass | none |
| 8001FD40 | Font_TextWidth | readable/font_text.c | pass | pass | none |
| 8002FF80 | TimTable_LoadCore | readable/tim_table_load.c (new) | pass | pass | none |
| 800302CC | TimTable_DecompressUpload | readable/tim_table_load.c (new) | pass | pass | none |
| 8003227C | SharedArchive_LoadEntry8 | readable/tim_table_load.c (new) | pass | pass | none |
| 80027B10 | Actor_RequestClip | readable/animation_request.c (new, 1,374 instructions; supersedes the excerpt) | pass | pass (prelink) | none in prelink; final link: 61 words by roster.install, open |
| 80031E70 | Match_ReplayReset | readable/replay_reset.c (new) | pass | pass (prelink) | none in prelink; final link: 4 index-edit words (CharOverlay_Setup stride), open. It re-runs every character overlay's Setup, the routine the effect-module stub patches |

1,000 states each; mutation checks: the Sfx remap constant and the UV mask are both detected.

**Finding withdrawn 2026-11-27:** the prelink Sfx_PlayInSlot remap compares the packed byte with 0x40, but the final
link (roster.install) rewrites it to 0x13 (Frida's id 19): the disc remaps Frida correctly (see Final link below).

Actor_RequestClip (decompiled by a delegated agent, re-run and mutation-checked here): 2,000 states, retail coverage
216 of 218 blocks (the two left are divide-by-zero traps), GTE routines stubbed with models, one unreachable combination
excluded (mode 0 with ids 10/14 on clips 0x84/0x85 reads the caller's s3/fp; only other ids play those clips). Two-part
reactions 200..299 (the knockdown's clip timing) are covered. Field names Likely (see the file header).

## Final link (2026-11-26, tools/final_link_census.py)

The disc's files are made from `prelink/` by tools/relayout.py apply(). The new tool replays apply() on prelink with
every installer wrapped; the replay equals the image's `files/` byte for byte (SLUS_011.59 and BUST2.BIN), so the
attribution is exact. Every code word that differs between prelink and final is classified (final_link.json):

| Class | Routines | Proof status |
|---|---|---|
| relocation only (the instruction a pure relink makes: moved BSS address) | 2,415 | proven mechanically by the replay (no C needed) |
| table address only (lui/addiu/ori/load/store immediate to a moved table or save block) | 37 | proven mechanically by the replay |
| code rewrite (index arithmetic of the table moves, or an installer) | 201 | CE changes: each needs vanilla C + `#if BAG2CE` diff + a final-image check |

Rewrites by producer (routines; P1/P2 and costume copies count separately):

| Producer | Routines | Modules |
|---|---|---|
| native_tables/save_block index edit | 139 | Bi-O Ending Host, Capoeira - Costume 1 - P1, Capoeira - Costume 1 - P2, Capoeira Ending Host, Chichi and Sally - Costume 1 - P1, Chichi and Sally - Costume 1 -  |
| roster.install | 19 | Main Executable |
| victim_framing.patch_readers | 12 | Tsutomu - Costume 1 - P1, Tsutomu - Costume 1 - P2, Tsutomu - Costume 2 - P1, Tsutomu - Costume 2 - P2 |
| xa_track_map.install | 12 | Main Executable |
| widescreen.install | 9 | Main Executable |
| soundtrack_pick.install | 9 | Main Executable |
| bag1_soft_clamp.install | 6 | Main Executable |
| stage_ring.install | 3 | Character Select |
| archive_dir.install_code | 3 | Main Executable |
| song_charts.install | 3 | Main Executable |
| added_stages.install | 2 | Main Executable |
| controller_remapping.install | 1 | Main Executable |
| bag1_fever.install | 1 | Main Executable |

ce_census.py adds these as rows ("final-link rewrite: producer (words)"): 129 rows, 69 of them new. A proven routine
with a final-link rewrite drops to "vanilla proven" (its CE proof ran on prelink): Actor_RequestClip (61 words by
roster.install, the slot-binding code) and Match_ReplayReset (4 index-edit words, CharOverlay_Setup's row stride).
Sfx_Play, Sfx_PlayInSlot, Font_DrawText and Font_TextWidth are relocation only there: their proofs stand.

**Final-image mode (2026-11-27).** `prove_exe.py --modes final` runs the C with `-DBAG2CE=1 -DBAG2CE_LINKED=1`
against the disc's executable (files/SLUS_011.59): externs, state addresses and word values go through the relink's
own map (prove_exe.linked: character tables to their new homes with re-strided rows, save blocks, moved BSS); a unit's
`final_extra(rng, state)` adds CE-only state (roster ids 19..26, link-time tables). BAG2CE_LINKED marks the final-link
CE code in the C. All 9 executable units pass all three references (1,000 states each):
- Sfx_PlayInSlot: the final link changes the Frida remap's compare from 0x40 to 0x13 (id 19), so **the disc remaps
  Frida's own id** (the "open finding" of batch 2 was prelink-only and is withdrawn); `SFX_FRIDA_PACKED` diff.
- Actor_RequestClip: roster.install's template branches (S3 Shorty companion placement, S4 single mirror body,
  `g_TemplateBranch` 80028A00) as `BAG2CE_LINKED` C; roster ids 25/26 with templates in the states; removing either
  diff is detected (S4 at state 0, S3 at state 29). (A first run passed without the diff: the roster id was written
  in `mem` and overwritten by the actor blob in `bytes`; fixed, recorded here as a harness pitfall.)
- Match_ReplayReset: CharOverlay_Setup rows 19 -> 32 (`CHAR_ROWS`); a 19-row C is detected.
- Font, TIM loaders, SharedArchive_LoadEntry8: relocation only; pass unchanged.
The census counts a routine with a final-link rewrite as proven only with a final pass (record_proofs writes it).

Next for this class: the other final-link rewrites (roster.install 19, xa_track_map 12, widescreen 9, soundtrack_pick 9,
bag1_soft_clamp 6, archive_dir 3, song_charts 3, added_stages 2, controller_remapping 1, bag1_fever 1 in the
executable; victim_framing 12 and 139 table-index edits in overlays, which need the overlay harness). Earlier plan:
a `final` mode in prove_exe.py (the C with BAG2CE 1, its externs translated with relayout.linked(),
against files/SLUS_011.59), and the C diffs for each producer's rewrite; the producers' own sources (roster.py,
victim_framing.py, widescreen.py, ...) say what each rewrite does. Building it needs the CRLF mirror (receipts hash
CRLF sources) and the build's generated inputs (copied into this worktree's git-ignored BAG2_build/generated, 1.3 GB).

Still open in the combat inventory: the character-overlay Setup routines patched by tools/combat/fx_modules.py
stub() (needs the overlay harness: the Character overlays component), Actor_LoadModelPackage 80030A4C (1 CE word), the Stage Play ending event
handlers, StagePanel_DrawPreview 80093610 / StageCursor_Input 8009105C (select), hud_popups.c / meter_hud.c (waiting
for the combat session's commit), the boot font-palette upload (g_FontSheets). New executable names for Studio
(annotations; apply with ApplyAnnotations, own CodeBrowser port): Records_IndexPointers 800140EC, Model_ResetRowScale
80031E50 (Confirmed), Actor_ResetPoseB 80019D18, Stage_ResetObjects 80031C1C, Stage_ResetObject 8002F0E8 (Speculative,
from their call sites). Regenerate the
context packs (`python tools/context_pack.py`) after it.

## Batch 3 (2026-11-27): the combat effect-module registration on every overlay copy

`python tools/prove_fx_setup.py [--modes ce,final] [--out notes/ce_census_20261126/proof_fx_setup.json]`. The CE change
tools/combat/fx_modules.py makes in a character's overlay is a prologue: Setup's entry jumps to a 13-word stub that,
while Game Flow is loaded (CE_FxModTag == FXMOD_MAGIC), stores the module header in CE_FxMod[side], runs Setup's two
moved instructions and jumps to Setup + 8. decomp/combat_fx/fx_setup_prologue.c states it as `#if BAG2CE` C followed by
a tail call to the vanilla Setup. The runner finds every patched copy by the stub's magic pair (106: 62 retail BAG2
overlay copies, 44 BAG1 port copies) and runs both from Setup's entry to Setup + 8 (or a moved `j`'s target): same RAM,
a0..a3, s0..s8, sp, ra; actor pointers as Setup's arguments (some moved words load through a0). All 106 pass in prelink
and on the disc (300 states each); a guard-less prologue and a wrong side slot both fail on every copy.

Census: those Setup rows are "CE proven" (the CE diff), not "proven": the Setup bodies are vanilla but not yet in C.
The 44 port copies are BAG1 code outside the retail inventory (the port census is still to do).

## Batch 4 (2026-11-27): the vanilla Setup bodies of the 16 effect-module characters

decomp/character_overlays/setup/*.c (Columbo by hand; Heat, Strike, Tsutomu, Shorty, Pander / Comet, Kitty-N, Hiro,
Chichi and Sally, McLoad / Kelly, Bi-O, Capoeira, Sushi Boy, Michael Doi by three delegated agents, re-run here):
units in tools/proof_units/character_setups{,_a,_b,_c}.py, one C per character compiled at each copy's base, the
proven registration first as FX_REGISTER() under `#if BAG2CE`. Every copy (costume 1 and 2, P1 and P2; Capoeira
costume 2 is a different module in CE, its retail bytes equal costume 1) passes USA, prelink and disc: 207/207 with
the executable units (1,000 states each, prove_exe.py full run 2026-11-27). P2 is a different build for Kitty-N, Bi-O
and Tsutomu (other offsets, same code); the C picks callees with `#if OVL_BASE == 0x801D3B64u`. Every retail block is
covered; per-character mutations are detected (the agents' reports: node numbers, map bytes, call arguments,
store order). Callees are stubs with neutral or Likely names; their bodies are not decompiled.

**Harness fix (2026-11-27):** prove_exe.py's stack window 801D0000..801F0400 was excluded from the comparison and
hid writes into the P2 overlay window and the top of P1 (Strike, Shorty and Sushi Boy mutations passed before the
fix). The stack is now at 801CC000, excluded 801B0000..801CC400; everything was re-run after the fix.

## Batch 5 (2026-11-27): the final-link rewrites in character overlays and ending hosts

decomp/character_overlays/final_link/*.c (39 routines; five delegated agents, groups in tools/proof_units/
final_link_g1..g5.py, re-run here): every copy passes USA, prelink and disc. Full prove_exe.py run 2026-11-27:
624/624 (208 units x 3 references, 1,000 states each), with the executable, effect-module and Setup units.

- What the final link did: every routine reads CharTexSlots[side][own id] (800548CC, moved to 8005E4C0, 32 rows per
  side); the side stride `side*76` became `sll 7` (CHAR_ROWS 19 -> 32 under BAG2CE_LINKED). Tsutomu's attack camera
  (victim_framing.patch_readers) reads g_FramingH = Framing[id < 18 ? id : BaseCharacter[id]] (GetActors compacted;
  Start / Reframe read it instead of Framing[id]); stated as BAG2CE_LINKED C, with CE ids 19..26 and BaseCharacter rows
  25/26 in the states. The ending host routine (801D5370, 11 copies; Pander's host is retired in CE, its retail bytes
  equal the others) reads row 18.
- Prelink CE changes found inside these routines (tools/stage11_view.py: the stage kind from object byte +3, the scale
  from +6): Tsutomu_AttackCamera_Reframe and Heat_DrawHandGlow, as `#if BAG2CE`.
- Sensitivity (agents' reports): a 19-row stride under BAG2CE_LINKED fails final for every routine; one vanilla
  constant per routine fails retail; removing the stage11 diff fails ce and final.
- Coverage: every reachable retail block; the misses are divide-by-zero traps and switch fall-throughs no value
  reaches. Pander_DrawGlow tests the caller's $v1: the runner's states may now set registers (`regs`), so both paths
  are in the proof.
- The Setup files' `(actor, 0)` callee is each character's CharOverlay_Event handler (exe table 800565DC): renamed
  <Char>_Event everywhere (no behaviour change; the full run above is after the rename).
- Stubs of note: the two empty Game Flow routines 800976D4 / 800976DC are 8 bytes apart, so their 12-byte stubs
  overlap and a call to D4 also records DC (same on both sides). GTE calls are modelled or recorded.

## Batch 6 (2026-11-27): combat 79ba3357 merged; the Game Flow HUD; every proof on the candidate image

- Merged the combat tip 79ba3357 (it includes the candidate-20261110 merge f8e8a9db: Columbo (1G) reconciliation).
  Disc combat-rebalance-ag predates that merge (the replay fails in roster.install); the candidate image built from
  5d9497bc replays byte-exactly from this tree, so it is the reference now: a pinned copy (prelink/, files/, receipts;
  imported_symbols.json written from the repository's timing receipt, whose regions it equals) at
  BAG2_build/tests/candidate-20261126 (git-ignored). All runs below are on it.
- hud_popups.c (by hand) and the HUD unit timing_display.c + meter_hud.c (delegated agent, checked here): retail in
  `#else`, CE text verbatim; CE pool bytes unchanged (pool sha256 b68e55a4..., receipt regions and symbols equal).
  15 HUD units in prove_game_flow.py (states in tools/proof_units/game_flow_hud.py). tools/timing_display.py skips
  the name-colour table write (8009EBFC, CE {5,5,5} / retail {5,12,7}) when -DBAG2CE=0.
  Limits: the attack-stock meter is compared with the pool build while the shipped one runs from the Game Flow
  Extension (its extension-only losses() / SHOW STEALER! are CE-only and not exercised); Font_DrawText's stub now
  returns a scripted width (retail Hud_DrawStageNumber uses it).
- Stale stubs: a Game Flow pool stub is kept only where that image's own symbol of the name lies (the old
  CE_TimingNext address 80094104 holds another routine in both pools).
- Results on the candidate image: final-link replay byte-exact; prove_exe.py 624/624; prove_fx_setup.py 106/106 copies
  (prelink and disc); prove_game_flow.py 130/130 (every Game Flow unit, HUD included, USA and CE); the match-judge and
  timing-display test suites pass (one stale mutation string in MatchJudgeDifferential updated: the line reads
  CPU_LEVEL + (classic ? 0x3C ...) since the 2026-11-23 REVISED answer rule and batch 1's macro).
- Receipt: input digests refreshed only for the files this branch changed relative to the combat tip (the other
  digests keep the combat receipt's CRLF values); regions, symbols and ELF unchanged.

## Batch 7 (2026-11-27): GameFlow_FinishMatch and GameFlow_Init

- decomp/game_flow/flow/game_flow_finish.c (delegated agent, re-run here): retail in `#else`, CE in `#if BAG2CE`.
  GameFlow_FinishMatch 80096A94 and GameFlow_Init 800972BC pass retail / ce / final, 1000 states each
  (tools/proof_units/game_flow_flow.py, run by prove_exe.py since the images load Game Flow at 8008F6C0).
- Two implementations of one routine (follow-up): the CE FinishMatch is the compiled output of
  decomp/game_flow/c_build/debug_match.c (the Debug Stage Select exit; Song_StageClear 8004BF60; the lbu route
  index). game_flow_finish.c restates it so the vanilla and CE versions sit in one file; the build still uses
  debug_match.c. Make one the source of the other (or have the build compile game_flow_finish.c) before more CE
  changes to the routine. Init's STAGE SKIP loop reads the raw address 800527FE (no symbol yet).
- ce_census.py: prove_exe.py rows whose C is under decomp/game_flow/ now count for Game Flow (they were filed under
  the executable, so Hud_DrawNameLabel's final-mode pass was not seen), and two runners reporting one entry merge
  (a fail in either wins). record_proofs.py still writes those rows' proof fields to the executable annotations only.

## Batch 8 (2026-11-27): actors, archive, overlays and scene loading (group X3)

14 executable routines, tools/proof_units/exe_x3.py, all pass retail / ce / final at 1000 states (42/42, re-run here);
retail block coverage complete except traps and impossible values; every BAG2CE / BAG2CE_LINKED removal and a vanilla
constant per routine fail (delegated agent's mutation runs).

| Entry | Routine | C | CE diff |
|---|---|---|---|
| 8002A858 | Actor_ClampRootTravel | actor_root_clamp.c | BAG2CE: guard 8002DA20 (id < 19, costume < 2, no BAG1 camera word) else 800403E0 (stub; the disc's BAG1 soft clamp is not covered here) |
| 8002A6C0 | ModeOverlay_Load | overlay_loader.c | BAG2CE: frame 0x15068 -> 0x19068 (buffer offsets logged by the stubs) |
| 8001F454 / 8001F5E8 | Archive_OpenToc / Archive_StartRead | archive_load.c | LINKED: `#include "../c_build/archive_dir.c"` (the shipped source, one implementation) |
| 80030600 / 800306B4 | Actor_SendEvent / Actor_SendClipEvent | actor_dispatch.c | LINKED: event / handler-C tables 19/18 -> 32 rows, handler C at 8005E880 |
| 8002F1EC | Exe_FrameUpdateB | stage_visibility.c | BAG2CE: CE_HammStageCull 8004BD18 inline |
| 800313EC | Fever_LoadStep | fever_load_step.c | BAG2CE: costumes 4/5 row 0x32, 2/3 row 0x2A for 0x14 |
| 80029088 | Actor_BindData | actor_bind.c | BAG2CE: no giant when g_Stage11Side < 0; LINKED: ids 12..26 height from the s8 table 80052C7C |
| 80031740 | Stage_BuildModel | stage_build_model.c | BAG2CE: word stores clear bytes +3, +6..7 |
| 80033324 | Scene_LoadStep | scene_load_step.c | ~18 BAG2CE + ~19 LINKED blocks (roster bind, 32-row tables, VS portraits, Frida id 19, added stages, route icons) |
| 80030A4C / 80030704 / 8002BEB4 | Actor_LoadModelPackage / Actor_LoadCompanion / Actor_PoseAndDraw | actor_package.c | BAG2CE: prop hook 800240AC; LINKED: 32-row tables, g_TemplateBranch, PropClass hook |

Findings: the Robo-Z giant scale is 1/14 (mult-high 0x92492493 then sra 3), not the 1/7 of older notes; the disc's
PropClass hook uses xor where prelink used or (differs only for costumes >= 4 on ids 4..7 / 12..15); the PropClass
hook covers ids 19..26 (model_prop_class.c said 22..26). Unproven: Scene_LoadStep's Studio-image jump to the empty
8005FE90 for a route opponent >= 12 outside 19..22 (states avoid it). Names Likely: Actor_SendClipEvent,
Stage_BuildModel, Actor_PoseAndDraw, Sprite_DrawMirrored, Stage_Install; Scene_Install* / Scene_Build* Speculative.
Ghidra renames pending (own CodeBrowser).

Runner: units may set `modes` (FINAL_ONLY units from a proof_units module run in final mode only) and
`not_in={mode: reason}` (recorded as result 'n/a', not run: no routine at that entry in that reference); the census
accepts a final 'n/a'.

## Batch 9 (2026-11-27): XA, pads, memory card, campaign (group X1); drawing, WIDESCREEN, GTE (group X2)

Both groups re-run here together: prove_exe.py, 1000 states, retail / ce / final, 111 pass + 1 n/a (X1 18 units and the
final-only Song_StageClear; X2 19 units). The GTE regression tests still pass (test_stage_speed 40, test_mesh_draw_skip
10 when run from tools/, test_hamm_floor 3). Coverage: every reachable retail block (misses are divide-by-zero
traps, impossible values and dead tails); mutation sensitivity per diff by the delegated agents.

X1 (tools/proof_units/exe_x1.py): Xa_Init / Xa_Play / Xa_SeekFile / Xa_Update (xa_track_map.c; xa_play.c is now a
pointer to it), Xa_ApplyTrackVolume (xa_volume_native.c), Pad_Read / Pad_RecordSample / Pad_ReadPressedCheckConnected
(pad_read.c), MemCard_Save / MemCard_Load (memcard_save.c), AutoSave_Enable / AutoSave_Run (memcard_menu.c),
Campaign_InitNewRun / CampaignMap_Load (campaign_new_run.c), Effect_DancerPoint (effect_dancer_point.c), the PsyQ
LIBAPI _patch_pad / _remove_ChgclrPAD whose space holds Song_Pick / Song_Walk / Song_StageClear on the disc
(libapi_pad_patch.c), Gte_Dot (gte_dot.c).
- BAG2CE: 28 XA files / 224 tracks and the Hamm / Frida / TWEAKS route chain (Xa_RouteTrack), the circle-as-triangle
  pad remap, the VERSUS CPU pad loop, the CE route row, the campaign-map V0 200, the stage byte +3, keep-CE-bytes in
  both autosave state machines.
- BAG2CE_LINKED: the 80010E00 XA name builder, the physical-track map stubs 80056B78..80056BB4 (Xa_SeekFile is
  remapped on the disc; the old "not remapped" note was wrong), Fever head, Song_XaHook, ControllerRemap_Sample, the
  0x94 save block (Song_TailPack, SaveBlock_Load, Song_LoadMerge, cleared flags 18 -> 32, offsets +0x10), CE_ROUTES.
- _remove_ChgclrPAD's final row is 'n/a': on the disc 8004BF2C is no entry (tail of Song_Pick, then Song_StageClear,
  both proven in final mode).
- Gte_Dot's only CE change is the busy-wait count 2 -> 0: timing only, invisible to a differential (ce passes with the
  retail count too). Proven = the C equals both images; the diff itself is not observable here.
- Names: 80023978 is annotated MemCard_FileExists but both callers create the file on non-zero, the C calls it
  MemCard_FileMissing (annotation rename pending). 80035C48 is MVMVA (rotation x V0) returning MAC3, a dot product:
  hit_effects.c's Vec_CrossY name for it is wrong (rename pending).

X2 (tools/proof_units/exe_x2.py): Camera_BuildView (camera_view.c), Game_Main (frame_display.c), the five Sprite3D
routines (sprite3d.c), Mesh_Draw + CE_MeshBoxCull, Stage_DrawNode (two units), Stage_DrawNodeList (mesh_draw.c),
Mesh_TransformVertices, Mesh_LightNormals, MeshPrim_Type11 / Type27, PointList_Project (point_list.c), Pose_BlendMatrix,
Clip_RootOffset (pose_blend.c), 8004BD18 (hamm_stage_cull.c: retail PsyQ_InstallHandlerPair, CE CE_HammStageCull).
- BAG2CE_LINKED: WIDESCREEN (g_ViewAspectX in Camera_BuildView, CE_WsPutDispEnv in Game_Main, g_BillboardMagic in the
  sprites). BAG2CE: Mesh_Draw's 390-word rewrite as the same routine plus diffs, CE_MeshBoxCull, seam_sides 15, the
  Robo-Z (1G) tiny-dancer rule, the busy-wait counts (timing only, as Gte_Dot).
- tools/gte_model.py now models RTPT, NCLIP, MVMVA (except mx=3 and the cv=2 hardware bug, which raise), NCS/NCT,
  NCCS/NCCT, NCDS/NCDT, CC, CDP, DPCS/DPCT, DCPL, INTPL, AVSZ3/4, the SXY FIFO, IRGB/ORGB and the sign-extended
  control registers; FLAG is still not computed. gte_asm.h: one asm instruction per macro under .set noreorder.

Follow-ups from batch 9:
- One GTE harness: exe_x1.py and exe_x2.py each wrap prove_exe.Machine (they chain correctly); move the wrapper into
  prove_exe.py as a unit option (gte ranges, scratchpad, same_bytes).
- The Hamm stage cull is written twice: inline in stage_visibility.c (Exe_FrameUpdateB, batch 8) and as the routine in
  hamm_stage_cull.c. Make the caller's C call the routine (its private v0 / s1 convention needs an asm shim).
- Stage_DrawNode's two units share entry 80029DBC and one proof_exe.json row (the later one wins; both pass).

## Batch 10 (2026-11-27): the vanilla routines CE calls, hooks around or points at (groups M1, M2, M3)

The 77 open Main Executable rows were vanilla routines whose own bytes CE leaves (prelink words = retail; the final
link only relocates them or moves a table they read). Each has one C file and no CE diff; all pass retail / ce /
final at 1000 states, re-run here (M1 90/90, M2 + M3 120/120); every reachable retail block covered; a vanilla
constant mutation per routine fails all three modes (delegated agents' mutation runs).
- M1, tools/proof_units/exe_m1.py, mesh_prims.c: MeshPrim_Type0..10, 12..26, 28..31 (80036230..8003804C; 80036508
  type 4 has no census row and is proven too). Slot -> routine Confirmed from retail Mesh_Draw's calls; the packet
  kinds in the comments Likely. The units also compare the caller's sp+0x10..0x1B (CE stores z / lit there once).
- M2, exe_m2.py: sound_core.c (Sound_OpenBankGroup, Sound_CloseBanksFrom, Sfx_StopAll, Sound_UpdateVoiceSlots,
  Sfx_StopVoice 8002D2DC (new, Likely), Sfx_SetSlotVolume, Sound_SetReverb, Sound_SetMixLevel (it sets the reverb
  return volume: Sound_SetReverbVolume Likely)), xa_control.c (Xa_Stop, Xa_ApplyCdMixVolume, Xa_RequestFade),
  frame_core.c (Frame_Begin, Frame_EndCleanup, Frame_ResetGraphics, Exe_FrameUpdateA: block 80013A3C unreachable),
  draw_helpers.c (Font_DrawNumber, Tile_AddRect, PolyFT4_DrawScaledCentered_Exe), pad_judge_core.c
  (PadJudge_OpenWindow / ReadBar / FinishBar / ResetSides). On the disc both command tables have 27 rows (ids 27..31
  would read the next table): ReadBar's final states use ids up to 26.
- M3, exe_m3.py: actor_core.c (Camera_InitMatch, Actor_StartEffect, Actor_GetAnimStatus, Clip_SeekFrame 800126B8,
  ModelNode_ComposeTree 80013430, ModelNode_DrawIfInFront 80029D84, RotMatrixZYX 8001EEF8, Side_SetBaseMatrix
  8002B63C, Vec_ScaleToShort 80035CFC), archive_core.c (Match_LoadSharedArchive, Archive_LoadEntry, IsBpeMagic,
  Archive_GetChild, Copy32Bytes, Bpe_Decompress, TimTable_Resolve), memcard_retry.c (MemCard_ProbeRetry,
  MemCard_SaveRetry). Bpe_Decompress's third argument is the source end, not a size (tim_table_load.c's prototype
  says int *size); it leaves the caller's s0/s1 at 1F800000/4 (stated with inline asm).
- tools/gte_model.py: a COP2 instruction in a branch delay slot now runs from a hook on its branch (condition read
  first, then the slot, then the branch; links; likely forms). Vec_ScaleToShort's mfc2 LZCR in jal Min3's delay slot
  needed it; a mutation of that mfc2 fails. The X1 / X2 / M1 GTE units (48 runs) and test_stage_speed,
  test_mesh_draw_skip, test_hamm_floor still pass.
- PsyQ: 8 rows are static helpers inside modules matched whole (relocations masked), now in
  decomp/main_executable/psyq_symbols_USA.csv as level 'static', Likely conventional names, size to the first jr ra:
  LIBSPU SPU _spu_FsetDelayR 80038F3C; LIBGPU SYS checkRECT 80047FF0, get_mode 8004923C, get_cs 8004925C,
  get_ce 800492F4, get_ofs 8004938C, get_tw 800493A8, get_alarm 8004A4C0. The census classes them SDK.
- One implementation: the superseded drafts are pointers now (battle_support.c, animation_status.c,
  archive_load.c Archive_LoadEntry, frame_display.c Frame_Begin excerpt, camera_frame_excerpt.c, gpu_scaled_quad.c,
  mesh_draw.c's renderer header, feature_integration/retail_xa_helpers.c Xa_ApplyCdMixVolume / Xa_RequestFade);
  the units compiling those files re-run (Archive_OpenToc / StartRead, Game_Main, the mesh units): pass.

Follow-ups from batch 10:
- pad_input.c still holds its own PadJudge_OpenWindow / ReadBar / FinishBar / ResetSides, compiled by
  tools/test_pad_judge_decomp.py with address macros (V()), while pad_judge_core.c (extern symbols resolved by
  prove_exe) is the proven one: have the test compile pad_judge_core.c (it needs the symbol addresses in its link)
  and make pad_input.c's four bodies pointers. pad_input.c's CountCommandSteps / MatchBackward / RecognizeCommand are
  not proven by a three-reference unit yet.
- GTE harness registry: exe_m1 and exe_m3 find exe_x2's GTE_UNITS by walking the wrapped Machine.__init__ closures
  (prove_exe loads each proof_units module fresh). Moving the wrapper into prove_exe.py (batch 9 follow-up) removes
  this.
- Names to apply (annotations + Ghidra, own CodeBrowser): 800126B8 Clip_SeekFrame (Clip_SampleRoot in pose_blend.c
  / exe_x2.py), 80013430 ModelNode_ComposeTree (PropMatrices / Stage_SetObjectMatrix elsewhere), 8001EEF8
  RotMatrixZYX (RotMatrix / NodeRotMatrix), 80029D84 ModelNode_DrawIfInFront (PropDraw), 80035CFC Vec_ScaleToShort
  (hit_effects.c says GTE SQR: wrong), 80035C9C Min3, 8002D2DC Sfx_StopVoice, 8002D518 Sound_SetReverbDepth,
  8003CD0C SsUtReverbOn, the camera callees in actor_core.c (Speculative), 80023E3C MemCard_SaveRetry.

## Fixed oracle

`HudPopupsDifferential.test_equal_on_random_states` failed because the native (Studio) image jumped to the fresh
compile's HudPopup_DrawMissText address, where Studio holds its older pool (Studio not re-exported since 4af4d1cc):
CE_Pierced was read from unrelated bytes (PIERCED vs MEMORY CARD text). DrawMissText is now a stub on both sides at
each side's own entry, recording its argument; its own proof stays in test_timing_display.py. 3 tests OK (3,000 states
+ mutations).

## Baselines and remaining binary dependencies

- Retail: `extracted/USA` (SLUS_011.59 sha256 9b30dfd0..., BUST2.BIN e2d32cf5...).
- CE: `combat-rebalance-af` prelink (worktree readme-execution-905386, built from 410cb3d7); its `imported_symbols.json`
  and `GFX_INSTALL.json` give the shipped pool symbols and the extension redirections.
- The vanilla Game Flow is fully C on `claude/gameflow-decomp-20261125` (102 routines, retail harness with DuckStation
  captures; not merged: conflicts in ce_build.py, check_port_compatibility.py, edits.json, annotations.json). That
  tree and this one are two implementations of the same retail routines; the one-implementation rule wants the CE pool
  to become that source plus `#if BAG2CE` (integration decision, see plan).

## Plan for the rest (by component, dependency order) and cost

Measured on batch 1: the two-reference runner took about half the session; after it, a Game Flow routine with a
verified retail counterpart (claude/gameflow-decomp-20261125 C as the reference text) took roughly 10-30 minutes
and 20-60k tokens to convert and prove. New component harnesses cost more up front.

| Batch | Rows (census) | Work | Rough cost |
|---|---|---|---|
| 2. Game Flow rest | ~60 | hud_popups.c / meter_hud.c (after the combat session commits its SHOW STEALER! edits), the timing_display.c HUD routines (CE_C_Result_*, Hud_DrawScore, panels, banners: extend test_timing_display's packet oracle to the two references), Studio/hand-asm edits in Game Flow outside the pool | 2-3M tokens |
| 3. Main executable | 166 (56 in the PsyQ library area) | classify SDK routines by PsyQ signature (documented dependency, no C); `prove_exe.py`: standalone C blob, retail vs prelink exe, states from the retail Game Flow captures (770 MB, real match RAM) + fuzz; ~110 game routines, 62 with no C at all (Actor_RequestClip 80027B10, Sfx_Play 8002D230, Font_DrawText 8001F970, SharedArchive_LoadEntry8 8003227C, TimTable_DecompressUpload 800302CC first) | 5-8M tokens |
| 4. Character Select + Title/Options | 77 | overlay harness at 8008F6C0 for entries 5 and 2; select C exists (M1), states from the recorded replay scenarios | 2-4M tokens |
| 5. Character overlays | 186 copies (~20 characters x P1/P2) | effect-module Setup stubs (tools/combat/fx_modules.py stub(), CharOverlay_Setup table 800549FC), port edits; one proof per shared pattern, each copy checked by the census | 3-5M tokens |
| 6. Stage overlays, Stage Play (ending events), Mode 1, ending hosts | ~22 | per-module harness | 1-2M tokens |
| 7. BAG1 port code | not counted yet | extend ce_census to the CE-added archive entries and their callees, then recover the callbacks CE actually runs | inventory first (0.5M); then unknown, likely as large as batches 3-5 together |

Total without ports roughly 13-22M tokens. Run batch by batch in one session: ~1-2 weeks of turns, one writer, no
merge risk. As a workflow (user must say "use a workflow"; <= 10 agents, one per component batch, each in its own
worktree, Ghidra on its own CodeBrowser port): similar tokens plus ~20% coordination, 1-3 days wall clock; the shared
files (annotations, census, timing receipt, edits.json) are integrated one batch at a time.

## Open items from batch 1

- Integration: the CE pool sources and the retail Game Flow tree (claude/gameflow-decomp-20261125) are still two
  implementations of the same retail routines; decide whether CE moves onto that tree (one implementation) or that
  tree's routines are proven equal to the BAG2CE 0 build here (cheaper; the runner can compare the two C builds).
- Ghidra: no routine names changed in batch 1 (every proven routine was already named). One new data name is used
  by the vanilla C: Retail_SecretOf 8009EC74 (retail C name, retail_symbols.csv on the gameflow branch); label it in
  Studio with the next ApplyAnnotations run (own CodeBrowser port; not done in this session).
- Context packs cover only the main executable; no main executable routine changed in batch 1.
- Not built or booted: the CE bytes are identical by construction (pool regions, symbols and ELF sha256 equal to the
  receipt), so no new disc was made.
