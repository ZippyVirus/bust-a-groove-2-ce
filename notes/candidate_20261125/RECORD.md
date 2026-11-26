# Candidate 2026-11-25: Columbo (1G), nine-entry rival pool, split pool icons, Hiro (1G) TV fix

User (2026-11-25): "Yes, integrate" (Studio import, shared candidate rebuild, push) after the Columbo (1G) port
(`notes/columbo1_port/HANDOFF.md`).

Commits on `candidate-20261110` after 2b33eb3:
- 3a2d578 (fast-forward): Columbo (1G) (roster id 40), the nine-entry rival pool, split pool-editor icons
  (branch `claude/columbo1-port-20261125`).
- 21ab013: merge of `claude/hiro-tv-stripe-20261125` 4062b4b (another session's Hiro (1G) stage TV fix; package
  data only). Agreed with that session so only one candidate build and Studio transaction ran (option a).
- the harness/record commits below.

## Canonical Studio

Under the shared `ghidra` lock, from the primary checkout (Ghidra runs only scripts in its registered directory):
1. `export_live.py`: live Studio equalled candidate 2b33eb3's edits.json in every component (`{}`).
2. `import_candidate.py` (EXPECTED_COMMIT 2b33eb3, reference = this checkout's edits.json): delta.json, 87 guarded
   ranges / 351 bytes (Character Select 51 / 189, Select Extension 36 / 162: select_pool.c's offline import), 21
   code ranges disassembled again; re-export equals the reference in every component. Character Select saved.
3. `notes/ws_heat_strike_20261118/studio_c_sync.py` (BAG2CE_SCRIPT_ROOT = primary): "59 MIPS functions; 0 guarded
   regions", export unchanged, receipt synced.
Copies of the scripts and delta.json are in this folder.

## Build

`build.ps1`: `ce_build.py build --experiment community` from `C:/workspace/candidate-build-20261112`, CRLF mirror
(22 files) applied and restored, `BAG2CE_MAIN` = that worktree. Port gate **997 tests OK** (1 skipped), all 13 ports.
`BAG2_build/candidate/BAG2CE_USA.bin` sha256 `2e15296f1c104587...`, CRC32 **4CCF5294**; sync-rom.ps1 copied and
verified the BIN to OneDrive (cue unchanged).

## Cold boots of the shared image (own DuckStation MCP 2481, private card copy)

Harness: `notes/columbo1_port/runtime/` (`run_rt.ps1 -Image 'C:\Bust a Groove 2 CE\BAG2_build\candidate'`).
| Case | Result |
|---|---|
| roster1p: ONE PLAYER as Columbo (1G) | PASS (slot 25 = id 40, COLUMBO, dances past beat 8) |
| columbo_vs.py p1: VERSUS on stage 21, P1 CPU 80 v CPU Comet | PASS (track 203, 292 beats, 36 clips, match ends, back to select) |
| pool_rt.py: Columbo (1G) entry, both Robo-Zs, Heat (1G) only, split icons, ONE PLAYER route | PASS (final nodes Robo-Z (1G), none elsewhere, Pander kept; Columbo (1G) drawn at node 3) |
| hiro_tv_check.py (requested by the Hiro TV session): VERSUS Hiro (1G) v CPU Hiro (1G) on stage 22 | PASS: 801E4690.. = 0, 0, 0x100, 0xF0 through the intro, later v 0x47 / h 0x61 (BAG1's band); intro TV shot (`shots/hiro_tv_19.0s.png`) shows no glyph line under the TV's HIRO bar |

Not run on this image: attack/reflect (run on the identical Columbo code in the branch test image), Practice,
Dance View, endings, widescreen.
