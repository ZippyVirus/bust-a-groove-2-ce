# TWEAKS > SOUNDTRACK pages (Shorty (1G) port, 2026-11-09)

User request (2026-11-08): "For the soundtrack select menu, you may add a paging feature. So page 1 at the top,
selecting lets you scroll with those yellow arrows visible. Add a new page when there is no more room in the menu."

Status: source, offline Studio plan and offline tests only. **Not imported into Studio, not built, not run.**

## What the player sees

| Row (logical `g_OptionsRow`) | y | Page 1 | Page 2 |
|---|---|---|---|
| 1 | 62 | PAGE 1 | PAGE 2 |
| 2 | 90 | COMET | KELLY (1G) |
| 3 | 118 | SHORTY | SHORTY (1G) |
| 4 | 146 | KITTY-N | |
| 5 | 174 | KELLY | |

- Entering SOUNDTRACK shows page 1 with the cursor on the PAGE row (the page's unchanged first row).
- PAGE row: Cross/Start arms it; while armed, Left/Right change the page (wrapping) and the yellow arrows show at
  x 288 / 350 beside the number (centred between them). Cross/Start or Triangle disarm it (Triangle then stays on
  SOUNDTRACK); Up/Down disarm and move. Unarmed Triangle leaves SOUNDTRACK as before.
- Up/Down wrap within the current page, PAGE row included (page 1: 1..5, page 2: 1..3).
- Song rows: Cross/Start opens the US/JP box on the row's current value; Up/Down choose, Cross confirms, Triangle
  cancels (as before). Labels are capitals (Options font 1 has no lowercase): `SHORTY (1G)`.
- Saved bits are unchanged: the native four in save +0x37 (8004F687: 8 Comet, 4 Shorty, 1 Kitty-N, 2 Kelly),
  KELLY (1G) save +0x3B bit 0, SHORTY (1G) +0x3B bit 1 (registry `alt_bit` 2). The page is not saved.

Arrows: the Japanese BAG2 character-select arrow already in CE Options Menus (800A3600, 24x12 TIM, the
Controller Remap P1/P2 selector, `notes/controller_remap_players_20261028/japanese_arrows`). Uploaded on entry to
the same VRAM place (pixels 960,304, CLUT 960,502) and drawn exactly as that selector (12x12, before the panel).
No new art. The user confirmed (2026-11-09) that these are "those yellow arrows", and that SOUNDTRACK opens with
the cursor on the PAGE row.

## How

- `tools/options_menus/soundtrack_rows.py`: rows = native four + every `roster` entry with `stage.alt_track`, in
  registry order (bit `stage.alt_bit` of +0x3B; label `stage.soundtrack_label`, else VS name + " (1G)"). Labels are
  checked against font 1. A later port with a second song needs only its registry record.
- `tools/options_menus/soundtrack_ports.c` (rewritten; same file, functions and reservation as Kelly's row-5
  version): wraps the update/dispatch chain and owns the page's navigation, box open/store and row drawing. Each page
  reuses logical rows 2..5, so the existing cursor (`CE_MenuDispatch`, row - 1), popup frame (`CE_MenuPopupHook`)
  and the packed controller's box choices (six-entry row-y copy 8009E6E5) stay right on every page.
- `tools/options_menus/soundtrack_pages.py`: compile, guards, plan, receipt (`decomp/options/soundtrack_ports_import.json`,
  schema 2 with `rows`). `tools/shorty1_studio.py options_edits()` calls it.

Size: 1685 of 2032 bytes (800A6600..800A6DEF) with six songs; each further port song costs about 20 bytes (the
test compiles twelve songs, every +0x3B bit in use, and it still fits).

## Studio edits (guarded, repeat-safe; `python tools/shorty1_studio.py` plans, `--apply` at integration)

| Component | Address | Change |
|---|---|---|
| CE Options Menus | 800A6600..800A6DEF | paged C (was Kelly's row-5 C; guard: zero or that receipt's allocation) |
| CE Options Menus | 800A0000 / 800A0010 | chain heads -> new update / dispatch entries (predecessors from the receipt: WIDESCREEN) |
| CE Options Pages | 8009E5D8..8009E5E7 | SOUNDTRACK label pointers rows 1..4 -> 8009E6BE "" |
| CE Options Pages | 8009E642..8009E645 | packed SOUNDTRACK bits 08 04 01 02 -> 0 (value loop 8009E340 skips zero bits; its open/store becomes a no-op) |

Unchanged and asserted: the arrow TIM hash, the six-entry row-y table and the popup-choice draw's pointer to it,
the native label strings, font glyphs. The Kelly (1G) label string at 8009E6DA is left in place, now unreferenced.

## Tests (`python tools/test_soundtrack_pages.py`, 15 OK)

Compiled MIPS under an R3000 interpreter (load/branch delays) with spies on Text/Effect/LoadImage/DrawScaled and the
chain: rows and registry errors, room, entry reset + arrow upload once per entry, wrap on both pages, arming and
paging (wrap both ways, Triangle disarm kept, unarmed Triangle passed on), exact Text/DrawScaled calls for both pages
(arrows only while armed, before the panel), box open/store for a port and a native song, box not grown, other
Options pages and the panel flash untouched, Ghidra annotation addresses, and the Studio plan (guards, chain
predecessors kept, repeat run changes nothing).

## Not done / to check at runtime

Cold boot both pages in 4:3 and CE widescreen: open, both highlights, arm, page both ways, confirm, reopen, cancel,
back, wrap at both ends; arrows' look and centring of the digit; card save of +0x3B bit 1.
