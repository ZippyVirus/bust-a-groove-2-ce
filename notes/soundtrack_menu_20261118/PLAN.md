# Soundtrack menu (Sound Options): implementation plan

Written 2026-11-18 as a plan only; nothing below is implemented. Executor: Claude Opus 5.5, high effort.
Base: `58b40b9` (= local `candidate-20261110`, candidate build A7322BEF). Target: the feature built into
`BAG2_build/candidate`, cold-booted and recorded. No push, no publish.

Labels used below: **Spec** = what the user asked for (2026-11-18, including four answers given during
planning). **Fact** = read in this repo during planning, with the file. **Reported** = found by a search
agent, not re-read by the planner: check it before relying on it. **Design** = the planner's proposal; change
it when the code says otherwise and record why.

## 1. What the player gets (Spec)

1. **Menu move.** TWEAKS > SOUNDTRACK (US/JP toggles, pages) is removed. Options > SOUND OPTION gets a row
   labelled `SOUNDTRACK` in place of the native BGM TEST row. The other rows (SOUND, BGM VOLUME, SE VOLUME,
   SE TEST) stay.
2. **Character select.** Choosing `SOUNDTRACK` fades to a character select inherited from the CHARACTER POOL
   editor (which inherits the 1P select). L1/R1 offer only the original and 1st Groove entries, as in the pool
   editor (no costumes).
   - Unlocks are followed: a locked character shows what the pool editor shows for it.
   - A character entry with only one song is dark and cannot be chosen (like a character left out of the
     pool). A variant with only one song is not offered by L1/R1 at all.
3. **Choosing a character** does not open the command-mode banner ("difficulty options"). Instead the stats
   card grows **vertically from its middle until it is as tall as the icon grid**, its stats fade out, and the
   name label and button prompts are hidden. (The first request said "horizontal"; the user corrected it to
   vertical.)
4. **Song list** inside the grown card: a vertical scrolling list. The focused title is centred; the others
   are smaller and darker the further they are from it. Up/Down scroll smoothly. Titles are the arcade-style
   song titles of the match intro HUD. A title too wide for the card starts to scroll sideways after resting
   on it for about two seconds.
5. **Cursor.** The arcade music note (the one in the match intro HUD) is the cursor. It bounces at the tempo
   of the character-select music.
6. **Square** previews the focused song; the note then bounces to the beat of the previewed song.
7. **Cross** grows a container under the focused title and the note moves down to become the bar's cursor.
   - The bar is a wedge: a right-angled triangle, thin at the left and tall at the right, right angle at the
     right. Dark green surround, light green fill, taken from the in-match flashing command bar.
   - It sets how likely that song variant is to play, as My Music does in Smash Ultimate (section 2).
   - It moves freely while Left/Right is held. It must not snap to fixed percentages.
   - It may shake subtly, more for a bigger bar.
   - **No words at either end of the bar.** "Rarely" and "Often" are not used; the user will decide the end
     labels later. Leave the two ends as data-driven, empty slots.
8. **Defaults.** Every song in the game today starts at 100, so two variants are 50/50. Future arcade tracks
   get a 25 % chance, and only once their stage has been played once; but if the player sets that track's bar
   beforehand, the player's value applies from the start.
9. **Tags.** Where two entries of one list have the same title (MAGIC TOWER, MOON LIGHT PARTY, TRANSFORM), a
   small `US` / `JP` tag follows the title. A `KR` tag will be needed for the arcade version's Korean tracks.
10. **Saving.** Leaving the screen back to Sound Options saves to the memory card automatically.
11. **Growth.** At most two variants per song today. Eighteen arcade tracks are planned, with their arcade
    names. Nothing may assume two.

## 2. Smash Ultimate's My Music maths (research result)

What public sources support, and how sure they are:

| Question | Finding | Basis |
|---|---|---|
| Stored value | Each track has an "incidence" from 0 to 10000 per stage playlist | Modding tool documentation (Sma5hMusic wiki) |
| How a track is picked | Weighted draw: chance = track's value / sum of the values on that stage | Tool author's description and a consistent player example; not confirmed from game code |
| Far right ("Often") | Not 99 % or 100 %. It is only the largest weight. Several tracks sit at maximum on one stage by default, so maximum cannot mean "always" | SmashWiki default tables |
| Far left ("Rarely") | Stored as 0, and some tracks ship at 0 by default. Whether 0 means "never" in every mode is unresolved: one forum report of a zeroed track playing, in online Quickplay where other settings may apply. SmashWiki's "exceedingly small, not zero" sentence is in its Brawl section and has no citation | Conflicting, unverified |
| Slider step count | Not documented anywhere found | none |

Sources: https://www.ssbwiki.com/My_Music, https://www.ssbwiki.com/Stage_music,
https://github-wiki-see.page/m/Deinonychus71/Sma5hMusic/wiki/Setup,
https://github.com/AceSpectre/UltimateMusicBuilder

**Rule for this feature (Design):** chance of a variant = its value / sum of the values of that song's
variants. Values run 0..100. 0 = never, provided another variant is above 0. If every variant is 0, all are
equally likely. 100 has no special meaning beyond being the largest value.

## 3. Current state the work starts from

### Soundtrack choice today
- **Fact.** `tools/options_menus/soundtrack_ports.c` (CE Options Menus 800A6600..800A6DEF), built by
  `soundtrack_pages.py`, rows from `soundtrack_rows.py`; receipt `decomp/options/soundtrack_ports_import.json`.
  It heads the Options update/dispatch chain at 800A0000 / 800A0010 (next: WIDESCREEN, CPU LEVEL, Controller
  Remap, CE menus).
- **Fact.** Native pairs: an exe stub at 8002ECF0 inside `Xa_Play` (80035760) turns track 2/4/5/7 into
  18/20/21/23 by bits 8/2/4/1 of the tweaks byte (Studio 8004F687). Port pairs: `roster.c` `Roster_StageLoad`
  picks `alt_track` when bit `alt_bit` of save +0x3B is set (`tools/bag1_ports.json`: Kelly (1G) 16/19,
  Shorty (1G) 200/203, Kitty-N (1G) 193/195, Capoeira (1G) 179/182).
- **Reported.** The `Xa_Play` hook word 80035768 runs a chain: Fever stub, `Hamm_XA_Route` (request 0 or 16
  becomes `g_AddedStageTrack`, byte 80052684), Frida stub (0 becomes 29), the soundtrack stub, then 80035770.
  The swap therefore applies to every `Xa_Play` caller, including loop restarts and replays.
- **Reported.** Kitty-N (1G) is the only pair with a second chart: its stage init compares
  `g_AddedStageTrack` with 195 (`tools/kittyn1_stage.py:87-95`). The others share one chart.
- **Reported, unverified bug.** `soundtrack_ports.c` writes the four native bits at expanded-save +0x37, but in
  the expanded layout the tweaks byte is at +0x47 (`tools/save_block.py`, `select_pool.c` uses 0x47). If true,
  the native US/JP rows currently do nothing. Confirm with one runtime read, record the result; the menu is
  retired either way.

### Songs with two variants today (Reported; rebuild this table from the registries)
| Stage owner (shares the stage) | Default track | Alternate |
|---|---|---|
| Comet; Sushi Boy | 2 MAGIC TOWER | 18 MAGIC TOWER (JP) |
| Kelly; McLoad | 4 MOON LIGHT PARTY | 20 MOON LIGHT PARTY (JP) |
| Shorty; Columbo | 5 HAPPY HEART IN THE SUNSHINE | 21 HIZASHINO OKUNO HAPPY HEART |
| Kitty-N; Michael Doi | 7 HELLO KITTY | 23 HELLO KITTY-N |
| Kelly (1G) | 16 TRANSFORM | 19 TRANSFORM (JP) |
| Shorty (1G) | 200 SHORTY AND THE EZ MOUSE | 203 WARATTE PON |
| Kitty-N (1G) | 193 BUST A GROOVE | 195 AOZORA NO KNIFE (own chart) |
| Capoeira (1G) | 179 CAPOEIRA | 182 UWASA NO CAPOEIRA |

Everyone else has one song today and is dark in the new screen. Titles: `tools/song_title.py` `NAMES`.

### Sound Options (Reported)
- The whole submenu is one undecompiled function, `FUN_8009387c` (8009387C..80094A73, 4600 B; only
  `decomp/options/raw/studio/8009387C.c`). Reached from `Options_UpdateRetail` 80092828 through table
  8009C564 indexed by `g_OptionsSubmenu` (80191AB8); entry 1 is inferred, not read.
- Rows by cursor byte 80191AD6: 0 SOUND, 1 BGM VOLUME, 2 BGM TEST, 3 SE VOLUME, 4 SE TEST. Labels are font-1
  strings at 8008F794..8008F7C0, positions in 8009C3F4..8009C418.
- BGM TEST: cursor 80191B1C, track table 8009C4F0, X fades and seeks, the play itself is in 80092828
  (`Xa_ApplyTrackVolume` + `Xa_Play(track, 0)`); the song name is a 192x20 sprite at (0xE4, 0x77), sprite
  records 12 + track.

### Options to character select and back
- **Fact.** CE marker byte 8002ED48: 0 normal, 1 ending viewer, 2 debug picker, 3 debug match, 4 pool editor.
  5 is free (**Reported**).
- **Reported.** Launch: the packed controller keeps "marker to set after the fade" in `STATE[3]` (8009E58C + 3)
  and `launch_common` (`tools/build_debug_menu.py:459-475`) hands over to state 33. Return: state 20 re-runs
  `Options_Init` 80092564; with marker 4 the payload reopens RIVALS row 2. The packed payload (CE Options
  Pages) is nearly full: 2053 B fixed, about 1463 of 1561 packed.
- **Reported pitfall.** The legacy state-14 wrapper treats any non-zero marker other than 2 as the ending
  viewer. The new mode must never let a character be committed (the pool editor never does).
- **Fact.** `CharacterSelect_Update` starts the exit when Triangle is pressed while choosing **or when
  `g_XaTrackPlaying == -1`**. A preview that ends would leave the screen.

### Character select pieces
- **Fact.** `CE_Pool_SelectUpdate` (`select_pool.c:338`) calls `VARIANT_PACKAGE->pool_frame` before the native
  update when the marker is 4, and turns `exit_state` 6 into 20. Its reservation is full (**Reported**
  0x6F8 / 0x700).
- **Fact.** `pool_frame` (`select_variants.c:437`) owns Cross/Circle, strips them from the pad word, dims
  icons (`POOL_DIM` 0x30) and sets `selectable_mask`, which dims portrait and name. `frame_body` gives L1/R1
  with `pool_entry()` (one entry per identity).
- **Fact.** Confirm path: `CharacterCursor_Input` sets `CURSOR_COMMAND_MODE` (the banner) or `CURSOR_DECIDED`.
- **Fact.** `Profile_Draw` (80093FB0, `select_panels.c:343`): text rows at y 0x52..0x97 and 0xA5, one frame
  sprite `SelectUiSprites[7]` at x `ActiveSide * (0xBC - w) + 0xA3`, y 0x4B, OT slot 0x78.
  **Reported:** its size is not recorded (a test fixture assumes 144x112); read it at runtime.
- **Reported.** Icon grid: no frame is drawn. Cells are 44x28, six rows from y 44, so the grid spans
  y 44..212 (168 px) and is 185 px wide.
- **Reported.** Variant package: 800CB200, budget 7,680 B, about 7,444 used before the 2026-11-17 additions.
  Row 212 (loaded at 800C7800 on every select init) has an apparently unclaimed gap 800E60A0..800E7000
  (3,936 B) and smaller ones; this comes from arithmetic on `tools/select_variants.py` constants, not a ledger.

### Song title HUD assets (Fact, `tools/song_title.py`, `timing_display.c:850-1070`)
- Titles are 4bpp pieces, 16 rows, in two VRAM bands: (0,240) 512x16 words and (32,496) 480x16 words; the
  static block at (396,240) holds the note, its grown version and six CLUT rows. They travel as HUD pack
  (BUST2.BIN entry 8) children 11 and 12 and are uploaded by `CE_SongTitle_Load` at match setup.
- `song_titles[]` (`song_title_data.h`) has one record per titled track. Titles can be up to 255 px wide.
- Polygons on rows 240..255 need the texture window `TWIN_ROWS`; fading uses a mask pass then an additive
  pass (`fade_sprite`, `note_quad`).
- The bands are proven free only during a match.

### Tempo (Reported)
- No tempo data exists for the select music (XA track 13; 14 for a challenger). Nothing on the select screen
  is beat-synced today.
- In a match the beat comes from the chart: `Chart_Load` 8009999C stores start, duration and beat count and
  builds `g_BeatTimes`; `g_XaClock` (8008A354) runs at 60 ticks a second. No chart is loaded at select.

### Save (Reported; `tools/save_block.py`, `notes/native_ids/SAVE_BLOCK.md`)
- RAM block 0x94 bytes at 800548CC (relinked). Card file 0x400: header 0x200 and two 0x100 records, XOR
  checksum at record +0xFC. `SaveBlock_LoadRecord` 800565DC converts old records.
- Free: +0x3C..+0x3E and bits 4-7 of +0x3B. +0x91 has no spare bits for another layout number.
- The card-merge autosaves OR the `cleared[]` bytes and copy only +0x45..+0x47 back from RAM, so a lowered
  value stored in `cleared[]` can return after a merge.
- Save without merge, as Controller Remap's `commit()` does (`tools/options_menus/remapping.c:50-72`):
  `MemCard_ProbeRetry` 80023D90, copy the three live sound fields into the block, `MemCard_SaveRetry`
  80023E3C. Synchronous, 0.2-0.5 s, slot 1 only.
- The pool editor's exit autosave was removed on 2026-10-28 at the user's request. This screen's autosave is
  an explicit new request and applies to this screen only.

### Free executable space (Reported)
- Main executable: roster area 8 B, data area 16 B, `roster.c` 0 B. The dead function 8002EC64..8002EFF7 holds
  CE stubs; retiring the soundtrack stub frees 8002ECF0..8002ED47 (88 B).
- Command bar colours: CLUT row 67 normal green (0, 0x40, 0), row 66 flash green (0x50, 0xD8, 0)
  (`notes/command_bar_fill_20261101/HANDOFF.md`, `timing_display.c:380`).

## 4. Design

### 4.1 One song registry
New `tools/soundtrack_songs.json` (name is a suggestion) as the single source for the menu, the picker, the
save slots and the tests. Per **song group** (one per stage that has a song):
`stage`, `owners` (select object + identity for every character entry that plays there, including the secret
characters that share a stage), and `entries`: `track`, `slot` (save index, append-only, never reused),
`tag` (`US`, `JP`, `KR` or none), `default` (weight 0..100, or `share: 25`), `after_first_play` (bool),
`chart` (which chart gives its tempo).

- Generate it from what exists (`song_title.py` `NAMES` / `ALT_TRACK`, `bag1_ports.json` `alt_track`), then
  make those read from it so there is one list. `alt_bit` stays only as a retired field name in history.
- A port adds a song by adding an entry. Update `docs/PORTING_BAG1.md` (recipe steps 7 and 9, the popup
  section near line 398, the Kelly/Shorty/Kitty-N/Hiro sections) to say so.
- `share: 25` is converted by the tool to a weight against the group's other defaults
  (`w = S * p / (1 - k * p)`, S = sum of the other defaults, k = number of share entries; two songs at 100 and
  one arcade track give 67). This is the planner's reading of "25 % chance"; say so in the handoff.

### 4.2 Saved data
Needed: one byte per entry (capacity 48: 16 today, 18 arcade, spare), a 32-bit stage-played mask, one marker
byte. That does not fit the 0x94 block, so the block or the card record must grow.

- **Byte format.** Bit 7 = set by the player; bits 0-6 = value 0..100. A zero byte means "not set: use the
  registry default (subject to `after_first_play`)". An old card therefore reads as all defaults with no
  conversion of these bytes.
- **Where.** Preferred: grow the RAM block through `tools/save_block.py` (its copy loops, the relinked
  instances, `SaveBlock_LoadRecord` and the record writer) and store the new tail in the record's unused bytes
  between 0x94 and the checksum at 0xFC. Confirm those record bytes are unused before relying on them. If the
  RAM block cannot grow, keep the tail in a separate CE RAM area and extend only the record pack/unpack.
- **Marker.** First tail byte non-zero = tail present (also the tail's format number).
- **Old US/JP bits.** Not read any more. On the first load without the marker, clear tweaks bits 0-3 and
  +0x3B bits 0-3 and set the marker, so those bits are free for later use. The user chose "every current song
  starts at 100", so an old JP choice is not carried over; state this plainly in the handoff.
- **Merges.** Both card-merge autosaves (state 32 and AUTO SAVE ON, stubs at 8002EF70 / 8002EFD0) must take
  the tail from RAM, not OR it with the card.
- **Stage-played bit.** Set for the scene's stage when the pick runs (after the pick), saved by whichever save
  happens next.
- Update every test that pins the layout (`test_rival_pool`, `test_controller_remapping`, the port tests,
  `test_ported_end_shots`) and `notes/native_ids/SAVE_BLOCK.md`.

### 4.3 Picking the variant
- **Once per scene load**, before the stage init, `Chart_Load` and the first `Xa_Play`, in every mode that
  plays a stage song (1P, VS, Practice, Debug Stage Select, Dance View, any demo). Retry and Continue skip the
  scene load, so they keep the song; `Xa_Play` loop restarts and practice replays must not re-roll.
  **Reported** candidate hook: `Roster_SceneEntry` (`roster.c:55`, `a0 == 0`).
- The pick writes one RAM byte: the chosen track for this scene, or "none".
  - `Roster_StageLoad` line 168 uses it in place of the `alt_bit` test (same or smaller code; `roster.c` has
    no spare bytes).
  - The native stub at 8002ECF0 is replaced by "if the request is this scene's default track, play the chosen
    track". Kitty-N (1G)'s chart test keeps working because it reads `g_AddedStageTrack`.
- A mode that does not pass the hook must clear the byte so a stale choice never plays.
- Draw: effective weight per entry (stored value, or the default; 0 while `after_first_play` and the stage
  bit is clear and the byte is not player-set), then one `rand()` scaled by rejection, as `rand_below` in
  `select_pool.c`. Seed as `rivals_seed` does if nothing has seeded the BIOS generator yet.
- **Placement is the main technical risk.** The pick needs roughly 200-300 B of code and the group table
  (about 50 B now, 100 B with the arcade tracks) in memory that is loaded at scene start. Decide this first
  (section 6, step 2). Candidates: the freed 88 B stub, the rest of the dead function, the Game Flow overlay
  beside the timing HUD C. If nothing fits without displacing an existing feature, stop and report the
  options; do not shrink other features to make room.

### 4.4 Options side
- **Sound Options row.** Decompile `FUN_8009387c` to readable C first (rule: decompile while adding). Then
  row 2 becomes `SOUNDTRACK`: label changed, the song-name sprite and the Left/Right track stepping removed,
  Cross/Start starts the panel-flash transition and, at its peak, launches character select with marker 5.
  Prefer importing the reconstructed function in place as enabled C (the BGM TEST code it drops makes room)
  once a differential test against the retail bytes passes for the untouched rows; otherwise use guarded
  Studio edits at the row's sites plus a wrapper in the update/dispatch chain.
- **Return.** On the first Options frame with marker 5: clear it, open submenu 1 with the cursor on row 2.
  Do this in CE Options Menus C (the freed 800A6600..800A6DEF reservation), not in the packed payload, which
  has no room.
- **TWEAKS.** Remove the SOUNDTRACK row and page 2; the rows below move up. Check each remaining row's id,
  bit and popup position. Retire `soundtrack_ports.c`, `soundtrack_pages.py`, `soundtrack_rows.py`, the
  receipt, the page-2 heading asset use (`tools/assets/options/retail/soundtrack.*`,
  `build_options_menus.py` `NAMES[2]`) and the `options_edits` calls in `kelly1_studio.py`,
  `shorty1_studio.py`, `kittyn1_studio.py`, `capoeira1_studio.py`, `font_parens.py`. Re-link the chain heads
  800A0000 / 800A0010 to the next wrapper (or the new one) with guards, and keep CPU LEVEL reachable
  (`test_ported_stage_guards.test_debug_cpu_level_page_stays_chained`).
- Follow `docs/OPTIONS_STYLE.md` for anything drawn in Options.

### 4.5 Character select, marker 5
- **Entry without new bytes in the full reservation.** In `CE_Pool_SelectUpdate` widen the two marker tests
  from `== POOL_MODE` to `>= POOL_MODE` (same size), and let the package's `pool_frame` branch on the marker.
  Marker 5 then gets the pool editor's pad ownership and the exit to state 20 for free.
- **New package.** `decomp/character_select/readable/select_soundtrack/select_soundtrack.c` (new CE code),
  built by its own tool on the model of `tools/select_variants.py`, placed in a verified free gap of row 212
  with a small header (magic, frame). The variant package calls it; keep the variant package's own growth to
  a few instructions.
- **Roster.** `selectable_mask` and icon shade as the pool editor does, with "has two or more songs for the
  entry shown" in place of "is in the pool". L1/R1 use `pool_entry()` plus that test, so a one-song variant
  is skipped. Locked characters: exactly the pool editor's treatment.
- **Screen states** (package-owned, the native cursor stays `CURSOR_CHOOSING` throughout):
  1. *Grid.* Cross/Circle on a lit entry opens the list (sound 0x201); on a dark one nothing happens.
     Triangle leaves the screen.
  2. *Opening / closing* (about 8 frames, the native panel timing). The card's top and bottom edges move from
     its own size to the grid's y 44..212; stats text fades; the name label, the 1st Groove label, the
     `CHANGE VARIANT: L1/R1` prompt and the variant counter / ALT are hidden. The portrait stays.
  3. *List.* Up/Down move the focus. Square previews. Cross opens the bar. Triangle closes the list (and
     stops a preview). The grid is not navigable.
  4. *Bar.* Left/Right change the value. Cross or Triangle closes the bar and keeps the value.
- **Hiding native draws.** `Profile_Draw` and `NameLabel_Draw` are enabled C; give them the smallest possible
  gate (for example a package-supplied alpha/hidden byte), and check their slots still fit. The grown card
  needs a three-part frame (top cap, stretched middle, bottom cap) from the same sprite so its border stays
  crisp.
- **Exit.** At the fully dark frame of the exit fade (fade_timer 16, where the pool editor used to save), if
  any byte changed since entry: the Remap-style save. No card or an unformatted card: skip silently and keep
  the values in RAM.

### 4.6 The song panel
Inner width is the card's (about 128 px if the frame is 144 wide); height about 150 px.

- **List.** Position is fixed-point and eases toward the focused index; every title's scale and brightness
  come from its distance to the centre line (1.0 and full brightness at 0; about 0.75 / 0.55 and darker at 1
  and 2 rows; nothing beyond the card). No wrap-around: with two entries a wheel would show duplicates.
  Held Up/Down repeats like the native cursor.
- **Titles.** Draw from `song_titles[]` pieces as scaled quads with the two-pass fade, clipped to the card by
  trimming u and width. Focused title at 1:1.
- **Marquee.** If the focused title is wider than the inner width: hold about 120 frames, scroll left at
  about 1 px a frame to its end, hold, return. Reset when the focus changes.
- **Tag.** `US` / `JP` / `KR` in the same arcade lettering, small, after the title, when another entry of the
  list has the same title. Generate the pieces with `tools/arcade_lettering.py`.
- **Note cursor.** `note_quad` logic, left of the focused title. Bounce as `song_note` does (grow and hop
  over 16 ticks) on each beat of: the select music by default, the previewed song while one plays.
- **Tempo table** (build-time, new): for track 13 and every listed track, first-beat time and beat length in
  `g_XaClock` ticks (8.8 fixed). Listed tracks: from their charts' start / duration / count, the values
  `Chart_Load` uses. Track 13: measured from its decoded audio. Check two songs against `g_BeatTimes` at
  runtime and track 13 by eye and ear.
- **Preview.** Square on a song: fade, seek, apply the track's volume and play that exact track (the BGM TEST
  sequence). Square again on the same song stops it and restarts track 13. The play must bypass the route
  stubs (requests 0, 16, 2, 4, 5, 7 are rewritten by the hook chain): add an explicit exact-track path.
  When any track ends in marker 5, restart it or track 13 before `CharacterSelect_Update` sees -1.
- **Bar.** A container grows under the focused title (titles below shift down). Wedge about 100 px or wider,
  so one unit is at least one pixel: outline triangle in the dark green, filled triangle from the thin tip to
  the current value in the light green. Value kept in 8.8 while held (slow start, accelerating), stored
  rounded to 0..100; draw from the fixed-point value so the fill moves pixel by pixel. Shake of 1-2 px while
  the value changes, amplitude growing with the value, decaying over about 8 frames. The note sits at the
  fill's right edge. Both ends have an empty label slot (text or sprite id in the registry header).
- **Sounds.** Reuse 0x200 (move) and 0x201 (confirm).

### 4.7 Textures at select
- Load HUD pack children 11 and 12 during a marker-5 select init and upload both bands, as
  `CE_SongTitle_Load` does. Before that, dump VRAM at the select screen (1P layout, both the grid and the
  list state) and prove rows 240..255 (x < 512) and 496..511 (x 32..511) are free there; the select screen
  has its own scratch rows (`notes/css_glyph_persist_20261105`). If they are not free, upload to a region
  that is and adjust the records.
- Tags and any bar texture go in the same proven-free space.

## 5. Decompilation owed with this feature
Readable C checked against current bytes, annotations with Confirmed / Likely / Unknown, Ghidra renames,
context packs refreshed:

- `FUN_8009387c` (Sound Options) and the BGM TEST part of `Options_UpdateRetail` 80092828.
- `Xa_Play` 80035760 around the hook word, and the soundtrack stub it retires (the analysis-only
  `CE_SoundtrackTrack_Legacy` in `decomp/legacy_features` becomes history).
- The save record load/save routines touched by the tail, and both merge paths.
- Whatever scene-start routine receives the pick.
- Dance View's song request (**Reported** as "track stage + 16", caller not found) and whether an attract
  demo plays a stage song.
- New CE code is marked as new, never as decompiled original.

## 6. Order of work
Each step ends with its own check; do not start UI work before steps 1-3 pass.

1. **Set up.** Rename the branch (`git branch -m claude/soundtrack-menu-20261118`). Read `AGENTS.md`,
   `docs/BUILD_WORKFLOW.md`, `docs/MULTI_LLM_WORKFLOW.md`, `docs/GHIDRA_WORKFLOW.md`,
   `docs/C_SOURCE_WORKFLOW.md`, `docs/OPTIONS_STYLE.md`, `docs/PORTING_BAG1.md`, `notes/CHARACTER_POOL.md`,
   `notes/song_title_20261112/HANDOFF.md`. Register the task. Build the untouched base into a task-owned
   output and confirm it matches the candidate.
2. **Verify the Reported facts and settle space**: marker 5 unused; record bytes 0x94..0xFB unused; the row
   212 gap; variant package free bytes; where the pick and its table live; the +0x37 / +0x47 question. Write
   the budget down. Stop and report if the pick or the save tail has no home.
3. **Registry, save tail, pick** (no UI yet): registry and generated headers, save growth and merges, pick and
   its two consumers, old stub retired. Tests: distribution of the linked pick under the BIOS LCG (as
   `test_rival_pool` does), all-zero and single-non-zero cases, `after_first_play` gate with a fixture
   registry, retry keeps the song, old card loads as defaults, merge keeps a lowered value. Runtime: set
   bytes in RAM, play Comet's and Kitty-N (1G)'s stages several times, both songs appear, the title HUD and
   chart match the song.
4. **Options**: Sound Options decompiled; `SOUNDTRACK` row; launch and return; TWEAKS row removed; old page
   retired. Runtime: every Sound Options row still works, the launch fades to select, Triangle returns to the
   row, TWEAKS rows and popups are correct, DEBUG pages reachable.
5. **Select mode**: marker 5 roster rules, L1/R1 filter, confirm interception, card growth and hiding.
6. **Panel**: textures, list, marquee, tags, note and tempo, preview, bar, shake.
7. **Autosave** at exit, with the card backed up first and restored byte for byte after the tests.
8. **Regressions and integration** (sections 7 and 8).

## 7. Tests and gates
- Replace `tools/test_soundtrack_pages.py` with tests of the new registry, the Sound Options row and the
  marker-5 flow; keep it in `check_port_compatibility.py`. Update `test_options_style.py` (its Soundtrack
  page-2 expectations go; nothing else may loosen), `test_ported_stage_guards.py` (chain walk),
  `test_ported_presentation.py` (page-2 heading), `test_song_title.py`, the four port tests that read
  `alt_bit`, and the save-layout tests. Never weaken a gate to pass; change an expectation only where this
  plan changes the behaviour, and list each such change in the handoff.
- Runtime matrix on a cold-booted build, no save states, 4:3 and WIDESCREEN:
  - Sound Options: all five rows; `SOUNDTRACK` launch and return; Options exit.
  - Select: a two-song character, a one-song character (dark, Cross does nothing), a locked character,
    a secret character that shares a stage, L1/R1 on Kelly / Shorty / Kitty-N / Capoeira (Capoeira's original
    entry must not be offered), list open and close, long-title marquee (HAPPY HEART IN THE SUNSHINE),
    same-title tags, preview start / stop / natural end, bar at 0, 100 and in between, Triangle at each state.
  - Matches: 1P campaign, VS, Practice, Debug Stage Select, Dance View; Retry; a stage with a native pair and
    one with a port pair; Kitty-N (1G) with each song (chart matches).
  - Save: change, leave, cold boot, values kept; no card; AUTO SAVE ON merge; SAVE DATA.
  - Unchanged: ordinary 1P select, VS select, pool editor, Debug Stage Select, ending viewer.
- Record screenshots and what was not tested (hardware, at least).

## 8. Integration to candidate
- Worktree pitfalls (user memory, 2026-11-17/18): set `BAG2CE_MAIN` to this worktree before builds; use an
  isolated `BAG2_build` (copy `generated`, junction `candidate`, `ghidra`, `memorycards`), build with `--out`,
  then mirror into the primary checkout's `BAG2_build/candidate` and run `sync-rom.ps1`; receipts hash line
  endings (write files with LF); Python that writes files runs from PowerShell, not Bash.
- Studio work goes through serialized transactions; other clients may be active. DuckStation MCP was not
  reachable during planning: start a task-owned instance on a free port if the default one is busy or down.
- Commits: on the renamed branch, subjects that state the change, authored by ZippyVirus with **no
  Co-Authored-By trailer** (user rule 2026-11-18). Decompilation and feature in the same commits.
- Finish: merge into local `candidate-20261110`, rebuild `BAG2_build/candidate` through `ce_build.py` with
  every gate passing, cold-boot it, leave DuckStation on candidate. Do not push or publish.
- Handoff in `notes/soundtrack_menu_20261118/HANDOFF.md` from `docs/TASK_HANDOFF_TEMPLATE.md`: retail and CE
  baselines, evidence, remaining binary dependencies, new reservations, save format, every changed test
  expectation, untested items. Update `notes/OPTIONS_TWEAKS_IMPLEMENTATION.md`, `docs/PORTING_BAG1.md`,
  `docs/XA_AUDIO_MAP.md` / `docs/ARCADE_TRACKS.md` where they describe the old US/JP swap, `CLAUDE.md`'s
  Options pointer, and `patches/manifest.json`.

## 9. Left for the user
- The two bar-end labels (currently empty by request).
- Confirm two readings made in this plan: old JP choices are reset to 100 / 100 rather than carried over; an
  arcade track's "25 %" is stored as a weight computed against its stage's other defaults.
- Whether 0 should mean "never" (this plan) or "almost never"; Smash Ultimate's own behaviour at 0 could not
  be confirmed from public sources.
