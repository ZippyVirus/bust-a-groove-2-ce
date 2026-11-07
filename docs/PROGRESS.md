# PROGRESS.md

## Done
- 2026-10-11: Inventoried the project folder. Extracted both discs with dumpsxiso (originals untouched). Parsed the exe headers and the BUST2.BIN archive table.
- 2026-10-11: Wrote tools/xa_info.py and tools/xa_split.py. Mapped every XA channel of both regions; the user identified the content by ear (XA_AUDIO_MAP.md).
- 2026-10-11: Installed JDK 21; created Ghidra project `BAG2CE` (C:\BAG2_ghidra); imported the USA exe by hand (verified). Disassembled the entry point, read the BSS loop, and followed the XA filename pointer table.
- 2026-10-11/12 (overnight, Claude):
  - tools/bust2bin.py (archive list/extract/compare).
  - Located the XA playback code and the per-track length table (sealed in ANSWER_KEY_SESSION_2.md for the guided walkthrough).
  - **Build pipeline:** tools/build.py + patches/ format. Tested on Linux: rebuild, patch verification, byte placement.
  - **Function map USA↔JPN:** tools/funcmatch.py → notes/funcmap_USA_JPN.csv (640 matches).
  - **BUST2.BIN fully opened:** DFS_ (nested archive), BPE_ (compression; tools/bpe.py), DBI_ (104 code overlays), 801 TIMs (tools/tim2png.py), recursive inventory (tools/bust2inv.py).
  - **Found:** the cut ending-show images are still in USA BUST2.BIN (Japanese text baked into the images).
- 2026-10-12: **3D models decoded and exported** (USA). The "encryption" claim was false: plain custom format.
  Format read from the game's loader/renderer code (MODEL_FORMAT.md). New tools: bag2model.py, bag2gltf.py,
  bag2_primtable.json, glbpreview.py, glbcheck.py, tools\derive\. Output: `BAG2_decoded\models\` (105 .glb:
  36 character costumes + extra parts, 15 stages, 23 ending-show models; contact sheets; export_log.txt).
  Verified: exact parse of 219 blocks, 193,085 primitives in range, all .glb pass structural checks, every model
  previewed. Also found: the ending show's 3D models (host and props) survive on the US disc.
- 2026-10-12: Created **ASSIGNMENTS.md**, the single list of the user's learning assignments and chores, with skill stages and a review log.
- 2026-10-12: **Dance animations decoded and exported** (USA). Format read from the game's animation player
  (MODEL_FORMAT.md → Animation). New tools: bag2anim.py, bag2ovlmap.py; bag2gltf.py now writes every clip
  (97-115 per character) as glTF animations; glbpreview.py renders posed frames.
  Verified: all ~217k streams decode exactly; posed renders of all 36 costumes; triangle-stretch metric.
  Exporter fixes found along the way (all models re-exported): shared seam vertices now processed in draw order
  (slots are reused), node scale applies only to child offsets, rotation order Confirmed (Rz*Ry*Rx).
  Hands/props (second skeleton root) attached to the forearms. Files replaced in `BAG2_decoded\models\`.
- 2026-10-12: **Decal fix** (user spotted see-through parts on Heat in Blender). Two-pass primitive types draw a coloured
  base polygon under a texture with transparent texels; the exporter now writes both layers (MODEL_FORMAT.md). All 105
  models re-exported, validated, contact sheets redrawn, copied to `BAG2_decoded\models\`. Heat = entry 129 (user).
- 2026-10-12: Two more exporter fixes from the user's Blender check of Comet (127): semi-transparency now per texel
  (STP bit) instead of 50 % everywhere (her eyes were see-through); hands/props without seam vertices now attached to
  the forearm by rest position (her food and wand floated). All 105 models re-exported and copied again.
- 2026-10-12: Colour-space fix (user, online viewer: Heat's skin/hair/hat too light). Vertex colours now written as
  linear values (glTF rule); glbpreview.py converts back for display. All 105 models re-exported and copied.
- 2026-10-12: **Hand swaps decoded and exported** (user: overlapping hands). Read from the game code: set-up frees
  the alternate hands and copies the default hand's transform into them; clip events (now decoded, bag2events.py)
  call each character's handler, which relinks a hand or prop under the forearm. Recovered for all 18 characters
  by emulating their overlay code (derive/handemu.py, genhands.py -> bag2_handtable.json). Export: one hand per
  wrist, swaps as held scale keys. Also: char+6 = costume flag (Likely), so second costumes now use the second
  slot map (5 characters were mis-mapped before). 105/105 pass glbcheck; swaps checked in renders (Heat fists,
  Comet's food tray, 143's microphone, 145's bag, 133's megaphone). Copied to `BAG2_decoded\models\`.
- 2026-10-12: **Archive pack for The Models Resource** (`BAG2_decoded\BAG2_archive\`, tools/bag2archive.py,
  tools/archive/). 45 submissions (18 characters with both costumes, 15 stages, 12 ending-show sets): per submission a zip
  (.dae + .gltf/.bin + real-size PNGs + READMEs + Blender material script), a preview .glb and a 750x650 icon rendered in
  Blender. Exact data: no decal push (two-pass polygons merged, base colour in a 2nd colour set), unclamped vertex
  colours, real-size textures, exact UVs. Verified with Blender 4.5: all 106 models x 2 formats import with 0 differences
  in position/UV/colour; all 782 PNGs pixel-exact against the TIM data; material script within 1/255 of the PS1 rule.
  Also found: textured semi-transparency is blend mode 0 for every model (builder 0x8001FFEC: tpage |= (flags>>5)-1 << 5).
  Names: only Bi-O, Capoeira, Comet, Heat known; the rest are 'Character NNN' until the user names them (C4).
- 2026-10-12 (evening): **Endings: found what the US build skips** (ENDINGS.md, tools/bag2endings.py, notes/endings_report.txt).
  The US game still enters the ending state (26) and loads the TV-studio scene with the host, but its ending set-up
  (overlay #3 `0x80092450`) hard-codes the "no ending" scripts instead of reading the per-character pointer tables,
  which survive unused at `0x80099EAC` (all 180 entries point at intact, relocated script data). Also mapped: the game
  state table, overlay mode table, scene loader tables, each character's ending music list, and the 8 exe/overlay changes
  a restoration needs (XA limit, names, positions, length/volume tables, 3 dropped event loops). Static only, not run yet.
  Side result for C4: character numbers follow the theme order, so model entries are probably 0 Heat 129, 1 Strike 143,
  2 Comet 127, 3 Tsutomu 145, 4 Kelly 133, 5 Shorty 141, 6 Pander 137, 7 Kitty-N 135, 8 Hiro 131, 9 Bi-O 123,
  10 Capoeira 125, 11 Robo-Z 139 (Likely: matches the 4 the user already named).

- 2026-10-14: **Stage identification** started (ASSIGNMENTS A10, answer key ANSWER_KEY_STAGES.md). Stages are
  numbers 0-12, mapped to BUST2.BIN entries by the u16 table at USA `0x80056958` (Confirmed, static). Which stage
  belongs to which character is still Unknown. Goal: Kelly's and Pander's stage textures.
- 2026-10-14: **All textures exported** (tools/bag2textures.py → BAG2_decoded\textures_USA, 3,000 PNGs, per-group zips).
  Pander's stage (stage 6): code always loads one of 238/239/240; their photo-collage textures are not used by the
  dome model. Where his "TV and usual area" comes from is Unknown; needs a DuckStation run (ANSWER_KEY_STAGES.md).
- 2026-11-06: **PsyQ library check.** tools/psyq_sigmatch.py reads the SDK's .LIB modules, masks relocations and finds them in the exe: 362 USA library functions Confirmed (all names already in the decomp agree; 15 raised from Likely), CdControlB/CdSearchFile identified, packet structs checked against LIBGPU.H. Names applied to the Studio Main Executable. docs/PSYQ_SIGNATURES.md.
- 2026-11-07: **PsyQ release comparison.** Downloaded the Psy-Q archives from psx.arthus.net (kept outside git in `psyq_releases/`), compared releases 3.0 to 4.7 with tools/psyq_compare.py: USA = 4.7 (Confirmed), JPN = 4.4 (Likely). Re-matched the USA exe against 4.7 (377 Confirmed, static helpers labelled) and the JPN exe against 4.4.

## Needs the user
See **ASSIGNMENTS.md** (learning assignments A1-A9, chores C1-C6).

## Current goal: Japanese/English theme option (USA base)
- Part 1: how the game chooses (file, channel) per song. **In progress**; next session follows SESSION_2_PLAN.md (ASSIGNMENTS A2).
- Part 2: proof of concept in DuckStation (force a JP theme). Pending (ASSIGNMENTS A6).
- Part 3: menu option (or simpler toggle first). Pending design decision. Note: the options menu code is probably in overlay #2 ("SOUND OPTION" string), not in the main executable.

## Restore the character endings (started 2026-10-12; plan in ENDINGS.md §6)
1. Runtime look in DuckStation, no patches (ASSIGNMENTS A9). **Next.**
2. Proof of concept: make the US set-up read its own pointer tables (overlay #3 rewrite of `0x80092540`-`0x80092708`). Needs go-ahead.
3. XA tracks 32-223 in the exe (names, positions, limit, length and volume tables). Needs a free-memory decision.
4. Re-add the three dropped event loops to the ending update.
5. Text: subtitles, redrawn English images, or Japanese. User decision.

## Requested development backlog (user, 2026-10-22)

- [ ] Optimize Comet's stage.
- [ ] Controller remapping.
- [ ] Port BAG1 characters and stages, including BAG1 versions of characters already present in BAG2. This expands the earlier missing-character/replacement scope below.
- [ ] New alternate skin system: use L1 and R1 to cycle skins instead of holding Select.
- [ ] Show the song title when the stage begins.

These are queued requests, not completed or hardware-validated features.

## Future goals (user, 2026-10-12; historical scope)
- **Replace alternate skins** (second costumes, model entries 195-230, textures 159-194).
- **Bust a Groove 1 characters (model, animations, music) replacing BAG2's hidden characters.** Decided 2026-10-12 instead of adding new slots (new slots need roster tables, overlays and the 32-track limit changed; kept as a possible later goal).
- **Custom dances on a character, as a test of what is possible** (e.g. Gangnam Style, Fortnite-style emotes). Added 2026-10-12.
  - Test character: Heat by default (user: first in the roster) = model entry 129 (confirmed by the user in Blender).
    Note: Heat's overlay (93) is one of the five with two track lists (char+6 variant), so that unknown applies to him.
  - A good test character is a plain human with no extras (not Bi-O, who carries his head) and not one of the five
    characters with two track lists (char+6 variant: models 127, 129, 133, 141, 143 and their second costumes).
  - Needs: an animation encoder (the reverse of bag2anim.py); retargeting a source skeleton onto the ~19-node BAG2 body;
    a clip slot to replace (same frame count first, longer later); patching BUST2.BIN through build.py; a runtime test
    in DuckStation. Unknowns: how the game picks clips per move and beat, and the playback rate.
  - Source motions: own keyframes or free motion-capture libraries. Ripping Fortnite's files would mean redistributing
    Epic's assets, so keep those out of anything shared.
- User has 2D engine experience, no 3D modelling/animation yet; learning 3D alongside.
- User has BAG1 disc images (USA and JPN); to be extracted and added to the project.
- Suggested order (2026-10-12 chat): recolour an alt skin → repaint texture → mesh import → animation format → BAG1 formats → hidden-character replacement.
  (Animation format: done 2026-10-12, read side. Writing animations back into the game is not started; the custom-dance
  test above is the natural first use of a writer.)

## Side track: 3D models and animation (2026-10-12)
- Open (discuss first): what drives the animation frame counter (real playback speed); character extras (Bi-O's
  head arm); clip event types 2/3/0x10; node types 3/4 (shadow?);
  animations of the small extra models (/2, /3); JPN comparison; texture source for ending models 321/0 (slot 3) and 275/2.
- Stage blocks next to each stage model (first look, 2026-10-12): a chained clip list like the dancers', but each clip is
  uncompressed, one record per frame: header flag 0x4000 = 12 bytes/frame (6 values, 309 clips), 0xC000 = 14 bytes/frame
  (75 clips), 0 = 6 bytes/frame + short header (41 clips); sizes fit exactly. Probably camera paths (position + angles),
  **Likely**, not yet checked in code. Two small blocks (233/10, 243/13) use the dancer clip format (animated stage props?).

## Investigation 1: Why does the USA disc carry BUST2E*.XA? (answered 2026-10-12)
- The ending audio, scripts, models and images all survive; the US code no longer selects or plays them. See ENDINGS.md.

## Open questions
- How is an XA track first started? (The play function has only one direct caller in the main exe; the caller may be in an overlay.)
- Does the USA game have a hidden path that plays the JP themes?
- Overlay load address `0x8008F6C0`: confirm in DuckStation. (Character overlays: `0x801CC510` for player 1, `0x801D3B64` for player 2, stage overlay `0x801DB1B8`, **Likely**; the exe's own table at `0x80010E50` lists the same addresses.)
- Animation playback rate (frames per second or music-driven).

## Tooling
- Have: Ghidra 12.1.4 + JDK 21, mkpsxiso/dumpsxiso, DuckStation (with BIOS), tools/*.py (see RESEARCH.md → Tools).
- tim2png.py, bag2gltf.py need Pillow (+ numpy for bag2gltf) (`pip install pillow numpy`; Anaconda usually has them).
- Large outputs (WAVs, builds, image dumps, models) go outside OneDrive: C:\BAG2_decoded, C:\BAG2_build (models are in `C:\Bust a Groove 2 CE\BAG2_decoded\models`).
