# Task completion handoff: Options > SOUND OPTION > SOUNDTRACK

Task ID / batch: soundtrack menu (plan `notes/soundtrack_menu_20261118/PLAN.md`), started by session local_ff1c08c1
Owner: Claude (worktree session), commits authored by ZippyVirus (no Co-Authored-By, user rule 2026-11-18)
Worktree / branch: `.claude/worktrees/opus-soundtrack-menu-feature-6afafb`, `claude/soundtrack-menu-20261118`
Agreed base commit: 8eeb041 (local candidate-20261110 lineage, DEBUG page record)
Owned files and Studio programs/address ranges: see "Allocations" below
Dependencies and overlap decisions: replaces TWEAKS > SOUNDTRACK (US/JP) and BGM TEST; an other session's
"+0x37 fix" for the old SOUNDTRACK pages is moot (the pages are gone)

## Result

What the player gets (verified at runtime unless marked):

- SOUND OPTION's third row reads SOUNDTRACK (was BGM TEST). Cross / Start flashes the panel and opens the character
  select in CE marker 5 (the CHARACTER POOL editor's select). Back with Triangle returns to SOUND OPTION, row 2.
- TWEAKS has RIVALS, CONTROLLER REMAP, WIDESCREEN (the SOUNDTRACK row is gone; rows moved up).
- On the select: an entry is lit when its stage has two or more songs (registry owners); one-song entries are dark and
  Cross does nothing; L1/R1 offer only entries with songs (Capoeira's BAG2 entry is skipped, Capoeira (1G) offered).
- The stats card never shows stats on this screen: while browsing, it holds the hovered entry's song list, darkened;
  an entry that is not selectable shows nothing at all (user). The name stays while browsing.
- Cross on a lit entry: the list brightens (8 frames) and the name/hint hide. The list is drawn from the top of the
  card (retail card size: user), titles in the match-intro arcade lettering texel for texel with the match's two-pass
  blending (coverage mask subtracted, colour added: drawn opaque they looked pixelated). Same-title entries carry
  US / JP (KR ready) in the same lettering at the end of the strip, scrolling with it. The note (native 26x16, two
  passes) is the cursor beside the focused title and pulses about its centre on the beat. The list scrolls smoothly
  only when the focus leaves the view; a bobbing yellow arrow (Controller Remap's P1/P2 arrow, turned) above / below
  shows that more titles lie beyond (no current list is long enough to show one). The focused title marquees after
  a rest; cut-off titles get a soft right-edge shadow that weakens as the text end nears the edge.
- Square previews the focused song (exact track, bypassing the pick), again stops it; a song that ends returns to
  the select music. Cross opens the weight bar: room opens under the title, the bar (thin, rounded ends, dark green
  surround, light green fill) draws in from left to right, then the note jumps onto it at the value and rides it as
  its cursor; RARELY / OFTEN (user's labels) under its two ends in the stats lettering at 3/4 size like the variant
  hint (font 2: font 1 did not fit the 109-px card). Left/Right move freely 0..100 (slow start, speeds up while held),
  with a slight shake.
- Each scene load rolls one variant per group: chance = weight / sum of the group's weights (all zero = uniform).
  Defaults 100 / 100. Arcade-track fields (`share`, `after_first_play`) are implemented and tested, unused yet.
- Weights live in a 52-byte save tail and are saved automatically when leaving the select if anything changed.

UI history (user feedback during the build, all applied): no vertical card growth; titles neither 0.7x (unreadable)
nor 1.5x (blurry, pixely) but texel for texel like the match, drawn with the match's two-pass blending; tags in the
arcade lettering; rectangle bar with rounded ends and the note as indicator instead of the planned wedge, drawn in
left to right before the note jumps on; note pulse from the centre; right-edge shadow on cut-off titles; list from
the top with scroll arrows; list preview (dark) instead of stats while browsing, nothing for unselectable entries;
bar labels RARELY / OFTEN. Ideas the user raised but did not confirm: a card that grows horizontally to the left so
more of each title fits.

Allocations added for the UI: row-212 gap g 800F8BB8..800F8CF8 (after Robo-Z (1G)'s preview); the preloader region
(CE Select Assets 800A8330..800A87FF) now also holds Soundtrack_SmallText and the tag/arrow pixels it uploads; VRAM on
the select only: band B page 22 u 208..254 (tags), page 20 u 240..251 rows 498..509 (arrow), CLUT (432, 246) (arrow).
Pitfall: Studio-resident code is relinked by the final link, so it is compiled against Studio addresses; row-212 code
is not relinked and gets linked ones (the first label build shifted the font table twice).

## Evidence

### Vanilla USA BAG2 contribution (decompiled with this feature, readable C, not built)
- `decomp/options/readable/sound_options.c`: Sound_OptionsPage 8009387C..80094A74 (Title and Options; all five rows,
  BGM TEST input and sprite, voice test, prompts) and the BGM TEST music hand-off and exit autosave compare inside
  Options_UpdateRetail 80092828. Compiles in ce_c's diagnostic pass.
- `decomp/main_executable/readable/xa_play.c`: Xa_Play 80035760 (CdlSetfilter / Setmode / ReadS sequence, state
  words) and every `jal Xa_Play` caller in all components; 8008A308 writers (match setups, Game Flow 8009D95C).
- `decomp/main_executable/readable/memcard_save.c`: MemCard_Save 800239CC, MemCard_Load 80023C90,
  MemCard_LoadRetry 80023E90 (and the CE edits the final link makes there).
- Annotations: decomp/options/annotations.json (Sound_OptionsPage, Options_DrawSlider, Options_SliderInput),
  decomp/main_executable/annotations.json (Xa_Play now Confirmed, MemCard_Save/Load/LoadRetry, MemCard_Ready,
  MemCard_FileExists, SaveRecord_Bad, Scene_LoadStep note). Ghidra renames: applied with the live Studio import
  (see Integration); the evidence came from the exported workspace image, the shared CodeBrowser was not switched.
- Dance View's song request: no Mode 1 `jal Xa_Play` exists; all stage songs go through Game Flow's match-song
  calls (8008A308), so Dance View reaches the pick (Likely; not runtime-tested). The title attract plays track 30.

### BAG2CE contribution (all NEW CE)
- Registry `tools/soundtrack_songs.json` + `tools/soundtrack_songs.py` (validation, defaults, picker table).
- Picker `decomp/main_executable/c_build/soundtrack_pick.c` (hand asm), `tools/soundtrack_pick.py` (installed at the
  final link by relayout.py): Song_XaHook 8002ECF0 (retires the TWEAKS stub), Song_SceneEntry, Song_LoadMerge,
  Song_Api 8002ED44, Song_TailPack 8002EF8C, Song_Walk 8004F650, Song_Pick + Song_Table 8004BEB4, Song_Ram 80061DA0.
  Hooks: MemCard_Save 80023A64, merges 8002436C / 80025040, card-load copy, Scene_LoadStep 80033324.
  Roster_StageLoad calls Song_Pick (alt_track / alt_bit retired from tools/bag1_ports.json).
- Options row `tools/options_menus/sound_soundtrack.c/.py` (CE Options Menus 800A6600..800A6DF0, chain head).
- Select package `decomp/character_select/readable/select_soundtrack/` + `tools/select_soundtrack.py` (row 212 at
  800E60C0 plus six small row-212 gaps), preloader `soundtrack_preload.c` (CE Select Assets 800A8330, in the chain
  Burger Dog -> preloader -> Gas-O), tag lettering in band B page 22 u 208..254 (uploaded on the first frame).
- Variant package and select hooks: entry filter (entry_ok), initial variant (first offered, else 0), hint/counter
  hidden while the panel is up, Profile_Draw / NameLabel_Draw gates (select_panels.c), marker >= 4 in select_pool.c /
  select_grid.c.
- Save tail: notes/native_ids/SAVE_BLOCK.md "SOUNDTRACK tail". Space: SPACE.md.

### Runtime (own DuckStation C:/workspace/ds_soundtrack_menu_20261118, MCP 2471, task card
`memcards/soundtrack_private.mcd` restored from its backup before save tests; persistent card BAG2_build/memorycards/
BAG2CE.mcd never mounted, SHA256 7322A7FB...A586 before and after). Cold boots only, real pad input; weight pokes only
in pick_rt (step 3). Image: BAG2_build/tests/soundtrack-2 (worktree build). Drivers and JSON in runtime/.

| Case | Result |
|---|---|
| Sound Options: five rows, SOUNDTRACK label, Left/Right on row 2 inert, launch, Triangle back to row 2 (rt_options) | PASS |
| TWEAKS rows RIVALS / REMAP / WIDESCREEN, WIDESCREEN popup toggles (rt_matrix2 tweaks) | PASS |
| Panel in WIDESCREEN and in 4:3 (shots m2_panel_ws0/m2_bar_ws0 and the WS shots) | PASS |
| Lighting: one-song Heat dark, Cross inert; owners lit, secret '?' owners lit (rt_select) | PASS |
| L1/R1 Kelly: BAG2 <-> (1G) only; Capoeira starts on (1G), R1 stays (rt_select) | PASS |
| List open (card 0x80, 8 frames), Up/Down clamp, Square preview 4 then stop -> 13 | PASS |
| Bar 100 -> 0xE4, between 0xB6, 0 -> 0x80, Triangle bar -> list -> grid | PASS |
| Leave saves (marker set, slot written), returns to SOUND OPTION row 2 | PASS |
| Save: Comet US 0, leave, card changed, cold boot restores tail, 3 Debug matches on Comet all JP track 18 (rt_save) | PASS |
| Picks with defaults: Comet 2 x3 / 18 x3 (step 3, pick_rt.json); Practice Comet -> 2 | PASS |
| Kitty-N (1G) forced US -> 193 chart 801DB1F8, forced JP -> 195 chart 801DB238 | PASS |
| Pool editor opens (marker 4), L1/R1, exit to Options; Ending Viewer opens (marker 1) | PASS |
| ONE PLAYER select (marker 0) + first campaign match plays (track 25, no group) | PASS |

Not tested (state plainly): VS mode, Dance View, Retry, attract demo, AUTO SAVE ON merge path, Options SAVE DATA,
no-card save path, a full campaign, real hardware; the beat tempo of the select music and songs is not measured
(note pulses at the 120 BPM default; registry `tempo` fields empty); the final UI revision's runtime evidence is
the preview screenshots (shots/pv11_*) plus the rerun listed under Build.

### Tests and gates
New: tools/test_soundtrack_songs.py (24 + 1 skipped), tools/test_sound_soundtrack.py (Row incl. peak-after-chain and
give-up, Plan, Package: header, offered() on R3000, labels empty, load delays, preload plan) in ce_build's Options gate
and check_port_compatibility. tools/r3000_machine.py shared. Full gate: 885 tests OK.

Changed expectations (each because this feature changes the behaviour): test_options_style (WIDESCREEN row 2, the
two TWEAKS SOUNDTRACK asserts removed), test_ported_stage_guards (chain walk through the new row),
test_song_title (registry tracks), test_kelly1/shorty1/kittyn1/capoeira1_port (no alt fields; registry group;
Song_Pick), test_ported_end_shots (marker >= 4; entry_ok / pool_entries(f, object, ...)), test_burger_select and
test_gaso_port (Burger tail -> preloader -> Gas-O; the freed 800A8330 copy now holds the preloader),
test_port_registry (Scene_LoadStep -> Song_SceneEntry -> Roster_SceneEntry), test_debug_page /
test_roster_template_branches / test_victim_framing (import r3000_machine). Removed: test_soundtrack_pages.
Pre-existing and unrelated: tools/test_select_variants.py RegistryTests counts are stale (not in any gate).

### Pitfalls met
- OT slot byte offsets must be word-aligned (0x6E hung the game on the first bar frame).
- A title strip ending at texel 256 wraps U to 0 (track 2): clamp to 255.
- Options flash peak is a one-update window the retail page consumes inside the chain: check before and after.
- R3000 load delay (`lw ra` then `jr ra`) crashed the boot; Unicorn does not model it (r3000_machine does).
- Receipts hash line endings by the committed convention (remap_policy.h LF, others CRLF): write_receipts follows
  the HEAD receipt; crlf_mirror restore converts back in place (it used to git-checkout edited files).
- GPU colour modulation darkens to black: fading text against the card needs blending, hiding is cleaner.

### Build (worktree test image)
`ce_build.py build --experiment community --out BAG2_build/tests/soundtrack-2` (BAG2CE_MAIN = this worktree, CRLF
mirror applied for the receipts, then restored): BIN SHA256 `0c14f6e278c51c5d5e4415a98039af53bf95c728b20984808a13c7cea17baddf`.
Options gate and test_sound_soundtrack OK; check_port_compatibility on that image (gate_rerun.log, after fixing my own
test_gaso_port expectation for the grown preloader): 885 tests OK, BAG1 compatibility checks passed for all 12 ports.
Screenshots are local only (`runtime/shots/`, *.png is git-ignored): ui4_sheet.png (panel states), fix_sheet.png
(final box-free highlight and label spacing), m2_* (TWEAKS, 4:3 / WIDESCREEN), st_select_open.png, opt_*.png.
The final UI revision (no highlight plate, even label insets) was checked by hot-load preview and is in this image;
the full runtime matrix above ran on the earlier images of the same branch (save/picker/Options logic unchanged since).

## Integration

Done 2026-11-18 (user: "merge and build"). Integration branch `claude/integrate-soundtrack-20261118` from
candidate-20261110 209fa90 (WIDESCREEN prison K + Heat near-plane clipper on the DEBUG paging work): f3cf30e merges
this branch at 46d2a60, 7cfe6f8 brings in 8a9f621 (stats card tint deep violet -> lavender ~#B8A2E8, modulation
0x89/0x60/0x80; the user asked for the box, not the bar, which keeps the command-bar greens). Conflicts:
`patches/ghidra/edits.json` merged byte by byte (one side's bytes taken where only it changed; no byte changed
differently by both sides; CE Options Menus 0x6600..0x6DF0 takes the new SOUNDTRACK row, replacing the retired TWEAKS
SOUNDTRACK code); `soundtrack_ports.c`, `soundtrack_rows.py`, `test_soundtrack_pages.py` deleted (modify/delete).
Local `candidate-20261110` fast-forwarded to 7cfe6f8 (C:/workspace/candidate-build-20261112), then this record.
Build (integration worktree, BAG2CE_MAIN = it, own BAG2_build, CRLF mirror applied and restored, generator CRLF-only
rewrites checked out): `ce_build.py build --experiment community` -> gates OK, 885 port-compatibility tests OK, BAG1
checks passed for all 12 ports; BIN SHA256 `71e0fcdf0f723428e3a477d10e230dd2e25e0ab8e624027ae0653d84034f5971`,
mirrored into `BAG2_build/candidate` and synced by sync-rom.ps1 (OneDrive copy SHA verified).
Cold boot (own DuckStation, MCP 2471, real pad input, no save states): ui_shots.py cand_* — SOUND OPTION > SOUNDTRACK
opens the select, grid preview dim, list, bar draw-in/note/labels, Triangle preview track 18, Square stop -> 13,
lavender card; persistent memory card byte-identical before and after.
Then (user): the lavender is reverted, 8734bf0 restores the deep violet card (bar greens unchanged); merged as 2d11c7e,
rebuilt with all gates OK (885 + 12 ports), BIN SHA256 `26fae7ef057930d7777ce04564f45e360bf298514d80bd4f28128ec060d07a1c`,
mirrored + synced, cold boot ui_shots.py violet_* (violet card, Triangle 18 / Square 13, card byte-identical).
Pushed origin/candidate-20261110 (user request; fast-forward from f861399). Not published.
Live Studio NOT updated: the Studio import (sound_soundtrack --apply, select_soundtrack --apply, ce_c sync, remap /
widescreen / debug_page) under the ghidra lock is still to do; candidate builds read the merged offline edits.json.
Remaining binary dependencies: Song_Table has room for about three more entries (arcade tracks need a bigger home);
the BGM TEST heading/page-2 assets stay in the generator baseline unused.

## Follow-up 2026-11-18 (late): six user changes and the card colour

From the user via the planning session (local_ff1c08c1), plus the card colour asked here directly. Committed 3b8c6ba
on the feature branch; then (user: "Merge and push", 2026-11-19) cherry-picked onto the rewritten candidate line as
a117b03 (edits.json auto-merged; a repeat select_soundtrack --offline plan was empty), candidate rebuilt: gates OK,
886 port tests OK, BAG1 checks passed for all 12 ports, BIN SHA256
`1252a61767a64b909ad47f3448674911ce60dd7c80dfea36a881f16f036a026d`, mirrored into BAG2_build/candidate, synced to
OneDrive; cold boot rt_followup.py on it (Square PLAY/STOP, 0 frames without a track, Triangle closes, card #6475BE,
both memory cards byte-identical). Pushed origin/candidate-20261110 e8dddcb..a117b03, then this record. Not published;
the live Ghidra Studio still lacks the SOUNDTRACK edits.

1. **Song tempos (BPMs) in the menu's data.** `tools/soundtrack_songs.json` entries carry `tempo` [first beat, beat
   length] in XA clock ticks, and `select_music` (track 13). All 16 stage songs are MEASURED from the chart the game
   loads for them (`runtime/rt_tempo.py`, 16 cold-boot Debug Stage Select matches, the entry forced by its weight;
   `runtime/rt_tempo.json`): Comet 125.41 BPM, Kelly 100.30, Shorty 120.36, Kitty-N 132.36, Kelly (1G) 104.21,
   Shorty (1G) 132.18, Kitty-N (1G) 132.38 US / 132.45 JP (its own JP chart, first beat 1065), Capoeira (1G) 110.31.
   Every other JP song plays its stage's chart. The select music has no chart: its tempo is MEASURED from the XA
   audio (`tools/xa_tempo.py`, 147.29 BPM; the stronger 73.6 BPM pulse falls on every other beat), scaled by the
   chart/audio ratio of the four BAG2 stage songs (audio 100.00/120.01/131.99/125.04 vs charts 100.30/120.36/132.36/
   125.41: the clock counts at the ~59.83 Hz frame rate) to 24.371 ticks; its first beat (15.5) is an ESTIMATE
   (audio phases disagree with the charts by up to half a beat on the other songs). The generator keeps the first
   beat modulo the beat length (the package's u16 8.8). Not checked by eye against the music.
2. **RARELY / OFTEN** at 0xB0 (between the hint's 0x80 and the 0xE0 the user found too bright).
3. **Square alone** plays the focused song and, on that song again, stops it; the hint is "Square PLAY", or "Square
   STOP" while the focused song plays (Triangle icon no longer uploaded; HUD pack child 13 smaller). Triangle closes
   the list as before the PLAY/STOP change (my choice, the user did not say), Circle also closes it.
4. **No bar shake** (st.shake removed).
5. **The panel vanishing on a preview start.** Frame by frame (`runtime/rt_vanish2.py`, the earlier image) a start
   held the game for 22 frames: `play()` called Xa_SeekFile, whose CdlSeekL waits for the seek (CdControlB), then
   Xa_Play. The emulator showed a frozen, complete screen, not missing elements; I could not reproduce elements
   disappearing. Fix: no Xa_SeekFile (Xa_Play's CdlReadS seeks by itself): 1 frame without a track now
   (`runtime/rt_followup.py`). Whether the user's setup still shows a vanish is unverified.
6. **Confirm sound first.** Square plays the confirm sound at once and starts the track START_DELAY = 12 frames later
   (the select music keeps playing meanwhile; measured: track switch at frame 15 after the press). Before, the sound
   was keyed after the 22-frame hold. Not checked by ear (the MCP SPU state has no voice list).
7. **Card colour** = the portrait backdrop behind Comet (#6477C0 measured): modulation 0x4A/0x46/0x6A, card measured
   #6475BE on the emulator output.

Space: main 3840/3904 (strip/set_ui/weight moved to gaps b/f/e), preloader 1228/1232.
Build: feature worktree test image `BAG2_build/tests/soundtrack-3`, ce_build gates OK, 885 port tests OK, BAG1 checks
passed for all 12 ports, BIN SHA256 `bdef83df0419b8b126200b68ec9067a98062d7e3c34c6c664263cf75ca79d593`.
Cold boot (own DuckStation, MCP 2471, real pad input): rt_followup.py shots fu_* (list with PLAY, STOP while playing,
PLAY after Square again, bar moving, Triangle closes); persistent memory card byte-identical before and after.
Not tested this round: the other menu paths (Options launch/return, save on exit, matches with saved weights) were
not rerun; their code is unchanged except `play()` (also used for the select music after a song ends).
