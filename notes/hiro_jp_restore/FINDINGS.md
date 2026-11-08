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

## Not done

The tool is not wired into `ce_build.py`, and the candidate is unchanged. `build.py` must run it
before the relink/prelink copy so `check_port_compatibility` still holds. See the thread for the decision.
