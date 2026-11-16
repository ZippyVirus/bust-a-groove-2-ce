# Shorty (BAG1) / "Shorty (1G)" port: handoff (2026-11-09)

Task (user, 2026-11-08): "Port Shorty and her stage from BAG1 to BAG2CE. Use Shorty from BAG2 as a base for her port.
Port the character from the US version. Port both the US and JP version of her song, with the US being her default.
For the soundtrack select menu, you may add a paging feature ... her selection will say Shorty (1G)". Stage picture
supplied (`tools/assets/shorty1/stage_preview.png`, 500x320, git-ignored: add with `-f`). User decisions 2026-11-09:
the SOUNDTRACK arrows are the Controller Remap selector arrows; SOUNDTRACK opens with the cursor on the PAGE row.

Worktree `C:/workspace/shorty1-port-20261109`, branch `claude/shorty1-port-20261109`, base main 6b29ef1. **Integrated
2026-11-10** (user: "complete 1-4"): canonical Studio holds the edits, `BAG2_build/candidate` is built from this
branch together with the groove-bonus / Hiro smoke work (branch `claude/project-thread-akjlqt`, merged here). Not
merged into main (the primary checkout is dirty with other work), not pushed, not published. Emulator: task-owned
DuckStation copy in an earlier session's scratchpad (`ds_shorty1`), MCP 127.0.0.1:2373, PID 24908, private card copy
`BAG2CE_shorty1.mcd`; shut down after the candidate checks. 2346 was never driven. **Start at "2026-11-10: items 1
to 4" at the end; the sections before it are the 2026-11-09 record, corrected where marked.**

## What was built

| Piece | Where |
|---|---|
| Roster id 34 on BAG2 Shorty (template 5), rows 592..599, stage 21 after Shorty's stage 5 in the ring, pool entry [5, 34], `template_branches` | `tools/bag1_ports.json` |
| CSS: Shorty's variants 03/04 (already declared, `port:Shorty (BAG1)`), stage 21 with the 1st Groove label (counterpart 5), preview at row 212 800EA000 | `tools/select_variants.json`, `select_variants.py` (`SHORTY1_PREVIEW`) |
| Character assets (USA BAG1): model, costume-2 model (geometry and both TIMs differ), Columbo (child 2), 101-slot clips (BAG2 Shorty donors), SFX 0x1500.. -> 0x2900.., name calls 0x2050/0x2051, Fever a/b/a, BAG1 commands, HUD label = BAG2's SHORTY lettering | `tools/shorty1_assets.py`, C in `decomp/shorty1/assets` (`shorty1_asset_export.py`, round trip OK) |
| Overlay: BAG1 Shorty's routines in C on BAG2 Shorty's layout (DEAD-range placement); attack = candy waves dropped on the opponent; blinks; pigtail spring; Columbo's node map | `decomp/shorty1/overlay`, `tools/shorty1_overlay.py`, `OVERLAY.md` |
| Template branches: roster slots take their template's id-specific executable branches (pose/hair, companion creation, companion requests) through a 32-byte table in freed words of `Actor_RequestClip` | `tools/roster_template_branches.py`, `tools/roster.py`, `decomp/main_executable/readable/template_branches.c`, `TEMPLATE_BRANCHES.md` |
| Stage ST_SYOW relocated (USA), 18 field rewrites, 13 texture records, switch table, private 80036AE8 copy | `tools/shorty1_stage.py`, `STAGE.md`, `tools/bag1_stage_research.py` (generic research tool) |
| Songs: USA BAG1 DANCEXA1 ch 5 -> XA track 200 (default), JP -> track 203, both in BUST2E22 (grown 3,008 -> 24,600 sectors since 2026-11-10: 150 silent rows after the cutoff), durations 156 / 152, levels 237 / 255 | `tools/xa_extend.py`, `tools/build_shorty1.py`, `tools/shorty1_studio.song_edits`, `SONGS.md` |
| TWEAKS > SOUNDTRACK pages: PAGE row, Controller Remap arrows, 4 songs a page, rows from the registry; SHORTY (1G) on save +0x3B bit 1 | `tools/options_menus/soundtrack_ports.c`, `soundtrack_pages.py`, `soundtrack_rows.py`, `shorty1_studio.options_edits`, `SOUNDTRACK.md` |
| Gate | `test_shorty1_port`, `test_shorty1_overlay`, `test_shorty1_stage`, `test_soundtrack_pages`, `test_xa_extend`, `test_roster_template_branches` in `check_port_compatibility.py`; entries in `test_port_identity`, `test_ported_end_shots` |
| Docs | `docs/PORTING_BAG1.md`: one-page "Current port recipe" at the top, Shorty section before s7a |

## Build

`python tools/ce_build.py build --experiment community --out BAG2_build/tests/shorty1` (`build/build6.log`): gate
**479 of 480 OK**; the one failure is `test_stage_ring_places_ports_before_random` (RANDOM slot 20): the ring grew, and
`SelectCursors_Setup`'s compiled `li` needs `python tools/ce_c.py build` with Studio open, which is an integration step.
Image `BAG2_build/tests/shorty1/BAG2CE_USA.bin`, sha256 `60d9262a14fa6ac4fee5e1f2f9b0cb3f8d5fd858943356d6fcd399a0752ee9a8`, 296,465 sectors.

Test-base mirrors (restore before integration, `TEST_BASE_MIRRORED.txt`): the SOUNDTRACK note in
`decomp/options/readable/ce_pages.c` is held back in `build/ce_pages_note.patch` (a C receipt input);
`tools/options_menus/remap_policy.h` is LF and assume-unchanged in this index (timing receipt).

## Runtime (cold boots, port 2373, `runtime/shorty_rt.py`, results `runtime/*_results.json`, `run*.log`, shots `runtime/shots`)

| Mode | Result |
|---|---|
| soundtrack: opens on page 1 / PAGE row; wrap on both pages; arm, page both ways with arrows; SHORTY (1G) JP in +0x3B bit 1 (Kelly's bit kept); back to US; reopen on page 1 | PASS 19/19 (4:3) |
| rosterdebug: Debug Stage Select, P1 Shorty (1G) 03 v CPU Comet on stage 21 | PASS: slot 25 bound to id 34, name SHORTY, marker 0x95, **track 200** |
| jpsong: SOUNDTRACK JP, then the same match | PASS: **track 203** |
| rostervs / roster1p / rostercpu / rostermirror / rosterretry / rosterpractice | PASS |
| bisect: native Shorty on stage 21; Shorty (1G) on Heat's stage 0 | PASS |
| rosterfull: whole match P1 CPU 80 v CPU Comet on stage 21 | PASS: end of match; 35..43 of her clips; attack clip 74; anchors x -444..483, z -363..421 (one garbage sample at t=3.8 s before the actor initialised) |
| attack: breakpoint on her attack wrapper, 200 frames stepped | PASS: event 1 ran; candy waves fall on Comet, bounce and fade (`shots/attack_sheet.png`); dodged in that run |
| natives (template-branch regression): BAG2 Shorty, Pander, Kitty-N, Capoeira, Chichi & Sally | PASS: all dance; companions 0x20C / 0x206 / none / 0x20A / 0x20E as retail |
| companion: Columbo companion for her slot | PASS: g_actor[0][1] = 0x20C; CPU never chose clip 46 (4 matches) |
| force46: forced clip 46 (Columbo release) | Columbo came on but hung at shoulder height (anchor vs frame translation, TEMPLATE_BRANCHES.md s5): **release gated off** (`COLUMBO_RELEASE 0`), he stays on her body |
| hair (`runtime/hair.py`): her hair spring entry (P1 overlay +0x396C) through the template branch | PASS: entered 30 times in 31 frames (P2 Comet has no id-5 branch), node 13 (left pigtail) changed after posing 3/3; the swing itself not judged by eye |
| build 6 rerun: rosterdebug, jpsong, rostervs, roster1p, natives; force46 with the release gated | PASS; forced clip 46 leaves Columbo inactive and on her body |

Candy size: the C matches BAG1 80036AE8 exactly, and BAG1's demo has the same GTE H (384) and similar depths (SZ
3,700..4,500 v BAG2 3,700), so BAG2 draws them at BAG1's size: large wrapped sweets. No BAG1 Shorty attack was
captured side by side.

## Not done / not verified (2026-11-09 list; superseded by the list at the end)

- **Integration**: `shorty1_studio.py --apply` under the Studio lock, `ce_c.py build` (ring `li`, the held-back
  ce_pages.c note), candidate build, candidate cold boots. Kelly's `kelly1_studio.py` no longer compiles the row-5 C
  (superseded by the pages; its song/glyph edits are unchanged).
- Columbo's jump-off (gated off, above); BAG1's mode/level conditions on it have no known BAG2 twin.
- **Nobody listened**: songs, levels (237 / 255 from RMS; the JP song stays ~2.5 dB under the native median), voices.
- SOUNDTRACK in CE widescreen.
- Stage: no side-by-side with BAG1 yet (s Continue here); win/lose shots not looked at separately; texture 12 is 0x0.
- Kelly (1G) likely misses her own executable-called routine (BAG1 80031100 -> 801DB5A0) and her template-4 pose branch:
  outside this task (`template_branches` is not enabled for her).
- Ending (credits-only for roster ids), Dance View, 2 human players, hardware.
- Pre-existing, unrelated: `test_select_variants` fails 3 tests on main (not in the gate); `tools/font_assets/
  ending_msgothic/atlas.png` is git-ignored although `ending_subtitles.py` says it is committed (regenerated here,
  deterministic, added with `-f`).

## Follow-up tests (2026-11-10, same image, port 2373; this session's emulator PID 24908)

| Item | Result |
|---|---|
| Card save of SHORTY (1G) JP (`runtime/card.py`, `nav.py`) | PASS: SOUNDTRACK JP -> OPTIONS > MEMORY CARD > SAVE DATA > YES ("SAVE OK") -> cold boot reads g_Save+0x3B = 0x2. The save writes card offsets 0x223B / 0x233B (+0x3B of both save copies) and their checksums 0x22FF / 0x23FF, nothing else |
| Bi-O's ending music from the grown BUST2E22 (`shorty_rt.py endingxa`) | PASS: DEBUG > ENDING VIEWER Bi-O plays the backstory themes in turn; track 201 played at 2:03..2:20 with the CD at LBA 246,148..248,402, inside BUST2E22 (LBA 245,990..269,246; its original 3,008 sectors end at 248,998), then the next theme (57) |
| Her stage's crowd / hype and Fever (`shorty_rt.py crowd`) | PASS: hype byte 801DB8B8 0 -> 1 -> 2 at P1 scores 3,810 / 7,650 / 18,700 (forced in RAM, 8005FBE8); hype 1 flying sweets/cans, hype 2 lollipops, candies and the bouncing snowman (`shots/crowd_sheet.png`); g_FeverMode on at 0:47 in state 15, Fever solo after YOU WIN on her stage |

**Pitfall found (fixed for this copy):** the DuckStation copy was cloned from another task's runtime whose
`gamesettings/SLUS-01159.ini` points card 1 at the **persistent** `BAG2_build/memorycards/BAG2CE.mcd`, overriding
`settings.ini`. The first save test therefore wrote SHORTY (1G) JP to the persistent card (09:48:12); it was reverted
in game (US + SAVE DATA from the data just loaded, 09:51:25), and the diff of the revert is exactly the 4 bytes above,
so the persistent card is back to its prior content. The copy's per-game file now names the private card. Every
earlier run here was read-only on the card. Other tasks' runtimes (2348..2350) carry the same per-game override.

## Continue here (2026-11-09 list; items 1 to 4 are done, see below)

1. **BAG1 side-by-side of her stage**: not done. `runtime/bag1nav.py boot` boots `roms/Bust A Groove (USA)` on 2373;
   then `bag1nav.py NAME key ...` taps keys and saves `shots/NAME.png` (no BAG1 RAM map: navigate by screenshots to a
   1P/VS match as Shorty on her stage) and compare with `shots/crowd_*` / `rosterdebug_*` (hype 0/1/2, intro camera).
   Shut the game down (`shutdown_system`) before any rebuild: a mounted image blocks mkpsxiso.
2. **Kelly (1G) template-4 branch**: unfinished. WIP patch `notes/shorty1_port/kelly1_template_wip.patch` (applies
   cleanly: `git apply`) from a stopped sub-task: edits `tools/kelly1_overlay.py`, `tools/test_kelly1_overlay.py`, new
   `decomp/kelly1/overlay/kelly1_hair.c`; unreviewed, tests not run. Goal: BAG2's pose selector 8002C0EC sends id 4 to
   8002C128, which calls her overlay at +0x3AEC (801CFFFC / 801D7650) **instead of** the generic pose; Kelly (1G)'s
   kelly1_attack.c code sits there, so `template_branches` must not be enabled for her until +0x3AEC is a real entry.
   BAG1's executable also calls 801DB5A0 for id 4 at 80031100 (BAG1 Kelly's overlay; OVERLAY.md's "never entered"
   claim for 801DAAA8..801DB7F4 is wrong for it). Decompile both (BAG2 Kelly's +0x3AEC, rows 97/98; BAG1 801DB5A0),
   re-place her effect C around +0x3AEC in `kelly1_overlay.py`, set `"template_branches": true` for Kelly (BAG1) in
   `tools/bag1_ports.json` (CRLF, json.dumps indent=2), update tests and `notes/kelly1_port/OVERLAY.md`, rebuild the
   test image and rerun `shorty_rt.py natives` plus Kelly's own cases (`notes/kelly1_port/runtime/kelly_rt.py`).
3. **Columbo's jump-off** (gated, `COLUMBO_RELEASE 0`): TEMPLATE_BRANCHES.md s5.
4. **Integration** (needs the user's go-ahead): `shorty1_studio.py --apply` under the Studio lock, restore the
   held-back `ce_pages.c` note (`git apply notes/shorty1_port/build/ce_pages_note.patch`), `ce_c.py build` with Studio
   open (RANDOM-slot `li` 19 -> 20), then `ce_build.py build --experiment community` (candidate), cold boots. Another
   session's candidate change (ported-stage lamp bonus, memory note 2026-11-09) is also pending: combine them.
5. Still open: SOUNDTRACK in CE widescreen; listening to both songs; 2 human players; hardware.

## 2026-11-10: items 1 to 4, and the "ending music at the end of Fever" question

Commits on this branch: d3179f6 (Kelly hair, Columbo, pigtail fix, song guard), b831540 (merge of
`claude/project-thread-akjlqt` b7d9969: groove bonus on ported stages, Hiro's smoke and select icon), bc0f1bf,
310d4a4, and the one that holds this text.

**Candidate** `BAG2_build/candidate/BAG2CE_USA.bin`: sha256
`afd6859a7f6b827bd693242068c33397016bae040434c3f0439289145ac44c8b`, 298,145 sectors, gate **494 OK**
(`build/candidate_build.log`), copied to OneDrive by the wrapper. It replaces the 2026-11-09 Hiro candidate and holds:
Shorty (1G), Kelly (1G)'s hair, the groove bonus on every ported stage, Hiro's smoke and select icon.
Test images on the way: build 7 fa171c9d (Kelly branch, Columbo on), build 8 a8e76bed (normalize fix), build 9 982be61e
(Columbo aliases, 57 guard rows, merge); each 1 expected gate failure (the RANDOM-slot `li`, gone with the C import).

### 1. BAG1 side-by-side of her stage (done)

BAG1 USA on the task emulator, 2 PLAYER GAME, Shorty v Shorty on her stage (`runtime/bag1seq.py`: the title only takes
Start at some moments, so `MODE` presses it until MODE SELECT shows; both players must confirm before the stage list
moves; the select screen times out to the title). Hype forced by writing BAG1's 80068714 / 800979D0 (they stay).
Port: `runtime/stagecmp.py` (the same pairing in VS) on build 9. `shots/bag1_vs_port_sheet.png`, `bag1_intro_*`,
`bag1_hype1_*`, `bag1_hype2_*`, `bag1_end_*`. Same in both: the intro path (sweep past the monster and the CHOCO CHIP
stall, the dancers, then the frontal view with the vending machine, monster and stall), the floor pattern, every stage
object, hype 1 (cans and sweets flying), hype 2 (candies from the monster's mouth, lollipops, the bouncing snowman).
Different by design: BAG2's match and end cameras. Not compared: the BAG1 win shots one by one (BAG1 cuts between
several solo angles, `bag1_end_*`; the 0:0 match ended in a draw).

### 2. Kelly (1G)'s template-4 branch (done)

`decomp/kelly1/overlay/kelly1_hair.c` (the WIP patch, read line by line against BAG1 801DAD8C / 801DB3BC / 801DB5A0,
exe 80019AC0 / 80019E2C and BAG2 80012AE0 / 80012D34 before use), `"template_branches": true` in her record,
`notes/kelly1_port/OVERLAY.md` s9. Runtime (`runtime/kelly_hair.py`): `kelly1_pose` is entered every frame with the
pose's arguments, hair segments 14..17 swing and keep their length; her hair hangs down her back as in BAG1
(`shots/noop_kelly_hair_*` against `bag1_kelly_*`). Candidate: `kelly_tracks.py` (track 16 / 19), `kelly_rt.py`
rosterdebug, roster1p, rostervs (as P2): PASS. Annotated and renamed in Studio: Pose_RootTree 80012AE0, Pose_NodeTree
80012D34, Pose_BlendMatrix 80012140 (Likely), g_PoseActor_Kelly 80060E1C.

### 3. Columbo's jump-off (done; two faults found on the way)

TEMPLATE_BRANCHES.md s6. (a) The jump wrote the wrong frame: his pose frame is +0x14A4 (+0x14B8..), now used.
(b) **With the release on the game froze** (build 8, CPU 100 match, beat 144): his own clip tables had the 14 aliased
slots empty, and a repeated clip request for one divides by 0 in 8002AA5C. His node map now applies the clip aliases.
(c) Both hair springs' `normalize` used shifted GTE products (OVERLAY.md s7): her pigtails were collapsed to nothing in
every build before 8. Runtime: `force46_step.py` (the arc, `shots/columbo_jump_sheet.png`), `columbo_full.py` (forced
release at beat 20, then the whole match and Fever with him active: 26..28 clips repeated on him including aliased 12
and 71, no stop), and on the candidate `feverend.py` had the CPU release him by itself (138 samples) and ran on.

### 4. Integration (done)

`notes/shorty1_port/integrate.py`. Canonical Studio equalled the groove-bonus export in every component before the
apply and the textual merge of both branches' `edits.json` after it. Pitfalls met: the SOUNDTRACK import receipt must
be the base's (6b29ef1's) version for `--apply` (the offline run had rewritten it; the apply writes the same new one);
the label-pointer edit at 8009E5D8 needs `code=True`; `test_roster_template_branches` took the candidate's final
executable as its "retail selectors" image and errored once the candidate had the rewrite (now the prelink copy).
Then `ce_c.py build` (SelectCursors_Setup's RANDOM slot 19 -> 20; the held-back `ce_pages.c` note) and
`ce_build.py build --experiment community`. `TEST_BASE_MIRRORED.txt` is gone; `remap_policy.h` stays LF and
assume-unchanged. Her stage installs the groove-bonus callback (`stage_bonus_bridge`).

Candidate cold boots (port 2373, `runtime/candidate_checks.sh`, log `runtime/candidate/run.log`; the result files
beside the scripts are now the candidate's): **211 checks passed.**

| Check | Result |
|---|---|
| soundtrack (19), rosterdebug (track 200), jpsong (203), rostervs, roster1p, rostercpu, rostermirror | PASS |
| natives: Shorty, Pander, Kitty-N, Capoeira, Chichi & Sally with their companions | PASS |
| feverend US / JP: whole match, Fever, result | PASS: tracks 200 (or 203), 22, 15 only; no CD position outside the playing track's file; no freeze |
| columbo_full, kelly_hair, kelly_tracks, kelly_rt rosterdebug / roster1p / rostervs | PASS |
| endingxa: Bi-O's ending from the 24,600-sector BUST2E22 | PASS: track 201 in its place in the list |
| ports: Frida, Hamm, Pinky, Gas-O, Heat (BAG1), Strike (BAG1), Burger Dog | PASS (the Burger Dog line printed FAIL: the script expected id 0, he is roster slot 25 and danced; expectation corrected afterwards) |
| bonus_combined: groove bonus on Shorty (1G)'s stage, Comet, Heat/Strike/Kelly (BAG1), Frida, Hamm, Pinky, Gas-O; Hiro as P2 | PASS |

The one other FAIL line in the log is `feverend.py jp`'s old check that the CPU released Columbo in that match (it did
not choose the move there); the check now only requires that the game kept running.

### "Bi-O's ending at the end of Fever time" (SONGS.md, "The end of the file")

Bi-O's ending theme (track 201) is never requested in a match. What could be heard was another ending clip: the USA
song filled BUST2E22 to its last row, a match that ends with Fever plays the song to its cutoff before the Fever theme
starts, the drive runs about 1.6 s ahead of that clock, and the next file on the disc (BUST2E23 channel 0, a scene clip
of Heat's ending) passes the same XA filter. The log of build 9 shows the read position 359 sectors past the old end
of the file while track 200 was still playing. The file now keeps 150 silent rows after the cutoff (24,600 sectors);
on the candidate every sample of tracks 200 and 203 is inside BUST2E22. **Nobody listened**: this is from CD positions,
not from audio.

### Still open

- Merge into main (the primary checkout has uncommitted work of other tasks), push, publication.
- Nobody listened to anything: both songs and their levels, voices, the end of the song before Fever.
- Columbo: the release on side 1 (P2); his slow move back towards her after landing (BAG2's own companion
  placement, not traced); a Retry after the release.
- BAG1's second condition for the release (side record 80068758[side] +4 >= 7) has no known BAG2 twin.
- SOUNDTRACK in CE widescreen; 2 human players; her ending (credits only for roster ids); Dance View; hardware.
- Kelly (1G)'s hair on side 1 was seen only through `kelly_rt.py rostervs` passing (not looked at closely).
- The lamp-bonus items its own handoff lists (`notes/stage_bonus_bridge_20261109/HANDOFF.md`), Hiro's second costume.
- Pre-existing: `test_select_variants` fails 3 tests on main (not in the gate).

## 2026-11-10, later: Burger Dog's floor fix merged, candidate rebuilt, branch pushed

User: "Merge all new changes to candidate, and push as new branch." Of the branches with work not yet in this one, one
is a finished game fix: `claude/project-thread-y54bvn` (1c4344d, 2026-11-07, Burger Dog floating above the floor:
roster slots carry BAG1's bind offset; `notes/bdog_port/FLOAT_FIX.md`). Merged here as 59b24e7 (conflict in
`tools/roster.py`: both sides add a per-slot block and an install step, both kept; the floor table 80052C7C and
Actor_BindData 80029390 do not touch the template-branch sites). No Studio change; `g_SecretFloorOffset` 80052C9C
renamed in Studio.

**Candidate** rebuilt: sha256 `81f2ab7c41c78b6b22f64bff6925bb23a5338828484d60598ceec80ec8c8afa5`, gate **495 OK** (`build/candidate_build2.log`), copied to OneDrive by the wrapper.
Cold boots (`runtime/candidate_checks2.sh`, log `runtime/candidate/run2.log`, port 2373, emulator PID 36564):
**85 checks passed, none failed**: Burger Dog on Hamm's stage and stage 0 (spawn / permanent Y -81 and -52, the
fix's own values), his VS and ONE PLAYER cases, Shorty (1G) rosterdebug / roster1p / rostervs, natives, columbo_full,
feverend, Kelly (1G) tracks and hair, every port once, the groove bonus on Shorty (1G)'s, Hamm's and Kelly (1G)'s stages.

**Pushed** as `candidate-20261110` (this branch's head; it carries main's unpushed Kelly (1G) commit 6b29ef1 too). main is
untouched, nothing is published.

Left out on purpose (not game changes, or old): the PsyQ / compilable-decomp branches `claude/vigorous-tesla-c1d276`
and `claude/dreamy-robinson-a0e269` (decomp documents and tools), `codex/four-beat-guidance` and its integration
branch (2026-10-30, never taken into main), `claude/cranky-goldwasser-ad65ef` and `claude/project-thread-1dx7cj`
(2026-10-27, superseded), the retired Qwen branch, and the primary checkout's uncommitted tool edits
(`tools/duckstation_http.py`, `docs/MULTI_LLM_WORKFLOW.md`).

Seen while merging, not acted on: BAG1's bind gives id 5 (Shorty) a y offset of +0x38 in the same if-chain that gives
Burger Dog -0x50 (FLOAT_FIX.md, "Cause"). Shorty (1G)'s record has no `bag1_draw_offset`; whether she stands about 37
BAG2 units low against BAG1 was not measured.

