# Ending backstory themes, ending-viewer inheritance, 4-line subtitle fix (2026-11-06)

Worktree `C:/workspace/ending-english-20261105` (branch `claude/ending-english-20261105`, on top of the uncommitted
English-subtitle work, which is the current candidate's source). Test image `BAG2_build/tests/ending_themes/build`.

## 1. DEBUG > ENDING VIEWER takes the 1P commit

Evidence (cold boots, real pad input, `viewer_vs_1p_before.json`): for the same picks, ONE PLAYER committed
Heat costume 2 = (0, 1), BAG1 Heat = (23, 0), Burger Dog = (32, 0), Comet costume 2 = (2, 1); the viewer committed
(0, 0), (0, 0), (0, 4), (2, 0). Cause: the select variant layer (`select_variants.c` frame(), row-212 package)
returned at once for every CE marker other than 0/2/3/4, and the viewer runs with marker 1, so L1/R1, the
variant's costume and the explicit identities were skipped. Fix: marker 1 takes the whole 1P layer (the user
chose "same commit as 1P"; every cell stays selectable). Command mode stays skipped for the viewer.
Ports and roster characters without an ending (ids >= 19) now reach the ending with their own id, exactly what a
finished campaign would hand over; the Gas-O hang (character_capacity/DESIGN.md s7) applies to them.

## 2. 4-line subtitles

Heat box 12, Strike 7 and 9, Hiro 11 wrapped to 4 lines and were raised to y 154, above the textbox
(y 168..220). 4-line blocks now use a 12-px line pitch (glyph ink is cell rows 3..15), ink y 169..217.
`tools/ending_subtitles.py` line_pitch(); Studio delta applied with
`apply_ending_studio_edits.py --from notes/ending_english_20261105/studio_edits_v2.json` (35 sprite records).

After the fix (`viewer_vs_1p_after.json`): the viewer commits exactly what ONE PLAYER commits for all four picks.
`viewer_play.json`: Heat costume 2 and Comet costume 2 play their endings through the viewer (timer past 6600).
BAG1 Heat (id 23) and Burger Dog (id 32, bound to slot 25 by the scene load) then hung on black at ending timer 0;
fixed in section 4.

## 2b. Evidence for the 4-line boxes

`subtitles_4line.png`: Heat 12, Strike 7 and 9, Hiro 11 on the test image, all four lines inside the box.

## 3. Character theme under the backstory

Design: `tools/ending_themes.py` docstring; decompiled music list / XA rules: `decomp/endings/readable/ending_music.c`.

- Why offline: one XA channel streams at a time, and each scene change also reads CG/text banks from the same disc
  (about 1 s of silence per scene change, present in retail too). The theme is mixed into each backstory clip at
  its place on the ending timer (the timer stalls during loads, so the theme resumes where it stopped).
- Start: the first backstory request (Heat 2310, during the black frames between the studio and the first CG).
  End: linear fade from 1 s before to 2 s after the E03/E04 request (the cut back to James and the character).
- Level: 0.5 x the theme's own in-game level (vol[theme]/vol[clip]); where the sum would clip only the theme is
  pulled down (look-ahead, smoothed). Typical clip: narration RMS -15..-17 dBFS, added theme -18..-22 dBFS.
- Extended clips: each backstory clip runs to its successor's request + 0.75 s; length entries raised to match
  (Studio Main Executable 80048CB0), JP copy entries copy their source's length/volume (80048E70).
- Soundtrack: NEW CE `CE_EndingMusic_SoundtrackTrack` (Stage Play 800926C8, call 80092B08). Copies: Comet ch 6 of
  the same odd file (+4), Kelly/Shorty/Kitty-N same channel of the next even file (+8), their E01/E05 copied
  unchanged, Capoeira's even-file ch-2 tracks duplicated into ch 6. E02 and E18 grew (rows appended).
- Encoder: own 4-bit XA ADPCM (4 filters x 2 shifts per block, decoder-exact); re-encoding the narration measured
  ~54 dB SNR. Generation ~2.5 min, cached in `BAG2_build/generated/ending_themes` by input digest.
- Gate: `tools/test_ending_themes.py` (unicorn run of the swap for every track x soundtrack byte, plan exported,
  every swapped request has a stream, JP copies only in silent channels, built image holds the swap with the
  relinked soundtrack byte 80054913). In the compatibility gate list.

Runtime (own DuckStation 2348, cold boots, test image `BAG2_build/tests/ending_themes/build`):
- `themes_0_0.json`: Heat's backstory clips play back to back with no length stop between requests.
- `themes_2_15.json`, `themes_4_2.json`, `themes_10_8.json`: Comet (all JP) requests 38, 86, 102 .. 54 (credits 31
  unchanged); Kelly JP 44, 92 .. 60; Capoeira with the Comet bit 46, 94 .. 62.
- Audio recordings (`BAG2_build/tests/ending_themes/rec/*.mp4`, analysed with `chunkcorr.py`): Heat's theme is found
  from theme time 0.1 s right after the cut, continuously to 16 s across a clip change (correlation up to 1.00 in
  narration pauses); in the return window it is at 77.5..81.7 s with falling correlation, then gone. Comet with JP:
  the recording matches the JP theme (track 18) better than the US one at every strong chunk.
- Not heard by a person; levels are measured, not judged by ear. Hardware not tested. Costume-2 endings use the
  same clips (Heat/Comet costume 2 seen playing through the viewer).

## Candidate

`BAG2_build/candidate` rebuilt from this worktree 2026-11-06, last with the ported secret endings (BIN sha256 11053646cf70f648...; before: 8a1db3bf...), all gates and the six port
checks passed (`candidate_build.log`). Cold boot: Shorty with SOUNDTRACK JP requested 45, 93 .. 205, 61 (+8 each),
credits 31 unchanged. Not committed, not published. Own DuckStation copy: `BAG2_build/tests/ending_themes/runtime`
(MCP 2348), system shut down.

## 4. Ported characters take the secret character ending (user request, 2026-11-06)

Every id >= 18 (Pinky 21, Gas-O 22, Heat (BAG1) 23, Strike (BAG1) 24, roster slots 25/26, roster ids before
binding) gets the hidden characters' ending: id 12's credits-only scripts (credits theme at once, the dance),
the no-op effects and handler, host row 320, and its own match model. Frida and Hamm (id 0, costume >= 2) keep
it and now also use the no-op per-character handler (they used Heat's). Rules and evidence:
`decomp/endings/readable/ending_identity.c`, `ported_secret_ending.py` (plans `_step1`, `_step2` applied in Studio).

- Cause found at runtime: after the five 18-entry tables, the ending update called the per-character handler table
  Stage Play 80099900[raw actor id] (AdEL at 000E08FF for id 23). Both call sites (80092888, 80092A54) now index
  through `CE_EndingActorIndex` (800240D4).
- Code space: the rest of the unreferenced retail function 800240AC..8002414B (800240FC CE_SelectConfirmState is no
  longer called: compiled select C reads the marker itself).
- Gate: `test_ending_themes.PortedEnding` runs the built helpers in unicorn for ids 0..17, 21..26, all costumes,
  and checks the five call sites.
- Runtime (test image, real pad input through DEBUG > ENDING VIEWER, `ported_viewer_play.json`, `ported_sheet.png`,
  `zoom.png`): Heat (BAG1), Strike (BAG1), Pinky, Gas-O, Burger Dog, Frida and Hamm all reach ending timer 5100..6750
  (credits rolling over the studio dance floor); Strike (BAG1) and Frida seen dancing in their own models.
- Not run: a finished campaign as a ported character (the campaign enters the same state 26 init with the same
  ids); Pinky/Gas-O/Burger Dog not seen up close (camera angles at the capture moments).

## Open

- Theme level is the requested 50%; nobody has listened yet. Change `GAIN` in tools/ending_themes.py and rebuild
  (`python tools/ending_themes.py plan` only if clip lengths change: the plan holds lengths, not gains).
- Any later edit of a BUST2E file must go through tools/ending_themes.py (it replaces BUST2E01..E23 on the disc).
