# Song title intro HUD: handoff (2026-11-12, unfinished)

User request: when a match loads, at the moment "STAGE n" appears top left, the playing song's
name fades in top right in the BGM TEST lettering and colour; the music note from the arcade game
(Bust A Move 2 Dance Tengoku Mix) spins in from the left edge and stops upright beside the name,
then bounces on the beat; name, note and STAGE label fade out when READY appears. Test case for
now: Heat's 2nd Groove stage, "The Heat is On".

**State: code written, compiled, unit-tested in Unicorn and imported into Studio. Nothing has
run in an emulator yet. Nothing is committed. The test image build was still running when this
was written.** Do not report the feature as working until the runtime steps below are done.

## Where everything is

- Worktree `C:/workspace/song-title-20261112`, branch `claude/song-title-20261112`, base
  `candidate-20261110` at dcc840b. All changes are uncommitted in that worktree.
- Junctions made there (untracked, ignored): `BAG2_build`, `extracted`, `roms`,
  `tools/toolchains` -> the primary checkout. Working files were mirrored from
  `C:/workspace/candidate-build-20261112`, so CRLF/LF state matches it (the four ` M` files
  `notes/disc_compact_20261112/candidate_build.log`, `notes/variant_mix_20261111/HANDOFF.md`,
  `tools/options_menus/remap_policy.h` are line-ending noise, not mine: do not commit them).
- Python with numpy/PIL/unicorn: `C:\Users\NinSe\AppData\Local\Python\pythoncore-3.14-64\python.exe`
  (plain `python` on PATH has no numpy).

| File | What |
|---|---|
| `tools/song_title.py` (new) | Rips the notes from the arcade ROM, converts the BGM TEST strip, appends children 11/12 to HUD pack entry 8, writes `song_title_data.h`. Called from `tools/build.py` after hud_hints; receipt `SONG_TITLE.json`, hashed in BUILD.json by `ce_build.py`. |
| `decomp/timing_display/song_title_data.h` (new, generated) | VRAM layout, CLUT ids, `song_titles[]` = {stage id, ink width}. Input of the timing receipt. |
| `decomp/timing_display/timing_display.c` | New section "Song title" at the end; READY/GO added to the `banners` table; reset in `CE_TimingScale`. |
| `tools/timing_display.py` | Three more slots (READY 80092A10, GO 80092B28, Hud_DrawStageNumber 80092C44), one entry-less slot (8009CCFC, 0x80), `hooks()`, `INTRO_BLOCK`, `MAIN_CALLS`, per-component `--apply`. 13812 / 13960 bytes used. |
| `tools/test_song_title.py` (new) | 8 Unicorn tests, all pass. `test_timing_display` still 53 OK. |
| `patches/ghidra/edits.json` | Exported after the import; see Studio below. |
| `notes/song_title_20261112/arcade_tims.py` | Research scanner for arcade-only TIMs. |

## Findings (decompiled / verified statically)

- **BGM TEST song names are sprites, not glyphs.** Title/Options 8009387C draws one 192x20 SPRT
  at (0xE4,0x77) from sprite record 12 + track. The 12 strips are USA BUST2.BIN entry 11 children
  13..24 (13 = The Heat is On), one shared palette, antialiased against the panel: index 0 ink
  3A19, 14 panel 6B5A, 15 transparent. Ink sits in rows 4..17 except Hiro's two-line strip
  (rows 0..19, will not fit the 16-row block as is). "BGM TEST" itself and "STAGE n" are font
  glyphs (Font_DrawText, font 1; STAGE uses palette 8).
- **Arcade note.** `mtr-bam-a02.u24` (sha256 pinned in the tool): 26x16 note = left part of the
  TIM at banked 0x757600 (VRAM 640,413, right under the arcade's own 14-px song-title strips at
  640,399; right half is the Jammer icon, CLUT row 1 is the Jammer's). The "growth version" was
  read as the 50x32 note in the arcade HUD sheet (banked 0x5DB81C, texels 0,72): same drawing,
  same 16 colours (checked by rendering it with the small note's palette). **Assumption to
  confirm with the user**: they may have meant something else by "growth version".
- **Intro banner block**, Match_UpdateFrame 8009CCEC..8009CD78 (t in s2, resumes 8009CD7C):
  80092A10 = READY and 80092B28 = GO (confirmed from the texels they address; were "Likely").
  80047F88 = DrawSync (its debug string). SharedArchive_LoadEntry8 leaves the whole HUD pack in
  the scratch buffer (0x800DDF98) after uploading its ten sprite records.
- `g_FramesSinceBeat` (8005FB5E) = frames since the last beat once g_BeatIndex >= 1; before
  that it is the raw XA clock.

## Design as implemented (all NEW CE code, marked so in the source)

- **VRAM**: the 16 rows between the frame buffers, y 240..255. Static block (396,240) 52x16
  (grown note halves, note, six CLUT rows at x 432) and title block (448,240) 48x16. Only
  evidence that the strip is free: one VRAM dump of a paused match on another session's emulator
  (all zero for x 0..511). **Needs checking on more stages, Fever shots and with widescreen on.**
- **Load**: Main Executable 8001E244 `jal Match_LoadSharedArchive` -> `jal CE_SongTitle_Load`
  (Game Flow 80092FC0; Game Flow is resident there). Uploads child 11 and the title for
  `g_StageId` with LoadImage + DrawSync(0). A pack with 11 children is left alone.
- **Draw**: 8009CCEC is now `jal CE_IntroHud; move a0,s2; j 8009CD7C; nop`. CE_IntroHud makes
  retail's READY/GO/STAGE choice, then fades: alpha +4 per tick while the label window is open
  (32 ticks), -8 per tick after (16 ticks). STAGE appears at once as in retail and only in game
  type 1; **the title and note show in every game type** (my choice; say so to the user).
- **Fade** is two passes per sprite: subtract a coverage-mask CLUT row, then add the colour row,
  both modulated by alpha. 128 = the opaque sprite exactly, so the label's pixels equal retail's.
- **Note**: 64-tick roll-in from x = -26 with sine ease-out, rotation 32 sine units per pixel
  left so it lands upright; then a 16-tick pulse on each beat (scale up to 1.625, hop 3 px).
  Above scale ~1.15 the 50x32 drawing is used, as two 16-row quads. Before the chart's first
  beat, beats are counted back from BeatTimes[0] in steps of BeatTimes[1]-BeatTimes[0].
- **Pitfall solved**: a polygon's v cannot reach 256, so textures ending on row 255 lose their
  last row. The note quads are wrapped in a texture-window command (E20F03C0, cleared to
  E2000000 after) and use v 0..16. Sprites (title, glyphs) do not need it.

## Studio (shared, live) - read before any export

- `timing_display.py --apply` was run under `multi_llm.py run --resource ghidra`. **The live
  canonical Studio now holds this feature** in Game Flow (0x80092A10..0x8009CD7B plus the
  repacked HUD slots) and Main Executable 8001E244. Any other session that exports will pull it.
- The export into this worktree also pulled the unmerged parry-reflect edits (8 Frida/Hamm
  components). Those were restored to this branch's version in `patches/ghidra/edits.json`;
  only Game Flow (1010 records) and Main Executable (1 record) differ from HEAD.
  `timing_display.verify_import()` passes (ELF fb2260db...).
- Export recipe used: primary checkout's `ce_c.run_studio_script('BAG2CE_ExportEdits.java',
  [worktree])` inside the ghidra lock, then restore foreign components.
- Not done: Ghidra renames via ApplyAnnotations (only `decomp/timing_display/annotations.json`
  was regenerated), and the Game Flow annotations still say `Hud_DrawBanner_80092A10/2B28`.

## Build

`ce_build.py build --experiment community --out BAG2_build/tests/song-title` was started in the
background and **finished successfully** (log `notes/song_title_20261112/build.log`): relink
passed, port compatibility gate passed (496 tests OK, all eight BAG1 ports), `BUILD.json`
written with `song_title` and `port_compatibility` entries. BIN sha256
a3dfd7779151211f652866b3388e65f1754ce6a57ce721373bdd17fa84b2301a. This image has not been
booted. Step 1 below is therefore done; start at step 2.

## Runtime session 2 (2026-11-12, own emulator 2347)

- First boot of build a3dfd777: Heat stage (DEBUG STAGE SELECT ring slot 0 -> g_StageId 0,
  game type 1). `CE_SongTitle` timer/alpha ran as designed (fade in at t<600, ~beat 14; out at
  4 beats left), but **nothing was visible, not even "STAGE n"**: VRAM x 396..495, y 240..255
  was all zero, so every CLUT the intro uses (title, note, and the STAGE fade rows) was
  transparent.
- Cause: the hook site was wrong. FUN_8001DFE8 (8001E244; only caller FUN_8001E70C) never
  runs for a 1P match. A breakpoint on SharedArchive_LoadEntry8 returned to 800964F4: the
  match setups in Game Flow load the HUD pack themselves (1P 800964EC, VS 80099C14,
  Practice 8009D8D4, all `jal 8001DFAC`, found in the built BUST2.BIN). The pack at that
  point has 13 children, so the CE children are on disc.
- Fix: those three calls added to `CALLS` in `tools/timing_display.py` (-> CE_SongTitle_Load);
  8001E244 kept. Imported into live Studio with `notes/song_title_20261112/studio_apply.py`
  (import + export + restore of the 8 parry-reflect components), verify_import passes, export
  differs from HEAD only in Game Flow and Main Executable. Rebuild log `build2.log`.
- Rebuilt image (BIN sha256 68acc85d..., port gate 496 OK): **title, note and STAGE 1 now
  show** on Heat's stage in DEBUG STAGE SELECT (game type 1), screenshots `runtime/debug_slot0_*`;
  grown note seen mid-pulse (t076); all gone under READY. Screenshot sampling is ~0.5 s, so
  roll-in smoothness and beat sync still need a frame-stepped log or the user's eye. Still
  untested: campaign, VS, Practice, Retry, Fever stages, widescreen, VRAM gap on other stages.
- Harnesses: `runtime/st_rt.py` (debug/hold), `runtime/probe.py` (code/callers/load).
  Pitfall: `from drv import *` overwrites a module-level `HERE`; use another name.
- Side note: plain `python` on this machine is the Python install manager stub; running it
  installed Python 3.15.2. Use the pythoncore-3.14 path.

## Session 3 (2026-11-12): every stage, US/JP, ported songs, box (in progress)

User requests: titles on every stage; ported (1G) songs in simplified names, lettered exactly like the
2nd Groove BGM TEST strips; names follow TWEAKS > SOUNDTRACK (JP tracks use the JP disc's romanized
strips, e.g. "Hizashi-no-oku-no Happy Heart"); slower note slide-in (ROLL_TICKS 128), smaller bounce
(peak 1.31x, 2 px hop); a slightly opaque black rounded box behind the name.

Done (code, tests, Studio import, image `BAG2_build/tests/song-title-2`, build3.log, gate passed):
- `tools/bgm_lettering.py`: glyphs cut from the 14 one-line retail strips (USA + JP) with a DP
  alignment that splits touching letters at the faintest column; 2 U V W Y d f j v synthesized from
  Segoe UI Bold at the strips' cap height/weight; spacing 2 px optical / 5 px word space (re-lettering
  the retail names reproduces their widths, mean error 2.7 px). Preview `preview/titles.png`.
- `tools/song_title.py`: 26 titles keyed by XA track (BAG2 0..11 = strips 13..24; JP 18/20/21/23 =
  JP strips; ports 16/17/19/24..27/29/200/203 lettered). Two-line strips (Hiro, JP Moon Light Party)
  are cut into two 16-row pieces at their emptiest row. All pieces packed into VRAM band A
  (0,240) 512x16 and band B (32,496) 480x16; table of SongTitleRec (16 B each).
- Stage survey (`runtime/survey.json`, slots 0..15): stage k plays track k for native stages; added
  stages all run on host g_StageId 0 (slot 1 = 24, 4 = 200, 6 = 17, 12 = 16). g_XaTrackPlaying already
  carries the SOUNDTRACK swap (slot 8 played 23 with the card's Kitty-N JP bit). Rows 240..255 untouched
  on all 16. So titles must be chosen at draw time from g_XaTrackPlaying, not from the stage.
- Runtime on song-title-2, slot 0: both VRAM bands survive the whole match intact.

**Blocker found at runtime:** the table + drawing code were put in "free" RAM at 8009F600/8009F800.
It is not free: Match_Prepare's staging buffer g_SceneParam304 = 8009F3C0 receives Memcpy (8001F084,
from 800324D0 and 800317B4) of 0x9D28 and 0xD4E8 bytes during setup, overwriting both (watchpoints,
`runtime/who_clears.py`). It reads zero mid-match only because it is cleared afterwards. Result: STAGE
label shows, no name/note. Space facts: timing slots 12968/13960 B with the drawing code in RAM
(would be ~544 B over with it resident, before the 420 B table); freed archive RAM full (roster code
ends at its limit); relink data area 16 B spare (+264 B possible only by cutting libcd directory cache
from 8 to 2 slots); kernel RAM 0x8000C000..DF7F "unused/reserved" per psx-spx (E000..FFFF = kernel
ExCB/EvCB/TCB), zero in dumps. Waiting on the user's choice of where the 2 KB lives.

## Session 4 (2026-11-13): blocker resolved, arcade style

- **Room (user chose "free code space")**: four native HUD routines rebuilt as compact C with
  retail-identical packets, giving their ranges to the timing slots (`tools/timing_display.py`
  SLOTS): Continue_DrawGameOver 80092E78 (0x140), Hud_DrawJitterWord 80092818 (0x1F8),
  PolyFT4_DrawScaledCenteredY85 800919F8 (0x208: = exe 8002D68C with the size pre-scaled and
  scale 0x1000, then u1/u3 = u+w-1, v2/v3 = v+h-1) and RetryMenu_Draw 80095F90 (0x35C, stops
  before the separate `jr ra` stub at 800962EC). Differential tests: `RewriteTests` in
  `tools/test_song_title.py` (native entry called on retail and rebuilt Game Flow; packets, OT,
  prim pointer, pad bytes; Unicorn now emulates BIOS A0 2Fh rand). Data addresses the
  readable C had wrong are fixed in annotations: glyphs 8009EAD4, x adjust 8009EB0C, retry
  palettes 8009EC68 (lui 800A + negative offsets). Slots: 15972 / 16164 bytes.
- The RAM table / RAM code / child 13 are gone. `song_titles[]` (10-byte records) and
  `song_title_lines[]` are compiled in from `song_title_data.h`; the pack carries band A
  (child 11) and band B (child 12) only.
- Runtime on song-title-3 (BGM-style titles, `runtime/titles_rt.py slots`): names, note and box
  visible on Heat (track 0) and Heat (1G) "2Bad" (track 24, host stage 0); both bands intact
  early and late in every slot run so far.
- **Style change (user, 2026-11-13)**: titles now in the arcade stage-select style: cyan
  capitals from the arcade's own strips (`tools/arcade_lettering.py`, mtr-bam-a02 banked
  0x751EE0.., VRAM 640,399, CLUT ramp 0..73A0). 11 tracks use an arcade strip as is
  (incl. JP Comet "HIZASHINO OKUNO HAPPY HEART", Hiro without "(Hiro's Groove)", JP Moon Light
  Party without "~ Clap your Hands"); 15 are lettered from its glyphs (1 2 F J synthesized
  from Arial Bold). The arcade's JP Kitty-N strip says "HELLO! KETTY-N"; track 23 is lettered
  "HELLO KITTY-N" (JP disc spelling) instead: ask the user if they want the arcade's.
  Strips sit at strip rows 5..18 so capitals centre on the STAGE label's line.
- Decomp bookkeeping done: 80092A10/80092B28 = Hud_DrawReady/Hud_DrawGo (Confirmed, VRAM
  evidence) in `decomp/game_flow/annotations.json` and readable C; rewrite notes on the four
  routines. Not yet: ApplyAnnotations in Studio, context packs rerun.

## Box centred on the name (2026-11-13, user: "too much space above the text")

The name's ink is strip rows 6..16 for every title (one-line, placed from row 3 at SONG_TOP 21),
so screen rows 24..34, centred on NOTE_Y 29. The 24-row box (16..39) left 8 rows above and 5
below. Now BOX_H=27 from NOTE_Y-13: rows 16..42, 8 above and 8 below; the hopping note
(16..38) still fits. Test image song-title-6: slots 0 and 1 pass (tracks 0 and 24, bands intact),
16 unit tests pass.

Then (user): the box is only corrected vertically. Its width is the name's again (BOX_SIDE 5 each
side), the note stays outside it to the left, and the text is unchanged. The note is NOTE_DROP 3 px
lower (centre y 32). At rest the note ends 3 px left of the box; the beat's 1.31x peak reaches the
box's first column for a few frames. Test image song-title-8: slot 1 (2BAD) passes, bands intact.

## Runtime evidence, arcade style (2026-11-13, own emulator 2347, normal speed)

- Box (user): light see-through tint (BOX_DARK 0x28 subtracted), 24 rows from y 16, from 5 px left of
  the settled note to 5 px right of the name; the bouncing note stays inside (test_box_behind_the_name).
- `runtime/titles_rt.json` / `titles_rt_arcade_song-title-4.json`: DEBUG STAGE SELECT slots 0..19 on
  song-title-4 (0..7) and song-title-5 (0, 8..19): every slot shows its track's title (tracks 0..11,
  16, 17, 23*, 24, 25, 26, 27, 29, 200); both VRAM bands equal the HUD pack early and ~30 s later in
  every match (* slot 8 plays 23: the private card has Kitty-N JP).
- `titles_rt.py jp` (SOUNDTRACK byte 80054913 |= 0x0F, port bits 80054907 |= 3): tracks 18, 20, 21
  ("HIZASHINO OKUNO HAPPY HEART", shots/titles_jp03_settled.png), 23, 19 (Kelly 1G), 203 (Shorty 1G).
- Harness fix: `notes/gaso_port/runtime/drv.py` debug_stage stepped the ring at most 18 times; slot
  19 (Gas-O) needs 19 (now 24).
- Not yet run at runtime: ordinary campaign, VS, Practice, Retry (title must survive without a HUD
  reload), widescreen, Fever stages; the four rewritten routines on screen (retry menu with/without a
  pad, GAME OVER, jitter word, pop-up glyphs) are only differential-tested.

## Remaining work, in order

1. Confirm the test build finished; fix what stopped it.
2. Runtime, own emulator only (2346 is mounted on another session's parry-reflect image). A
   portable copy is prepared but **not launched**:
   `C:\Users\NinSe\AppData\Local\Temp\claude\25c50922cf44845f\47f1f104-293b-4245-8c3a-7471070b601f\scratchpad\ds`
   (MCPServerPort 2347, private card copy, no exit save state). Launch
   `duckstation-qt-x64-ReleaseLTCG.exe`, verify the listener PID, then drive it with
   `notes/gaso_port/runtime/drv.py` using `DUCKSTATION_MCP_URL=http://127.0.0.1:2347/mcp` and
   `BAG2CE_CANDIDATE=<worktree>/BAG2_build/tests/song-title`. If that scratchpad is gone, the
   recipe is in `notes/character_capacity/HANDOFF.md` ("Runtime testing").
   - Cold boot, DEBUG > STAGE SELECT, Heat's stage (stage id 0; check `g_StageId` 8005FB56 and
     the game type it runs as), P1 CPU 80. Frame-step the intro logging `CE_SongTitle`
     (800958F0: s16 timer, u8 alpha), XA clock, beat index, beats left; screenshots of the
     roll-in, the settled note, a beat pulse, the fade at READY.
   - Look for: title legible on the stage, note upright and round, pulse actually on the beat
     (also before the chart's first beat), no seam between the grown note's halves, nothing
     else disturbed by the texture window, READY/GO unchanged.
   - Ordinary one-player campaign (STAGE label fade on a stage without a title), VS, Practice,
     Retry (does the title survive a retry without a HUD reload?), a stage with Fever shots,
     and widescreen ON (new primitives are not routed through the 4:3 HUD path: check).
   - Dump VRAM mid-match and late on several stages: x 396..495, y 240..255 must hold only the
     two blocks, and the rest of rows 240..255 must stay untouched.
3. Tune by eye (constants at the top of the C section: SONG_RIGHT, SONG_TOP, NOTE_Y, NOTE_GAP,
   ROLL_TICKS, ROLL_RATE, PULSE_TICKS, GROW_AT). Every C or tool change needs
   `timing_display.py --apply` under the lock, a fresh export, and the foreign-component restore.
4. Decomp bookkeeping (project rule): rename 80092A10/80092B28 to Hud_DrawReady/Hud_DrawGo and
   name 80047F88 DrawSync in `decomp/game_flow/annotations.json` / main-exe annotations with the
   evidence above; update `readable/game_flow/match_update_frame.c` section F and
   `hud_words_banners_panels.c`; record the BGM TEST sprite finding for 8009387C in
   `decomp/options`; apply annotations in Ghidra; rerun `tools/context_pack.py`.
5. Add `test_song_title` to the regression list if wanted (it needs the arcade ROM present).
6. Finish this file with actual runtime evidence and limitations, commit scoped changes on the
   branch (LF in the index), then, as the jammer task did, fast-forward local
   `candidate-20261110`, rebuild `BAG2_build/candidate`, cold-boot it. No push or publish
   unless the user asks.
7. Later, not requested yet: the other 11 strips (add rows to `TITLES`), Hiro's two-line strip,
   US/JP soundtrack variants (key on the track, not the stage), titles for ported songs (no
   BGM TEST strip exists for them).

## Final image and integration (2026-11-13)

- **song-title-9** (`BAG2_build/tests/song-title-9`, BIN sha256 9ac03c04...7b50, gate passed) is the accepted
  state: box BOX_H 23 centred on the ink (rows 18..40), NOTE_DROP 1; `runtime/titles_rt9.log` slot 1 (2BAD)
  bands intact early and late.
- Integration into candidate added track **206 = "THE NATURAL PLAYBOY"** (Hiro (1G), BAG1 USA song; name from
  the user's BAG1 song table, now in `docs/PORTING_BAG1.md`). Lettered, VRAM (448,240); 16 unit tests OK,
  slots 15968 / 16164 bytes. Every future song port must add its XA track to `NAMES` in `tools/song_title.py`.
