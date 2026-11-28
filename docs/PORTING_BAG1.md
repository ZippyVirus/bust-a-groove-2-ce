# Porting BAG1 characters, stages and songs into BAG2 CE

## Current port recipe (read this first; distilled from Kelly (1G) and Shorty (1G), 2026-11-09)

The sections below are history; this is the order that actually ran for a roster port with its own stage and two songs.

1. **Worktree**: own branch and worktree (`MULTI_LLM_WORKFLOW.md`); junction `BAG2_build` and `extracted` to the primary
   checkout; copy the git-ignored inputs (`tools/assets`, `tools/font_assets`, `dumpsxiso.exe`, `mkpsxiso.exe`).
   `tools/font_assets/ending_msgothic/atlas.png` is git-ignored: regenerate it with `python tools/ending_subtitles.py font`
   (deterministic). Convert `tools/options_menus/remap_policy.h` to LF and mark it assume-unchanged (timing receipt).
2. **Facts**: BAG1 id from the name table (USA 800594B8), template rows from the retail row tables 80056778 (overlay)
   / 80056850 (model) and CharAnimBlock (Fever), BAG1 per-id tables (actor scale 800558FC, winner voice 80054E3C, victim
   80054E78, name calls 80059B78). `tools/bag1_stage_research.py <STAGE>` for the stage inventory, field flow (it follows
   argument-borne stage objects now) and exe-call map.
3. **Assets**: `<port>_assets.py` + one-time `<port>_asset_export.py` (C under `decomp/<port>/assets`, round trip).
   The model-package limit is Heat's model row (340,816 B), not the template's row.
4. **Overlay**: decompile the whole BAG1 overlay, **including routines the executable calls directly by id** (Shorty's
   pigtail spring 801DC6F4 from 80031194, Kelly's 801DB5A0 from 80031100) and the targets of static `jalr` tables.
   For a template not used before, write a DEAD-range placement like `strike1_overlay.py` / `shorty1_overlay.py`.
   Three mistakes of 2026-11-09 that only the picture showed (2026-11-10): (a) **GTE command words**: read the `sf`
   bit (bit 19) of every COP2 command. SQR(0) 0x4AA00428 and GPF0 0x4B90003D do not shift by 12; treating them as the
   shifted forms made both hair springs' axes 64 times too short (pigtails and Kelly's hair collapsed to nothing).
   (b) **The actor frame a second actor is placed by** is the one the pose branch passes to the pose: BAG1 `+0x4388`
   (translation `+0x439C`) = BAG2 `+0x14A4` (`+0x14B8`), not `+0x14C4`. (c) **A companion has its own clip tables**
   (Actor_LoadCompanion 80030704), built by the same routines as the main actor's, so its node map must apply the BAG1
   clip aliases too: an aliased slot left empty divides by a 0 frame count in 8002AA5C once the executable repeats the
   dancer's clip requests on it (`break` 8002AB14, the game stops). Check a new overlay routine by looking at it move
   in both games, not by counting entries.
5. **Stage**: `<port>_stage.py` (Kelly's or Shorty's); assert every rewrite's old value. Install the lamp/lottery
   bonus callback (`stage_bonus_bridge.install(prefix, BASE)` as the update slot 80052F10) and add the stage's row to
   `test_stage_bonus_bridge.STAGES`.
6. **Songs**: `tools/xa_extend.py` puts both regions' songs into silent channels of one ending file; duration/level
   entries are Studio edits in `<port>_studio.song_edits()`. The file grows to 8 x (longest song's cutoff + 150 silent
   rows): a song must never end at the end of its file, because the track is only stopped at the duration entry (up
   to a second later) and the XA filter also passes the next file on the disc (`notes/shorty1_port/SONGS.md`).
7. **Registry**: `tools/bag1_ports.json` `ports` + `roster`, `stage_ring`, `pool_entries`; select stage entry with
   `counterpart`; named preview in row 212 (`select_variants.NAMED_PREVIEWS`). A stage with two or more songs (regional
   versions) gets a group in `tools/soundtrack_songs.json` (2026-11-18; replaces `stage.alt_track` / `alt_bit` and the
   TWEAKS SOUNDTRACK rows): see "Soundtrack variants" below.
8. **Gate**: `test_<port>_port`, `_overlay`, `_stage` in `check_port_compatibility.py`, entries in `test_port_identity`
   (template rows; twins such as 142/214 are reused by native ports, so exclude them from "untouched" checks) and
   `test_ported_end_shots`.
9. **Test build**: `<port>_studio.py --offline`, `ce_build.py build --experiment community --out BAG2_build/tests/<port>`.
   At integration the offline edits must come out of `edits.json` again before `--apply` (export canonical Studio
   first: the plan's old bytes are Studio's), and an import receipt the offline run rewrote (for example
   `decomp/options/sound_soundtrack_import.json`) must be the base's version, or its guard stops the apply
   (`notes/shorty1_port/integrate.py`). Data edits over words Studio lists as instructions go in as code.
   A new stage grows the ring, so `SelectCursors_Setup`'s RANDOM-slot `li` needs `ce_c.py build` with Studio open
   (integration): until then only `test_stage_ring_places_ports_before_random` fails. Any edit to a C receipt input
   (`decomp/options/readable/*.c`, comments included) also needs that re-import.
10. **Runtime**: own DuckStation copy and port; `notes/<port>/runtime/<port>_rt.py` (copied from `shorty_rt.py`).
    Play at least one whole CPU 100 match through Fever to the result with the frame counter watched
    (`notes/shorty1_port/runtime/feverend.py`): a forced-clip check of a rarely chosen move does not show what the
    game does afterwards.

Shared widescreen HUD rule (2026-11-02): retain the corrected sprite-to-quad
sampling in `tools/widescreen/resident.S` and the mandatory widescreen/Options
style tests in `ce_build.py`. Polygon UV edges are exclusive; v+h-1 loses the
bottom texel row of short score sprites and popup text. Use CE's in-game
widescreen setting with emulator 16:9 and emulator Widescreen Rendering OFF.
For global HUD changes verify both dancers' scores and RETRY/QUIT as well as
ordinary campaign loading. Evidence: `notes/widescreen_followup_20261102/HANDOFF.md`.

Widescreen packet ownership (2026-11-03): sprite-to-quad conversions must stay
inside the finished frame's 0x4B80-byte packet buffer. Game_Main has already
flipped g_FrameParity, so the draw hook owns parity^1. Accepting space in either
half let Kitty's ending at timer 11300 spill into the next frame; its writes
then made a GPU packet at 80086BC8 link to itself and DrawSync never finished.
Keep the two-buffer boundary regression in test_widescreen.py. The fallback
retains the native sprite when this frame has no room. Evidence and runtime
status: notes/gameplay_fixes_20261103/PROGRESS.md.

Shared action hints (2026-11-03): `tools/hud_hints.py` composes seven-row
letters from BAG2's native HUD character names into verified empty rows of the
existing shared HUD sheet. Keep native CLUTs and other texels byte-exact. Blue
hints use name CLUT row12; do not substitute the thin resident text font.
The `HUD_HINTS.json` receipt is hashed by the build wrapper, and the mandatory
port gate compares the built sheet against the reviewed art. Combo/freeze
centres at y146 directly below the timing bar; attack hints sit at y184 above
names (y198), while Dodge right-aligns above each fourth box.

Shared camera song-end wait (2026-11-03): hold when BeatAheadIndex exceeds
ChartTotalBeats, after the explicit Fever/result checks. The native section
clock advances four ticks early (8009A358..8009A39C), so both phase4-only and
actual-beat guards are late: the director can cache home while phase is still3
and the actual index equals the total. Hamm cold boot verifies the final pose
holds through that boundary and phase4, then native result events take over.
Do not change actor/audio waits. Mapped Frida/Hamm require guarded imports as
well as regenerated stage builds. See the per-port task handoff and PROGRESS.

This is the checklist distilled from the Frida (2026-10-16..20) and Hamm
(2026-10-22..24) ports. It lists every piece a port touches, where it lives,
how to verify it, and the mistakes that have already cost a rebuild. Per-port
history stays in `notes/FRIDA_PORT_RESEARCH.md`, `notes/FRIDA_ALT_COSTUME.md`
and `notes/HAMM_PORT.md`. Build and publication rules are in
`docs/BUILD_WORKFLOW.md`; Studio rules in `docs/GHIDRA_WORKFLOW.md`.

Shared opening Neutral (2026-11-05): zero-intro charts skip the native intro
judgment that queues logical clip0. The shared camera helper
`Bag1Stage_StartNeutral` queues it for both idle dancers before the first
fourth-beat judgment, through the existing animation flush. Keep its pending,
forced, physical-idle, Practice-side, first-bar and flow guards. Never write
actor anchors to start a dance. Mapped Frida/Hamm require guarded imports as
well as regenerated ports. Evidence: notes/opening_neutral_20261105/HANDOFF.md.

## 0. Ground rules

- **Disc size limit (user rule, 2026-11-27).** A port's songs, stage and assets must fit
  within the 71:00 data limit; check `data_headroom_sectors` in
  `BAG2_build/candidate/DISC_LAYOUT.json` before planning the port, and stop and ask the
  user when it does not fit. Never trim the burned end padding to make room
  (`docs/BUILD_WORKFLOW.md` "Disc size limit"). Register every port song as a
  soundtrack song (track map entry) so `disc_layout.play_files()` keeps its XA
  file in the inner, normal-play group; 80-minute CD-Rs are the primary target.
- **No BAG1 2D artwork (user rule, 2026-10-28).** Never take 2D artwork from
  the BAG1 discs for a port: no character-select or VS name text/labels and no
  portraits (BAG1 `P_*A1` children 0-2: the 162x80 portrait, the 120x18 name
  TIM, the 156x36 caption). Names are lettered with BAG2 glyphs or the Lettering
  Studio; portraits and select art come from the user or are left as an
  explicit placeholder that is reported. BAG1 3D data (models, their model
  textures, clips, stages, sounds, songs) is still the port's source.
  **Exception: the FIRST GROOVE 1P mode** (user rule, 2026-11-27). Its own BAG1-style
  character select (ported from BAG1 `SELECT.DBI`), its BAG1 VS screen and its BAG1 staff
  credits may reuse BAG1 2D art. The arcade-style blue name column is still lettered new with
  BAG2 glyphs (no source has it). Everywhere else (the BAG2 select, BAG2 VS screen, Dance View,
  ports in SECOND GROOVE / TENGOKU MIX) the rule above stands.
- **VS screen: BAG1-only characters use the Japanese-style name-only VS screen**
  (user rule, 2026-10-28): names, VS and NOW LOADING, no side portraits. A
  conditional Main Executable helper selects that route (`CE_VsPresentationMode`
  800483AC; `notes/port_regressions_20261024/HANDOFF.md`). Only the character's
  name is needed, lettered from BAG2 glyphs; no VS portrait art.
  **1st Groove versions of BAG2 characters keep the US VS screen** (user rule,
  2026-11-17): they show their BAG2 counterpart's VS portrait (inherited
  `LoadPortraits` rows). Mark such a port `"vs_screen": "portrait"` in its
  `native_ids` / `roster` record; `tools/vs_presentation.py` (installed at final
  link by `tools/roster.install`) reads ids 19..26 from a per-id byte table and
  roster records write their slot's byte. Frida, Hamm, Pinky, Gas-O and Burger
  Dog stay name-only; when either side is name-only, the whole screen is.
  Test: `tools/test_vs_presentation.py`.
  **"1st Groove" under the name on that US screen** (user request 2026-11-18,
  "like it is on the CSS"): `decomp/main_executable/c_build/vs_first_groove.c`
  (`tools/vs_first_groove.py`, final link) draws the select screen's 1st Groove
  texture (still in VRAM at (960,376) from the select screen) under every side
  with an id >= 19 in that name's palette and lifts the name to keep the label
  inside line 231; the names' centre lines are halfwords in the TimTable
  terminator records (800563C0 / 800564B0). A new 1st Groove port needs nothing
  for it. Its code sits in the retired Frida/Hamm VS and loader hooks (the
  helpers are compact native copies at 8003ACCC). Test:
  `tools/test_vs_first_groove.py`.

- **Code and assets are C (user rule, 2026-10-28).** Overlay routines are written in C
  and compiled per side at the base character's routine addresses
  (`decomp/pinky/overlay/pinky_overlay.c`, `tools/pinky_overlay.py`). Assets are C
  data compiled to exact bytes (`decomp/pinky/assets/`, `tools/c_assets.py`); the
  Python converters are only the one-time exporter and its byte-identity tests
  (`tools/test_pinky_c_assets.py`). Python remains glue: placing compiled bytes.
- **Native ids (Pinky = 21) copy a template character** for every per-character
  table (`native_tables.TEMPLATES`; Pinky's is Kelly, id 4) and override only
  what is hers (`OVERRIDES`: archive rows, winner voice, VS name). Archive rows
  cannot be appended (the directory's RAM copy is exactly 501 entries at
  8005E7F8); reuse byte-identical P2 model copies via `ROW_ALIASES`. New strings
  go in vacated table slots (`STRINGS`, checked by `install_strings`).
- **Builds started from Studio inherit Ghidra's `CPATH`** (its launch.bat
  classpath), which GCC reads as an include path; with `-Werror` every C
  generator fails. `ce_build.py` clears the compiler variables at start.

- Character-select labels must be rasterized from outlines at their resting
  draw resolution. Enlarging a 144x27 TIM into a 177x48 draw box loses detail.
  The Lettering Studio has general single-line (176x34) and two-line (177x48)
  presets plus distinct retail character-select and Options palettes. TIM row
  padding does not enlarge the draw record: 177 pixels needs 180 stored pixels.
  Burger Dog's native label is at 800B9DC0, with relocated setup/identity at
  800A8A00/800A8B00 inside the existing row-43 mapping. See
  `notes/lettering_native_20261025/HANDOFF.md`; preserve its guarded edits and
  the frozen initial generator baseline.

- This guide is the shared porting contract for Codex and Claude, required by
  both root instruction files. Reuse the shared helpers described below and
  include their regression tests for every new port. A new fix must update
  the shared implementation/checks and this guide, not only a private handoff.

- Every Studio port build now runs `tools/check_port_compatibility.py` from
  `ce_build.py` before writing its successful build receipt. Failure aborts
  the build. Results are recorded in candidate/PORT_COMPATIBILITY.json and its
  digest in BUILD.json. Register every new finished port in
  `tools/bag1_ports.json`; its camera table and song duration are then checked
  alongside existing ports. This is a static/integration gate, not evidence
  that a runtime animation or complete match passed. Do not bypass the gate.

- Original discs and `extracted/` are inputs only. Extract a disc with
  `dumpsxiso.exe -x extracted/<NAME> -s extracted/<NAME>.xml <bin>`. Present:
  `BAG1_USA` (SCUS_942.63) and `BAG1_JPN` (Bust A Move, SLPS_012.32).
- Assets (models, clips, textures, sound banks, XA audio, new archive rows)
  are built by Python generators. Code is a Studio program: a generator may
  create its *initial* bytes, but every later code fix is a guarded Ghidra edit
  (`patch_bytes` with old bytes, then save). Never regenerate a code baseline to
  get a fix in. If a generator's code output changes, the build stops; that is
  intended.
- Code changes need cold-boot runtime evidence in DuckStation. Static analysis
  and "it built" are not tests (see section 9).
- Ask which regional version the user wants for anything with language
  content (songs, voices, text). Hamm's song is the **Japanese** version by
  request; the USA chart and audio differ in length (section 5).

## 1. Identity: how an added character exists

**Update 2026-11-18: no port uses Heat's costume index any more.** Frida is
native id 19 and Hamm native id 20, costumes 0/1 (packed `13`/`33`, `14`/`34`),
by user request ("ensure that Hamm, and any other ported characters are not
using Heat's costume index"). Their rows come from their `native_ids` records
(`tools/bag1_ports.json`, `studio_rows: true`: the code rows stay Studio
components), and `tools/frida_hamm_ids.py` (final link, guarded) changes the
code that made or recognised the costumes: VS select fragments `8003FA1C` and
`8002DA6C` store id 20/19, the 1P commit (`select_commit_identity`,
`select_cursor.c`) the same, the CPU costume helper `800187E8` does retail's
`costume = 0` (route values 19/20 are the ids, the native mirror rule covers
them), Frida's SFX remap `8002D894`, stage `8002D9A8`/`80018830` and ending
model `80048538` test id 19, Hamm's added stage has identity 20, and the
prop-class table starts at id 19 (Hamm's burger). Dance View's Mode 1 takes
the stage from the id: its secret range fix (`native_tables.RANGE_FIXES`, Mode 1
80091CF0) now covers ids 12..20, so Frida and Hamm get host stage 0 (zero bytes
after 80052E14) and their stage hooks load their stage; without it id 20 loaded
stage 20 and stopped in the sound-bank loader (SystemError 'V'). The costume hooks listed
below (loader rows, Fever, VS portrait/name, HUD label, ending clamps, campaign
mirror exception) are left in place but never match; their values are the
registry rows. Heat v Frida/Hamm no longer flips Heat's costume, and Frida v
Frida / Hamm v Hamm mirror as native characters do. Gate:
`tools/test_frida_hamm_ids.py`. Record: `notes/hamm_frida_ids_20261118/HANDOFF.md`.
A new port takes a native id (if one is left) or a roster id, never a costume.

The rest of this section is the history (2026-10-24): BAG2's roster tables
were full, so a BAG1 character was **Heat's id 0 with an unused costume
number**. Every `[id]` table (commands, attack routine, node
map, overlay handlers, endings) stays valid through a cloned Heat overlay; only
`[costume][id]` tables and loader hooks need new rows.

| Character | Costumes (packed byte `costume<<5 | id`) until 2026-11-18 | Since 2026-11-18 | Select object | Stage slot | CPU route value |
|---|---|---|---|---|---|---|
| Frida | 2 / 3 (`40` / `60`) | id 19 (`13` / `33`) | 18 | 13 | 19 |
| Hamm  | 4 / 5 (`80` / `A0`) | id 20 (`14` / `34`) | 19 | 14 | 20 |

Every resident check must test the exact costume range. Pitfall found
2026-10-24: the CPU-Frida mirror helper treated any human costume >= 2 as
Frida, so a human Hamm made CPU Frida load costume 5 (Hamm's alternate).
`andi 0xdf` style tests (ignore costume bit 0) are fine for "is this Hamm".

Places that must learn a new character (search for the Frida/Hamm versions):

1. Select fixup (Main Executable `8003FA1C` Hamm, `8002DA6C` Frida): object id
   -> id 0, costume = base + native choice (`FB58 & 1`). Do not overwrite the
   choice with a constant; that silently loses the alternate costume.
2. Loader hooks for texture/code rows (P1 `80033FB8`, P2 `800340E0`) and model
   rows (P1 `800342B0`, P2 `800343F4`), one row per costume when the costumes
   differ.
3. Fever entry hook (`8003147C`), VS portrait/name helpers (`8004A940..`), HUD
   label record (`8004A9F8`).
4. CPU opponent: route value in the remap helpers (`800187B0`, `800187CC`) and
   the mirror-costume helper (`800187E8` -> `8004819C` -> `800449EC`).
5. Debug Stage Select (C: `SelectState_ExitFade` in
   `decomp/character_select/readable/character_select/select_flow.c`): stage
   marker -> route value. Forgetting this made stage 14 fight Chichi & Sally
   (route 14).
6. Select tables (C: `select_extension_tables.c`): grid, icon, label, colour,
   **profile** (`{sex, age, height, weight_x10, B, W, H}`).
7. Ending (`notes/hamm_port/ending_secret_fix.py`): added characters use the
   hidden-character credits-only ending. "id 0 with costume >= 2" maps to id 12
   for the script table (Stage Play `80092554`), the per-frame effects table
   (exe `8002EC78`, else Heat's fire/smoke draw) and the subtitle bank
   (`800926A4`). Ending-mode tables indexed `[costume][id]` have only two costume
   rows: host texture/code `80056808`, host model `800568E0` (clamped to the
   costume's low bit) and P1 ending model `80056910` (the P1 model hook loads
   the dance package). Reading past them hung the ending at load.
8. Dance View (game type 4): selectable only with a "cleared" save flag for the
   18 native ids; added characters are ORed in (`select_grid.c`). There is no
   P2 (`8008A319 = FF`) and the stage comes from id 0, so the stage-hook call
   `800341C0` lends P1's identity to P2 during the stage load, and the song
   routes accept Dance View's track request stage + 16 as well as 0
   (`notes/hamm_port/dance_view_fix.py`).
9. Practice (game type 3) needs nothing extra, but test it: it uses the normal
   loaders and the added stages. Its bars need not start on a multiple of 4, so
   input harnesses must time the final button from `g_BarBeat` (`8005FB74`)
   (`notes/hamm_port/fix_20261024/hamm_input.py --bar`).

## 2. Archive rows

The executable copies a fixed 501-entry TOC, so new data reuses rows that are
byte-identical to another row. Before reusing a row, point every executable
reference at its twin (Main Executable tables `80056850` and `8003B8BC` for
model rows; `80056704` for animation rows). `build_hamm.py` asserts the
identity in `hamm_assets.ALIASES`. Used so far: 34, 36-50 (copies of 33),
130/132/134/136/138 (P2 copies of 129/131/133/135/137).

Size limits: a model package (model + clips + prop) must not exceed Heat's
model row (340,816 B), which is the runtime buffer. Hamm's packages are about
308 KB.

## 3. Character assets (`tools/hamm_assets.py` is the reference)

| BAG1 file | Contents | BAG2 use |
|---|---|---|
| `PLAYER1E/P_xxx_A1.DFS` | UI TIMs, DBI overlay, 2 model TIMs, SFX bank, name bank | texture/code rows (P1 and P2 copies) |
| `PLAYER2/P_xxx_A2.DFS` | model, 84 clips, **prop model** (child 2, if any) | model row: `dfs([model, clips, prop])` |
| `PLAYER3E/P_xxx_A3.DFS` | second-costume textures | costume-2 texture rows |
| `PLAYER4/P_xxx_A4.DFS` | second-costume model (when it differs) | costume-2 model row |

A/B in the file name is the **player side**, not the costume. Compare every
child between costumes before deciding what to duplicate: Frida's second
costume changes one TIM; Hamm's changes one TIM **and** the model geometry.

- Models: `tools/bag1conv.py` (24 -> 32 primitive lists). Check
  `parse_model(m)[2] == len(m)`.
- Clips: map by role (`build_frida_model.ROLE`/`SLOT`); BAG2 indices 84-100
  are used (idle 89), so alias rather than leave empty clips.
- Clip events: type 2 sounds need the character's own unique SFX id range
  (`2Exx` Frida, `2Fxx` Hamm since 2026-11-24; they were `1Cxx` / `1Dxx`), because
  BAG2 resolves the first matching id in load order (one flat table,
  `decomp/main_executable/readable/sfx_lookup.c`). The whole native range
  0x1000..0x21FF is off limits: see "Shared Fever block" below. Type 0x10 events call the attack routine with
  `(char, event value, duration)`; keep every value the BAG1 attack uses
  (Hamm: 1 = take burger, 2 = throw).
- TIM placement: header positions are replaced at load by the character
  records; Heat's P1 CLUTs start at (960,0), P2 at (960,16). A CLUT taller than
  16 rows would collide.
- Prop models: BAG2's loader (`FUN_80030A4C`) loads child 2 of the model
  package for ids 3,4,5,8-12,14,16 (one object) and 7,15 (two) into
  `80060E20` (P1) / `80060E28` (P2). Heat's id 0 is not in the list; the hook
  at `80031104` adds "id 0 with costume >= 4". BAG1 used `80069380/88`.

### VERSUS announcer lines: name calls and the winner call (shared, 2026-11-24)

User report: "Hamm's 2 player voice when winning does not play. Ensure all BAG1 character ports have their 2nd
player announcer lines from the first game." "2 player" is VERSUS (game type 2). BAG2 speaks three per-character
lines there, each through `Sfx_PlayInSlot` (Main 8002D050), which plays the FIRST `g_SfxTable` entry with the id
(tables of every open bank, in open order; readable C `decomp/main_executable/readable/sfx_lookup.c`):

- **Intro name calls** (Scene_LoadStep 80034DEC..80034F4C): P1's `LoadNameVoice[id][0]`, "vs" 0x3130, P2's
  `LoadNameVoice[id][1]`. BAG2 keeps them apart by side: a P1 overlay row's name SEDT holds only 0x3n00 (+ 0x3130), a
  P2 row's only 0x3n01. Ports keep that: `build_frida_model.name_bank(row's SEDT, NAME_VOICE + side, BAG1 bank,
  BAG1 80059B78[id][side])` swaps in BAG1's P1 take in P1 rows and BAG1's P2 take in P2 rows. All 12 ports + Pinky
  were already right (Hiro (1G) uses the JPN disc's takes, by user rule).
- **Winner call** (Game Flow `MatchEnd_DecideWinner` step 3, VERSUS only,
  `decomp/game_flow/readable/game_flow/match_end_vs_practice.c`): `Sfx_PlayInSlot(14, WinnerVoiceId[winner's id])`,
  then "wins" 0x100. The id must be in the winner's own character SFX bank. BAG1's is table 80054E3C[bag1 id]
  (Hamm 0x1307, Frida 0x1104), renumbered with the bank. **Frida and Hamm had kept Heat's 0x1007** (registry
  `winner_voice` was optional, default the template's), which is in neither bank: their VS win call was silent on
  either side. Frida's remap (Main 8002D868, 0x1000..0x1007 -> +0xC00) only runs when `g_SfxSide` is set (clip
  events), and the winner call runs with 0. Fixed: `winner_voice` 0x2E07 (Frida) / 0x2F07 (Hamm, after the bank moves
  below); the registry field is now required (`native_tables.character_overrides` raises without it).
- **Gate**: `tools/test_port_voices.py` (in `check_port_compatibility.py`) checks, for every gated port and Pinky,
  both sides and both costumes, that the winner id and the side's name-call id resolve in that side's overlay row to
  BAG1's own sample (USA or JPN disc), and that P1 rows hold no 0x3n01 / P2 rows no 0x3n00. A new port gets this for
  free once it is in `bag1_ports.json` `ports`.
- **Shared Fever block (user report "Hamm's sfx plays over and over again when he got a fever time", 2026-11-24)**:
  `CharAnimBlock[id][1]` is the second Fever child, rows 33..50 (one near-identical copy per native). Its routines,
  danced when both dancers are in Fever (`g_FeverMode` 2: both above the threshold within 1000 points), carry sound
  events naming EVERY native's 0xNN00 / 0xNN01 (Columbo 0x1C04 / 0x1C05) on the same frame; only the dancer whose bank
  holds an id is heard. Hamm's bank was 0x1Dxx (= Sushi Boy's) and Frida's 0x1Cxx (= Columbo's), so Hamm's 0x1D00 /
  0x1D01 played 25 / 33 times in one Fever (runtime trace: Sfx_Play from the clip-event player, return 8002AE68, both
  sides; 1,025 calls, nearly all misses). The same overlap made the earlier-opened bank answer both characters' ids
  against Sushi Boy / Columbo. Fix: Hamm 0x2Fxx (`hamm_assets.HAMM_SFX`, burger `SFX_LAND` 0x2F06), Frida 0x2Exx
  (`FRIDA_SFX`, `frida_fx.SFX` 0x2E06, Main 8002D868 remap +0x1E00), the three code immediates as Studio edits in
  `patches/ghidra/edits.json` (9 bytes; canonical Studio import pending). No bank or code used 0x2E / 0x2F.
  Rule (gate `test_port_sfx_ids_are_their_own`): a port's SFX ids lie outside 0x1000..0x21FF and belong to no other
  character. Ports therefore play no step sound in the shared routines (natives hear their own); not changed.

### VS portraits, win poses and the paused countdown (shared, 2026-11-25)

User reports (VERSUS, Hiro (1G) P1 v Robo-Z (1G) P2): "robo z first groove has their versus sprite facing the wrong
direction (right) ... as well, when hiro 1g won, he did not play his victory animation, only his idle shuffle"; and
"when pausing on 1st groove stage (right at the beginning), the ready, go text still appear over the pause menu".

- **VS portrait of a slot on Robo-Z Gold's / Capoeira's rows.** Most characters' P1 and P2 portrait rows hold the
  same art and the VS screen draws P2 mirrored. Bi-O (P2 row 52), Capoeira (54) and Robo-Z Gold (78) have their own
  left-facing P2 art, which Scene_LoadStep draws as is when the P2 packed id is 9..11 (80033AE8); Robo-Z Gold also
  gets extra sprites (load 800333D0 / 8003343C for ids 11 / 13, draw 80033600 / 800339EC for id 11). A roster slot
  fails every id test, so Robo-Z (1G) and Capoeira (1G) as P2 had their art mirrored back to facing right.
  `tools/vs_presentation.py install_portrait_rows` (link time) makes all seven tests ask which row the side loaded:
  the nops after the CE row helpers save it in RESERVED `VsPortraitRows` (P1 the row, P2 row >> 1, distinct mod 32 for
  every P2 row, so the 6-word mirror test is a mask test: lui/lhu/lui/ori/sllv/bgez). The draw's Sushi Boy tests
  (800336FC / 80033A60) stay retail: no port uses his rows. Readable outline:
  `decomp/main_executable/readable/vs_portraits.c`. Lesson: a template's art can carry id tests anywhere its screen
  is drawn; check every `li`/range compare against the template ids, not just tables.
- **Win poses.** Logical 140 + rand() % WinPoseCount[id] = physical 94..; the shared policy fills only 94..96 with BAG1
  victories (`bag1_animation_policy.WIN_SLOTS`). A port inherited its template's count; BAG2 Hiro has 4, so Hiro (1G)
  could reach 97, which the frozen role map fills with BAG1 clip 0 (his basic step). `native_tables.character_overrides`
  now writes WIN_POSES (3) for every port; gate `test_end_pose_count.test_ports_win_poses_are_their_bag1_victories`.
- **READY/GO under the pause menu.** The BAG1 banners are drawn by the stage callback (`camera.c` ->
  Bag1Stage_ReadyGoDraw), which keeps running while `g_PauseActive` (8005FC07) is set; retail draws them from
  Match_UpdateFrame, which then only runs Pause_UpdateMenu. `camera.c` skips the draw while paused. The menu has no
  continue (RETRY / QUIT), so there is no mid-countdown resume. The check is in camera.c, not the helper: Hamm's helper
  copy (801DBBF8) has 4 bytes of room. Frida's and Hamm's camera copies are Studio code: updated offline in
  `patches/ghidra/edits.json` (ce_c compile + `notes/arcade_songs_20261118/c_import_offline.py`, Hamm's block like
  `tools/hamm_camera_import.py`); canonical Studio import pending.

## 4. Character code (overlay clone of Heat)

All ported BAG1 dancers (Heat costumes >= 2 and native ids >= 19) share a resident
movement policy in `tools/bag1_movement.py`, BAG1's own (2026-10-29, replaces the
2026-10-24 "anchor never moves" policy, which snapped dancers back to spawn at every clip
change after a travelling finisher):
- clip change: every dancer runs BAG2's rebase 8002A7DC, which folds the clip's
  end-of-clip root motion into the anchor exactly as BAG1 80031574 does (BAG1 also
  rescales Z by scaleZ/scaleX while a squash effect is active; not reproduced);
- distance limit: ported dancers take `Bag1Actor_SoftClamp`
  (`decomp/main_executable/readable/bag1_soft_clamp.c`, installed at 800403E0 by the final
  link) instead of BAG2's hard clamp 8002A858: outside radius 480 (at actor scale 132,
  scaled by +1514/132) of spawn +1524/+152C, anchor -= offset >> 5 per update (BAG1
  8003161C). BAG2's clamp is hard (440) and on BAG1-framed stages centred on the unframed
  spawn (ctrl+0x28 stays at +-520), which is why ported dancers drifted when it ran.
- Natives keep both native paths on native stages. On a BAG1-framed stage every dancer takes the
  soft clamp (2026-11-02, user report that BAG2 dancers stood too close): the start itself was right,
  +-784 as BAG1's 80030990/800309AC, but BAG2's clamp stayed centred on +-520, so outward steps ratcheted
  the anchor inward (Heat vs Comet: 950 apart by beat20). The guard now compares the installed camera
  call at80013E18 with the native call. Spawn and scripted origin can differ on native endings:
  Kitty's ending moves origin to(0,80,-4550) while spawn stays(-672,0,0), and the former spawn/origin
  heuristic incorrectly pulled her back toward spawn. The guard still fits its64 bytes: the native
  stack step moved into the entry jump delay, and the guard branch saves RA before entering either
  path. Preserve both delay slots. Guards: `tools/test_movement_stage_guard.py`,
  `test_ported_end_shots.StartPositions` and the shipped-entry test below.
Guard: `test_ported_stage_guards.test_ported_dancers_use_bag1_soft_clamp` (runs the shipped
clamp entry). Runtime (Hamm, CPU 90): no position jump at 57 clip changes (max 230 per
0.23 s sample vs 423 within clips), max 584 from spawn; anchor -795..9 (was -1283..-66).

The clamp guard occupies 8002DA20..8002DA5F (it grew into the retired anchor guard), the retired icon-only map table (the retired
anchor guard 8002DA08..8002DA1F is zeroed).
The map must continue using the complete native table at 800569FC, and the
active select helper at 8002DA6C must remain intact. Never regenerate the old
Frida runtime/map layout over these live Studio edits.

`build_frida_model.code()` rewrites Heat's node map (+0x2DE0), hand handler
(+0x2FDC), init (+0x3C80) and post-draw hook (+0x3B88). Free space inside the
clone, proven unreferenced: Heat's projectile block +0x18C..+0x9C4 (2104 B)
and the rest of his hand handler +0x307C..+0x38D4 (2136 B). Attack routine
entry: wrapper at +0x38D4 (exe table `80056674`).

Large ports go in C: `decomp/hamm/hamm_burger.c` compiled by
`tools/hamm_burger.py` (PSn00bSDK GCC, `-march=r3000 -G0 -fno-pic`,
`-fno-zero-initialized-in-bss` so state lives inside the overlay image, which
reloads each match). The script splits functions between the two free blocks,
rejects load-delay hazards and patches every program that shares the overlay
(P1, P2 and each costume's copies) with the same bytes.

Interpret BAG1 values in their actual runtime branch before porting them.
Correction, 2026-10-26: Hamm's recovery depth `0x18` IS thin. BAG1 loader
800307AC starts divisor s1 at 1 (800307F8); only stage 11's special branch
sets it to 8 (80030908). Ordinary actors therefore use the table at 800558FC,
roughly 128, through 80030A20/30 and 800321A0..B4. The previous claim that 24
was ordinary depth misread that branch and removed the thin recovery pose.
Hamm now uses a proportional 24/128 depth. The first hit regrows to the
actor's base; later hits retain the thin depth through the rest of the match,
as BAG1 case 4 and native Shorty do. The next match/replay resets the scales
through Actor_BindData. Both actor slots receive the effect.

Result animation policy lives in `tools/bag1_animation_policy.py`: logical
140..142 maps to physical 94..96, and 150..152 to 98..100. Populate ALL of
these with the port's own BAG1 result clips, rather than just 94 and 99.
Keep the frozen ROLE/SLOT alias ABI; substitute asset bytes at existing
physical slots. Hamm uses Frida's neutral, root-normalized Kitty-N donor
for the remaining BAG2-only reactions, removing Heat's borrowed gestures.
All eight imported character overlays also retire the unreachable Heat
post-draw tail at +3B90..+3C7F after their unconditional replacement jump.
The import audit requires these bytes to match the frozen baseline and
rejects outside branches/pointers into the body before clearing it. Keep
init at +3C80 and the replacement entry at +3B88. This also prevents the
relinker's analysis from following dead Heat calls into reused code space.
Future ports must explicitly use this shared result policy and audit donor
clips, overlay callbacks, SFX, Fever, endings, HUD and loading identities.
The mandatory gate checks candidate result bytes and all four Hamm attack
overlays. Runtime evidence and limitations: notes/port_cleanup_20261026/HANDOFF.md.

Hamm's large select portrait is now the original BAG1 SELECT_E.BPE child 10,
converted to the established 152x240 slot as guarded data edits at 800AD800.
`hamm_assets.select_art()` intentionally retains the frozen Heat baseline;
`reviewed_select_art()` supplies the exact expected final art for the gate.
Do not regenerate the baseline to apply this portrait. Frida's supplied art
remains intact. The five complete word images are preserved under
`tools/assets/supplied_words/`; their reviewed native TIMs replace the four
Options headings and Burger Dog label through Studio. Options title text is
Tweaks, Debug, Soundtrack and Rivals. Keep final-resolution masks and the
existing native palette, height and outline-weight checks when importing art.

Options popup compatibility (2026-10-27): the Soundtrack and Rivals dropdowns
share the native opening routine via CE Options Menus. Preserve its pre-panel
draw order, opening input/text gate and Soundtrack's shared 28-pixel row offset
for labels, values, cursor and popup. Do not restore a full-size frame hook
when adding song choices. Studio import and regression evidence are recorded
in `notes/options_popup_20261027/HANDOFF.md`.

Controller Remapping and campaign backup (2026-10-28): preserve the new C menu
and its reserved texture slot when adding Tweaks rows. Options and Character
Select reuse addresses, so relink edges must respect their overlay ownership.
When remapping's compiled entries move, re-import the existing CPU LEVEL wrapper
and then WIDESCREEN's menu wrapper under the Studio lock. Preserve their guarded
allocations and chain; the mandatory port gate checks that CPU LEVEL remains
reachable. The shared `remap_policy.h` defines the zero-profile L1/R2 Dodge
default, including Easy mode, while explicit nonzero saved mappings keep their
meaning. Gameplay hints show one binding per action, preferring R1 Attack and
R2 Dodge, then another effective mapping if the preferred one is remapped.
The old autosave shim's delay-slot instruction overlaps the first halfword of
the campaign backup at 8002EF8A. `native_tables.CampaignRoutePristine` relocates
the verified 4x17 bytes to 8004F41C; never restore that halfword over the autosave
instruction or remove Studio edits to repair a Route A loading failure. Both
the resident reset and Character Pool readers must use the relocated backup.
Runtime evidence and limitations: `notes/controller_remapping_20261028/HANDOFF.md`.

Rivals roster and expanded saves (2026-10-28): the pool uses the same unlock
mask as ordinary character select. Resolve select objects 18/19/20/22 to
campaign ids 19/20/21/20, respectively; Burger Dog follows normal select's Hamm
identity. Reserve objects 21/23. The native BaseCharacter entries 12..17 define
clone pairs; do not infer pairs from port template ids. Repeat Rivals occupies
tweak bit 5. Pool schema 3 stores Pander and the added roster flags in expanded
save byte +91 without replacing either controller profile. Obtain an opaque
save base through the separate `pool_block` call before using expanded offsets
+45/+46/+47/+91. Combining old-layout field constants with that base can make
the linker miss the +10 field shift. Run `tools/test_rival_pool.py` against the
final candidate, as well as the mandatory compatibility gate. Handoff and
cold-boot evidence: `notes/rivals_roster_20261028/HANDOFF.md`.
Character Pool exit does not save the game (2026-10-28 user request). Keep
edits active in RAM and return to Rivals; use native Options > SAVE DATA for
persistence. Regression evidence: `notes/rivals_roster_20261028/no_exit_save/HANDOFF.md`.

Hamm campaign-map icon (2026-10-28): route value 20 uses hamburger record 19
in the complete 20-record map table at Main 80048410. Records 0..18 retain
the native icons, Frida and all five connectors. Both map branches must use
the same table and matching height pointer (34704/34868 and 349F4/34BB0).
The shared sheet now uploads at (960,176), growing upward by 24 rows; the C
upload wrapper retains its virtual V origin 200 and native child-index return.
The extra image rows contain exact copies of the CLUT at y197..199, because
the image upload follows the palette upload. Preserve those rows and the
original image payload. `tools/campaign_icons.py` imports C through guarded
Studio edits and packs C bitmap data into all copies of this shared sheet.
Do not restore the old helper that sent every added rival except Frida to '?'.
Evidence and loading checks: `notes/hamm_vs_icon_20261028/HANDOFF.md`.

BAG1 -> BAG2 structure map (character struct):

| Field | BAG1 | BAG2 |
|---|---|---|
| id / side / costume | +2 / +3 / +4 | +4 / +5 / +6 |
| nodes | inline at +0x14, stride 0x100 | `*(+0x28)`, stride 0xB0 |
| node child / sibling | +0xE8 / +0xE4 | +0x98 / +0x94 (world matrix +0x2C in both) |
| position x / z | +0x36F4 / +0x36FC | +0x810 / +0x818 |
| clip index | +0x43F0 | +0x154C |
| Y squash (draw if < 0x1000) | +0x43E8 | +0x1544 |
| current / base scale xyz | +0x43A8 / +0x43B8 | +0x14E4 / +0x1514 |
| stage matrix for drawing | — | +0x14C4 (compose with `8005E4D0`) |

Globals: character pointers `80069390` -> `80060E30` (+side*8, second object
+4); frame step `800774E8` -> `8006EE8C`; pause `800674A4` -> `8005E7C4`;
sin table `80051B74` -> `8004F800`. Attack judgement: BAG1's per-side record
`80068758` has no BAG2 twin; use MatchSide `8005FC18 + side*0x32`
(`attack_state +0x2C`, `hit_flag_a +0x2D`, `recover_bars +0x22`), documented
in `decomp/game_flow/readable/bag2_game_flow_types.h`.

Function map: `notes/frida_port_research/overlays/funcmap_BAG1_BAG2.csv`.
Check ambiguous matches by instruction similarity, not the first 32 bytes:
BAG1 `RotMatrix 8004BCEC` is BAG2 `800465CC` (both start like `8004633C`).

### BAG1 world lengths and the victim effect (Pinky, 2026-10-28)

- BAG1 effect code is sized for the character's BAG1 actor scale (table `800558FC[BAG1 id]`,
  Pinky 131). BAG2 draws the character at its base scale `+0x1514` (template's native value, e.g.
  85, or 132 after BAG1-stage framing). Lengths read from her node matrices already carry the
  scale; BAG1 world constants (sprite/card size, heights, speeds, gravity, offsets) must be
  converted by `base / BAG1 scale` (see `bag1_len` in `decomp/pinky/overlay/pinky_tarot.c`).
- The effect on the victim of a landed attack is exe-side, not overlay-side:
  `FUN_80019AE0(victim, HitReactionClip[attacker][1])`. Values: 1 chicks/stars, 2 pink hearts,
  3 green skulls (unused by natives), 10-0x13/0x15 others. A port inherits its template's value;
  set the BAG1-appropriate one in `native_tables.OVERRIDES['HitReactionClip']`.

### Donor clips follow the donor's floor contact (all ports, 2026-11-14)

- User report: Capoeira (1G) floated in his miss animation, "a consistent issue among these ports". Cause
  (Confirmed offline with `tools/clip_ground.py`, which poses clips as the game does): donor clips (BAG2
  animations in roles BAG1 has no clip for, `build_frida_model.DONOR_FILL`: the reactions after a miss
  67/76/79/80, hit reactions 91-93, the clips around the win screen) only had their root scaled by the
  standing hip ratio. On a BAG1 skeleton with other leg proportions their lowest vertex missed the floor:
  Capoeira +3,600 model units in every donor clip (about 14 % of the hip height), Frida/Shorty/Strike/Heat
  (BAG1) +400..+2,000 in some, Burger Dog/Hamm/Kitty-N/Kelly sinking by up to 7,000 in others.
- Fix (NEW CE, asset side): `donor_clip(clip, scale, ground)` with `ground = f.ground_rigs(<BAG1 model>,
  own[0], '<BAG1 code>', <donor row>)` corrects root Y per key so the port's lowest posed vertex stands as
  far above its own floor (median lowest vertex of its basic step, clip 0) as the donor's does above the
  donor's, scaled. Jumps, drop-ins and lying poses keep their height; contacts land. Only root 0's subtree
  counts (a second root can hold a static mesh). Track maps: `bag1_maps.json` (port) and the donor's own
  overlay (`bag2ovlmap`).
- **Every new port's `clip_block` must pass `ground`**: `tools/test_port_floor_contact.py` (in the gate)
  finds every `*_assets.py` that calls `donor_clip` and fails unless it calls `ground_rigs` and every key of
  every donor slot is within 64 model units of the donor's contact.

### Floor offset at bind (Burger Dog, 2026-11-07)

- BAG1's bind (SCUS_942.63 800309D0..80030A04) gives three characters a vertical bind offset in its
  {x, y, z} bind position: BAG1 id 12 (Columbo) -64, id 13 (Burger Dog) -80, id 5 +56; every other
  id 0. BAG2's Actor_BindData does the same for its secrets from `80052C9C[id - 12]` (negative lowers
  the dancer). A port that drops it floats or sinks by that much: Burger Dog stood about 80 units
  above Hamm's floor until 2026-11-07. Check this table for every new BAG1 port.
- Roster characters: set `bag1_draw_offset` (BAG1 units) in the record; `tools/roster.py
  draw_offset_hook` widens Actor_BindData's lookup to ids 12..26 (signed bytes x 4 in the vacated
  CharDrawParam slot 80052C7C) and every record writes its slot's byte (value x 85/128). On a
  BAG1-framed stage the shared actor-scale helper scales it by 132/85 like any spawn Y. Native ids
  19..24 have no BAG1 offset and read 0. Evidence: `notes/bdog_port/FLOAT_FIX.md`,
  `decomp/main_executable/readable/actor_floor_offset.c`.
- Diagnose a float with `notes/bdog_port/runtime/float/` (pose math: root height plus lowest posed
  vertex per clip; runtime: write the actor's +0x14BC Y and compare feet to the shadow).

### Attack effects are always implemented and gated (Gas-O, 2026-10-29)

- Every port implements its BAG1 attack effect (overlay side) **and** its BAG1 victim reaction
  (exe side). The reaction is not only the `[1]` effect byte: `HitReactionClip[attacker][0]` is
  the victim's **state** (BAG2 80028150: 200..204 -> clips 85..93 via 80052C5C/64; 100..199 ->
  80052BF8 + state - 100, e.g. 0x6A -> the still stance 71, 0x6C -> 70). BAG1 picks it from table
  `80054E78[BAG1 id]`, except Gas-O (80022564: his own state 0x7B, no effect call).
- **Look at the reaction in BAG1 before choosing it** (user rule, 2026-10-30): a guessed "nearest"
  state shipped twice for Gas-O (Bi-O's 202 crumpled the victim; 0x6A, a frozen still stance, was
  not BAG1's either). BAG1's 0x7B plays clip 70, a static choking pose (arm over the head, hand at
  the mouth) that every BAG1 clip set carries and no BAG2 clip resembles. Seen and logged with
  `notes/gaso_port/runtime/bag1_jar/bag1_jar_watch.py` (BAG1 2P match, P2 idle; BAG1's attack is
  the Triangle command, evaluated once per bar at the downbeat, so the script frame-steps to it).
- When BAG2 has no such clip, the attacker's overlay can lend one: Gas-O's `pose_lend`
  (`decomp/gaso/overlay/gaso_attack.c`) points the victim's clip slot 70 (+0x824/+0x828/+0x82C
  tables, built per actor at 80030B20) at a copy of BAG1's clip 70 with the victim's own root,
  from his attack event until the victim leaves the pose, and state 0x6C plays that slot (a
  pre-song stance, never requested mid-song). BAG1 and BAG2 clips share their format and joint
  numbering (tools/bag2anim.py); the decoder caches by clip pointer, so a swapped pointer is
  decoded afresh. Lend before the exe requests the state: the request sizes the playback by the
  slot's frame count.
- Hold and release like BAG1: BAG1 frees the victim on the frame its knock-down timer runs out;
  BAG2 frees it a bar after recover_bars reaches 0, so an effect that marks the trap (the jar)
  should end when the victim leaves the reaction clip, not at recover_bars 0.
- Gate: `tools/bag1_ports.json` `attack` per port: `effect`, `bag1_victim` (checked against the
  BAG1 executable) and `victim` (checked against the built, relinked HitReactionClip row of the
  port's char_id; 0 for costume ports); optional `bag1_victim_clip` / `victim_clip`: the clip each
  game's victim state plays, checked in both executables. `check_port_compatibility.check_attacks`
  fails the build when the declaration is missing or either side drifts. New ports must add it.
- Runtime: land the attack on a native victim and log the victim's clip/frame/hips per frame
  (`notes/gaso_port/runtime/jar_check.py`), with screenshots next to BAG1's.

### Native attacks that index tables by the victim's id (Tsutomu, 2026-11-13)

- A native overlay may read per-victim data with `lbu x,4(victim)` into a table sized for ids 0..17. Ports (19..24)
  and roster slots (25/26) then read past it. Tsutomu's attack camera did (`Tsutomu_Framing`, h = -32768 / 0 for
  slots: his attack was off screen against every port). Fixed by `tools/victim_framing.py`: added ids use their
  BaseCharacter template's row. A scan of all native character overlays found no other such table.
- New native-side code that needs a port's "body" should use BaseCharacter[id] (template for ids >= 18; roster
  records write the slots' rows). Test a native attacker against a port, not only a port's attack on a native.
- Per-id count tables used as divisors must not be 0 for a port's id (2026-11-22). `g_EndPoseCount` (exe 80052B48,
  u8[20], not relocated by `tools/native_tables.py`) held 0 for ids 18/19: Frida's end-of-section pose
  (`match_judge.c end_pose`, on a two-bar move or a perfect final command at a section end) divided by 0, the pool
  (built without zero-division traps) gave a garbage clip, and the game stopped in the clip routine 8002AA5C. Fixed
  by Frida's own entry (`tools/frida_hamm_ids.py` edit 7) and a guard in `end_pose`. A new native id below 20 needs
  its entry; ids 20+ read the old WinPoseCount bytes after it (3). Watch a side's `SideAnim.next_clip` with a write
  watchpoint (`notes/combat_rebalance_20261117/runtime/clip_watch.py`) to find who requests an impossible clip.

### Parry reflect: a countered attack comes back (shared, 2026-11-12)

- BAG2 can counter an attack; BAG1 could not. The executable scores it (Game Flow D6c: the
  launcher's `attack_state` +0x2C becomes 2, `attack_power` +0x26 grows, the parrier plays clip
  0xAC and effect 0x15), but the reflected projectile is drawn by the **attacker's own overlay**.
  Native BAG2 effects (Heat P1 `Heat_CheckArrival` 801CC860, decompiled in
  `decomp/heat/readable/heat_attack_result.c`) read the result on the `g_JudgeTick` (8005FBC8)
  frame: target's `hit_flag_a` +0x2D == 1 -> hit; else own `attack_state` == 2 -> swap source and
  target (`Heat_SwapPair` 801CC590) and relaunch (`Heat_Relaunch` 801CC7A4: hidden for
  `timer_0x24 / 5 * 3`, then flies `timer_0x24 / 5`, arriving just before the next judgement);
  else dodged. Every native character overlay has exactly one such test. BAG1 effect code has
  none, so until 2026-11-12 a parried ported attack simply vanished (or, for Hamm / Burger Dog /
  Gas-O, which read `attack_state != 1`, played as a dodge).
- Every port uses `decomp/ports/port_reflect.h` (NEW CE): `port_pair_arm` at the attack event,
  `port_result` exactly once per frame from the per-frame hook (an edge latch on `g_JudgeTick`),
  every travelling/impact stage aimed at the pair's target side (never `c[CHAR_SIDE] ^ 1`), and on
  `PORT_REFLECT` a replay from the new source arriving `port_reflect_arrive()` frames later. Link
  `g_match_side` and `g_judge_tick` as resident symbols (`pinky_overlay.REFLECT_GLOBALS`) so the
  relink moves them. A re-counter swaps again; the reflect replays each time.
- How each port comes back (pick what fits the effect's shape; arrive at the native time):
  Hamm / Burger Dog: the parrier knocks the burger up and it drops onto the attacker, who is
  squashed on a reflected hit (`squash`/`thin_depth`/`inflate` follow the target). Gas-O: the jar
  drops onto Gas-O and `pose_lend` lends the BAG1 choke pose to **him** (a reflected hit plays
  `HitReactionClip[22][0]` = 0x6C on the original attacker). Heat (1G): the column burns at the
  parrier's feet and comes down on Heat. Strike (1G): a return tracer from the parrier's chest
  with impact sparks on Strike. Kelly (1G) and Frida: hidden for the native wait, then the
  sparkles / the wolf fly back in the native flight time. Pinky: a card dealt at the parrier's
  head is thrown back. Shorty (1G): a candy wave rains on Shorty.
- Space: Gas-O's effect block was full; `gaso_overlay.EXTRA_TEXT` links `pose_watch` and
  `gas_reflect` into the spare room after `gaso_init` / `gaso_hand`, and his `G` may not grow
  (narrowed `pair` / `hit` to s8 for the pair). Frida's effect is generated into the Studio
  baseline, so the reflect variant (`frida_fx.build(reflect=True)`) is installed as Studio edits
  by `tools/frida_reflect.py` (as `tools/hamm_burger.py` installs Hamm's); it moves her draw routine
  by 0xFC, so `native_tables.MANUAL` carries her texture-table stride sites at both layouts
  (`FRIDA_REFLECT_SHIFT`, guarded by `test_port_reflect`).
- Gate: `bag1_ports.json` `attack.reflect` (how it comes back; costume ports list their overlay
  rows) and `check_port_compatibility.check_reflect`, which scans every built overlay of each port
  (and registry characters outside the port list, e.g. Pinky) with
  `tools/port_reflect_check.py` for an `attack_state == 2` test and a `g_JudgeTick` read. A new
  port without the reflect fails the build. Tests: `tools/test_port_reflect.py` (native
  `Heat_CheckArrival` against `port_result` and Frida's assembly in unicorn, case by case).
- Runtime: both sides CPU 100 (Options > DEBUG), port on P1, keep `attack_stock` +0x1B topped up,
  log MatchSide and the port's pair on every change and shoot the bar after a counter:
  `notes/port_parry_reflect_20261112/reflect_rt.py`.

### Anti-clone gate (2026-10-28)

`tools/test_port_identity.py` runs in the mandatory gate. It fails when a port's NORMAL commands are
not its BAG1 commands (`tools/bag1_commands.py`), when any model/alt/Fever clip is byte-identical to a
template clip, when Fever does not load the port's own row, or (native-id ports) when a per-character
table row equals the template's without a reviewed reason in its INHERITED list. Found on adding it:
Hamm kept all of Heat's command lists, Pinky all of Kelly's plus Kelly's fourth Fever routine (fixed).
Add every new port to its PORTS table. Template data the port does not replace is the usual leak:
check every row of the template package (Kelly's Fever row has four routines, Heat's three).

### MIX of a 1st Groove variant is its BAG2 counterpart's (shared, 2026-11-11)

A BAG1 version of a BAG2 character (`bag1_commands.counterpart_ports()`: a select family with a bag2
variant and a bag1 `identity: port` variant; today Heat, Strike, Kelly and Shorty (BAG1)) keeps its
BAG1 NORMAL lists and its directions-based EASY, but **MIX is the BAG2 character's own lists, unchanged**
(user request). Command mode changes only the inputs per id, never the clip, so the dancer still
performs their BAG1 moves. Mechanism: `bag1_commands.modes(..., counterpart=True)` leaves MIX empty, the
`<port>_commands.c` MIX block stays empty, and `repack()` keeps every list it is not given, so each side's
overlay keeps the template's retail MIX lists (P1 and P2 lists are identical for all four templates).
BAG1-only characters (Frida, Hamm, Pinky, Gas-O, Burger Dog) keep the earlier rule: their directions plus
the template's MIX final button. Gate: `test_port_identity.test_variant_mix_is_counterparts` compares
each variant's built P1/P2 overlays with the retail template overlays (add the template's rows to
TEMPLATE_TEX_ROWS for a new counterpart). A new variant port passes `counterpart=True` in its export.

## 5. Songs

- Audio: copy the BAG1 XA channel sector for sector into a free BAG2 channel
  (`BUST2_04.XA` channels hold filler Fever copies). Hamm: JP `DANCEXA1` ch 3
  (2185 sectors) into track 27 (file 4 ch 3); Frida: track 29.
- Chart: from the **same region's** executable as the audio. USA table
  `800513DC`, JP table `8004D980` (24 entries, index = BAG1 song id). Hamm USA
  starts at frame 532 / 6264 frames; JP at 520 / 6266. BAG1 type 0 (both
  dance) becomes BAG2 type 3 (`build_frida_song._pack`).
- Duration table entry `80048CB0 + track*2` must allow the final chart beat
  to pass. Hamm now uses `ceil(sectors / 18.75)` = 117, preserving all 2185
  JP sectors. The former seconds-minus-four recipe set 113 seconds (6780
  frames), before the JP chart's last beat at 6786, freezing result entry.
  Assert `cutoff_seconds * 60 > first_beat + chart_frames` for every port.
- XA route: Studio hook at `80035768` maps the stage's request to the track.
- Sector-perfect XA transfer preserves source level and dynamics, not BAG2
  loudness consistency. The 2026-10-26 investigation measured Hamm JP roughly
  8.4 dB below the native USA-song median in RMS energy, Frida US about3.2 dB
  below and within the native range. Cold-boot Heat/Hamm/Frida all used gain170
  with master127 and identical SPU main/CD volumes; source coding/audio hashes
  matched exactly in that investigation. Current corrections (2026-11-03):
  the bounded104-byte volume body routes Frida through her own track29 byte
  (240), as well as added stages; Heat uses185. Keep Strike's existing251,
  Gas-O165, Pinky255 and Hamm255. Original byte arithmetic and remapped-stage
  routing are tested exhaustively. Hamm additionally uses a reviewed Japanese
  source level asset, +3.39dB decoded RMS with linked-channel limiting. Its
 2185 sectors, sample count, coding, headers and padding remain native;
  only sound groups and EDC change. The normal build uses pinned asset/recipe
  hashes and needs no encoder. Keep the loudness and timing gates; do not
  remove the Japanese-source, chart or duration checks. Runtime status and
  asset provenance: notes/gameplay_fixes_20261103/PROGRESS.md and
  tools/audio_assets/hamm_level.json.

### Soundtrack variants (shared, 2026-11-18)

Options > SOUND OPTION > SOUNDTRACK (it replaced BGM TEST; TWEAKS > SOUNDTRACK US/JP is gone) lets the player weight the
songs of every stage that has more than one. The data is `tools/soundtrack_songs.json` (schema 1): one group per stage
song set, each with its owners (the select entries that open it: `object` and `variant`, `bag2` or a port name from
`bag1_ports.json`) and its entries (`track`, save `slot` 0..50, `tag` US/JP/KR, `default` weight). Nothing assumes two
entries. A port with regional songs adds:

- its group (both tracks; owners = the select entry that plays that stage), slots from the next free ones (the tail has
  51; `soundtrack_songs.validate` checks them), and each track in `song_title.py NAMES` (the list shows those titles);
- nothing in the roster record: the stage's `xa_track` is the group's first track, and `Roster_StageLoad` asks
  `Song_Pick(track)` (`tools/soundtrack_pick.py`), as `Xa_Play`'s route does for every other request;
- for a song whose chart differs by region (Kitty-N (1G)), the overlay reads the chosen track (`Song_Ram[2]`, written by
  the pick) as before it read the save bit.

The choice is rolled once per scene load (`Song_SceneEntry` clears the key on `Scene_LoadStep(0)`), weight / sum of the
group's weights; all-zero means uniform. Future arcade tracks may set `share` and `after_first_play` (25 % share
only after their stage was played once, unless the player set a weight). Weights live in a 52-byte save tail after the
save record (records +0x94, inside the checksum) and in `Song_Ram` (linked 80061DA0). Tests: `test_soundtrack_songs`,
`test_sound_soundtrack` (gate). Implementation record: `notes/soundtrack_menu_20261118/HANDOFF.md`.
### Song titles in the match intro (shared, 2026-11-13)

Every ported song's XA track needs an entry in `NAMES` in `tools/song_title.py` (arcade
capitals, lettered from the arcade glyphs when the arcade has no strip), then
`python tools/song_title.py`, `timing_display.py --apply` under the Studio lock and an export.
**The title text lives off screen, in VRAM rows 240..255 (x 0..511) and 496..511 (x 32..511)**, the 16 rows under each
240-line frame buffer (`song_title.py` bands A/B). Retail and BAG1 leave them unused, so a port never knew they were
shown. Any ported code that textures from a frame buffer (a 16-bit tpage at x < 512) must keep its v range within
0..239, including before its own rectangle is first set (Hiro (1G)'s TV, 2026-11-25, below).
A JP alternate track gets its own entry (the variant groups of `tools/soundtrack_songs.json` list both). Use the
**simplified** titles (user rule): the US title for US recordings, the romanized JP title for
JP recordings, no subtitles.

BAG1 songs (sourced by the user from the Bust A Groove fandom wiki, 2026-11-13):

| Character | Title (US / JP) | Vocals | Composer |
|---|---|---|---|
| Heat | 2Bad | Sweet Jodi | Sweet Jodi |
| Frida | Sora to Umi to Niji no Yume (空と海と虹の夢) | Akiko Sugawara feat. DJ IKE | Devi Kobayashi |
| Strike | Power | Terry T & Sweet Jodi | Sweet Jodi |
| Hamm | i luv hamburgers | RAVEMAN feat. Terry T & Sweet Jodi | t-kimura |
| Shorty | SHORTY and the EZ MOUSE / Waratte Pon (笑ってぽん) | Crystal Kay / Rina Genga | Tomoki Ishizuka |
| Kelly | Transform (both; US has English vocals) | Robbie Danzie / Atsuko Yamaoka, feat. Kaleb James | Tomoki Ishizuka |
| Gas-O | CHEMICAL LOVE | Devi Kobayashi feat. Kaleb James & Chey | Devi Kobayashi |
| Pinky | I Know | Donyale Fredericks feat. Kaleb James | Tomoo Ishizuka |
| Hiro | The Natural Playboy | Kaleb James | Tomoo Ishizuka |
| Kitty-N | Bust A Groove / Aozora no Knife (青空のknife; new US arrangement) | Sharon Woolf / Hatsumi Morinaga | David Ford |
| Robo-Z | FLY'N TO YOUR SOUL | US-TOM feat. Donna | MOTSU |
| Capoeira | CAPOEIRA / Uwasa no Capoeira (噂のカポエラ) | Dawn Moore / Rui Tsurumizu | Devi Kobayashi |
| Ending theme | Blue Knife Dream (Orchestra Stall Mix) | David Ford | David Ford |

In the table already: tracks 24 2BAD, 29 SORA TO UMI TO NIJI NO YUME, 17 POWER, 27 I LUV
HAMBURGERS, 200/203 SHORTY AND THE EZ MOUSE / WARATTE PON, 16/19 TRANSFORM, 25 CHEMICAL LOVE,
26 I KNOW, 206 THE NATURAL PLAYBOY, 193/195 BUST A GROOVE / AOZORA NO KNIFE.

## 6. Stages

- The stage overlay is BAG1 code relocated by `frida_stage_ovl`/`hamm_stage`.
  Stage object layout (BAG1 -> BAG2): nodes +0x0C -> +0x20, **per-node
  matrices +0x10 -> +0x24**, per-object matrices +0x14 -> +0x28, positions
  +0x18 -> +0x2C, scales +0x1C -> +0x30, animation clips +0x70/+0x74 ->
  +0xAC/+0xB0; node type +0xF0 -> +0xA0.
- Pitfall found 2026-10-24: Hamm's stage passed +0x28 to the animation
  applier, so Burger Dog's per-node animation rotated and moved whole
  background objects. Native stage 233 passes +0x24. Verify any struct offset
  against a native BAG2 stage that does the same thing.
- Pitfall found 2026-10-24: relocation by reachability (`frida_reloc.analyse`
  from DRAW/INIT) misses routines entered only through a function table built
  at runtime (Hamm's hype-2 effects, `801E30B0..801E3B38`, called via `jalr`
  on a stack table). They kept BAG1's frame step and stage pointer and crashed
  the game at a leading score of 15000. List every `jalr` in a ported body and
  add its possible targets as entries, then re-run the relocation with every
  function start as an entry and diff (`notes/hamm_port/stage_hype_reloc_fix.py`).
  Test every hype level: force a score in RAM if the input harness cannot
  reach it, and say so in the evidence.
- **Lamp bonus on every added stage (2026-11-09):** a stage's update callback (slot 80052F10) must
  turn `g_HypeVoiceTick` into `g_BonusStageRequest`, as native stages do. BAG1 has no such callback,
  and an empty one shows the lamp match but pays nothing and never sets the campaign route override.
  New stages: `stage_bonus_bridge.install(prefix, BASE)` and use its address as the slot value
  (`tools/test_stage_bonus_bridge.py` checks it; add the stage there). Stage transformations (FC93) stay out.
  **No stage-event camera (2026-11-16):** the same callback clears `g_StageEventCueChanged` (8005FB64). The bonus
  starts the group-2 event timeline; every cue change raises that flag in StageEvent_Update (8002FC80), and on the
  next frame Exe_FrameUpdateA (80013BE4) plays Camera_StartStageEventShot (800180E4) from mode/slot/length bytes
  (8005FBA8/A1/AA) that only native stage callbacks fill. On a ported stage that played a stale shot from an earlier
  native stage ("the camera completely breaks when the Groove bars activate"). Any new stage that writes its own
  callback must clear the flag too, unless it fills those three bytes with its own valid shot.
- **Added-stage loader (2026-10-28, C):** `decomp/pinky/stage/added_stages.c` /
  `tools/added_stages.py` replaced Hamm_Stage_Load with one data-driven loader for every
  stage on host stage 0 (list entries: Debug marker, CPU identity, archive row, XA track,
  14 host-table values). It is installed by the final relink at 8004F18C (vacated
  CommandTableLong slot) with linked addresses; the Dance View wrapper's call 80038EE4 is
  retargeted there. Added stages share the draw callback 801DB6B8, so the song route
  (80038E80, four guarded instruction edits) reads g_AddedStageTrack 80052684 instead of
  comparing callbacks. Add a new stage as one list entry plus its 14 values; keep the
  executable free of new caves (none remain). Ring: 16 slots (`tools/pinky_studio.py`).
- **Pitfall found 2026-10-28: code rows outside the Studio manifest are not relinked by
  default.** The BSS relink (`tools/relayout.py`) walks the Studio components only. A native-id
  port's appended rows (Pinky's overlays 124/126/140/142, stage 150) kept pre-relink BSS
  addresses: her stage read the stage object through 8008A2C8 and took a bus error at
  801E2A08 (black screen, no game frames), and the Kelly code in her overlays read and wrote
  stale BSS that now overlaps the moved character tables. Register every such row in
  `native_tables.CODE_ROWS`; compiled C linked at runtime addresses is kept as built
  (`native_tables.linked_ranges`). `test_pinky_stage.test_code_rows_are_relinked` (port gate).
- **Shared camera on every added stage (2026-10-28).** A stage built with `frida_camera.build()`
  compiles `decomp/frida_stage/readable/camera.c` at its own block (`pinky_stage.camera_c`,
  -D BAG1_CAMERA_STATE/EXTRA/SOLO_TICKS), points the director's `angle` at the C pose helper and
  takes `bag1_camera_policy.score_limit_patches(stage, camera_base)`. Pitfalls: the intro hold
  must be the intro path's own length (Pinky's is 135 frames, not 150); the actor-scale helper
  must accept native ids up to the table capacity (32), not 18.
- Added stages share host stage 0's tables; the loader hook installs the
  overlay, chart, textures and camera when the stage marker or the CPU's
  packed identity says so.
- Stage scale: BAG1 1536 vs BAG2 1024 (`8005674C..54`).
- Actor framing must preserve the native per-character normalization table at
  `80052C7C`, used by `Actor_BindData` (`80029088`). The shared helper applies
  rounded `132/85` to current and base XYZ scales once, guarded by all three
  native base values. Only accepting current scale 85 left Hiro (92), Bi-O
  (98) and other dancers small next to corrected dancers on both ports.
  Process all four actor-pointer slots, including companions with native
  overrides 47 (id 6) and 60 (id 14). Retain temporary attack scaling and
  replay/reset behavior. Native vertical offsets must receive the same ratio:
  adjust spawn Y, permanent Y and current Y together, inside the once-only
  scale guard. Otherwise McLoad's -236 and H-Kong's -144 remain unscaled and
  lift their enlarged models above the floor. Hamm's per-actor helper uses
  reviewed zero padding 801DB4F0..801DB6AF, between existing animation thunks
  and the active helper at 801DB6B8. `test_stage_actor_scale.py` executes the candidate's
  Hamm helper with R3000 load/branch delays as part of the mandatory gate.
  Frida imports the same header through the C workflow. Both ports' guarded
  code edits are required; never change a frozen generator baseline for this.
  Evidence: `notes/stage_scale_20261026/HANDOFF.md`.
- Share presentation fixes, not just the raw relocated camera wrapper.
  `decomp/frida_stage/readable/bag1_presentation.h` supplies the BAG1 actor
  framing (132, anchors -784/+784) and native Ready/Go banners for zero-intro
  charts. Frida compiles it through the C importer; Hamm's guarded pre-camera
  hook compiles the same header via `tools/bag1_stage_presentation.py`.
- **Back-to-back solos of one side (2026-11-11).** BAG1's director (80018978) starts a path only when the
  requested mode differs from the playing one (state 80061350 bits 2..3); BAG1 charts alternate solos, BAG2
  can give one side two solo sections in a row (Hamm's last two, runtime). The second kept extrapolating the
  first path (eye y ~6000, "camera hangs above both dancers"). `camera.c` clears the playing mode when a solo
  section starts (countdown 8005FB48 rises; last value in EXTRA+0xFC). Every stage built from camera.c has it.
- **Attacks use BAG1's camera (user request 2026-10-29; supersedes the 2026-10-26 rule that
  yielded to BAG2's attacker close-up).** BAG1's mode-2 director (BAG1 800179E4..80017A3C)
  eases 1/8 per frame to its home two-shot, eye (0,752,4000) -> target (0,752,0), while either
  side's record (BAG1 80068758 +6 / +0x1A, ported as EXTRA+0x46 / +0x5A) has bit 0x08 (attack)
  or 0x80 (knocked down), then eases back. The shared `camera.c` sets bit 0x08 while BAG2's
  attack owner byte 8005E525 is nonzero and keeps the director running; never write 8005E525.
  Attacks during solo paths do not move the camera (as BAG1). Guard:
  `test_ported_stage_guards.test_attacks_stay_with_the_bag1_director`.
- **BAG1 intro (2026-10-29).** BAG1 (80019774) stretches stage path 0 over 300 ticks whatever its
  frame count (with interpolation), blends 30 ticks to the home shot and holds it through
  Ready/Go until the first beat. The old port played one path frame per tick and held the last
  frame (Pinky's 135-frame path decoded past its end). Guard: `test_intro_ends_on_the_bag1_home_shot`.
- **Practice, Retry and "Go" on ported stages (2026-10-29).** `camera.c`:
  - game types 3..5 (Practice, Dance View, 5) stay on the fly-in path after the first beat,
    holding BAG1's home two-shot: the native frame update skips its director for these types
    (Exe_FrameUpdateA 8001372C), so native stages hold the shot their fly-in ends on;
  - the director's first frame keeps the shot the fly-in left in the BAG1 state. Seeding it from
    the rendered pose took BAG2's own director's eased pose of that frame (a ~100-unit jump at
    "Go", eased back over ~28 frames);
  - Pause RETRY, CONTINUE and Practice RETRY restart the match without reloading the stage
    (Match_ReplayReset 80031E70). Every match (re)start zeroes g_MatchTimer 8006EE78, which
    Frame_Begin only ever increases (Fever included); the camera keeps the value it saw last frame
    (EXTRA+0xF8) and, when the timer is smaller, clears the BAG1 state and private globals (zero at
    load) so the fly-in plays again (`Bag1Camera_Restart`; Frida's build places it in
    FridaCamera_Angle's spare room). **Pitfall (2026-10-30):** the first version keyed this on the
    song clock (back below the first beat after the song had started). A retry before the first
    beat never fired it (the clock was below the first beat on both sides), so the retried song
    opened on the home shot, the user's "camera pointed to the players instantly". The pause menu
    also restarts the XA clock while it is open and the camera C keeps running under it. Test Retry
    both before the first beat and mid-song, frame by frame against the first opening at the same
    clocks: `notes/gaso_port/RETRY_CAMERA.md`, guard `test_restarted_match_replays_the_intro`.
- **One camera source for every ported stage.** Frida (C import), Pinky (`pinky_stage.camera_c`)
  and Hamm (`bag1_stage_presentation.hamm_camera`, in his director's dead event-handler range
  801DDFD0..801DE9C0; his wrapper 801DB7B8 is now `j 801DDFD0`) all compile
  `decomp/frida_stage/readable/camera.c`. Research: `notes/bag1_camera_research_20261029`
  (summary in the Pinky porting log).
- **Pitfall (2026-10-29): never place code in a delay slot of the ported director.**
  frida_camera.py exits the removed BAG1 handlers with `j 800196B0` at relocated 80018CB4;
  its delay slot (Hamm 801DDFC8) must stay a nop. Hamm's camera C first started there: its
  first instruction ran on every solo exit (broken solos), and the relink took it as part of
  the jump, so the entry's stage-object pointer stayed pre-relink (garbage intro, then a bus
  error at 801DE164). Guards: `test_director_exit_delay_slots_stay_nop` and
  `test_relinked_intro_matches_the_studio_code` (runs the shipped, relinked camera).
- Ready/Go banners only before the first dance beat (flow step < 3): Fever Time restarts the XA
  clock and reopened the banner window under "Fever Time!" and on results (2026-10-29).
- Song level: added stages read their own track's volume byte (`Xa_ApplyTrackVolume` in C,
  `decomp/game_flow/c_build/xa_volume.c`); BAG1 songs measure 4..8 dB below native, so their
  bytes are raised (Pinky/Hamm 255). Frida keeps stage 0's byte (within the native range).
- Campaign map: the native code reads records as table + index*4; added ids need a record and an
  icon (Pinky: index 118 at 800485E8, diamond beside the burger). The blink read after the icon
  bridge must be relinkable (lui outside the call's delay slot), or every map blinks node 0.
- **BAG1 camera and rendering on every port (2026-11-27; user: "Implement the bag1 camera system and rendering to all
  1st Groove stages. Ensure that Frida and Hamm uses this shared behavior rather than their own manual
  implementation").** BAG1's code, decompiled in `notes/bag1_floor_analysis_20261127/` (BAG1_STAGE_DRAW.md,
  BAG1_CAMERA.md), is the reference; every port follows it through ONE implementation:
  - Camera wrapper: `decomp/frida_stage/readable/camera.c` (+ `bag1_camera_pose.h`, `decomp/ports/bag1_fever_centre.h`,
    which camera.c includes itself). Generated stages compile it at build time; Frida's copy is ce_c's
    (`tools/ce_c.py compile` + the C import); Hamm's is `tools/bag1_shared_camera.py` (camera.c at HAMM_CAMERA_C, its
    Fever-centre wrapper at 801E10D0). Hamm's director pose stub 801DF4BC jumps to camera.c's FridaCamera_Angle like
    every port's; his own helper at 801DB804 is gone (B8B8 stays LIVE hype state).
  - No eye clamp. BAG1 clamps nothing: its solo splines (path 15 reaches -2548) go below Y = 0, and BAG1's floor
    routines and floor shadows then skip the whole floor (stub on the eye Y, BAG1 8006141C = BAG2 8005E53C, which
    the ported floor code still reads). The former 128 clamp (2026-10-29) kept the eye just above the floor, where
    BAG1's one-corner tile test drops rows: the "square by square" floors. Native attack/result cameras never pass
    through the pose copy.
  - Score framing: BAG1's own +-12288 range (three tiers, the third a close-up on the leader);
    `tools/bag1_camera_policy.score_limit_patches()` returns no changes, `capped_words()` records the former +-6144
    cap (2026-10-26, made for unscaled BAG2 dancers) for the migration and the tests.
  - Rendering: BAG1's floor routine and the retail origin test for objects on every port. Hamm's own floor clipper
    (tools/hamm_floor.py) and CE_HammStageCull (notes/hamm_despawn_20261119/stage_cull_edit.py) were removed; both
    tools are marked RETIRED. Do not add a per-port renderer change: change the shared code or none.
  - Floor clipper (2026-11-27, user: "Fix what's not covered"): ONE clipper in the Game Flow Extension
    (`decomp/ports/bag1_floor.c`, `bag1_floor_glue.S`; notes/bag1_floor_analysis_20261127/FLOOR_CLIPPER.md) fills the
    near tiles BAG1's one-corner depth test drops when the eye sits just above the floor (the black wedge, Heat (1G)
    eye 29..263, the 640-pitch floors below ~60). Every port floor routine of BAG1's kind takes it: variant A (Hamm /
    Burger Dog, Gas-O, Heat (1G), Kelly (1G), Capoeira (1G)), B (Shorty (1G) / Columbo (1G)), C (Kitty-N (1G)). The
    disc and Studio keep BAG1's bytes; `Floor_Hook` (each match frame) writes the `jal` into the LOADED overlay,
    because stage overlays also run where the extension is absent (Dance View). **A new port whose stage carries
    BAG1's floor routine goes into `floor_at` (bag1_floor.c), with a new variant if its registers differ:** the
    extension build's `tools/port_floor.py` check refuses a disc whose routines and table differ, and
    `tools/test_port_floor.py` (in the gate) runs each variant's routine with and without the hook.
  - Gates: test_stage_camera_policy (BAG1 range, BAG1 words present), test_stage_actor_scale and the four port tests
    (rendered eye == BAG1's eye for every solo-path frame), test_ported_presentation (Hamm's shared camera, Fever
    wrapper, pose stub, BAG1 floor sites, retail 8002F314). Runtime A/B: `notes/bag1_floor_analysis_20261127/runtime/`.
  - The former deviations (BAG1_CAMERA.md items 3-9: solo length, attack trigger, Fever node targets, Capoeira
    midpoint, offset source, view-matrix check, intro timing) were applied 2026-11-27; the Capoeira (1G) midpoint and
    the Fever close-ups were seen in play (FLOOR_CLIPPER.md, "The two other open camera items").
- Keep the two camera-table ABIs separate. `ported_camera_paths` in
  `build_frida_stage.py` retains intro + 21 BAG1 dance paths at slots 0..21,
  then uses native BAG2 paths at slots 22..27. Native result dispatch 8001525C
  selects 24..26 and plays them at quarter speed. Filling these with BAG1's
  final 240-frame dance path caused a 16-second wait after the result. The
  native result paths are 60 frames, giving the usual four-second shot.
- Result shots after BAG1's path ends (2026-11-28, notes/robo_end_camera_20261128/HANDOFF.md): the win/lose handler
  (BAG1 80018CB4, `camera.c` Bag1Camera_Event 0x100) plays a common path of 110..120 frames at half speed (~3.8 s);
  the ported director copies its pose to BAG2 only while a path plays, so for the rest of the result poses BAG2's
  native result pose (slots 22..27, quarter speed) is on screen. BAG1 holds its last frame. Every BAG1-camera stage
  has this gap; only Robo-Z (1G)'s stage holds BAG1's pose (robo1_stage.c Robo1_HoldResultPose), because there the
  native shot frames a 1/8 dancer from 2,800 units under his roof. Fix it in the shared `camera.c` (and Frida's /
  Hamm's Studio copies) if a stage with full-size dancers shows the same problem.
- Tiny dancers in result shots (stage 25): BAG1 and BAG2 never frame a small dancer with the full-size common shots
  in their own games (BAG2 stage 11 uses stage paths in the rider's frame, Camera_StartResultShot kind-11 branches);
  BAG1's handler does on its stage 11, and in a city that ends behind walls. Robo-Z (1G)'s stage scales BAG1's shot
  to 1/4 about a tiny focus and keeps the eye at least 640 from him: a dancer nearer than the GTE projection
  distance H (384 in matches) is not drawn (1/8 put the eye ~300 away). A giant focus (two giants) gets BAG1's boss
  shots (ST_ROBO 2..6) instead of the common shots, which aim at a normal dancer's chest (his shins).
- Stage-zero sound loading (800326F8) opens effects bank 0, then one random
  announcer bank from 1 onward. Hamm's original bank 0 is a BAG1 announcer,
  not effects. `stage_sound_bank` selects effects by ID and supplies Heat's
  effects bank when none exists, followed by the complete native announcers.
  A BAG1 announcer in bank 0 shadows the supposedly imported BAG2 voice.

## 7. Select screen and menus

The final row's objects 20, 21 and 23 remain reserved and locked regardless of
save completion. Object 22 (screen position 23) is explicitly enabled by the
user's 2026-10-25 request as Burger Dog, using Hamm's gameplay and costumes.
CharacterSelect_LoadUnlocks clears only the three remaining reserved bits;
IconGrid_Initialize supplies their locked tiles and skips them in cursor links.
Frida/Hamm at objects 18/19 stay available. When
implementing a future character in a reserved cell, enable only that finished
character explicitly; never restore the old blanket 18..23 unlock mask.

Use the C tables (`docs/C_SOURCE_WORKFLOW.md`): `python tools/ce_c.py build`.
Name label: supplied TIM, preserved texel for texel; draw-scale it to match
the roster's name height rather than displaying an authoring canvas at 1:1.
Hamm's 176x50 source is drawn at 17/24 scale with its center retained, matching
its 48 visible source rows to Hiro's 34. Big art and stage
preview: row 43 package (`hamm_select.py`). Debug Stage Select ring: 15 slots,
`StageRing_StageIds` in the C tables.

The stage ring now ends with Frida (slot 12), Hamm (13), RANDOM (14).
Left from Heat wraps through RANDOM, Hamm, Frida. Keep the inverse stage-to-slot
table, both remembered-random initialization sites, cursor cycling/sound,
confirmation flag and name comparison synchronized with slot 14. RANDOM's
display-name id stays 12. Its row-43 modulo-14 helper directly samples slots
0..13; the old skip-slot-12 remap must remain disabled. The mandatory
presentation test covers these guarded instructions and both C tables.

Frida's 2026-10-26 portrait framing is fitted to the user's fourth reference.
For the 2087x3637 source, use viewport (439,26)..(1398,2419), stored as source
fractions in tools/frida_assets/select_art.py, then resize to 152x240 and place
at the top left. This gives about 158% horizontal scale relative to vertical.
A full-figure height-fit with 150% width was compared in an overlay and rejected:
it made her head/torso too small. Do not stack the old upper-body zoom or 8/5
factor onto this viewport. Other characters retain their own policies.
See notes/frida_portrait_20261026/HANDOFF.md.

The stage cursor's ring index is at `80096F56`. `80096F59` is the currently
previewed stage ID and changes randomly on RANDOM; it must not be used to
assert that the added slot is selected. Confirm the installed stage callback
and XA track after loading, not only the cursor or selected character.

VS side portraits require proper dedicated art. Heat is only a large-select
fallback. Frida/Hamm currently use the native Japanese-style text loading
presentation in VS: names, VS and NOW LOADING, without portrait panels or
campaign map. The guarded Main helper at 800483AC changes presentation only;
the real game type, CPU control and result rules stay intact. Native pairs
retain their side-portrait screen.

One-player campaign loading must retain the route map. Its sprite rectangle
table has **19 four-byte records**, not fourteen: 14 icons followed by five
route connectors (indices 14..18). The original resident table at 800569FC
already contains Frida's spare-cell rectangle (216,21,35,21). Scene_LoadStep's
pointer pair is at 80034704/08. An earlier relocation to 8002DA34 copied only
the icons; connector reads then consumed the following executable code and
drew long corrupt streaks for every one-player character. Use the complete
native table; never treat an icon-only copy as the complete map ABI. The
candidate regression in test_ported_presentation.py resolves the actual
pointer and checks all nineteen records. Cold-boot actual ONE PLAYER from
the title menu after changing loaders or loading-screen presentation.

The 2026-10-25 runtime check found another independent absolute pointer at
80034868/6C: the icon-height byte lookup must target 800569FF (native table+3).
The prior fix restored only the main pointer, leaving this one at 8002DA37,
which now contains executable bytes and produced vertically stretched icons.
Both pointer pairs are now guarded Studio edits and covered by the mandatory
candidate test. Connector-height lookup 80034BB0/B4 already targets 800569FF.

Options headings use the exact retail Options CLUT with neutral RGB 128
modulation. Its solid outline is index 9 and fill is index 15. Reusing the
character-select outline index 5 changes the visible color even with the same
CLUT. The native OPTION MODE packet is x=48, y=27, 220x25; its visible artwork
is 208x20. Lettering Studio's Options preset calibrates fixed glyph metrics
against that artwork, rasterizes the thin outline at final size, and allows
each word its natural width. Do not stretch short titles to a common width.
Reviewed TIMs live in tools/assets/options/retail/. Preserve frozen generator
baselines and import revisions through guarded Studio edits.

The native Game Flow mirror check also compares engine IDs, after selection
has converted ports into Heat plus a costume. Its load at 800963E4 now calls
Main 8002DB10, which excludes id-0 costumes >=2 from native Heat matching.
It preserves native costumes 0/1 and the original delay-slot register value.
Selection_ApplyMirrorCostume uses visual object groups, bounds the native
18-entry table, and groups Burger Dog with its Hamm gameplay alias. New ports
must audit BOTH the select and campaign mirror paths. The mandatory gate runs
test_visual_identity.py against actual candidate instructions with R3000 load
and branch delays. Since 2026-11-19 (combat rebalance branch) the 1P load
(Match_Prepare 800962F4) can be compiled C: decomp/game_flow/match_judge/
match_load.c pick_opponent makes the same rule in C, and the gate then runs
that compiled code from the candidate (unicorn) over every character, costume,
opponent and side. A port that changes the rule changes it there. Also cold-boot Heat versus each port in both orientations,
and a native Heat mirror as a control.

DEBUG > STAGE SELECT uses CE_DebugSelect_Update at 800A8C00 in CE Select Assets
and Hooks. Controller 1 chooses P1, then P2, then a stage. P2 Triangle restores
P1 control; stage Triangle also reopens P1. Both portraits use native VS layout,
but match gameplay remains one human versus CPU. Marker 3 preserves the chosen
CPU at GameFlow initialization by skipping campaign assignment, and explicit
stage selection must override either fighter's own-stage helper. Debug exposes
all stage bits, including Robo-Z's otherwise restricted stage. Test backtracking,
both identity orientations, native mirrors, and an unrelated stage. Never infer
campaign compatibility from this separate debug route.

Burger Dog's row-43 assets and initial setup/identity helpers are allocated by
tools/burger_select.py. The guarded resident setup hook and Select Extension
identity hook enter those helpers before the existing Hamm paths. The supplied
no-CLUT name TIM retains its pixels and uses the native name-sheet palette.
The independent name descriptor is at 800A2DC0, outside the 24 portrait records.
Burger Dog's 144x27 source name is drawn in Hustle Kong's 177x48 name box,
centered at the same name-label anchor. Source UVs and pixels stay unchanged;
the same scale animation applies to the target box on either player side.
Superseded 2026-11-05: Burger Dog is now a registered port (roster id 32, "First roster port"
below); object 22 keeps this select art, label and setup chain, and its variants carry his identity.

The C importer pins both reviewed Hamm XA helper versions, including the entire
Dance View route/stage wrapper from notes/hamm_port/dance_view_fix.py. Do not
replace its baseline or allow arbitrary Xa_Play edits when syncing newer C.

### First roster port: Burger Dog (BAG1 id 13, roster id 32, 2026-11-05)

Section 7a's recipe for real, on Heat (BAG1)'s tools (`tools/bdog_assets.py`, `bdog_overlay.py`,
`build_bdog.py`, C in `decomp/bdog`; gate `test_bdog_port`). Handoff and BAG1 evidence:
`notes/bdog_port/HANDOFF.md`, `OVERLAY_DIFF.md`, `bag1_bdog_overlay.c`, `bag1_billboard.c`.
- **A character may share another port's stage.** BAG1 sends him to Hamm's stage (80032264: stage 13 ->
  3), so his record says `stage: {"shared": "Hamm"}` and names that added stage's row, per-frame call,
  track and host values. The record header now carries the host values' address and stride (Hamm's are
  {address, value} pairs, stride 8; Gas-O's shared set, stride 4); `Roster_StageLoad` reads them instead
  of Gas-O's fixed values. Such a character has no `stage` row, stage id or ring slot; roster stage ids
  still follow roster ids (stage 19 stays unused). `port_registry.code_rows` skips the missing stage row.
- **Props for roster slots.** The model loader's prop count is a retail if-chain on the actor id
  (`decomp/main_executable/readable/model_prop_class.c`); CE's hook at 800240AC maps ids first.
  `roster.prop_hook` rewrites it at link time (guarded by Gas-O's exact words) so ids 22..26 read
  `PropClass` (native_tables RESERVED, 8 bytes): Gas-O 7, ids 23/24 none, and each slot the class its
  record writes (registry `prop`: objects in model child 2). A record always writes its slot's byte.
- **Sound ids collide across ports.** BAG1 Burger Dog's 0x1D00..0x1D09 equal CE Hamm's renumbered bank:
  his are 0x27xx (winner 0x2705). Check every new bank against all registered ranges, and keep it out of the native
  range 0x1000..0x21FF (2026-11-24: Hamm, then 0x1Dxx, collided with Sushi Boy and the shared Fever block; he is
  0x2Fxx now). `tools/test_port_voices.py` enforces both.
- **The gate reads roster rows from the record.** `roster.bound_bytes` (what a record writes in a slot
  when it binds) backs `check_attacks` and `test_port_identity` for ids >= 32.
- **Variant package room:** 44 bytes were left after his Dance View guard (`apply_identities` returns in
  game type 4, so an all-identity family commits through the native chain there; his cell stays Hamm in
  Dance View, which has no route for added ids). The package must end before 800CD000.
- **Shared select C (imported 2026-11-05, integrate-candidate-20261105):** the pool route of object 22 is
  its first variant's identity (else Hamm's 20; `Variant_ObjectIdentity`, select_variants.h, in
  `rivals_refill`). The patch's mirror half was dropped: `Selection_ApplyMirrorCostume` uses 0xEC of its
  0x100 relocated reservation (data follows at 800A9000) and the package read costs about 0x44, so cell 22
  stays in Hamm's mirror group (Hamm v Burger Dog in one costume flips the later decider: lookalikes).
  Pitfall: importing Studio C from a task worktree changes the shared C receipt and blocks every other
  checkout's build until the source is merged, and even `ce_c.py compile` rewrites the shared select ELF
  the gate reads: do it under the integration step, and compile the patch there before relying on it.
- **Ranking (audit, 2026-11-05):** name entry stores `g_PlayerCharacter[winner]` low byte (Title 8009172C)
  and the display indexes an 18-entry 6-byte table at 8009BE8C (Title 80091018/8009102C). Every id >= 18
  reads past it (ids 21..25: zeros, 26: other data), so added characters show a wrong ranking icon, and a
  slot id does not say who it was. Pre-existing for ids 21..24; not fixed here.

### Second native-id port (Gas-O, id 22 on Bi-O, 2026-10-29): what had to grow

Every "last free slot" Pinky used was full; a third native port will meet the same walls.
Notes and evidence: `notes/gaso_port/PORTING_LOG.md`.
- **Data area:** `ID_MAJOR_CAPACITY` 22 -> 23 made the relinked tables 8 bytes too big;
  `WinPoseCount` now has a fixed home in the vacated VsNames slot (80052808). Grow capacity per id
  and give small tables homes in vacated slots (`native_tables.layout()` raises when it does not fit).
- **Archive rows:** 196..212 (costume-2 P2 model copies) after Pinky's 124..156. Rows 152/154/158
  are read by ending tables (80056808, 4A868): never reuse them. `native_tables.row_of()` resolves
  CODE_ROWS keys (Pinky's names or plain row numbers).
- **Stage ring:** 17 slots no longer fit before the inverse table: `Stage_RingSlotById` moved to
  80096118 (the retail panel-colour table, unread since Select Extension moved the colours) with its
  readers 8008FF0C/8009002C; the row-43 stage-name pointers and stage->host byte map moved to
  800A8880/800A88D0 (readers 80093B14/80091794). Stage bit 16 does not fit the `ori 0xE800` at
  80090460: `CharacterSelect_LoadUnlocks` sets it. The two ring tables are Ghidra-owned now; their
  C mirror in select_extension_tables.c is a stale snapshot (never edit it). `tools/gaso_studio.py`.
- **Added-stage loader list:** moved from 8002971C (two entries' room) to the vacated CharDanceBytes
  slot (8004F460, four entries) with Gas-O's values at 8004F490 (`tools/added_stages.py`).
- **Route remap:** `CE_RemapRouteMarker` (800187B4/800187D0) now sends routes 19..22 to host stage
  0; route 22 otherwise read 80052E14[10], a byte of the next table (12).
- **Campaign map record:** `CE_CampaignMapIcon` was compacted to a byte lookup so record 117
  (800485E4) is free; Gas-O's G icon is beside Pinky's diamond.
- **Select setup chain:** Burger Dog -> Gas-O (800A8260) -> Pinky -> Hamm. Zero bytes inside a
  reserved C room are not free: 800A8D9C.. belongs to `CE_DebugSelect_Update`'s 0x300 bytes
  (`ce_c_functions.allocation_specs()`); the C import reported a region conflict.
- **GCC switch tables:** an if-chain or a three-way choice in a relocated/in-place C function can
  compile to `.rodata.CSWTCH.*`, which the ce_c link rejects ("Unexpected allocation or function
  code exceeds reserved placement"). Write such mappings as arithmetic.

### Select variants: L1/R1 and FIRST GROOVE (2026-11-01)

Every select icon is a family; L1/R1 cycle its variants (01, 02, ...), Cross/Circle confirm
the shown variant (Circle no longer means "costume 2"). The registry is data:
`tools/select_variants.json` (one family per select object 0..23, any number of variants).
`tools/select_variants.py` keeps only variants whose `requires` hold for the build
(Studio component, finished port in `tools/bag1_ports.json`, native-id costume rows) and
compiles the NEW CE package `decomp/character_select/readable/select_variants/` into archive
row 212 at 800CB200 (after Gas-O's preview and label; budget to 800F8CF8). Hooks: Studio C
`variants_frame` (select_pool.c, Profile_FormatText's slot) and `variants_label`
(select_panels.c, CommandModeLabel_Draw's slot). Notes/evidence:
`notes/css_variants_20261101/HANDOFF.md`.

For a new port:
- Add or extend its family in `tools/select_variants.json` with `game: bag1` (the 1st Groove label
  appears under its name only when the family also has a `bag2` variant; its stage gets a `stages`
  entry with `game: bag1`, `preview` and, for a BAG1 version of a BAG2 stage, `counterpart`) and a `requires` entry naming its registered port, so
  it stays hidden until the port is finished. A BAG1 version of a BAG2 character is a variant
  of that character's family with `identity: 'port'`: the package stores the port's own
  character id after the commit chain. Never map an unported variant onto another character.
- A two-line BAG1 name needs 16 free lines under its box above line 231 (overscan-safe); see
  the Burger Dog raise in NameLabel_Draw.
- Variant portraits: `portrait` picks a Select_PortraitSprites record. Temporary art is
  accepted only in test fixtures (`tools/select_variants_fixture.json`, TEMP ART on screen).
- Tests: `python tools/test_select_variants.py`; the gate's test_gaso_port checks row 212's
  package bytes exactly. Runtime: `notes/css_variants_20261101/runtime/variants.py` and
  `regress.py` (1P, VS, Practice, Dance View, pool editor, Debug Stage Select, challenger,
  mirror). Debug Stage Select and the pool editor keep their native controls (no variants).

### Fever, win and lose on ported stages (shared, 2026-11-02)

Single-player loading-map icons (2026-11-03, frame 2026-11-11): keep the native 35x21 records and
the full connector table. A port's map icon is its CSS cell's face only (the cell's last 4 columns and
rows are the drop shadow; `pinky_campaign_icon.py`, `... hamm`) resized to 35x21, and
`campaign_icons.py native_frame()` gives it the native button frame in build copies of the map TIMs:
the retail blank cell (216,21) supplies the transparent corners and grey rim, and rim-joined face pixels
take the native face index 0xD. (The 2026-11-03 hard radius-3 clip of a 32x18 face left port icons
smaller, whiter and square-cornered: user report 2026-11-10.) Hamm/Pinky/Gas-O occupy the added prefix;
Frida occupies its existing cell. CLUT copies, UV origin 200, other native pixels and source PNGs stay
exact. A new port with its own map art: generate it the same way and frame it in `install_assets`.
Never alter the VS logo or Stage Select photo for this fix.

Every ported stage uses BAG1's Fever Time theme and timing and BAG1's Fever, win and lose cameras (user
request; BAG2's native shots are framed for BAG2's stages and cut in too close here). Details and evidence:
`notes/heat1_port/FEVER.md`.
- `tools/frida_camera.py` keeps the director's event handlers; a new stage gets them from its builder and
  needs nothing else. `camera.c Bag1Camera_Event` enters them, before the pre-roll hold (Fever restarts the
  XA clock), never in game types 3..5. A stage in Studio (Frida, Hamm) has a frozen baseline and takes them
  as edits (`tools/bag1_event_camera.py`).
- FeverTime_Begin stays retail; a stub on `Xa_Play` (`tools/bag1_fever.py`) picks XA track 22 and chart
  timing 113 / 895 when 80013E18 is not `jal Camera_BuildMatrix`, and every other song restores 98 / 778.
- **Zero on disc is not free:** account for every runtime owner, including relocated save buffers.
  The old HandlerB table at80052D78 is `g_SaveBackupB`, not a code cave. A Fever stub placed there
  ran until campaign autosave replaced it with `BUST_A_GROOVE_2`, then the next XA call raised a CPU
  exception. `tools/bag1_fever.py` now uses the 152-byte `native_tables.RESERVED` FeverStub allocation
  at8005F6D0, after the other data-area blocks. Do not reuse the save-buffer slot or move the fixed
  roster/icon allocations. Runtime story evidence: `notes/gameplay_fixes_20261103/PROGRESS.md`.
- Guards: `tools/test_ported_end_shots.py`, in the mandatory gate. Run Fever at runtime: the gate cannot
  infer unknown runtime owners. Its save-buffer overlap check and execution with a populated save
  backup fail the retired placement; the exact arithmetic and routing checks remain mandatory.

### BAG1 version of a BAG2 character (Heat (BAG1), native id 23, 2026-11-02)

The first port of a character BAG2 already has. Per-port log: `notes/heat1_port/PORTING_LOG.md`.
- **Identity:** a native id (23) on the BAG2 character as template (`TEMPLATES[23] = 0`), never extra
  costumes of the BAG2 id. The player picks it as variants 03/04 of the BAG2 family
  (`select_variants.json`, `identity: 'port'`); BAG2 Heat (id 0, costumes 0/1) keeps every row.
  The VS name-only screen and HUD reuse the BAG2 name (VsNames inherited; the retail HUD label pixels
  are copied into a free strip of the port's own TIM with its own NameLabelRecords record).
- **Same family, two identities:** the native mirror rule compares select objects, so BAG2 Heat vs
  BAG1 Heat flipped a costume. The variant package (`apply_identities`) now gives both sides of one
  family the costume their variant chose and flips only equal final (id, costume) pairs (later player).
  Dance View has no route for added ids: L1/R1 skip identity variants there.
- **Debug Stage Select has variants** (2026-11-02): controller 1 cycles the active player's variants,
  so the CPU opponent can be any variant.
- **Character Pool (user rule 2026-11-02):** the editor shares the select variants: hint, number,
  portrait, label, transition. It offers one entry per identity, not per costume: Heat has 2 (BAG2, 1st
  Groove), a costume-only family 1 (`select_variants.c pool_entry`). The 1st Groove entry is pool bit 24,
  saved in Robo-Z's unused raw bit 11, route value 23, map icon Heat's. With REPEAT RIVALS off it is the
  BAG2 self's counterpart, like a clone pair (`select_pool.c`). The save has room for this one entry; a
  second BAG1 version of a BAG2 character needs another bit (superseded 2026-11-02: see Adding a character).
- **Data area (ID_MAJOR_CAPACITY 24):** 64 bytes short; VoiceGroup, CharDrawParam and FeverClipCount
  (24 B each) got homes filling the vacated LoadNameVoice slot (80056B2C..80056B73). Pitfall: widescreen
  (`widescreen.install`) accepts only old slots of tables moved to the data area (`home is None`), and
  it owns HitReactionClip's and WinnerVoiceId's old slots, so those two must stay data-area tables. Remaining free vacated space is tiny (VsNames tail
  80052820..8005283F; 17/18-byte old u8 slots). Widescreen owns WinnerVoiceId/HitReactionClip old slots,
  CharDanceBytes' tail 8004F4C8.., and the CharOverlay/ModelRows old slots.
- **EndPoseCount (80052B48), missed by the scope scans (found 2026-11-24):** Match_UpdateFrame D6e picks the
  end-of-section pose as clip 0x65 + rand() % EndPoseCount[id] (Game Flow 8009BD40 / 8009BF30, Mode 1 8008F998). The
  retail table has 18 rows, then two zero pad bytes and WinPoseCount's old slot. Frida (id 19) read the pad 0 and
  divided by zero: `break` at 8009BD60 (cause 9), the game hung near the end of a VERSUS song (VSync clock and XA
  clock frozen, both dancers' last frame on screen; P2 Frida v Kitty-N (1G) on stage 20 hung 4 of 9 runs, also on
  the base image). Ids 20..26 read stale WinPoseCount bytes. `native_tables` now grows it in place to
  ID_MAJOR_CAPACITY rows (new ids copy their template's count) over its pad bytes and WinPoseCount's vacated slot
  (`extends_into`; the data area had 16 spare bytes and freed RAM is followed by fixed-address blocks and the roster
  code); gate `test_end_pose_count`. Lesson: any per-id byte
  table a divide or a clip index reads is a crash for ids >= 18 until it is in TABLES; WinPoseCount, FeverClipCount
  and this one were all found by a crash, not the scan.
- **Added-stage list:** a fixed count (`ADDED_STAGES` = 4 entries of 12 B, no terminator) with
  `{marker, identity, row, track, values, u8 stride, pad, u16 call}`. Added stages share the base
  801DB1B8 and Pinky's prefix, so their 14 host values differ only in slot 12 (Main 80013E18, the
  per-frame `jal`): an entry may reuse another stage's values and carry its own call (low half; the
  high half 0x0C07 comes with the values). `added_stages.heat1_call()` refuses any other difference.
  The found path's tail `AddedStage_Finish` lives in the dead padding 8002971C..8002973F (the loader's
  192-byte room is full). A fifth added stage needs new room for the list.
- **Archive rows:** 214..230 (costume-2 P2 model copies, aliased). Remaining identical copies:
  410/468/500 (read by ending tables or unverified) — none proven free.
- **Stage previews are data:** `select_variants.json` `stages[].preview` gives each added stage's
  preview TIM address; `StagePreview_Upload` reads the package's `stage_previews[32]` (one generic path
  replaced the per-stage branches, which no longer fit its 0x200 room). Heat (BAG1)'s TIM follows the
  package in row 212 at `HEAT1_PREVIEW` 800CD000.
- **Stage ring:** a stage may be inserted mid-ring (Heat (BAG1)'s 17 at slot 1, right after Heat's 0);
  stage ids never change, only `StageRing_StageIds`/`Stage_RingSlotById` and the RANDOM slot
  (`tools/heat1_studio.py`). Debug markers stay stage ids (`marker - 13 < 5` -> route 19..23).
- **1st Groove labels (user rule 2026-11-02):** only for a BAG1 version of something BAG2 already
  has: a `bag1` variant in a family that also offers a `bag2` variant (Heat 03/04), and a `bag1`
  stage with a `counterpart` BAG2 stage id (Heat's 17 -> 0). BAG1-only characters (Frida, Hamm, Pinky,
  Gas-O, Burger Dog) and their stages show no label. Same texture for both; the character label sits
  right under the name's lettering, the stage label in the preview's lower right.
- **Stage package size limit (VS):** during the VS loading screen (game state 19) a call stack lives
  at about 801EAD00..801EAEE0 inside the stage window (VSync frame at sp 801EAD48), with resident code
  from 801EAEE0. An added stage whose package reaches it is overwritten there (Heat (BAG1)'s first
  layout ended 801EADF4: bus error in the shared camera C). Keep packages at or below Gas-O's end
  (801E9DA4, `heat1_stage.PACKAGE_LIMIT`). When the BAG1 body keeps a late load address, put the
  private copies and the camera block + camera C in the gap between the texture records and the
  body, as `heat1_stage.py` now does (package end 801E6944, the body's own end). Hamm's stage ends
  801EC09C, but everything past 801E8B58 is a dead camera copy (and his event handlers); runtime result:
  `notes/heat1_port/runtime/combined/hamm_vs_results.json`.
- **Stage overlay limit (matches, gated, 2026-11-23):** during a match the stage node list and the dancer
  draw wrappers (exe 80029F04 / 80029D4C, 0x15060..0x15068-byte stack frames) write their work area down to
  about 801EA290 every frame (Heat vs Kitty-N; shallower with lighter pairs). Every stage overlay (body + bss
  from 801DB1B8) must end at or below 801EA000 (`tools/stage_overlay_limit.py LIMIT`); retail stage 11 (row
  241, 801EA098) keeps its retail layout and is the only exception. The port gate checks prelink and disc
  archives (`check_port_compatibility.py`, `test_stage_overlay_limit`). Two packages broke this unnoticed:
  Gas-O's camera C grew to 3,596 bytes after his camera block (end 801EA2FC: VS stage 23 bus error) and
  Hamm's floor clipper put its `.far` piece at 801EBD58 in the dead camera copy (VS stage 21 reserved
  instruction). Fixes: Gas-O's camera C is compiled at 801DBAC0 in his prefix gap (package end 801E94F0);
  the `.far` piece is at 801E9560 after the event handlers, and the build cuts Hamm's disc copy at 801E95F0
  after the Studio edits (the Studio component keeps 69,348 bytes; `ce_ghidra.disc_trims()`). A region that is
  zero in the package and in a few match states is not free above 801EA000: the draw depth depends on the
  dancers. Notes: `notes/stage_overlay_limit_20261123/HANDOFF.md`.

### Second BAG1 version of a BAG2 character (Strike (BAG1), native id 24, 2026-11-02)

Heat (BAG1)'s recipe again (per-port log `notes/strike1_port/PORTING_LOG.md`); every "one more" wall it
listed was full. What grew, and the rules that came out of it:
- **The relink shift is frozen.** The widescreen and Controller Remap residents are linked at the
  current `relayout.SHIFT` (0x14A0) and refuse any other. Growing the data area, or the archive
  directory copy, moves every global and breaks them. Find room inside the data area instead.
- **Data area (ID_MAJOR_CAPACITY 25):** a side-major table keeps its CAPACITY (32) row stride, but no id
  at or above ID_MAJOR_CAPACITY exists, so a data-area table no longer allocates the last row's tail
  (`native_tables` TAIL_TRIM, ~190 bytes back). FeverClipCount moved to the VsNames slot's tail
  (80052824), CharDrawParam to 80056B48. Other initialised data can take a block after the tables
  (`native_tables.RESERVED` / `reserved(name)`; Gas-O's host values since 2026-11-02).
- **No archive rows are left.** Strike took the last eight identical twins (`native_tables.STRIKE1_TWINS`). Those read
  through unmoved tables (410, 468, 500) need Studio data edits, and three Studio components were retired
  (`tools/strike1_studio.py`). A further port needs another source of rows.
- **Archive directory (Confirmed, Archive_OpenToc 8001F454, readable C in
  `decomp/main_executable/readable/archive_load.c`):** the game reads two sectors (room for 511 entries)
  but copies only 0xFB0 bytes (501) to 8005E7F8, and globals follow at 8005F7A8. Rows still come from
  byte-identical twins whose readers can all use the twin (audit: `notes/strike1_port/ROW_AUDIT.md`).
- **Added-stage list:** grows in place to 8 entries (8004F460..8004F4C8, up to the widescreen block); the
  row is a byte, so an added stage's row must be below 256 (`added_stages.strike1_row`).
- **Character Pool:** the 1st Groove entry of family object k is pool bit 24+k and route 23+k (Heat 24/23,
  Strike 25/24). Strike's bit is saved in expanded-save +91 bit 5, which stored Pander (hidden, never
  pooled). Superseded 2026-11-02: entries are a registry table of up to 8 (`pool_entries`), saved as below.
- **Campaign map:** routes 23/24 use their BAG2 selves' records 0/1 (`campaign_icons.c`, 132-byte room
  full).
- **Stage ring:** 19 slots; each BAG1 version follows its BAG2 self (Strike (BAG1)'s 18 at slot 5). The
  row-43 name table now ends exactly at the host-byte table (800A88CC); a 20th slot needs new room.
- **Stage previews** in row 212 are named (`select_variants.NAMED_PREVIEWS`): Strike (BAG1)'s at
  800DA000, after Heat's portrait.
- **Regional assets:** BAG1 JP and USA Strike share clips byte for byte; the JP model, second model
  TIM and overlay differ. Take a region's model, TIMs and overlay together, and its song with the same
  region's chart (JP table 8004D980).
- **Type-2 nodes vanish on stages (pitfall, 2026-11-02).** A model node of type 2 reuses another node's mesh. BAG1's
  stage draw takes them; BAG2's (`Stage_DrawNode 80029DBC`) draws type 1 only, silently. Strike's prison lost 30 of 44
  nodes and every static test passed. Use `bag1conv.expand_reused_meshes` for a stage model; the mandatory gate
  now fails on any type-2 node in a ported stage. Evidence: `notes/strike1_port/STAGE.md` s10.
- **Compare every new stage with a BAG1 run.** Boot the BAG1 disc on a task emulator and put the same shots side by
  side (`notes/strike1_port/runtime/bag1_jp/`). The Japanese disc confirms with Circle; the USA one needs a second
  Start after the unskippable intro. Without the comparison the missing prison looked like a plausible dark stage.
- **A 4:3 screenshot with WIDESCREEN on looks too narrow.** The card copy used in these tests had the option on, so 3D
  draws at 1.2 instead of 1.6 (world-screen row 0). Dancers then seem closer than BAG1's although both start at +-784;
  read the anchors instead of judging from the picture.

### First roster port with its own stage and two songs: Kelly (BAG1) ("Kelly (1G)", roster id 33, 2026-11-07)

BAG1 Kelly (id 4, `P_KERY*`, `ST_KERY`) on BAG2 Kelly (template 4), Kelly's variants 03/04, stage 20 after BAG2 Kelly's
stage in the ring. Tools `kelly1_assets.py`, `kelly1_overlay.py`, `kelly1_stage.py`, `build_kelly1.py`, `kelly1_studio.py`;
gate `test_kelly1_port`, `test_kelly1_overlay`. Handoff: `notes/kelly1_port/HANDOFF.md`, `STAGE.md`, `OVERLAY.md`.
- **Stage objects can arrive as arguments (pitfall).** BAG1 stage DRAW gets the stage object in a0 (BAG2's callback passes
  BAG2's: runtime 800B2660 = *(8008A2C8)). `fieldflow.py` seeds only from `800979D4` loads, so a routine that takes the
  object as a parameter is invisible to it. Kelly's 801E1E78 wrote nodes 3..6's transform scale through BAG1's `+0x0C` at
  BAG1's stride (`index << 8`, +0x308..+0x310): the first frame built a broken GPU packet and `DrawSync` never returned
  (native Kelly hung there too). A shift cannot become the 0xB0 stride, so the branch is reassembled for BAG2's layout in
  the private gap (`kelly1_stage.NODE_SCALE_FIX`). For every new stage grep `0x..(\$a0..a3)` and node-stride shifts too,
  and bisect a stage hang by stubbing routines from a breakpoint at DRAW (`notes/kelly1_port/runtime/stub_probe.py`).
- **Static call tables in stage data** (801E39E0: four code words) are relocation entries like runtime-built ones; the body
  keeps its load address, so the words stay valid. Assert them from the body (`STATIC_TARGETS`).
- **Zero-fill dead overlay ranges you do not fill.** A template's retired code left behind a smaller C block is still
  analysed by the global relink, which stopped on a retail lui pair (`unexplained use`). `kelly1_overlay.compile_side`
  returns every replaced extent padded with zeros, so `native_tables.linked_ranges` keeps all of it as built.
- **Two songs for one stage (history; superseded 2026-11-18 by the soundtrack variant groups):** the record header's last halfword was `alt_track` / `alt_bit` (`roster.py`, `roster.c`
  `Roster_StageLoad`): the alternate track plays while that bit of save byte +0x3B (cleared[28], expanded layout, which
  no id uses) is set. Kelly: USA track 16 (default), JP 19 (BUST2_03 channels 0/3, the last filler channels), one chart
  (the regions' charts are identical). Duration and level entries are Studio edits. The next port needs extended
  BUST2Exx channels (s7a Song).
- **XA track map (2026-11-12; full map 2026-11-18, `tools/xa_track_map.py`, `notes/arcade_songs_20261118/`):** a song's *logical*
  track (length/level tables, route, chart, registry) no longer has to equal its disc slot. A song placement from
  `song_placements()` may carry `track` (a number from `python tools/xa_extend.py logical`) with `file`/`channel` any slot
  from `python tools/xa_extend.py slots N`; a mapped slot's own number must not be requested by an ending list
  (`eligible_physical`). The final link installs one map byte per logical track (file 5 bits, channel 3 bits);
  `xa_track` in `bag1_ports.json` stays the logical track. Test: `test_xa_track_map` (in the gate). Build worktree tests
  with `BAG2CE_MAIN` set (Pinky pitfall).
- **A song's own chart on a native stage (2026-11-18; `tools/song_charts.py`, `decomp/main_executable/c_build/song_charts.c`):**
  Chart_Load asks ChartFor, which keeps the stage's chart unless `Song_Pick(stage)` (this scene's version of the stage's
  song) is one of `CHART_SOURCES`' tracks; then the chart comes from one archive row (64 bytes per chart, read through the
  stage window row at chart time). Slot 0 holding another value than Heat's own chart means an added or roster stage is
  loaded: it keeps its own chart (Kitty-N (1G) still switches its two charts in its stage init). A new song with its own
  tempo on a BAG2 stage: add `(track, chart bytes)` to a `charts()` source; at most 32 charts. Test: `test_song_charts`.
- **Arcade songs (2026-11-18, `tools/arcade_songs.py`):** the arcade's six alternates are on their BAG2 stages (SOUNDTRACK
  25 %, offered after the stage's first play), encoded by the in-repo `tools/xa_encode.py` (no outside encoder; pinned in
  `tools/audio_assets/arcade_songs.json`). Titles: `tools/song_title.py` NAMES; whole arcade strips (`arcade_lettering.WHOLE`)
  and mixed-case lettering (`MixedLettering`) exist for them. The title record is compact (one line, u8 track) to fit the
  timing HUD slots, and the SOUNDTRACK select reserves its band B tag and arrow texels from the title packer.
  The twelve Korean songs (2026-11-19) use the **stage slot**: one 26-word slot in the title bands that
  CE_SongTitle_Load fills with the loaded stage's Korean title from HUD pack child 14 (and writes its record into
  song_titles[]'s last entry); the SOUNDTRACK select shows them from its own VRAM right of the controller hint
  (`select_soundtrack.korean_layout`). Hangul without an arcade strip is lettered by `HangulLettering`. A future title
  that does not fit the bands must be a slot title (one per stage) or find VRAM of its own: the bands are 99 % full.
- **SOUNDTRACK rows for ports (history; removed 2026-11-18):** `tools/options_menus/soundtrack_ports.c` (CE Options Menus 800A6600..800A6DEF, the unused
  tail of the DEBUG heading slot) extends navigation past the packed controller's last row, opens and stores the popup
  itself and draws the row; CE Options Pages holds the label and a six-entry row-y table for the popup choices. Options
  font 1 has no lowercase and had no parentheses: `tools/font_parens.py` adds `(` `)` in blank resident font texels and
  their glyph-table entries. Read the relinked save block at its new address (800548CC), not `relayout.linked()` of an
  old field offset: the block grew.
- **Latent link-time bugs fixed:** `stage_ring` with a roster stage past Studio's 19 slots (stage 19 has no character;
  Burger Dog's shared stage has no `id`).
- **Receipts follow line endings and comment edits:** a decomp header edited without a C import (main's game-flow
  headers, 2026-11-06) blocks every build until `ce_c.py build` re-imports with Studio open (done at this port's
  integration); the timing receipt expects `tools/options_menus/remap_policy.h` with LF endings.

### Roster port on a new template with a companion: Shorty (BAG1) ("Shorty (1G)", roster id 34, 2026-11-09)

BAG1 Shorty (id 5, `P_SYOW*`, `ST_SYOW`) on BAG2 Shorty (template 5), Shorty's variants 03/04, stage 21 after BAG2
Shorty's stage in the ring. Tools `shorty1_assets.py`, `shorty1_overlay.py`, `shorty1_stage.py`, `build_shorty1.py`,
`shorty1_studio.py`, `xa_extend.py`; gate `test_shorty1_port`, `test_shorty1_overlay`, `test_shorty1_stage`,
`test_soundtrack_pages`, `test_xa_extend`. Handoff: `notes/shorty1_port/HANDOFF.md` (OVERLAY.md, STAGE.md, SONGS.md,
SOUNDTRACK.md, TEMPLATE_BRANCHES.md).
- **Executable calls into the overlay by id.** BAG1 80031194 calls 801DC6F4 (her pigtail spring) for id 5 and 800392B8
  calls 801DA9F0 (Columbo's node map, stored in her file) for id 12; Kelly's file has the same pattern (80031100 ->
  801DB5A0). BAG2 has the same shape: the pose branch 8002C0F4 has id-4/5/7 cases that call overlay code. A roster slot
  is id 25/26 and takes the generic branch, so template-specific executable paths need roster support
  (TEMPLATE_BRANCHES.md).
- **Companions.** Her model package's child 2 is Columbo (BAG1 `P_PET_A2` child 0), a second actor the executable creates
  for id 5 only; it is not a prop (the registry has no `prop` for her).
- **Model package limit** is Heat's row (340,816 B): her BAG1 clips and Columbo make 314,092 B, more than BAG2 Shorty's row.
- **Songs in extended ending files** (`xa_extend.py`, first use): USA track 200 and JP track 203 in BUST2E22 channels 0/3;
  the file grows from 3,008 to 24,600 sectors (+21,592, two songs for one extension, with the silent rows after the
  cutoff). Ending files are found by name, so the later LBAs simply move.
- **Kelly (1G) follow-up (2026-11-10)**: her pose with the hair spring (BAG1 801DB5A0, called by the executable for id 4)
  stands at BAG2 Kelly's id-4 pose entry +0x3AEC and her record takes `template_branches`
  (`notes/kelly1_port/OVERLAY.md` s9).
- **Columbo's jump-off** is on (`notes/shorty1_port/TEMPLATE_BRANCHES.md` s6).
- **SOUNDTRACK pages** (history; removed 2026-11-18) replaced Kelly's single row 5: a PAGE row with the Controller Remap arrows, four songs a page, rows
  from the registry (`soundtrack_rows.py`); `kelly1_studio.py` no longer compiles the row.

### JPN character, USA stage, one song: Hiro (BAG1) ("Hiro (1G)", roster id 35, 2026-11-13)

BAG1 Hiro (id 8, `P_HIRO*`, `ST_HIRO`) on BAG2 Hiro (template 8), Hiro's variants 03/04, stage 22 after BAG2 Hiro's stage
8 in the ring. Tools `hiro1_assets.py`, `hiro1_asset_export.py`, `hiro1_overlay.py`, `hiro1_stage.py`, `build_hiro1.py`,
`hiro1_studio.py`; gate `test_hiro1_port`, `test_hiro1_overlay`, `test_hiro1_stage`. Plan and evidence:
`notes/hiro1_port/PLAN.md`, `HANDOFF.md` (OVERLAY.md, STAGE.md).
- **Mixed regions are allowed when each piece is self-consistent.** Character from JPN (user rule: the cigarette), stage
  from USA: the regions' ST_HIRO differ only in the floor logo (BUST A MOVE / BUST A GROOVE) and in the overlay being
  compiled against its own executable; the stage tools are built on SCUS_942.63. Compare every child of both regions
  before choosing (`notes/hiro1_port/PLAN.md` "Region choices"), and take a region's model, TIMs, overlay, SFX and name
  calls together.
- **A template may already have BAG1's texture layout.** BAG2 Hiro descends from BAG1 Hiro: three model TIMs in both, and
  BAG2's costume-2 third TIM is 64x128 like BAG1's costume-2 one (costume 1: 32x96 against BAG1's 18x96). Place costume-2
  TIMs at the template's **costume-2** package positions (rows 167/168), not costume 1's.
- **One song in a channel an earlier extension already paid for.** BUST2E22 was grown to 24,600 sectors for Shorty (1G)'s
  2907-row songs; his 2906-row USA song takes its eligible channel 6 (track 206) with no disc growth. When one regional
  song is chosen, a single `xa_track` with no `alt_track` needs no SOUNDTRACK row (`soundtrack_rows.py` lists only records
  with `alt_track`). Check `xa_extend.py channels` before choosing a file: a song longer than the file's rows grows it by
  8 sectors a row.
- **Relocation misses a base register spilled to the stack (pitfall, stage freeze).** BAG1 Hiro's floor-letter routine
  801E23EC loads `lui t8, 0x8005` once, saves t8 at 0x60(sp) and later builds BAG1's packet pointer 80056D48 as
  `0x6D48(t8)` at six sites; `reloc.analyse` does not follow a register through a stack slot, so those low halves kept
  BAG1's address and the first frame took a bus error (native Hiro froze on the stage too). `hiro1_stage.SPILLED_LO`
  rewrites them; `test_hiro1_stage.test_no_unrelocated_lo_half` scans the relocated body for any memory/addiu
  immediate equal to the low half of a mapped BAG1 address. Run that scan on every new stage.
- **A TV that copies the last frame must not reach rows 240..255 (2026-11-25).** In floor mode 0 the same routine draws
  the monitor as a POLY_FT4 textured from the previous frame's buffer (GetTPage(16-bit, x, parity ? 0 : 256)), with
  u/v/w/h from bss 801E4692. Only entering mode 0 from another mode sets them (rows 71..167); INIT leaves the mode at 0,
  so through the intro they are zero, u+w-1 / v+h-1 wrap to 0xFF and the TV showed all 256 rows, the bottom 16 being the
  song-title text (a stripe of glyphs under the picture). `hiro1_stage.TV_RECT_PRESET` writes {0, 0, 0x100, 0xF0} into
  the package's bss (whole frame, visible rows only); `test_hiro1_stage.test_tv_samples_only_visible_rows`; readable C
  `decomp/hiro1/stage/tv_monitor.c`. When porting a stage, grep its calls for GetTPage (BAG1 8004F96C) with mode 2.
- **Fever row with four slots** (BAG2 Hiro's row 21, like Kelly's): two BAG1 routines fill it a, b, a, b.
- **Retail row 13 must keep its size.** Character Select reads its compressed package at 80096FCC and decompresses to just
  after it (80096FCC + rounded size = 800F8CF8); CE loads rows 40/43/212 into the dead compressed copy up to 800F8CF8
  (`select_variants.ROW_LIMIT`). Any change to row 13 (Hiro's JPN icon cell, `hiro_jp.select_sheet`) re-encodes so the
  row stays 400,683 bytes; a shorter row would move the decompressed package into CE's budget.

### Two songs with two charts: Kitty-N (BAG1) ("Kitty-N (1G)", roster id 36, 2026-11-13)

BAG1 Kitty-N (id 7, `P_KITY*`, `ST_KITY`, USA files) on BAG2 Kitty-N (template 7), Kitty-N's variants 03/04, stage 23 after
BAG2 Kitty-N's stage 7 in the ring. Tools `kittyn1_assets.py`, `kittyn1_asset_export.py`, `kittyn1_overlay.py`,
`kittyn1_stage.py`, `build_kittyn1.py`, `kittyn1_studio.py`; gate `test_kittyn1_port`, `test_kittyn1_overlay`,
`test_kittyn1_stage`. Plan and evidence: `notes/kittyn1_port/PLAN.md`, `HANDOFF.md` (OVERLAY.md, STAGE.md).
- **Regional charts can differ.** Her USA and JP songs share sections and beats but not the first beat (870 / 1065) or the
  length. The stage package carries both charts and its init (called by the scene loader before Match_Prepare's
  Chart_Load) stores the chosen chart into the chart slot 8004F280 by `g_AddedStageTrack`. Compare the two regions'
  chart tables (USA 800513DC, JP 8004D980) before assuming one chart.
- **roster.c has no free bytes.** Its freed-RAM region ends exactly at 80060360; a new record header field (32 bytes of
  code) did not fit. Put per-port choices in the port's own stage or overlay code.
- **Reading a byte in a moved table's old slot from port code (pitfall, runtime).** `g_AddedStageTrack` 80052684 is the
  vacated BaseCharacter slot; the global relink redirected her stage's read to the table's new home and the JP song kept
  the USA chart while every static test passed. Read it as `lui; lbu 0x2684(base)` (the native readers' form) and list
  that lbu in `native_tables.EXCLUDE`; check the relinked row of the built disc, not only the generated package.
- **A template whose P1 and P2 overlays differ.** BAG2 Kitty-N's P1 overlay is larger (every entry at P2 offset +
  0x838); `kittyn1_overlay.py` places code per side, and `install()` must get each side's retail overlay.
- **Songs in a second extended ending file.** BUST2E21 channels 1/3 (tracks 193/195), grown to 24,000 sectors; add the
  file to `ce_build.py`'s `port_songs` replacements (only BUST2E22 was listed). SOUNDTRACK rows follow the registry; the
  page tests list the port rows by name and need the new row.
- The floating, flashing KITTY NAKAJIMA lettering in front of the dancers is BAG1's own (checked on the BAG1 disc).

### A pair character: Capoeira (BAG1) ("Capoeira (1G)", roster id 37, 2026-11-13)

BAG1 Capoeira (id 10, `P_KAPO*`, `ST_KAPO`, USA files) on BAG2 Capoeira (template 10), Capoeira's variants 03/04, stage 24
after BAG2 Capoeira's stage 10 in the ring. Tools `capoeira1_assets.py`, `capoeira1_asset_export.py`, `capoeira1_overlay.py`,
`capoeira1_stage.py`, `build_capoeira1.py`, `capoeira1_studio.py`; gate `test_capoeira1_port`, `test_capoeira1_overlay`,
`test_capoeira1_stage`. Plan and evidence: `notes/capoeira1_port/PLAN.md`, `HANDOFF.md` (OVERLAY.md, STAGE.md).
- **The second alien is a companion actor that the executable drives only for raw id 10.** BAG1 and BAG2 both create it
  from model child 2 and pose it from the main actor (BAG1 800305A4..80030770; BAG2 inside Actor_RequestClip, ~20 tests of
  `lbu 4(s1) == 10`). A roster slot with `template_branches` (BRANCH 10) gets the companion (S2) but none of the driving, so
  his overlay drives it as BAG1 does: HandlerA (8002C0A8, before the pose) and HandlerB (8002C768, after pose/draw/shadow)
  copy the main's 23 node matrices with BAG1's sideways 0x200 (scaled by base/124), hands, position, scales and lights,
  then draw it (`decomp/capoeira1/overlay/capoeira1_pair.c`). Both hooks are skipped while paused: the companion is not
  drawn on paused frames (BAG1 drew it). The camera centres on the main (BAG1: the pair's midpoint, 80016B80; a BRANCH site
  at 80013FC8 would add it).
- **S3 now keeps the raw id in v1** (`roster_template_branches`): BRANCH goes to `at` for the id-5 test, so the retail
  10/14 pair split at 80027EC0 never runs for a slot (it would move the main by half the pair offset at dance start).
- **Clip block stays 101** although BAG2 Capoeira's has 118: 101..117 are the companion's clips for the raw-id-10 code,
  and Fever_LoadStep appends the Fever block after the count, shifting Fever requests by 0x11 only for raw id 10/14. With
  118 his Fever would play donor clips.
- **`prop` 0** with a companion: the companion is child 2 and the prop loader would read a child 3 that is not there.
- **BAG1 effect byte 0xFF means "no effect"** (BAG1 80022590 skips the call); BAG2 calls the effect for any nonzero byte, so
  his HitReactionClip row is (200, 0). Declared in the gate as `bag1_victim` [200, 255], `victim` [200, 0].
- **A two-bank name SEDT.** BAG2 Capoeira's P2 name bank holds two VAB banks (both only 0x30A1);
  `capoeira1_assets.single_bank` keeps bank A in the single-bank format `name_bank` expects.
- **BAG2 Capoeira's costume-2 rows 161/162 are already CE-modified** in the base candidate: build from retail frames, and
  do not assert those rows equal retail.
- Songs: one chart for both regions (first beat 650); USA "Capoeira" track 179, JP "Uwasa no Capoeira" track 182 in
  BUST2E19 channels 3/6 (27,152 sectors). E21's free channel 6 holds 3000 rows, too few for a 173 s song.
- Not ported (BAG2-only): the UFO abduction attack, the spaceship (model child 3) and its palette cycle. His attack is
  BAG1's light column on the victim (`capoeira1_beam.c`).
### Robo-Z (BAG1) ("Robo-Z (1G)", roster id 38, 2026-11-14): stage memory, load delays, stage 11

Per-port records: `notes/robo1_port/` (PLAN, STAGE, OVERLAY, research/STAGE11_BAG1.md). Shared rules that came out of it:
- **Stage memory budget (runtime).** The scene loader keeps a stage's model and camera child in a heap; later
  allocations follow it directly and end at player 1's model buffer (800DDF98 at runtime). Native stages keep at most
  102,932 B there; 40 KB more froze the game at the first frame (an interrupt storm, black screen). The stage row is
  also read whole into the load buffer at 800DDF98 (natives at most 517,844 B). Keep a ported stage's model + camera
  child and its file within those (robo1_stage KEPT_LIMIT / FILE_LIMIT, tested). Extra data goes in the stage window
  after the body (below PACKAGE_LIMIT), not in the kept children.
- **Camera child ABI stays 28 entries** (gate). Extra stage paths may follow the list's terminator in the same child
  (the loader 800140EC builds pointers in place and stops there); a stage whose director takes the BAG1 stage-11
  branches reads the common bank only at entries 0..5 and 10, so the other common entries may be 1-frame stubs.
- **Load delays in hand-written stage asm.** Unicorn does not emulate them; DuckStation does. Robo-Z's roster reader
  used a loaded byte in the next instruction and his boss never appeared. Every hand-written block needs a static
  hazard check (test_robo1_stage.test_no_load_delay_hazards_in_the_stage_code).
- **Final-address reads in a stage row.** A RESERVED block in the new data area (e.g. RosterState) has no Studio
  address, so the global relink shifts a read of its final address by SHIFT. `native_tables.linked_ranges` now asks a
  stage module for `linked_ranges(base)` (words kept as built); EXCLUDE only covers table readers.
- **BAG2 stage 11 (Robo-Z Gold) in Debug Stage Select.** The first stage INIT of a debug match already applies the VS
  rule (the Robo-Z Gold side is the giant), but Pause > RETRY re-runs INIT under game type 1 and the CPU became the
  giant (runtime-confirmed on candidate 83c21997). `tools/robo1_studio.py` stage11_edits makes a debug match
  (g_CE_DebugRoute[0] == 3) take the VS branch; test_robo1_studio runs retail and edited INIT for every case.
- **Root motion on a stage-11-style ported stage:** BAG2's Clip_RootOffset divides root motion by 8 only on its own
  stage 11; robo1_studio.root_motion_edits adds "track 198 and the stage's per-actor tiny flag" in place (retail
  results unchanged elsewhere, tested side by side).
- Table pitfalls: CharAnimBlock (80056704) is u16[18][2] (Robo-Z Gold's Fever row is 28, not 47); the retail id-11
  HUD label reads ROBO-Z GOLD (the port crops ROBO-Z).

### Columbo (BAG1) ("Columbo (1G)", roster id 40, 2026-11-25): a clone on a shared roster stage

The last BAG1 character. Per-port records: `notes/columbo1_port/` (PLAN, OVERLAY, HANDOFF). Shared rules that came out of it:
- **A clone's overlay can be its base's code.** BAG1 Columbo (id 12, `P_PET_*`) is BAG1 Shorty's clone: his overlay's
  node map, candy attack and its eleven helpers are byte-identical (masked) to routines in her file
  (`notes/columbo1_port/research/cmp_shorty.py`). Compile the base port's C again with variant macros (one candy
  implementation, `decomp/shorty1/overlay/shorty1_attack.c`), and prove the base port's bytes unchanged.
- **A character may share a roster character's stage** (`stage: {"shared": "Shorty (BAG1)"}`): `roster.stage_entry`
  now resolves a roster host's own stage (row, call, track, host values, stride), so both records load the same
  stage; the song pick keys on the host's track (the `soundtrack_songs.json` group lists him as an owner). Like Burger
  Dog he has no stage row, id or ring slot (stage 27, roster id 40's, stays unused).
- **Roster ids may skip a number**: id 39 (rows 632..638) is left to the unmerged Banbi slot. Record rows and icons are
  per id, so a gap costs nothing.
- **BAG2's id-12 executable branches are the companion's** (8002C0B8 pose hook for side + 2, 800308C4 node map in
  Actor_LoadCompanion), so a roster slot on template 12 needs no `template_branches`. BAG1's id-12 branches are the
  floor offset -64 (800309D0, `bag1_draw_offset`) and the companion loader's direct node-map call (800392A0).
- **His model TIMs are Shorty's sheets** (P_PET_A1 children 4/5 = P_SYOWA1 4/5). The HUD label strip may cover her
  body texels, which his model never samples: `columbo1_assets.label_place` checks his UVs and the code's texel areas
  (candy sprite, blink frames) instead of empty texels.
- **The rival pool holds nine entries** (user, 2026-11-25: "expand the pool"). Entry k is pool bit 23 + k (24 + k
  until then): bit 23 is the reserved / RANDOM cell's, which is never a pool member. The save bits did not move
  (old cards keep their entries); entry 8 (Columbo (1G), [12, 40]) is bit 7 of save +0x3A. PoolEntries is 20 bytes.
  A tenth entry needs a wider pool word (select_pool.c, select_variants.c). Rival-pool and port-registry tests cover it.
- **Pool editor split icons** (user, 2026-11-25): a family with a BAG2 self and a 1st Groove entry shows the BAG2 self
  on the icon's left half and the 1st Groove entry on its right half (select_variants.c `pool_icons`, table
  `pool_split` generated by tools/select_variants.py): only one chosen draws the other half again at POOL_DIM (a
  subtractive tile also darkened the background at the icon's transparent corners). The package gained two pieces from
  the SOUNDTRACK package's spare room: `.ext4` 800E6F48..800E7000 (robo_bits; select_soundtrack.PACKAGE_LIMIT moved
  down, 4 bytes left there) and `.ext5` 800ECFA0..800ED000 (current; GAPS['b'] shortened, 4 bytes left).

### Giant Robo-Z on either side (2026-11-14, both Robo stages): shared findings

Record: `notes/robo_giant_20261114/HANDOFF.md` (BAG2 stage-11 map `STAGE11_SIDE.md`, kind-11 site scan
`STAGE11_SITES.md`). User rule: a Robo-Z (BAG2 Robo-Z Gold or Robo-Z (1G)) is a giant on either side of either Robo
stage, in 1P, VS and Debug Stage Select; supersedes the 2026-11-13/14 "CPU Robo-Z in 1P only" and "debug = VS" rules.
- **"Is this dancer a Robo-Z" from Studio code: BRANCH[id] == 11.** `roster_template_branches.BRANCH` (80028A00, code
  area, final exe only) is the identity for native ids and holds a bound slot's template when its record takes
  `template_branches`; a template with no id-specific BRANCH code (11) can take it purely as an identity marker. No
  resident code was needed (the roster code area has 0 bytes of slack: Roster_Bind cannot grow).
- **BAG2's own stage 11 had exactly one giant** (`g_Stage11Side`, the other side 1/14 in the helicopter); retail
  has no "both giant" value. Two Robo-Zs there (2026-11-15) store -1: rider tests then never match, six executable
  "this dancer is the giant" tests jump to thunks in the stage overlay that substitute the dancer's side, the INIT
  hides the helicopter and the placement puts both on the giant matrix (`robo1_studio.py` 1d,
  `notes/robo_giant_20261114/STAGE11_BOTH.md`). Do not change the stage kind byte for such a mode: it also indexes
  nine per-stage engine tables (callbacks, chart, clip groups, timelines) and kind-specific camera/shadow constants.
  A CE `j` from the executable into a stage overlay must be named in `relayout.MAIN_OVERLAY_ENTRIES`, or the relink's
  dataflow follows it into every overlay sharing 801DB1B8 and refuses the build.
- **BAG1's stage-11 OT offset matters for tiny dancers.** BAG1 800379D8 sorts the stage 0x24 OT entries deeper on
  stage 11 (every match), or the large roof quads (OT slot = average of two corner depths) hide the 1/8 dancers' feet.
  BAG2's equivalent is the per-node s16 OT bias list at g_StageObject+0x10 (Stage_DrawNode adds bias*4 to the OT
  pointer 8006EE88 around Mesh_Draw; no clamp anywhere, depth = (SZa + SZb) >> 3).
- **Hiding a stage node** = its type word +0xA0 = 0 (Stage_DrawNode draws type 1 only). Faces the hidden node always
  covered may be untextured (BAG1 left the walls behind ST_ROBO's left building as flat F3/F4 polygons):
  `robo1_stage.texture_hidden_wall` copies the wall's own FT4 quads down, snapping to its vertex grid.
- **BAG2 characters' attacks on a BAG1 stage-11 stage: the rider view** (2026-11-15, `tools/stage11_view.py`). Kind 0
  hosts never took BAG2's per-overlay kind-11 "rider" branches (effect sizes /14 or /10, radii, ring particles), so a
  tiny BAG2 dancer's attack effects were full size and partly at street height. The real kind cannot become 11 (92
  other kind-11 tests: camera, Actor_BindData/RequestClip scaling, Clip_RootOffset, and calls into BAG2's stage-11
  overlay at 801E3C1C/801E3C78). Instead the stage object loader's `sb`/`sh` of byte 0 / +4 widen to `sw` (bytes 1..3,
  6..7 were heap leftovers), and every attack/effect kind-11 test reads the kind from **+3** and its rider scale from
  **+6** (one-word offset changes: 15 in the executable, 1..21 per dancer overlay, 456 in 70 overlays). BAG2's stage 11 INIT
  sets +3 = 11, +6 = +4 (retail results unchanged there); a BAG1 stage-11 stage sets +3 = 11, +6 = 690 and
  g_Stage11Side (its giant side, 2 = both tiny) every frame. Every other stage keeps +3 = 0: nothing to reset.
  Pitfalls: a build step that rebuilds an overlay from retail by checksum (Hiro's JP smoke, `hiro_jp.view_patched`)
  must accept the view patches; "BAG2 X is untouched" guards compare `stage11_view.unview(built, retail)`; BAG2
  Capoeira's costume-2 rows 161/162 have no Studio component (not patched); Comet's and Sushi Boy's tests that index
  actor[g_Stage11Side] keep the real kind (side 2 would read past the actor table).
- **BAG1 ports' attacks on both Robo stages** (2026-11-15). Most ports already size their effects by the dancer's
  base scale (`len()` / `bag1_len` / `own_len`), so a tiny or rider port's effects shrink with it. Fixed-size BAG1
  effects use `decomp/ports/port_rider.h` `port_rider(actor, v)`: v / 14 for BAG2's helicopter rider, v / 8 on a BAG1
  stage-11 stage (BAG1's own tiny-dancer rule), unchanged elsewhere. Users: Hamm's and Burger Dog's burger (draw
  size; Hamm's rise), Frida's wolf (frida_fx.py reflect build, asm). A new port with a constant-size effect must
  take port_rider() too.

### Retry, landing and camera fixes on Robo-Z (1G)'s stage (2026-11-19): shared findings

Record: `notes/robo1_stage_fixes_20261119/HANDOFF.md`.
- **Retry re-picks a 1P CPU opponent from the route table** (every roster port, every stage). Pause > RETRY re-enters
  Match_Prepare (Game Flow 800962F4) with g_FlowSubStep 0: 80096374..800963D0 writes the route value (a roster
  character's raw id, e.g. 38) into g_PlayerCharacter[cpu] and the CPU costume helper resets its costume, but step 0
  skips Scene_LoadStep while g_RetryRequested is set, so Roster_Bind never mapped it back to slot 25/26; step 3 re-runs
  Actor_BindData (a ported stage sees a fresh bind). Robo-Z (1G)'s giant rule then failed and he was placed tiny on
  the other rooftop. Fix: the helper at Main 800187E8 tail-jumps to RETRY_CPU (`roster.retry_cpu_hook`, in Frida's
  retired CPU costume helper 800449EC): on a retry, a re-picked id equal to g_RosterBound[cpu] whose loaded packed
  byte is the slot gets the slot id and the loaded costume back. Test 1P campaign Retry against a roster CPU, not only
  Debug Stage Select (where the human side holds the roster character and is never re-picked). Still open (not
  roster-specific, retail-shaped): in Debug Stage Select the CPU P2's id is re-picked from the debug route on Retry
  (Comet's id became 1 or 8 while Comet's model stayed).
- **BAG2's camera shake never reached a BAG1-director stage.** Exe_FrameUpdateA applies g_CameraShake (8005E4C8;
  shake 8001510C, decompiled in `robo1_stage.c` Robo1_ReapplyShake) to eye/target at 80013DF8, just before the
  80013E18 call a ported stage takes over; the BAG1 director then copies its own pose over both. Robo-Z (1G)'s stage
  re-applies the same offsets on the final pose. The other ported stages (shared `camera.c`, receipt-hashed) still
  drop every shake (e.g. Robo-Z Gold's hand code 0x834 there): move Robo1_ReapplyShake into the shared camera with a
  Studio C import.
- **Robo-Z (1G)'s landing**: CE stands a 4-beat descent (Y is up in actor coordinates: hidden at anchor + 0x1000)
  in for BAG1 clip 84; that clip's frame-44 events (sound 0x2D04, hand code 2100 = 0x18 frames of shake) now fire at
  the landing. His ordinary intro clip (BAG2 clip 72 = BAG1 62) also plays 0x2D04 at its frame 15, mid-descent; left
  as is.
- **Pander's stage (stage 6) after any added or roster stage** (black screen, song playing, no pause; first seen as
  STAGE SKIP from Robo-Z (1G) at campaign node 15 into Pander's node 16, but not specific to Robo-Z or to the skip).
  Scene_LoadStep state 4 reads stage 6's random row (238..240) with a direct Archive_StartRead at 80034198; only the
  other branch (800341C0) goes through the Dance View wrapper 80038EBC -> AddedStage_Load -> Roster_StageLoad ->
  Frida_StageLoad, which zeroes g_AddedStageTrack and restores native stage 0's 13 host words, among them the per-frame
  `jal` at 80013E18. So Pander's stage kept the previous ported stage's per-frame jal into the stage window.
  `added_stages.install` (PANDER_READ) points 80034198 at the same wrapper. Any new stage path that bypasses that
  wrapper must reset the same state.
- **Small-vs-small camera on stage 25** sits near rooftop height in the director's shots; the eye is lifted by a
  quarter of its horizontal distance to the target while no giant dances (song started, not Fever/results).

### Beta report fixes (2026-11-27): shared findings

Record: `notes/beta_fixes_20261127/HANDOFF.md`.
- **Rider-view picks must not set stage-11 event flags (Jammer crash on stage 25).** BAG2 Heat, Tsutomu, Columbo,
  Shorty and Michael Doi answer a hit on the stage-11 rider by setting a private flag in their own overlay; a per-frame
  routine turns it into `801E3C78(4, 0, 0, 8)` (BAG2 stage 11's helicopter / claw event) gated by the flag ALONE, not
  by a kind test. Moving their kind test to the rider view (+3) made the call run on Robo-Z (1G)'s stage, where
  801E3C78 is BAG1 ST_ROBO crowd code: the game faulted at the hit (EPC 801E3D50 / garbage). `stage11_view.select()`
  now skips any kind test whose 11 arm stores a flag that `stage_call_flags()` finds gating a call into the stage
  window without a real kind test (10 tests, 20 words with costume 2). A new port or a new rider-view site must keep
  this rule; `notes/beta_fixes_20261127/scan_rider_flags.py` lists the paths.
- **Ending height table (black credits).** The ending actor-script step adds `g_EndingHeight[id]` (Stage Play
  8009A17C, 18 entries: hidden characters' ending models are lifted) to the winner's record Y. Ported ids (>= 18) read
  past it (Frida -32759, Hamm +32008, Gas-O +5508, roster slots 0x801D): the winner stood far off the studio floor and
  the camera followed him into empty space. `tools/ending_height.py` adds nothing for ids >= 18 (ports dance in their
  match models, which stand on the floor). Any new per-character ending table must be checked the same way
  (`decomp/endings/readable/ending_identity.c`).
- **Clip-start prop reset.** BAG2 and BAG1 both send a dancer's overlay its prop resets when a clip starts (events
  1, 4, then per character through a jump table: Strike 0x44D/0x44F/0x457/0x459; BAG1 Hamm and Burger Dog
  0x514/0x516). Ported ids fall outside BAG2's 17-entry table, so a port whose clips draw a prop and rely on that reset
  keeps it forever (Strike (1G)'s guns). `tools/port_clip_reset.py` routes id 24 to Strike's case; check a new port's
  clip events (`notes/strike1_port/research/clip_events.py`) for props that are only ever put away by the reset.

## 7a. Adding a character (2026-11-02, read this first)

Adding a character is a registry record plus assets. Design, measured limits and evidence:
`notes/character_capacity/DESIGN.md`. Older sections above describe how earlier ports found room; do not repeat their row and byte hunts.

**Identity.** Ids 0..24 are fixed and have their own table rows; none is free. Ids 25 and 26 are **loaded slots** and ids 27..31 stay unused.
A new character is a **roster id from 32** (`roster` in `tools/bag1_ports.json`, up to id 87). It can be picked (a select variant's `identity`), be a
campaign rival (a route value) or be anyone's opponent, because `g_PlayerCharacter` holds a whole word until the scene loads. `Roster_Bind`
(`decomp/main_executable/c_build/roster.c`, entered from the first instruction of `Scene_LoadStep`) then writes the character's record into the slot's rows of the
ordinary tables, and everything after that sees id 25 (P1) or 26 (P2). Packed bytes, actors and all table readers are untouched. Never read `g_PlayerCharacter` as a table
index before that call, and never save a slot id: it does not say who the character is, `g_Roster[side]` does.

**The record** (`roster` entry): `name`, `id`, `template`, `overlay`, `rows`, `winner_voice`, optional `hit_reaction`, `vs_name` (`text`), `name_label`, `draw_param`,
`map_icon`, and `stage` (`id`, `track`, `module`, `name_from`). `tools/roster.py` builds the on-disc record from these at link time. Also add the finished port to `ports`, as the gate
requires; `requires: port:<name>` in a variant then releases it.

**Rows.** Use `archive_dir.put_row(data, row, body)`, with rows from 568 up, about 8 per character. There is no twin hunting any more. These rows are in the file's directory only: the character's
record points the RAM directory's window rows (557..567) at them when it binds, so it costs one RAM row, its record row (501 + id - 32). A row may be any size up to 1,048,560 B. `Archive_StartRead` returns a size rounded up to 16 B, so
never rely on an exact size; the sector count read stays exact.

**Stage.** Stage ids 19..31 belong to roster characters 32..44 in order, and the entry lives in the record: same base 801DB1B8 and same host values as Gas-O's, with its own per-frame call.
Add the stage to `stage_ring` in the registry, in the order the ring should show it. `tools/stage_ring.py` derives every synchronized site at link: no Studio edit, no
`<port>_studio.py`. The ring holds 32 slots, and a stage id has to fit the 32-bit availability mask.
Keep `PACKAGE_LIMIT`, and compare the stage with a real BAG1 run.

**Song.** Tracks 16 and 19 are the last free filler channels. After them, extend a short `BUST2Exx` ending file: 89 of its channels are silent, and their track numbers,
duration and level entries already exist. A channel plays as long as its file, and existing clips keep their sectors. Measure with `notes/character_capacity/research/xa_channels.py`.
Any channel that is silent in the retail ending file may take a port song (`xa_extend.eligible`). The ending backstory
themes that once owned some channels and moved tracks on channels 2/4/5/7 were removed 2026-11-13.

**Rival pool.** A character without its own select object needs a `pool_entries` entry (`[family object, route value]`, at most 9 since 2026-11-25). Entries 2..7 are saved in `cleared[27]`
bits 0..5, which old cards hold as zero, meaning not in the pool.

**Select.** Ids in a variant are `identity`. The 24 cells are not growing, see the open question in `DESIGN.md` section 8.

**Test.** `tools/capacity_fixture.json` with `BAG2CE_PORT_FIXTURE` and `tools/capacity_variants.json` with `BAG2CE_SELECT_VARIANTS` build a throwaway id 32 into a test image; the
cases are in `notes/character_capacity/runtime/rt.py` (`rostervs`, `rosterdebug`, `roster1p`, `rostercpu`). `ce_build.py` refuses a fixture without `--out`. Never register the fixture.

**Rules that came out of it.**
- `test_port_registry` is in the mandatory gate: rows unique, roster rows above the RAM directory, window rows empty on disc, the data area and freed RAM fit, the freed-RAM addresses Studio C uses still match.
- Freed RAM (`archive_dir.FREED_START`..`FREED_END`, 8005FC98..80060368) is loaded with the executable because the startup clear at 80038270 begins after it. New initialised data goes there
  through `native_tables` (`freed=True`, `FREED_RESERVED`). Studio C names these at their Studio address, final minus `relayout.SHIFT`.
- Endings (2026-11-06): every id >= 18 (native-id ports, roster slots and roster ids) takes the secret character ending (id 12's credits-only scripts, host row 320) with its own match model; Frida and Hamm (id 0, costume >= 2) already did. A new port needs nothing for this; run its ending through DEBUG > ENDING VIEWER (which now commits like ONE PLAYER) and report it. Rules: `decomp/endings/readable/ending_identity.c`, gate `test_ported_ending`.
- Select reopens its cursors from the stored characters. Ids >= 19 go back to the cell the commit picked (`Roster_SelectOpen`), so a port need not be its own cell's number.

## 8. Studio workflow for a new port

1. Generators produce assets and the initial overlay; build the candidate.
2. `python tools/ce_ghidra.py expand` adds components for new DBI blocks
   (new archive rows need an `overlay_identity` mapping first).
3. Run `BAG2CE_Setup` from the registered scripts directory
   (`C:\Users\NinSe\ghidra_scripts\BAG2CE_Setup.java`) to import them.
4. Apply guarded edits (scripts like `notes/hamm_port/fixes_20261024.py`,
   `tools/hamm_burger.py`). The patch endpoint rejects touching ranges: merge
   adjacent changes. Saving can return PROGRAM_BUSY right after a disassembly;
   retry.
5. `BAG2CE_BuildCandidate` (or `python tools/ce_c.py build` for C) exports and
   builds. Programs that share a baseline (costume copies) need the same edits.

## 9. Testing checklist (cold boot, persistent card, no save states)

2026-10-28 shared allocation update: the recovered 68-byte campaign route backup
now resides at Main 8004F41C in the vacated CharDanceBytes slot. It must not be
placed at 8004F190: AddedStage_Load owns 8004F18C..8004F24B. The remapping helper
uses 8004EDCC..8004EFA7 and HUD name records use 8004F00C..8004F18B. See
`notes/controller_remap_players_20261028/HANDOFF.md` for the candidate tests.
The Main selection shim's jump at 8003FA5C to 800A2124 belongs to Select
Extension, returning to 8003FA64. `relayout.MAIN_OVERLAY_ENTRIES` records that
ownership. Following the same target in CE Options Menus propagates a stale
Main global base into unrelated compiled C and corrupts its member offsets.

- Select: both costumes from both buttons, P1 and P2; name, art, profile.
- Ordinary title-menu ONE PLAYER: native and added characters, route map,
  connector lines, stage number, names, NOW LOADING and transition to gameplay.
  This is separate from Debug Stage Select, which skips the campaign map.
- Fight as the character and against the CPU character (Debug Stage Select
  stage slot, or the route value), on its stage and on a native stage.
- **Player 1 plays as CPU at difficulty 80 (user rule, 2026-10-28; first 40, raised to 80 so
  the ported character performs well enough to reach Fever).** When
  testing a ported character, make P1 CPU-controlled and set `g_CpuLevel`
  (0x8005FB51) to 80, at linked addresses (`relayout.linked`). Not
  `g_MatchSide` +0x2A: that is `result_kind`, not a CPU flag.
  Harness: `notes/pinky_port/runtime/moves/pinky_moves.py --cpu 80` (demo control
  during the dance via g_GameType 0, 1P restored two beats before the end).
- Attack: launch with R1 and watch both a landed hit and a dodge/counter.
- Stage: animations, objects staying in place, every hype level, intro camera.
- Character movement: sample +14B8/+14C0 permanent anchor against +1524/+152C
  spawn anchor on BOTH sides through ordinary moves, 4/8-beat finishers,
  looping/clip changes, attack and recovery. Positions +810/+818 may move with
  the local dance. Staying inside the viewport is not sufficient. Reuse the
  real-input/anchor harness in notes/hamm_movement_20261024/. Record exercised
  clip IDs and anchor ranges, both costumes and a native character control.
  Full-match score/result tests alone do not cover this.
- Scores high enough for every threshold (hype 1/2, Fever) at least once.
- Song: first note on the beat, the end of the chart, the duration table.
- Finish the match, not only its last scored beat. Observe YOU WIN / YOU LOSE,
  music stop, the result camera releasing its wait flag, and automatic return
  or the correct next mode. Record time from result to transition. Test both
  new ports after changing a shared asset builder. Never report a full pass
  from a harness that stops at the final beat.
- Load delays: generated MIPS must not read a loaded register in the next
  instruction; DuckStation emulates the delay slot.
- Other modes: Practice (bar-timed input, points rise), Dance View (program a
  route with the pad: the dancer must leave clip 71 and play its own stage and
  song), DEBUG > ENDING VIEWER (credits-only ending through to the title).
- Record what was not tested.

Shared select-art rule (2026-11-02): use registry portrait -1 for missing port art.
Hamm, Pinky and Gas-O now leave the portrait area empty, including the former Bi-O
substitute. Keep Frida/Burger Dog custom art. Heat uses tools/assets/heat/select_art.png,
152x227 bottom-aligned (Y=13) in a 152x240 slot, appended to row 212 at 800D0000.
The variant uploader uses a distinct empty-art cache key and a fully transparent
CLUT; preserve this on cursor moves, back steps, both sides and stage select.
See notes/heat_select_art_20261102/HANDOFF.md and tools/test_select_portraits.py.

Gas-O select art (2026-11-03): supplied art in tools/assets/gaso/select_art.png (324x835, git-ignored path: add -f),
scaled with the 8/5 texel aspect from source rows 0-539 and columns 66-279.75 (crop at the upper leg, whole mask kept), top-aligned, mirrored, at row 212 800DD000. Record 21 is
his native Bi-O copy: replacing a record's image needs key bit 0x20 (portrait_key), because a native cursor move
caches key [object] in st.shown and the upload is otherwise skipped. Keep package-only defines in select_variants.c:
select_variants.h is a ce_c input, so editing it forces a Studio sync. Hamm and Pinky remain empty (portrait -1).
See notes/gaso_art_20261103/HANDOFF.md.

Shared actor geometry correction (2026-11-03): the132/85 stage scale must also
scale the model reference offsets actor+1534/+1538/+153C, once under the base-scale
guard. Native8002B40C derived them from model+18/+1C/+20 times bind scale /4096.
The Y value is camera height, not an independent fixed character constant.
Hamm camera.c calls its existing mapped scale helper at801DB4F0, avoiding a second
copy in the bounded camera block. Frida stores the same helper in its angle-code
reservation. See notes/gameplay_fixes_20261103/PORT_HANDOFF.md.

Shared gameplay follow-up (2026-11-04): Combo/freeze retains retail y166. The
name-font hints read Attack R1 below the fourth-box timing indicator and red
Dodge L1 above it; during response beats3/4 and4/4 Attack becomes Parry. Only the
binding glyph bounces. Prefer L1 for the displayed dodge while keeping both
L1/R2 effective defaults and explicit saves. Fade unavailable Attack/Parry over
8 game ticks. Start the solo fade12ticks before the two-beat exclusion boundary
(8fade+4buffered-display lead), so no final dark glyph remains at that boundary.
Native beat counters count crossed timestamps: after launch index4, response
beats3/4 and4/4 are indices7/8, not6/7. The counter test fails the earlier window.

Hint follow-up (2026-11-12): the Attack word now reads JAMMER (new CE J from TSUTOMU's U,
M from COMET; sheet rect 124,224,99). Its solo cutoff moved from BeatTimes[end-3] (two beats) to
BeatTimes[end-5], four beats: native D6d launches only with g_SectionBeatsLeft > 3 at the bar judge,
so the whole last bar before a solo is dead. See notes/jammer_hint_20261112/HANDOFF.md.

The shared widescreen pillarbox DISPENV must be word-aligned. Original libgpu
80048840 reads its final flags/pad with lw at env+16. The old CE record527DA caused
AdEL/BadVAddr527EA on CONTINUE; .balign4 places it at527DC, still32/36reserved bytes.
The actual original load reproduces the old fault in test_widescreen. Ordinary
1P Kitty loss/CONTINUE now counts down to title states6/7 with the card unchanged.
Only Hamm's camera linker imports external Bag1Stage_ApplyActorScale at801DB4F0;
other stages keep their local helpers. Do not add an unconditional absolute
symbol that hides those local function addresses in generated reports.
See notes/gameplay_fixes_20261103/PORT_HANDOFF.md for exact evidence and limits.


### Combined gameplay candidate validation (2026-11-04)

See [the final gameplay handoff](../notes/gameplay_fixes_20261103/FINAL_HANDOFF.md)
for the shared HUD, claw hold, model-height camera references, end-pose hold,
Fever/save allocation and native ending-clamp fixes. The canonical candidate
passed326 port,12 widescreen and3 Options gates plus ordinary campaign, VS,
Debug, attack/solo/CONTINUE and Gas-O portrait checks. Source remains secured in
the isolated integration checkout while independent primary edits are dirty;
rebuild from that checkout until source integration into primary is available.
Particle, early win-pose timing, intermittent Mix and broader camera-jitter
reports remain explicitly unconfirmed. Hardware and exhaustive seed/roster
cross-products are not established by the passing checks.

Shared CSS/HUD layout (updated2026-11-05): the static CHANGE VARIANT: L1/R1
caption draws once at the bottom right (right edge480, y214) at0.75x font1,
palette5. Matching private colon/slash bitmaps occupy verified blank resident
font texels; tools/select_caption.py preserves every other pixel and palette.
No global glyph table changes. Attack/Parry/Dodge bindings share centers214/469
and a10-pixel word gap, at0.75x with centered fourth-beat growth. Dodge uses gray
row4 modulated173/56/34, giving the Circle icon's bright red RGB5(31,10,6).
Incoming power parity selects Parry throughout the response; Dodge appears
only on response beats3/4 and4/4, including reflected attacks. Labels remain
remap-aware. Individual Just particles are twice their former size, with the
same orbit, native clock, colors and lifetime. Pool editor: the focused icon,
portrait and name follow the selected identity's bit, independently of its
other version. See notes/opening_neutral_20261105/HANDOFF.md for exact coverage.

CSS/HUD follow-up (2026-11-05, notes/css_glyph_persist_20261105/HANDOFF.md):
- Shared rule: the resident font sheet (BUST2 row 0, VRAM 896,0 64x240) loads
  once at boot and is never reloaded. Gameplay rows 8 and 246 upload TIMs over
  its top left as scratch ((896,0,60,72), (912,72,46,32), (896,0,27,64),
  (923,0,11,33)). Any CE texels added to that sheet must avoid every other TIM
  upload on the disc, or they vanish after the first match. The colon/slash
  now sit at sheet (128,160)/(136,160); test_select_caption.py scans the disc.
  A textured quad's right UV edge (u+w) must stay below 256: at (248,0) the
  slash wrapped to u 0 and drew the whole row backwards as a dark streak.
- The variant counter and ALT draw at full stats size in the caption's blue
  palette5, 4 px further left (STATS_INSET 8).
- Hint lettering: cut glyphs drop edge texels that belong to the neighbouring
  letter of their source name (ATTACK's stray line between the T's; L is cut
  from KELLY at 30, so L1/L2/CIRCLE are 2 px narrower).
- Hints: Parry is absent for the whole response bar whose judge would see fewer
  than four section beats left (native D6c "counter too late": cancel only),
  i.e. the last bar before a solo or the song end; Dodge stays. Parry needs no
  stock (D6c never reads it). Dodge fades over 8 ticks. Dodge and
  Attack/Parry words share one right edge. The binding pops on beat four with
  the JUST popup's 12-tick half sine, 0.75x to 1.75x.
- Just burst: rounded 6x5 dots centred on the fourth command box (213/468,121),
  emitted after the 188x3 base so they draw behind the whole timing row.
- Code space: the five Result_Draw* banner constructors are one table plus
  8-byte native entries (packet-identical, tested); their ranges are timing slots.
