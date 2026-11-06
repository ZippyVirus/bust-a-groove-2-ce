# CSS glyphs, counter/ALT, action hints and Just burst (2026-11-05)

Task `css-glyph-persist-20261105/glyphs` (Claude), worktree
`C:/workspace/css-glyph-persist-20261105`, branch `claude/css-glyph-persist-20261105`,
base `626722e`. Batch registered and sealed with `tools/multi_llm.py`.

## User requests and what changed

1. **CSS colon/slash vanished after any match.** Cause: the glyphs sat at font
   sheet (0,0)/(8,0). The resident font (BUST2 row 0, VRAM 896,0 64x240) is loaded
   once at boot. Gameplay rows 8 and 246 upload TIMs over its top-left as scratch:
   (896,0,60,72), (912,72,46,32), (896,0,27,64), (923,0,11,33). Moved to
   (128,160)/(136,160). A first move to (240,0)/(248,0) exposed a second bug: a
   quad's right UV edge u+8=256 wraps to 0, so the slash drew the whole row
   backwards (dark streak). Both rules are now tests (`test_select_caption.py`:
   disc-wide TIM upload scan; UV edge <= 255; C table names the same cells).
2. **01/04 and ALT:** full stats-text size, the CHANGE VARIANT caption's blue
   (palette 5), 4 px further left (`STATS_INSET` 8). `draw_small_text` takes a
   quarters scale (caption stays 3/4).
3. **PARRY before a solo:** decompiled rule (match_update_frame.c D6c): a counter
   judged with `g_SectionBeatsLeft < 4` only cancels the attack. The response bar's
   judge runs with the ahead index at its start + 4, so Parry is hidden whenever
   `g_BeatAheadIndex + g_SectionBeatsLeft - next_unjudged_bar_start < 8` (uses
   `g_BarJudged` 8005FC01): the whole last bar before a solo (or the song end).
   Dodge still works there and stays.
4. **Parry with no attacks left:** D6c never reads the stock (+0x1B); only D6d's
   launch does. The stock gate now applies to Attack only.
5. **L1/R1 bounce:** user chose the JUST popup size. The binding pops on beat four
   with the popup's 12-tick half sine, 0.75x rest to 1.75x peak (exact quarter turn).
6. **Dodge alignment/fade:** words end at one right edge (`cx - max(11, half) - 10`),
   bindings stay centred at 214/469. Dodge has its own fade (8 game ticks).
   `ActionHint` stays 6 bytes: `{beat, power, word, fade[2]}`.
7. **Just sparkles:** rounded 6x5 dots (26 px; first 4x3, then 8x6), centred on the
   fourth command box (row x+183, y+8 = 213/468,121; ButtonPopup_X was 1-2 px
   right), emitted after the 188x3 base so they draw behind the bar, markers and
   command panel. The base moved into `TimingGauge_Draw` for that ordering.
8. **ATTACK artifact:** `hud_hints.py` cut T from HEAT with HEAT's A leg in its
   first column (a vertical line between the two T's). Detached edge texels are now
   cleared; L is cut from KELLY at 30 (it carried E's arm tips), so L1/L2/CIRCLE are
   2 px narrower (RECTS and `hint_words` updated together).

## Code space

The HUD timing unit was 4 bytes from full. The five `Result_Draw*` banner
constructors (80092FB8..80093953, only `jal` callers in Hud_DrawMatchOverlay, no
other Studio edits in range) are now one 9-record table + the shared sprite writer;
each native entry is a direct `j banner; li a0,first|count<<4`. Packet-identical to
retail (`test_result_banners_match_retail_packets`). Capacity 12,944, used 11,156.
Readable originals keep a CE note in `hud_words_banners_panels.c`.

## Studio / integration (protected change)

The canonical BAG2CE_Studio was **not** modified (shared with Burger Dog etc.; its
build guard reads the worktree receipt). `offline_timing_import.py` applied the
guarded `timing_display.make()` plan to this worktree's `patches/ghidra/edits.json`,
recomputing Game Flow runs exactly like BAG2CE.export (only Game Flow changed;
8,882 bytes, all inside timing slots and the six hook sites). Integration owner:
run `python tools/timing_display.py --apply` under the ghidra lock on the canonical
Studio, export, compare with this edits.json, and apply
`decomp/timing_display/annotations.json` (new: CE_Timing_Banner, Hint_word,
Fade_step; labels hint_rgb, banners).

`tools/testdata/timing_rainbow_canonical.json` (from `make_rainbow_canonical.py`,
compiled from 626722e) keeps the accepted-rainbow regression: every slot-3 payload
except the burst dots and base must stay byte-exact.

## Evidence

- Unit: 81 tests (test_timing_display 53, hud_hints, select_caption,
  select_stats_labels, select_variants, pool_variant_shading) pass; hud_hints'
  built-sheet test run against this image.
- Build: `ce_build.py build --experiment community --out BAG2_build/tests/css-glyph-persist-20261105`,
  port gate passed. BAG2CE_USA.bin sha256 e54be33a68d36a83c70f297a59ca5801c87521815ff784641ebc45cf965d3c7e,
  ghidra_edits e53de707..., timing ELF e90bb431120896ac....
- Runtime (`runtime/runtime_check.py`, own DuckStation PID 36360 port 2372, private
  card copy, cold boot, no save states): glyph VRAM cell intact before the match,
  after gameplay load and after quit-to-title -> ONE PLAYER (`runtime.json`).
  Gameplay overwrote 3,431 font-page words, bbox 896..957 x 0..100. Screenshots:
  css before/after (`zoom_after.png`: 02/04 and L1/R1 slashes), ATTACK R1 clean,
  DODGE L1 above PARRY R1 aligned, burst at age 24 ringing the fourth box behind
  the bar.

## Limitations

- Ordinary 1P campaign (P1 CPU 80 via game type 0) and quit-to-title tested; VS,
  Practice and Debug Stage Select were not run on the image (unit tests cover the
  hint gates; the font scratch rows are the same TIMs in every mode).
- The Parry last-bar rule was verified by unit fixtures, not by a live capture of a
  bar before a solo. Dodge fade and bounce peak likewise by unit tests.
- Worktree setup: receipt-exact `remap_policy.h` / `test_select_portraits.py` copied
  from the primary (assume-unchanged); untracked assets and mkpsxiso/dumpsxiso copied.
