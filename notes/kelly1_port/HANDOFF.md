# Kelly (BAG1) / "Kelly (1G)" port: handoff (2026-11-07)

Task (user, 2026-11-07): "Port Kelly and her stage from Bust a Groove 1 to BAG2CE. Make her the third and fourth variant on
the CSS ... for her stage song, import both. give her an option on the soundtrack menu where her name is stated as
"Kelly (1G)". Make the US track the default song", plus "use bag2 kelly as a base". Stage picture supplied (saved as
`tools/assets/kelly1/stage_preview.png`, 500x320, git-ignored like the other supplied art: add with `-f`).

Worktree `C:/workspace/kelly1-port-20261107`, branch `claude/kelly1-port-20261107`, base main 455805c. **Integrated
2026-11-07 (user: "Yes, integrate"): canonical Studio holds the edits, `BAG2_build/candidate` is built from this branch.
Committed on the branch; not merged into main, not pushed, not published.** Emulator: task-owned DuckStation, portable copy in the session scratchpad
(`ds_kelly1`), MCP 127.0.0.1:2372, PID 81148, private copy of the CE card (`BAG2CE_kelly1.mcd`). 2346 was never driven.

## What was built

| Piece | Where |
|---|---|
| Roster id 33 on BAG2 Kelly (template 4), rows 584..591, stage 20, ring slot after Kelly's stage 4, pool entry [4, 33] | `tools/bag1_ports.json` (`ports`, `roster`, `stage_ring`, `pool_entries`) |
| CSS: Kelly's variants 03/04 (already in `select_variants.json`, requiring `port:Kelly (BAG1)`), stage 20 with the 1st Groove label (counterpart 4) and the supplied preview at row 212 800E7000 | `tools/select_variants.json`, `select_variants.py` (`KELLY1_PREVIEW`) |
| Character assets (USA BAG1): model, costume-2 model, 101-slot clips (BAG2 Kelly donors), TIMs (BAG2 Kelly's third TIM emptied), SFX 0x1400.. -> 0x2800.., name calls, Fever a/b/a/b, BAG1 commands, HUD label = BAG2's KELLY lettering | `tools/kelly1_assets.py`, C in `decomp/kelly1/assets` (`kelly1_asset_export.py`, round trip OK) |
| Overlay: BAG1 Kelly's routines in C at BAG2 Kelly's entries; attack = six sparkles spiralling into her left hand, then flying at the opponent | `decomp/kelly1/overlay`, `tools/kelly1_overlay.py`, `notes/kelly1_port/OVERLAY.md` |
| Stage ST_KERY relocated (USA), 22 field rewrites, two call tables, node-scale fix | `tools/kelly1_stage.py`, `notes/kelly1_port/STAGE.md` |
| Songs: USA BAG1 DANCEXA1 ch 4 -> XA track 16 (default), JP -> track 19 (BUST2_03 ch 0/3), 126 s each, levels 165 / 255 | `tools/build_kelly1.py`, `tools/kelly1_studio.py` |
| JP choice: record `alt_track`/`alt_bit`, `Roster_StageLoad` plays 19 while save +0x3B bit 0 is set | `tools/roster.py`, `decomp/main_executable/c_build/roster.c` |
| TWEAKS > SOUNDTRACK row 5 "KELLY (1G)" US/JP, new `(` `)` glyphs in Options font 1 | `tools/options_menus/soundtrack_ports.c`, `tools/kelly1_studio.py`, `tools/font_parens.py`, `decomp/options/soundtrack_ports_import.json` |
| Gate | `tools/test_kelly1_port.py` (15), `test_kelly1_overlay.py` (18), entries in `test_port_identity`, `test_ported_end_shots`, `test_ported_stage_guards`, `check_port_compatibility` |

Label: Options font 1 has no lowercase (every Options row is capitals) and had no parentheses, so the row reads
**KELLY (1G)**; `font_parens.py` adds the two parentheses.

## Build

`python tools/ce_build.py build --experiment community --out BAG2_build/tests/kelly1` (`build13.log`): gate **384 tests OK**,
"BAG1 compatibility checks passed: Frida, Hamm, Gas-O, Heat (BAG1), Strike (BAG1), Burger Dog, Kelly (BAG1)". Image
`BAG2_build/tests/kelly1/BAG2CE_USA.bin`. Test-base mirrors (restore before committing): `TEST_BASE_MIRRORED.txt`.

## Runtime (cold boots of that image, port 2372; `runtime/kelly_rt.py`, results `runtime/*_results.json`, shots `runtime/shots`)

| Mode | Result |
|---|---|
| soundtrack: row 5 navigation (4 -> 5, 5 -> 1, 1 -> 5, 5 -> 4), popup opens on US, JP stored in save +0x3B bit 0 and shown, back to US | PASS 8/8, `shots/soundtrack_04_popup_jp.png` |
| rosterdebug: Debug Stage Select, P1 Kelly 03 v CPU Comet on stage 20 | PASS: slot 25 bound to id 33, name KELLY, marker 0x94, **track 16** by default, dances past beat 8 |
| jpsong: SOUNDTRACK JP, then the same match | PASS: **track 19** |
| rostervs: P1 BAG2 Kelly 01 v P2 Kelly (1G) 03, ring to stage 20 | PASS |
| roster1p: ONE PLAYER as Kelly 03 | PASS (campaign match runs) |
| rostercpu: Kelly (1G) as the first campaign rival (route written in RAM) | PASS |
| rostermirror: Kelly (1G) v Kelly (1G) | PASS: P2 flips to costume 2 |
| rosterretry, rosterpractice | PASS |
| rosterfull: whole match P1 CPU 80 v CPU Comet on stage 20 (3 runs) | PASS: to the end and out; 29..34 of her clips; peak scores 20790 / 22230; her attack clip 74 seen in 1 of 3 runs. Anchors from spawn (+-784), gameplay samples: P1 x -297..343, z -584..416; Comet x -670..521, z -1563..2040 |
| sparkles: her attack frame-stepped from a breakpoint on her attack wrapper (P1 CPU 100, 4th try) | PASS: event 0 ran; magenta star sparkles spiral around her and gather at her hand (`shots/sparkles_sheet.png`, frames 8..96); Comet went to clip 75; no hit flag in the 200 frames stepped. Stage hype lighting and bubbles visible in the same frames |
| bisect: BAG2 Kelly on stage 20 / Kelly (1G) on Heat's stage | found and fixed the stage hang (below); Kelly (1G) on stage 0 PASS |

**Bug found and fixed at runtime:** the first build froze on stage 20's first frame (DrawSync never returned), also with
native Kelly. Stubbing from a breakpoint at DRAW (`runtime/stub_probe.py`) isolated 801E273C -> 801E1E78, which writes
nodes 3..6's scale through an argument-borne stage object at BAG1's node stride. Reassembled for BAG2's layout
(`kelly1_stage.NODE_SCALE_FIX`, gate `test_stage_node_scale_fix`); after it the match runs (DRAW's a0 = 800B2660 =
*(8008A2C8), the BAG2 stage object). Shared lesson in `docs/PORTING_BAG1.md`.

## Not done / not verified

- **Nobody listened**: songs, levels (165 / 255 from RMS), her voices.
- Her attack: the throw (event 2) and a landed hit with the pink-hearts reaction were not captured; sparkle size and
  path not compared with BAG1 (they look large next to her). The CPU rarely attacks (1 of 3 full matches, 1 of 4 tries).
- No side-by-side BAG1 comparison of the stage or of the camera; hype 1/2 stage animations and Fever on stage 20 not
  checked on screen (the full matches reached ~22000 points).
- Ending (credits-only for ids >= 18), Dance View (no route for added ids, as for the other ports), ranking icon.
- Card save of the SOUNDTRACK bit (RAM only was tested), 2 human players, hardware.
- Select portrait: 03/04 show BAG2 Kelly's portrait (no supplied art); campaign icon: BAG2 Kelly's record 4.
- The JP stage model and JP overlay/TIM differ from the USA ones; the USA ones are used.

## Integration (done 2026-11-07)

- Live Studio was first exported and equalled main's `edits.json`. Under the Ghidra lock: `kelly1_studio.py --apply`
  (Main Executable 6 changes, CE Options Pages 2, CE Options Menus 3; the popup-table `addiu` must go in as code),
  export byte-identical to the tested offline plan.
- `BAG2CE_SCRIPT_ROOT="C:/Bust a Groove 2 CE" python tools/ce_c.py build`: re-imported main's game-flow headers (C receipt
  and timing receipt; timing bytes unchanged) and one function, `SelectCursors_Setup`, whose `li` of the RANDOM stage
  slot follows the registry ring (18 -> 19 for the 20-slot ring; `stage_ring.C_OWNED_SITES`). `test_ported_presentation`
  now derives that slot from the registry.
- `python tools/ce_build.py build --experiment community`: candidate, gate **385 OK**, BIN sha256
  `553904fe71d7991b84e23724f4e2826ad4332589fc4e5a4b4abe6a28d1e3d6b4`.
- Candidate cold boots (port 2372, `runtime/candidate/`): soundtrack, rosterdebug (track 16), jpsong (track 19),
  rostervs, roster1p, native Kelly on stage 20, Kelly (1G) on stage 0, Burger Dog's rosterdebug: all PASS.
- The test-base mirrors are gone: the game-flow headers are main's again; `remap_policy.h` stays LF (assume-unchanged in
  this index), as the timing receipt expects.

## Original integration steps (kept for reference)

1. `python tools/kelly1_studio.py --apply` (durations, levels, font glyph entries, Options row), then export.
2. `python tools/ce_c.py build` with Studio open (re-imports main's game-flow headers; see TEST_BASE_MIRRORED.txt).
3. Restore the mirrored headers and `remap_policy.h` to HEAD, build the candidate, cold-boot.

## 2026-11-10: her hair spring

Her pose with the hair spring (BAG1 801DB5A0, which BAG1's executable calls for id 4) is ported
(`decomp/kelly1/overlay/kelly1_hair.c`, OVERLAY.md s9) and her record takes `template_branches`. Done in the Shorty
(1G) branch and in the candidate of 2026-11-10 (sha256 afd6859a...): `notes/shorty1_port/HANDOFF.md`.
