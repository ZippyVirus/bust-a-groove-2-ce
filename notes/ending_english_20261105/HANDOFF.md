# English ending subtitles (2026-11-05)

Worktree `C:/workspace/ending-english-20261105`, branch `claude/ending-english-20261105`, based on
`claude/integrate-candidate-20261105` (8df9ded). Test image: `BAG2_build/tests/ending_english/`
(candidate since 2026-11-06, not published).

## What changed

- **Script**: the user's English scripts ("00 HEAT'S ENDING.txt" .. "10 CAPOEIRA'S ENDING.txt") mapped
  box-for-box onto the existing Japanese subtitle boxes in
  `tools/assets/ending_subtitles/english.json`. A box = all type-4 events of script slot 3 with one start
  time. Box counts are unchanged for every character (Heat 26, Strike 30, Comet 21, Tsutomu 23, Kelly 24,
  Shorty 26, Kitty-N 24, Hiro 22, Bi-O 25, Capoeira 21). Where the English had more lines than boxes,
  neighbours share a box (e.g. Heat "The doctor said ... That's when..."); where a Japanese box was a
  continuation, the English line is split ("It's time to" / "BUST A MOVE!", Tsutomu's "dream is" / "to
  marry ..."). Text is verbatim, typos included (see Open).
- **Font**: CE ending font = MS Gothic (msgothic.ttc) at 13.5 px, widened 1.6x, 10.5 px advance, 16 px
  rows: fitted against the retail "FAMILY TV PROGRAM! / DANCING HEROES!" lettering on page 314/2 (best
  of a grid search over size/width/advance/offset; the retail heading is itself this shape). Mixed case.
  Atlas (2 sub-pixel phases, 98 glyphs incl. o-acute and degree) in `tools/font_assets/ending_msgothic/`,
  rebuilt with `python tools/ending_subtitles.py font`; builds use the atlas, not the Windows font.
  Antialiased coverage is quantised to each page's own 16-colour CLUT (same white text, dark fringe).
  Box 0 ("FAMILY TV PROGRAM!") keeps its retail pixels.
- **Layout** (`tools/ending_subtitles.py`, last community generator): each box is one block of up to
  448 px x N lines (balanced wrapping), drawn by the box's first image with 1-2 sprites (256-px texture
  page limit); the box's other images get count 0. Sprites come from the character's sprite-record pool.
  Blocks start at y 170 (retail) and move up only when 4 lines would pass y 218.
- **Page capacity**: English needs ~1.5-2x the Japanese area. Text pages occupy two VRAM slots (A 512,256:
  banks 0/1/3/4; B 576,256: bank 2). CE loads the slot-B bank at frame 0 (it stays resident) and places
  the slot-A loads at box boundaries that balance the text; the bank table entries are reordered to match.
  No slot-5 record is added or removed and no other record fires at a different frame (checked). The
  loader's side output 0x801C9E68 is read only by display type 1, unused by every ending script (all
  overlays and the exe scanned). The residency model is checked against every retail box first.
- **Where bytes go**: text pages (TIMs, same size/CLUT) by the generator into the regenerated BUST2.BIN;
  all overlay bytes (Stage Play bank tables/schedules/Heat+Strike sprites, Ending TV Studio, Capoeira
  Ending Host, Tsutomu/Kitty-N/Bi-O costume 1+2 P1 overlays) are Studio components, applied in
  BAG2CE_Studio by `tools/apply_ending_studio_edits.py` (one serialized transaction under
  `multi_llm.py run --resource ghidra`: export-and-compare, guarded patches, save, export) from the plan
  `tools/assets/ending_subtitles/studio_edits.json`. The generator refuses to build unless the exported
  `patches/ghidra/edits.json` contains exactly those bytes. 881 edits, ~20 KB.
- **Gates**: `tools/test_ending_subtitles.py` (heading match, every box resident for its whole display
  time, records/fire times, guarded same-size edits) added to the compatibility gate list;
  `test_kitty_claw_visibility` now also expects the reviewed ending bytes in Kitty-N's P1 overlays.
- **Decompilation**: `decomp/endings/` (README + readable C of slot-3 events, type-4 sprite draw,
  slot-5 commands, `EndingBank_Load` 0x80091F50, `EndingStage_Command` 0x8009218C). Studio Stage Play:
  those two functions and `g_EndingBankFiles`/`g_EndingBankDescs`/`g_EndingImageLists` renamed, comments
  at 80092964/80092FA0/80093484 (saved).

Robo-Z (11) keeps the Japanese pages (no script supplied). Pander (6) has no subtitles.

## Build and runtime evidence

`python tools/ce_build.py build --experiment community --out BAG2_build/tests/ending_english`: EXIT 0,
all gates and the six port compatibility checks passed.

Runtime: own DuckStation (portable copy in `BAG2_build/tests/ending_english/runtime`, MCP 2347, PID
48920, card = copy of BAG2CE.mcd), cold boot of the test image, endings launched from the title by
writing the ending-viewer values (relinked exe addresses via `relayout.linked`), capture driver
`notes/ending_english_20261105/capture_endings.py`, screenshots ~30 frames after each box start in
`BAG2_build/tests/ending_english/shots*/`.
- Heat: full ending ran and returned to the title; English shown in the studio intro, CG section and the
  post-credits boxes; 24/26 boxes captured with correct text and position (2 missed only by
  fast-forward overshoot in the first run).
- Strike, Comet, Tsutomu, Kelly, Shorty, Kitty-N, Hiro, Bi-O, Capoeira (cold boot per character, slow-down
  before each box): every box captured, 21-30 per character, all with the mapped English text, correct
  wrapping and position, in the studio, CG sections and after the credits (`shots2/sheet_<id>.png`).
  This covers all four data locations (Stage Play, Ending TV Studio, character P1 overlay, Capoeira host)
  and the moved bank schedule (no box drew from an unloaded page).
- Real menu path: Title -> Options -> DEBUG -> ENDING VIEWER -> character select -> Hiro, controller input
  only: state 27 with character 8; English at timers 1234, 2913, 3995, 5074, 6655, 17285
  (`viewer/hiro_sheet.png`).
- Note for scripted tests: in CE the startup logos are state 3 and the title menu state 7; after an
  ending the game runs into the attract loop, so the driver cold-boots per character.

## Open

- 2026-11-06 proofreading (user request): 73 typo/grammar/punctuation fixes, listed in `PROOFREAD.md`
  (applied by `proofread.py`). Studio delta applied with
  `apply_ending_studio_edits.py --from notes/ending_english_20261105/studio_edits_v1.json` (previous plan),
  which patches from the previously applied bytes and returns bytes no longer planned to retail.
- Costume-2 endings use identical copies of the overlay edits (Studio-verified), not run separately.
- 2026-11-06 later: 4-line boxes use a 12-px pitch and the backstory themes were added (notes/ending_themes_20261106/HANDOFF.md).
- Candidate (2026-11-06): `BAG2_build/candidate` rebuilt from this worktree (base 8df9ded = previous
  candidate's source) with the proofread text; all gates passed. Cold boot on own DuckStation (2347), all
  243 boxes of the ten characters captured (`BAG2_build/tests/ending_english/shots_candidate/`,
  `sheet_<id>.png`), text and placement checked on Heat, Strike, Shorty, Kitty-N and Bi-O sheets.
  Candidate left booted in the shared client 2346. Not committed or published.
