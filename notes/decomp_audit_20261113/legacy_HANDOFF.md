# Legacy decompilation audit handoff

Task: `decomp-legacy-20261113`. Worktree `C:/workspace/decomp-legacy-20261113`,
branch `codex/decomp-legacy-20261113`, base `652b143`. Owned files:
`decomp/legacy_features/` and `notes/decomp_audit_20261113/legacy*` only.
No emulator endpoint, PID, card or Studio writer was acquired. No bytes were
installed, generated assets changed, candidate rebuilt, published or pushed.

Reference is the 13 November audit's accepted BIN
`17bbea9889e84d9c7731bc50f6d0f66b4584203328915322dd119052a8915ee6`.
The shared candidate changed during the wider task. Final verification explicitly
read and hashed the retained image under
`BAG2_build/tests/disc-compact-20261112`, including its patches and prelink.
It reproduced the initial audit's counts and range comparisons. Untouched USA
input hashes and pinned prelink hashes are recorded in `legacy_patch_catalog.json`.

## Delivered evidence

All 24 patch-index sources and 771 ordered expected-old operations are mapped
to feature, current or historical source owner, target offsets and remaining
gaps. All 771 guards pass when replayed in memory. Only 730 old-byte operands
match retail directly; 41 intentionally depend on prior patches. At the same
logical offsets, 524 complete new-byte operands still equal pinned prelink.
The other 247 have later byte changes, not necessarily inactive behavior.
All 24 worktree patch files match index hashes when normalized to CRLF; their
raw checkout hashes differ because of line endings. The audit uses the pinned
consolidated operations, not unchecked current patch-file bytes.

Readable source now covers four whole retail bodies, 520 original instruction
bytes in total: Main `Campaign_InitNewRun` 8001FE24..8001FEF3; Title/Options
`Title_UpdateLogos` 8008F92C..8008F9AF, `Title_FinishLogos`
8008FEF8..8008FF37 and `Title_UpdateIntroMovie` 800924F0..80092563.
Byte-derived listings reconcile calls, conditions, widths and stores. These are
static analysis reconstructions, not exact compiler matches or installed C.
Active lifetime: Main resident throughout; Title/Options only while overlay #2
is loaded at 8008F6C0. Retail remains the binary authority.

Legacy NEW CE source models cover logo skip, soundtrack mapping, ending-viewer
and cancel dispatch, Debug Stage Select dispatch, route restore/random fill,
secret/base/icon lookup fragments, host-event dispatch and the initial-bank
fragment. These are labeled as authored CE reconstructions, with custom ABIs
and historical supersession called out. Retail fragments are kept separate.

The original random fill is bypassed: pinned prelink 8002EE50 is `j 8002EF00`.
That skipped region contains other current helpers, so it is not free space.
The current pool owner is `decomp/character_select/readable/character_select/select_pool.c`.
The current viewer is compiled `CE_EndingViewerDispatch` from
`decomp/game_flow/c_build/debug_match.c`, accepting flag==1 and otherwise
tailing to 8002DAD0. The historical patch accepted any nonzero flag and tailed
to 800972BC. Current title cancellation clears a halfword, historical one a
byte. Current initial-bank fragment calls actor-index adaptation 800240D4.
These observed differences prevent an unsafe historical-source promotion.

## Validation and limitations

Passed: pinned BIN SHA-256; 771 ordered patch guards; all 24 operation counts;
four translation units with PSn00bSDK GCC `-std=c99 -Wall -Wextra -Werror
-ffreestanding -fsyntax-only`; annotation JSON parsing; `git diff --check`.
The audit and C syntax checks were rerun after final changes. No emulator,
hardware, function replay, C-to-retail compilation comparison or combined
candidate regression was run by this worker. Syntax checking is not behavioral
equivalence. Listings include entire binary callees only as call sites.

Remaining binary dependencies include logo rendering, intro decoder, resident
reset services, retail ending initializer/updater/bank internals and host
callbacks, packed menus, full port loaders and BAG1 decoder/director. Mapping a
patch source does not establish whole-function source coverage for its targets.

## Integration and next verifiable step

`decomp/legacy_features/annotations.json` has standard `externals` and overlay
`sections` for whole reviewed entries. `historical_producer_models` and
`bounded_fragments` deliberately do not declare current functions. Synchronize
only reviewed whole entries into canonical component annotations and Ghidra,
preserving existing accepted names. Relevant programs: `/CE Workspace/Main Executable`,
`/CE Workspace/Title and Options`, `/CE Workspace/Stage Play`.
Refresh context packs only after that serialized integration transaction.

Next retail step: bind and differential-test the four bounded retail functions
against untouched USA with controlled resident/movie calls. Next CE step:
compare an ABI-correct source build of the unchanged logo wrapper or 180-byte
host-event helper against pinned prelink, then run cold-boot regressions before
transferring ownership or retiring a guarded writer. No writer was retired here.
