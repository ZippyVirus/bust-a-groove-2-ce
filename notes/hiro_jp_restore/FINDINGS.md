# Hiro: restoring the Japanese cigarette (2026-11-08)

Requested: replace Hiro's in-game icon and model in the USA build with the JPN versions.
Tool: `tools/hiro_jp.py`. Applies to USA-layout BUST2.BIN (retail or CE), finding data by hash.
Original discs and `extracted/` are read only. No game data is stored in the repo.

## What differs (retail USA vs JPN, Confirmed by byte comparison)

Hiro's USA entries 131/132 (main) and 203/204 (second costume) are the JPN entries 97/98 and
169/170. Only the mesh (child 0) differs. Animation (child 1) and the extra block (child 2) are
byte-identical.

| Asset | USA | JPN | Change |
|---|---|---|---|
| Main mesh | 59,200 bytes | 59,740 | Head node 12: +11 vertices, +17 primitives |
| Second-costume mesh | 65,880 bytes | 68,048 | Nodes 12, 16 and 25 differ (head +13 vertices) |
| Texture pages | 95, 96, 167, 168 | 61, 62, 133, 134 | Same size; pixels (and some palette) differ |
| Attack-icon sheet | cell shows "I ♥ ME" | cell shows a cigarette | Only that cell differs |

- Skeleton: 40 nodes with identical links in both costumes, so USA animation and overlay code
  still address the right nodes. Later nodes differ only by shifted normal indices. **Confirmed**
- The JP-only head vertices form a thin line leaving the face, ending about 4,000 units forward
  of the head origin. Reading them as the cigarette is **Likely** (shape only); it was not seen
  close-up in a screenshot.
- The icon sheet is a 64x56 TIM stored in all 36 P1 texture entries, so whichever character
  loads supplies it. All 36 must change, or Hiro's icon depends on the opponent. **Confirmed**
  CE's enlarged 64x80 sheet (51 copies) has the cell 24 rows lower; the tool searches for it.
- The P1 and P2 overlays (DBI_) also differ between regions (20,676 vs 20,692 bytes). This is
  not analysed: the USA overlay is kept. Whether JP code does anything cigarette-related is
  **Unknown**.
- Entries 360/361 (USA) hold copies of the two meshes for the ending show; the tool swaps these too.

## Memory

P1 slot is 488,092 bytes (MODEL_EDITING.md). Main costume measured 445,164 before this change;
this adds about 1,880 bytes. The second costume has no prior measurement: estimated
479,208 bytes, about 8,900 spare (assumes main's non-packet overhead applies).

## Test (tests performed by Claude, cold boots, DuckStation)

Disc: `BAG2_build/tests/hiro-jp/BAG2CE_USA.cue`, from the 2026-11-07 candidate BUST2.BIN.
Tool output: 8 pages, 51 sheets, 4 model entries (361 appended; others in place).

- One Player, Hiro main (real input), vs Bi-O: loads, dances about 45 s, no glitches seen.
- Second costume vs Bi-O: loads and dances. This used a RAM poke of the packed character byte
  to 0x28, because Circle no longer selects costume 2 in CE and Hiro's variant is unregistered.
- P2's slot header was intact (`DFS_` at 0x80155234) during both, so P1 did not overrun it.

Not tested: the cigarette close-up, the icon appearing in play (the sheet is in VRAM at the
expected location; pixels were not decoded), Hiro as P2, Hiro's ending (360/361), VS mode, real hardware.

## In the candidate (2026-11-09)

`tools/build.py` runs the restore just before the relink, so `prelink/` holds these assets and `files/` stays exactly its relink.
Candidate BIN SHA256 `0394d9ec180542bacb69426faa2fe3aa6e2dc61ebdc6170db86361e0ef5b3b97`; port gate 385 tests OK.

The gate's `test_ported_presentation` required every pixel of the row-93 sheet to equal retail USA. By the user's decision (2026-11-08), Hiro's cell
must now equal retail JPN exactly; every other pixel is still checked against USA. Measured before the change: 516 pixels differed, all in that cell, all equal to JPN.

Cold boots on the candidate, real input (`runtime/hiro_rt.py`, results and screenshots in `runtime/`): Hiro as P1 and as P2 in VS against Kitty-N, and One Player against Bi-O.
In each: 32 of 33 JP-only mesh windows found in RAM, 0 of 34 US-only windows, the VRAM icon cell equals retail JPN, match still running at beat 90+.
P2 slot header intact with Hiro as P1. Persistent card hash unchanged.

Not tested: Debug Stage Select, Hiro's ending (360/361), his second costume on this build (earlier test disc only), a finished match,
the icon drawn on screen during an attack, a cigarette close-up (camera never framed it in screenshots; shape reading stays **Likely**), real hardware.

## Smoke and select icon (2026-11-09)

Reported by the user: the model had the cigarette, but no smoke and no cigarette icon on character select.

**Smoke (Confirmed).** USA kept JPN's smoke routines in all four Hiro overlays and removed only the calls to them from the end of 801CCA3C. In USA, 801CCE30 and 801CD440 (JPN 801CCA1C and 801CCFF8) have no caller.
JPN, after that routine's existing work: `on = state == 1 && a[0] && a[1] && a[2]; if (on) Smoke_Animate(a); Smoke_SelectFrame(a, !on);`. `research/` holds the comparison scripts; the load addresses that matter are USA 801CC510 and JPN 801CC090.
`tools/hiro_jp.py` restores those calls. The overlay has no free or dead code (801CC9E4, which looked unreferenced, is the middle of the live routine at 801CC9DC), so the new 22 words go after its bss: bss becomes explicit zeros and the header's bss size becomes 0. The overlay grows by 476 bytes and stays inside its window.
This is a build step and not a Studio edit because Studio cannot grow a program.

**Select icon (Confirmed).** The grid icon is a separate sheet from the attack icon: USA row 13 / JPN row 15 (BPE), TIM child 1, cell (44,28,44,28). CE's grid comes from a redrawn atlas in the row-40 package, 1 pixel left of the retail cell, so only the pixels that differ between the regions are painted, at the measured offset.

Tested on `BAG2_build/tests/port-fixes-20261109` (cold boots, real input, `notes/stage_bonus_bridge_20261109/runtime/`): Hiro as P1 on eight stages, as P2 on Comet, and One Player. His second costume was not reached (see the handoff); the smoke state runs and the smoke is visible in `shots/comet_smoke_state_1.png`; the select atlas in VRAM equals the built one, and the tile shows the cigarette.

## Select package icon sheet (2026-11-13)

User report: Hiro's icon in the character icon sheet was still the USA one. Scan of every TIM in retail USA vs JPN
BUST2.BIN (same VRAM rectangle, differing pixels): only two icon sheets differ, the attack/map sheet (960,200 64x56;
CE 960,176 64x80, all 53 copies already JPN) and Character Select's own package, retail USA row 13 / JPN row 15,
child 1 (88x224 4bpp at VRAM 512,256). CE draws the grid from its row-40 atlas (already JPN), but row 13 is still
loaded and was byte-identical to retail USA in the 2026-11-12 candidate. **Confirmed** by byte comparison.

The row is BPE_-compressed (203 blocks). Both regions cut the package into the same block sizes around Hiro's cell,
and the 206 differing bytes all lie in block 7 (decompressed 31132..36131). `hiro_jp.select_sheet` takes JPN's block 7
into the USA stream: the result decodes to USA bytes except exactly Hiro's cell (asserted). JPN's block is 63 bytes
shorter, and the row must keep its size: Character Select reads the compressed row at 80096FCC and decompresses it to
just after the compressed copy (80096FCC + rounded size = 800F8CF8), and CE loads rows 40/43/212 into that dead copy
up to 800F8CF8 (select_variants.ROW_LIMIT), so a shorter row would move the package into their budget.
`padded_block` re-encodes block 7's pair table less tightly (more, shorter records; same pairs) to the USA block's
2,017 bytes: the row stays 400,683 bytes (asserted) and is written in place. Gate: `test_ported_presentation.test_select_package_icon_sheet_has_hiros_japanese_icon`.
Child 33 also differs between regions (not an icon; untouched).
