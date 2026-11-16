# Hiro (BAG1) / "Hiro (1G)" port: handoff (2026-11-13)

Task (user, 2026-11-13): port BAG1 Hiro, character from the Japanese version, stage and song from whichever version
is best, the attached image as his stage-select picture; check that the baseline porting guidelines are in place.
Same day: replace Hiro's US icon in the remaining character icon sheet with the Japanese one.

Worktree `C:/workspace/hiro1-port-20261113`, branch `claude/hiro1-port-20261113`, base `candidate-20261110` dcc840b.
**Nothing is committed, integrated into canonical Studio, merged, pushed or published.** Decisions and facts:
`PLAN.md`; overlay `OVERLAY.md`; stage `STAGE.md`.

## Baseline guidelines

The distilled "Current port recipe" (top of `docs/PORTING_BAG1.md`) exists on `candidate-20261110` but **not on main**
(main lacks the Kelly/Shorty-era sections). This branch follows it and adds a Hiro section with four shared rules
(mixed regions, template TIM layout, single song in a paid-for channel, row-13 size) and the stack-spilled relocation
pitfall. Generic fixes made on the way: `test_xa_extend` and `test_soundtrack_pages` no longer assume Shorty is the
last / only song port; `ending_themes.check_studio` compares only the bytes its plan changes.

## Hiro's icon sheet (JP cigarette)

The 2026-11-12 candidate already had the JP cell in CE's row-40 select atlas and all attack/map icon sheets; the one
USA copy left was Character Select's own package (retail row 13 child 1, VRAM 512,256). `tools/hiro_jp.py`
`select_sheet` splices JPN's BPE block 7 into the USA row, re-encoded to the same 400,683 bytes (the select overlay
decompresses the row to just after its compressed copy, so the size must not change). Gate:
`test_ported_presentation.test_select_package_icon_sheet_has_hiros_japanese_icon`. Runtime: `hiro_rt.py icons` read
VRAM 512,256 on the select screen: Hiro's cell equals retail JPN (PASS). Details: `notes/hiro_jp_restore/FINDINGS.md`.

## What was built

| Piece | Where |
|---|---|
| Roster id 35 on BAG2 Hiro (template 8), rows 600..607, stage 22 after Hiro's stage 8 in the ring, pool entry [8, 35] | `tools/bag1_ports.json` |
| Variants 03/04 (already declared), stage 22 with 1st Groove label (counterpart 8), preview at row 212 800ED000 from the supplied picture | `select_variants.json/.py`, `tools/assets/hiro1/stage_preview.png` (git-ignored: add with `-f`) |
| JPN assets: model with cigarette, costume-2 model, 101-slot clips, three model TIMs per costume, SFX 0x17xx -> 0x2Axx, JP name calls, Fever a/b/a/b, BAG1 commands (MIX = BAG2 Hiro's) | `tools/hiro1_assets.py`, C in `decomp/hiro1/assets` (`hiro1_asset_export.py`, round trip OK) |
| Overlay: BAG1 JP Hiro in C on BAG2 Hiro's layout: card attack (thrown, pops as the rose-framed portrait), cigarette smoke + ember, blinks, hand swaps; no template branches needed | `decomp/hiro1/overlay`, `tools/hiro1_overlay.py`, `OVERLAY.md` |
| Stage: USA ST_HIRO relocated (63 rewrites + 6 stack-spilled low halves), shared camera, Fever/win/lose shots, lamp bonus | `tools/hiro1_stage.py`, `STAGE.md` |
| Song: USA DANCEXA2 ch 0 -> XA track 206 (BUST2E22 ch 6), no disc growth; duration 155, level 187 (Studio edits, offline) | `tools/build_hiro1.py`, `tools/hiro1_studio.py`, `xa_extend.PORT_SONGS` |
| Gate | `test_hiro1_port`, `test_hiro1_overlay` (28), `test_hiro1_stage` (18); entries in `test_port_identity`, `test_ported_end_shots`, `test_stage_bonus_bridge` |

## Build

`python tools/ce_build.py build --experiment community --out BAG2_build/tests/hiro1` (Python 3.14 with numpy/PIL;
`BAG2_MIPS_BIN` = primary toolchain). Image `BAG2_build/tests/hiro1/BAG2CE_USA.bin`, sha256
`2d8565897e74185fa70223d9975c76115d34d94ba2bcb86b411fc44d820e2781`, 273,150 sectors (candidate 272,204: +946).
Gate **553 of 554 OK**; the one failure is `test_stage_ring_places_ports_before_random` (RANDOM slot 21): the ring
grew, and `SelectCursors_Setup`'s compiled `li` needs `python tools/ce_c.py build` with Studio open (integration).

Worktree build pitfalls met (recorded in `build/crlf_mirrored.txt`):
- The candidate's receipts hash **CRLF** working files (its checkout); this worktree checked out LF. 44 receipt inputs
  were converted to CRLF in the working copy only (content identical, assume-unchanged); restore them to LF
  (`git update-index --no-assume-unchanged` + `git checkout`) before committing. `remap_policy.h` stays LF.
- `widescreen.write_offline` merges adjacent edits; it merged track 206's level byte with two ending-theme level bytes,
  which the theme check then could not find. The entries are split again in `patches/ghidra/edits.json`.
- A build regenerates tracked patch files with CRLF; they were restored (EOL-only diffs).

## Runtime (cold boots, task DuckStation copy, MCP 127.0.0.1:2381, PID 39652, private card; shut down)

`runtime/hiro_rt.py` (from Shorty's), logs `runtime/run_*.log`, shots `runtime/shots/`.

| Mode | Result |
|---|---|
| rosterdebug: Debug Stage Select P1 Hiro (1G) v CPU on stage 22 | PASS: slot 25 bound to id 35, name HIRO, marker 0x96, track 206, past beat 8 |
| rostervs (as P2), roster1p (ONE PLAYER, map, match), rostercpu (as the campaign CPU), rostermirror, rosterretry, rosterpractice | PASS |
| bisect_stage: native BAG2 Hiro on stage 22 | first FAIL (freeze, bus error), **fixed** (stack-spilled `lui` base, STAGE.md s8), then PASS |
| bisect_char: Hiro (1G) on Heat's stage 0 | PASS |
| crowd: hype 0/1/2 forced (8005FBE8), Fever | PASS (stage fork; floor modes, spotlights, Fever) |
| rosterfull: whole match CPU 80 on stage 22 | PASS: song 206 to the end, result, back to the menu; 36 clips incl. attack 74; hype 2 reached in play |
| attack: frame-stepped from his attack entry (+0x3D28) | PASS: card in his hand, thrown, the rose-framed portrait pops over Comet; Comet hit (clip 87, state 201); smoke wisp seen (`shots/attack_sheet*.png`) |
| icons: VRAM 512,256 Hiro cell on the select screen | PASS (JPN cell) |
| native_hiro: BAG2 Hiro on his stage 8 | PASS |

Seen on screen: VS select shows the 1st Groove label on his variant and the cigarette grid tile; stage select shows
the supplied picture, HIRO and the 1st Groove label (`shots/ui_sheet.png`).

## Not done / not verified

- **Integration** (needs the go-ahead): export canonical Studio, `hiro1_studio.py --apply` (duration 80048E4C,
  level 80048F3E; the level byte sits between two ending-theme level edits: apply it as its own one-byte change), then
  `ce_c.py build` with Studio open (RANDOM slot `li` 20 -> 21), then `ce_build.py build --experiment community`
  into `candidate`, cold boots. Restore the CRLF-mirrored files first.
- Nobody listened: the song, its level (187 from RMS), the JP voices.
- BAG1 side-by-side of the stage (intro path, floor colours/modes, spotlights, the BUST A GROOVE logo, which emblem
  each opponent gets: roster slots show Hiro's own I<3ME emblem, STAGE.md).
- His second costume on screen; the ember/blink close up; parry reflect (add the PortPair when
  `claude/port-parry-reflect-b27782` lands); his ending (credits-only for roster ids); Dance View; widescreen; hardware.
- A JP alternate song: needs a free song-length channel (the XA track map branch `claude/xa-track-remap-25100e` frees
  three) or ~23,000 sectors of new extension.
