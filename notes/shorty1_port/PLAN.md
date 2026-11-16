# Shorty (BAG1) / "Shorty (1G)" port: task plan for a local client (2026-11-08)

Static research for this plan is in `notes/shorty1_port/RESEARCH.md` (scripts in `research/`).
Written by a Claude session that had file access to this folder but **no shell** on the machine, so it could not
build, run Studio or DuckStation. Nothing below has been built or tested. Run it from a local Claude Code or Codex
session, following `AGENTS.md`, `docs/PORTING_BAG1.md` (s7a first, then Kelly's s7 entry) and
`docs/MULTI_LLM_WORKFLOW.md`. Write the per-port handoff in `notes/shorty1_port/HANDOFF.md` when done.

## User request (verbatim, 2026-11-08)

> Port Shorty and her stage from BAG1 to BAG2CE. Use Shorty from BAG2 as a base for her port. Port the character from
> the US version. Port both the US and JP version of her song, with the US being her default. For the soundtrack select
> menu, you may add a paging feature. So page 1 at the top, selecting lets you scroll with those yellow arrows visible.
> Add a new page when there is no more room in the menu. her selection will say Shorty (1G)

Supplied stage picture (BAG1 Shorty's fairground stage, 500x320 RGB, same size as Kelly's):
`tools/assets/shorty1/stage_preview.png` (git-ignored like the other supplied art: `git add -f`).

## Agreed scope (user, 2026-11-08)

- Port Shorty on Kelly (1G)'s recipe, **plus** the three generalizations this port needs anyway (below). The full
  shared config-driven port pipeline is a follow-up task after Shorty, built from Kelly and Shorty as two reference
  implementations. Do not refactor the existing ports' builders here: their generator outputs are frozen baselines
  and a byte change stops the build.

## Template: Kelly (1G) (roster id 33), one-for-one

| Piece | Kelly (1G) | Shorty (1G), proposed | Status |
|---|---|---|---|
| BAG1 files | `P_KERY*`, `ST_KERY` | `PLAYER1E/P_SYOWA1/B1`, `PLAYER2/P_SYOWA2`, `PLAYER3E/P_SYOWA3`, `PLAYER4/P_SYOWA4`, `STAGEE/ST_SYOW` (USA) | Confirmed present in `extracted/BAG1_USA` |
| BAG1 id | 4 | **5** | Confirmed (RESEARCH.md s1) |
| Roster id | 33 | **34** | next free |
| Template (BAG2 base) | 4 (Kelly) | **5 (Shorty)**, select object 5 | Likely; confirm in `native_tables.TEMPLATES`/roster ids |
| Rows | 584..591 | **592..599** (tex1, tex2, model, alt_tex1, alt_tex2, alt_model, fever, stage) | follow s7a `archive_dir.put_row` |
| Stage | 20, ring after stage 4 | **21**, ring after BAG2 Shorty's stage (5): `stage_ring` `[..., 1, 18, ...]` -> insert 21 right after 5 | ring order data only |
| Variants | Kelly 03/04 | **Shorty 03/04 already exist** in `tools/select_variants.json` (object 5, `requires: port:Shorty (BAG1)`) | so register the port as `Shorty (BAG1)` exactly |
| Stage entry in select | stage 20, preview `KELLY1_PREVIEW`, counterpart 4 | stage 21, `SHORTY1_PREVIEW` (new named preview in row 212 after Kelly's 800E7000; check the budget to 800F8CF8), counterpart 5 | |
| Pool entry | `[4, 33]` | `[5, 34]` | 8 max, 3 used |
| SFX ids | 0x1400.. -> 0x28xx | her bank is 0x15xx -> renumber to **0x29xx** in the bank, the clip events **and the overlay's own Sfx_Play immediates**; check against every registered range | RESEARCH.md s4 |
| Name | BAG2's KELLY lettering for HUD/VS | BAG2's SHORTY lettering (no BAG1 2D art, s0) | |
| Songs | US track 16 (default), JP 19 | DANCEXA1 ch 5: USA 2907 sectors (duration 156), JP 2834 (152), one chart (871 / 7953 / 292) on **new tracks in extended BUST2Exx channels** (16/19 are gone) | Confirmed sources, RESEARCH.md s3 |
| Alt song bit | save +0x3B bit 0 (`alt_bit` 1) | save +0x3B **bit 1** (`alt_bit` 2) | |
| Tools | `kelly1_assets/overlay/stage/studio/asset_export.py`, `build_kelly1.py` | `shorty1_*.py` copies, adapted | |

Port the character, overlay and stage from the **USA** disc (user). Kelly's notes found the JP model/TIM/overlay
differ from USA; check whether Shorty's do and record it, but use USA either way.

Also from RESEARCH.md: costume 2 changes **both model TIMs and the model geometry** (needs `alt_model` as well as
`alt_tex*`, like Hamm); she has a **prop model** (set the registry `prop` field after counting its objects); her
overlay has four static `jalr` tables whose targets are extra entries; her stage has **13 texture records** (Kelly's
prefix layout holds 4, so the layout must change), a switch table at the start of its body, two exe routines with no
BAG2 twin (8001DED8, 80036AE8), one wrong funcmap entry (8004B4AC is 800460DC) and BAG1 globals Kelly's stage did not
use (80068704 first).

## Steps

1. **Worktree and endpoints.** Task worktree and branch (`claude/shorty1-port-<date>`), task-owned DuckStation port
   and a private card copy, per `MULTI_LLM_WORKFLOW.md`. Never drive 2346.
2. **Research (decompile what you touch, AGENTS.md rule).** BAG1 Shorty's id, overlay routine map (as Kelly's
   OVERLAY.md s2), attack effect, prop objects in `P_SYOWA2` child 2, clip events, hand codes; stage `ST_SYOW`
   children, DRAW/INIT, every `jalr` target (runtime-built and static tables), field rewrites, and the
   **argument-borne stage object / node-stride** check from Kelly's pitfall. Readable C plus annotations; mark new CE
   code as new.
3. **Assets** (`shorty1_assets.py`, C in `decomp/shorty1/assets`, round-trip test): model, costume-2 model, 101 clip
   slots with BAG2 Shorty donors, TIMs, SFX bank renumbered, Fever clips, BAG1 commands. Size limit: the model
   package must fit the model buffer.
4. **Overlay** (`decomp/shorty1/overlay`, `shorty1_overlay.py`): BAG1 routines in C at BAG2 Shorty's entries; attack
   implemented and gated (s4). Zero-fill dead template ranges (Kelly lesson).
5. **Stage** (`shorty1_stage.py`): relocate `ST_SYOW`, shared camera C, `PACKAGE_LIMIT` (801E9DA4), expand type-2
   nodes (`bag1conv.expand_reused_meshes`), stage sound bank policy.
6. **Songs** (see below), chart from the **same region** as each audio, duration entries satisfying
   `cutoff_seconds * 60 > first_beat + chart_frames`, levels measured as Kelly's.
7. **Registry**: `ports` and `roster` entries in `tools/bag1_ports.json` (with `stage.alt_track` / `alt_bit` 2),
   `stage_ring`, `pool_entries`, select stage entry with `counterpart: 5` (1st Groove label applies: BAG2 Shorty
   exists).
8. **SOUNDTRACK paging** (see below).
9. **Gate**: `test_shorty1_port.py`, `test_shorty1_overlay.py`, and Shorty entries everywhere Kelly has them
   (`test_port_identity`, `test_ported_end_shots`, `test_ported_stage_guards`, `check_port_compatibility`), plus the
   new paging tests. Never weaken an invariant.
10. **Build and cold-boot** the task image, then integrate (Studio lock, `ce_c.py build`, candidate). Runtime list:
    PORTING_BAG1 s9 and every mode in Kelly's handoff table (soundtrack, rosterdebug US, JP song, rostervs, roster1p,
    rostercpu, rostermirror, retry, practice, full match P1 CPU 80, attack frame-step, BAG1 side-by-side of the
    stage). Also close what Kelly left open where cheap: hype 1/2 and Fever on the new stage, card save of the
    SOUNDTRACK bit, ending through DEBUG > ENDING VIEWER.

## Songs: first use of extended BUST2Exx channels

Tracks 16 and 19 were the last free filler channels. `notes/character_capacity/DESIGN.md` s6 designs, but has
**not built or tested**, extending a short `BUST2Exx` ending file with empty interleave so one of its 89 silent
channels can carry a full song (its track number, duration and level entries already exist).

- Build this as a reusable tool (`tools/xa_extend.py` or similar), not a Shorty-only script: input = file, channel,
  source XA channel; output = extended file with existing clips' sectors untouched; with its own test.
- Channel choice: run `notes/character_capacity/research/xa_channels.py`; exclude every channel listed in
  `BAG2_build/generated/ending_themes/report.json`, and never use channel 2/4/5/7 of an ending file (the ending music
  list moves those requests). Rebuild the ending themes after changing any BUST2E file and confirm its report.
- Measure disc growth against the 74-min CD-R budget in DESIGN.md (two full songs, about 2 x 2,300 sectors).
- US audio from `extracted/BAG1_USA/XA/DANCEXA*.XA`, JP from `extracted/BAG1_JPN`; find Shorty's file/channel from
  her BAG1 song id (Kelly's id 4 was DANCEXA1 ch 4). Compare the two charts (USA table 800513DC, JP 8004D980);
  Kelly's were identical, Hamm's were not. If they differ, the alternate track needs its own chart: extend the
  record's alt fields rather than reusing one chart.

## SOUNDTRACK paging (user request) and registry-driven rows

Current page: native rows COMET, SHORTY, KITTY-N, KELLY (US/JP) at y 62/90/118/146, then `soundtrack_ports.c`'s
hard-coded row 5 KELLY (1G) at y 174. A sixth row would sit at y 202, on the X OK / Triangle EXIT legend drawn at
y 205..219 (`menus.c` `help_sprite`), so it does not fit. That is why the user asked for pages.

Requested behaviour, as understood (confirm on screen with the user's description if anything is ambiguous):
- The top row of SOUNDTRACK is a page selector reading **PAGE 1** (then PAGE 2, ...). Selecting it (Cross) lets
  Left/Right change the page, with **yellow arrows** visible on either side while it is active. Find the yellow
  arrows the user means in art the game already has (for example the stage-select arrows, `stage_arrows.py`, or
  a native Options arrow) and ask the user before drawing new art.
- Song rows fill a page until it is full; the next row starts a new page. With the page row taking the top slot,
  4 song rows fit per page (y 90..174). So page 1 = COMET, SHORTY, KITTY-N, KELLY and page 2 = KELLY (1G),
  SHORTY (1G), unless the measured spacing allows more.
- Up/Down wraps within the current page, including the page row. Popup open/confirm/cancel and its row-y table
  must work on every page (the current table has six entries; it needs one per visible slot, not per logical row).
- Saved settings stay where they are: native rows keep their bits, KELLY (1G) keeps +0x3B bit 0, SHORTY (1G) uses
  bit 1. The page number is UI state only (not saved), and opening SOUNDTRACK starts on page 1.

Make the port rows data: generate the row list (label, save byte/bit) from the roster entries that have `alt_track`,
in registry order, so the next port adds no menu C. Label text: `SHORTY (1G)`. Options font 1 has no lowercase
(Kelly's row reads `KELLY (1G)`; `font_parens.py` already added the parentheses). Tell the user that it shows in
capitals like every other Options row.

Constraints: `docs/OPTIONS_STYLE.md` (Vibration frame and palettes, US above JP, X=312/304 value and frame columns)
and the mandatory `test_options_style.py` / widescreen gates. Room: `soundtrack_ports.c` lives in CE Options Menus
800A6600..800A6DEF; measure whether paging fits there before looking for more. Cold-boot both pages in 4:3 and CE
widescreen: open, both highlights, confirm, reopen, cancel, back, and wrap at both ends.

## Process improvements to make while doing this port (cheap, needed anyway)

- Move Kelly's per-port research scripts (`notes/kelly1_port/research/stage_inventory.py`, `fieldflow.py`,
  `calls_map.py`, `stage_coverage.py`, `runtime/stub_probe.py`, the `kelly_rt.py` cases) into `tools/` with the
  stage/roster id as an argument, then use them for Shorty instead of copying them.
- Registry-driven SOUNDTRACK rows and the BUST2Exx extension tool (above).
- At the end, add a short "current port recipe" checklist at the top of `docs/PORTING_BAG1.md` (one page, with the
  steps that actually ran for Shorty) so later sessions read that first instead of the full history.

## Follow-up task (not this one)

A shared `bag1_port.py` pipeline driven by a per-port config (BAG1 prefix, ids, template, rows, XA source/target,
stage field rewrites, overlay module), used by new ports only. Existing ports keep their frozen builders.
