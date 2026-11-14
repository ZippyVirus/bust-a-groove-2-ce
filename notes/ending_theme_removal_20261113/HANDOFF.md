# Backstory theme code removed (2026-11-13)

User request after `notes/ending_theme_preload_20261112/FINDINGS.md`: remove the background-song code entirely.
Scope chosen by the user: full removal, now (xa-remap / Task A rebases on top).

## Removed
- `tools/ending_themes.py` (generator, offline mixer, own XA encoder, Studio plan builder, soundtrack-swap assembler),
  `tools/test_ending_themes.py`, `tools/assets/ending_themes/studio_edits.json`.
- Studio edits (copy kept as `studio_edits_removed.json`): 42 runs of the XA length/level tables (Main Executable
  80048CB0 / 80048E70: raised clip lengths and JP-copy entries) and the Stage Play soundtrack swap
  (`CE_EndingMusic_SoundtrackTrack` at 800926C8..80092707, call at 80092B08) are gone from `patches/ghidra/edits.json`
  (`revert_studio_edits.py`; checked: only the plan's bytes differ, each is back to the plan's `old` byte).
- Build wiring: `ce_build.py` no longer runs the generator, no longer replaces `BUST2E01..E23` (the retail files are
  used; only `BUST2E22` comes from `xa_extend`), no `ending_themes` receipt.
- Docs: `decomp/endings/README.md`, `readable/ending_music.c` (swap function removed), `docs/ENDINGS.md`,
  `docs/PORTING_BAG1.md` s7a, comments in `build_shorty1.py` and `soundtrack_rows.py`.

## Kept / moved
- `PortedEnding` tests (ids >= 18 take the secret ending) moved to `tools/test_ported_ending.py` and named in
  `check_port_compatibility.py` instead of `test_ending_themes`. Not theme code.
- The in-game TWEAKS > SOUNDTRACK bits and the Xa_Play soundtrack hook are untouched (they are not the ending swap).

## xa_extend.py (Task A's file; minimal change, needs a rebase)
`_edc` is now local (was `ending_themes.edc_many`); `THEMES`, `MOVED_CHANNELS`, `themes_report()` are gone;
`base_path()` is always retail; `eligible(name)` = channels silent in the retail file (the +4/+8 move and the
channel-6-with-2 rules died with the swap). Shorty (1G) on BUST2E22 channels 0 and 3 stays eligible, E22 stays
24,600 sectors.

## Live Studio (NOT done here)
The open BAG2CE_Studio program still holds the removed edits (and the shared Studio lock was held by another session
during this task). `edits.json` is the source of the build, so builds are right; to make the live program match, under
the Studio lock run
    python tools/apply_ending_studio_edits.py --plan <an empty file containing []> --from notes/ending_theme_removal_20261113/studio_edits_removed.json
after the next export equals the committed edits.json.

## Verification
See the end of this file (updated after the build).

### Verification (2026-11-13)
- Test image `BAG2_build/tests/ending_theme_preload/removal` (community profile, built from this branch with
  `BAG2CE_MAIN` set to the worktree; see the pitfall below): the compatibility gate passed (Frida, Hamm, Gas-O, Heat
  (BAG1), Strike (BAG1), Burger Dog, Kelly (BAG1), Shorty (BAG1)); `test_ported_ending`, `test_xa_extend` pass.
- 270,444 sectors against the candidate's 272,204 (1,760 fewer); all 23 BUST2E01..E23 files in the image are
  byte-identical to retail, BUST2E22 carries Shorty's songs on retail.
- Cold boot, Heat's ending through the viewer values (own DuckStation, port 2399, no save states): music list requests
  0x20, 0x50, 0x60 play with each clip stopping by its retail length (stop at timer 2664, next request 2673), stream
  moved each time (`trace_heat_removal.json`). Only the first 2700 timer units were run; other endings, the JP
  SOUNDTRACK variants, and a campaign-entered ending were not run. Nothing was listened to.
- Not rebuilt: `BAG2_build/candidate` (still the theme-era image). The shared `generated/port_songs` was restored to its
  previous content after the test build.

### Pitfall found
`tools/pinky_env.py` puts the MAIN checkout's `tools/` first on `sys.path` (the folder that contains
`.claude/worktrees`), so a worktree build of Pinky's stage compiles the main checkout's *uncommitted* decomp/tools and
the gate fails on stage bytes (7 failures: Hamm camera, Pinky bonus bridge, Kelly/Shorty stage package). Build from a
worktree with `BAG2CE_MAIN=<the worktree path>`. Also copy `tools/timing_display.py` and
`tools/options_menus/remap_policy.h` (LF) from the candidate-build tree and keep them uncommitted.
