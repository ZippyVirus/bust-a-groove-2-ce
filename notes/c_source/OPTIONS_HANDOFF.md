# Options decompilation and C integration

2026-10-22. Current guide: `decomp/options/README.md`.

Delivered 85 raw decompilations and per-function instruction listings, 18 named
Studio functions, and 13 public readable C reconstructions covering animation,
input, cursor/popup drawing and CE controller/hooks. Other code remains raw
evidence. Current total: 26 compiled replacements and 14 checked function units.

Four whole functions in `options_animation.c` build through the guarded importer
into Title and Options: popup grow, transition draw/update, transition start and
peak query. Compiler/importer support explicitly includes this existing program.
No workspace reimport, baseline regeneration or allocation growth was used.
The compressed CE payload remains generator-owned; its C is diagnostic only.

Actual tests:

- 43 automated tests passed (`options_tests.log`). Expected negative-link tests
  emit errors to verify unknown/fragment calls are rejected.
- Candidate cold-booted through native DuckStation MCP. All four Options regions
  matched the disc receipt. Actual entries returned to their callers with
  sp/gp/fp/s0..s7 preserved. The update returned 1; the sampled query returned 0.
  `options_runtime.json` contains the register evidence.
- VIBRATION popup reached state 2 and 42x10 inner dimensions through compiled C.
  Confirming its existing selection left the setting unchanged.
- SOUNDTRACK popup opened and canceled without changing the tweak byte.
  Screenshot: `options_soundtrack.png`.
- DEBUG > STAGE SELECT started the compiled transition, brightness advanced by
  five through the compiled update, the peak was observed, and character select
  loaded with game type 3.
- Persistent card hashes matched. No save states or RAM writes. Title and
  Options saved with names and byte edits. All earlier 24 owned select code
  regions match the prior 22-function receipt. Source/import/build hashes agree.
- Candidate BIN SHA256:
  `44f9788e85e4c59b04c274c116f725b0a38293b3927727e5a0342eb691c49726`.

Resolved development issues: the first compile exceeded two slots; removing
redundant loads and using local dimensions made the C fit without changing the
budgets. The first disc assembly could not overwrite the mounted candidate;
shutting DuckStation down allowed a clean rebuild. An initial navigation test
assumed the returned main-list row, missed DEBUG and timed out. The corrected
test checks actual page/row before acting and passed sequentially. Returning
from TWEAKS was observed to reach main row 0 while its saved row remained 3;
the exact cause is unestablished.

Remaining: integrate the CE payload C with compression and guarded Studio
export; enable reviewed cursor/input and drawing functions; then tune animations
with the user. See the guide for the exact editable/diagnostic distinction.
No publication, hardware test, full overlay reconstruction, animation redesign
or pixel-identical rendering claim. Emulator left paused in Debug character select.
