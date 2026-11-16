# Unmerged-work integration (2026-11-14)

Branch `claude/integrate-unmerged-20261114`, worktree `C:/workspace/integrate-unmerged-20261114`, cut from
`candidate-20261110` at `1223ab0` (Tsutomu framing record). At first not merged into `candidate-20261110`, because another
session was integrating Capoeira (1G) at the same time. After that finished (user: "Yes, after Capoeira"), the branch took
the candidate tip `63901cf` and Capoeira's integration `70a1ee6` (merge `d92daca`), was built, gated and cold-booted (section
"Second pass" at the end), and `candidate-20261110` was fast-forwarded to it. Not pushed, not published; the canonical
`BAG2_build/candidate` was not rebuilt.

## Survey: branches whose work is in neither main nor the candidate
Classified by patch-id (`git cherry`) and then by file presence and history in the candidate.

| Branch | Verdict |
|---|---|
| `claude/project-thread-1dx7cj`, `claude/cranky-goldwasser-ad65ef` (Pinky commits) | Superseded: continued as `454c5bb` "Port Pinky as native id 21" |
| `claude/cranky-goldwasser-ad65ef` (native ids, OneDrive guard) | Superseded: character capacity work and ce_build's test-copy guard are in the candidate |
| `claude/cranky-goldwasser-ad65ef` `b544c2a` LOCAL SNAPSHOT | Backup, "do not push"; skipped |
| `claude/project-thread-cnd6of` (Qwen live view) | Superseded and retired (CLAUDE.md, 2026-10-22) |
| `codex/four-beat-guidance`, `codex/integrate-four-beat-20261030` | Patch-equivalent commit already in the candidate |
| `local-snapshot-2026-10-16` | Backup; skipped |
| `codex/decomp-{ports,gameplay,legacy,evidence-audit}-20261113` | **Merged** via `codex/integrate-decomp-evidence-20261113` |
| `claude/port-parry-reflect-b27782` | **Merged** (runtime record) |
| `claude/ending-theme-preload-8fb034` | **Merged** (theme removal, user-requested 2026-11-13) |
| `claude/dreamy-robinson-a0e269` | **Merged** (PsyQ 3.0-4.7 comparison, USA/JPN symbol tables) |
| `claude/vigorous-tesla-c1d276` | **Merged** (compilable decomp M1/M2; opt-in via `BAG2CE_DECOMP`) |
| `claude/epic-hopper-5838e9` | **Merged** (WIDESCREEN saturated-object cull) |
| `claude/xa-track-remap-25100e` | **Not merged**, needs a rebase (below) |
| `claude/capoeira1-port-20261113` | Not touched: being integrated by its own session |

## Conflict resolutions
- Theme removal `patches/ghidra/edits.json`: kept the candidate's file and reverted only the 234 bytes the theme plan
  changed. `notes/ending_theme_removal_20261113/revert_studio_edits.py` also reverts plan bytes where old == new; that
  would have undone Hiro (1G)'s track-206 level (80048F3D..F3F). Checked byte for byte: all 234 bytes equal the branch's
  own result, no other candidate change lost.
- Theme removal `check_port_compatibility.py`: candidate test list with `test_ending_themes` -> `test_ported_ending`.
  `xa_extend.py`: `MOVED_CHANNELS` dropped, `PORT_SONGS` keeps Hiro and Kitty-N. `ending_themes.py` deleted.
- `tools/psyq_sigmatch.py` add/add: the compilable-decomp copy is the PsyQ copy plus the `OP_3C_HAS_BYTE` flag; took it.

## Still to do before this becomes the candidate
1. **Live Studio**: the theme removal changes `edits.json` only. The live `BAG2CE_Studio` program must be brought to the same
   state (see `notes/ending_theme_removal_20261113/HANDOFF.md`) under the Ghidra lock, after Capoeira releases it.
2. Merge Capoeira's candidate result with this branch, rebuild, run `check_port_compatibility` through `ce_build.py`, and cold
   boot (campaign, Debug Stage Select, VS, endings, memory card save/load with WIDESCREEN on and off).
3. **XA track remap** (`claude/xa-track-remap-25100e`): rebase onto the theme removal as its handoff planned. It conflicts with
   later allocations: it regenerates `BUST2_03/04` (also produced by `frida_model`), grows `BUST2E19` (Capoeira's songs, tracks
   179/182, are in `BUST2E19`) and assumed `BUST2E21` free (Kitty-N's songs now there).
4. **WIDESCREEN cull, user decisions** from `notes/widescreen_edges_20261113/HANDOFF.md` s10-12: stage 5 frame cost (+1.4 % CPU),
   one 685 px sliver on stage 18, stage 16 y-range sliver left open.
5. **WIDESCREEN cull placement**: `CE_WsCullFlag` sits at 8004BD18. The handoff called it unreferenced; it is not. The retail
   executable has `jal 8004BD18` at 8004BC14 (in LIBAPI `PAD_init`) and 8004BCA4 (in `InitPAD`), per the merged
   `psyq_symbols_USA.csv`. Neither `PAD_init` nor `InitPAD` has any jal or stored pointer in SLUS_011.59/BUST2.BIN, so the slot
   is dead transitively, which matches the session's breakpoints. Re-check if CE code ever calls the old PAD API.
6. `.claude/worktrees/beautiful-nash-834f10` has two newer, uncommitted parry-reflect results JSON files (hamm, hirobag1).

## Tests run here (no build: the Studio lock was held)
`python -m unittest` from `tools/` (Python 3.14): test_hud_hints, test_select_portraits, test_movement_stage_guard,
test_hamm_port, test_xa_extend, test_roster_template_branches, test_ending_subtitles, test_ported_ending, test_widescreen: OK.
The other gate modules need `BAG2_build/candidate` or the PS1 compiler (`BAG2_MIPS_BIN`) and did not run.

## Naming rule
Also on this branch: AGENTS.md/CLAUDE.md branch-naming rule and `tools/git-hooks/pre-commit`. The repository's
`core.hooksPath` points at `C:/Bust a Groove 2 CE/tools/git-hooks` (absolute, so every worktree uses it).

## Second pass (2026-11-14 afternoon): Capoeira, live Studio, build, cold boots

### Merges
- `8cfb27d`: `candidate-20261110` at `63901cf` (Tsutomu rebuild record), clean.
- `d92daca`: `claude/candidate-capoeira-20261114` at `70a1ee6`.
  - `edits.json`: byte-level three-way merge. Theme removal = 234 bytes; Capoeira = 970 bytes (Game Flow 871, CE Options
    Menus 93, Main Executable 4, Character Select 2). No overlap and no conflicting byte. Run format checked against the
    exporter: maximal runs, no old == new bytes.
  - `check_port_compatibility`: Capoeira's list, with `test_ported_ending` in place of `test_ending_themes`.
  - `xa_extend.PORT_SONGS`: adds `build_capoeira1`.
  - Under the retail-file eligibility rule, all placements are on silent channels: BUST2E19 ch 3/6 (Capoeira), BUST2E21
    ch 1/3 (Kitty-N), BUST2E22 ch 0/3/6 (Shorty, Hiro).
- The XA track remap was rebased onto `d92daca` by its own session (`claude/xa-track-map-rebase-20261114`; clips moved to
  BUST2E02 ch 4/5/6). It is not part of this branch.

### Live Studio (canonical BAG2CE_Studio)
- Main Executable theme bytes reverted with `tools/apply_ending_studio_edits.py --plan [] --from
  notes/ending_theme_removal_20261113/studio_edits_removed.json`, run from a clean detached worktree at `70a1ee6`. Its
  precondition passed: the export equalled that commit's `edits.json`. 141 runs, saved.
- **Stage Play failed** in that tool ("Memory change conflicts with instruction at 800926c8"): with an empty plan it sets
  no `disassemble` flag. Patched by hand through MCP `patch_program_bytes` as two whole runs with `disassemble: true`
  (800926C8..80092707 back to the CE baseline, 80092B08 call -> nop), guarded with the current bytes from `70a1ee6`'s
  `edits.json`, then saved.
- That tool skips old == new neighbour bytes (current == target), so Hiro's track-206 level byte was not touched.
- Export afterwards == `d92daca`'s `edits.json`, byte and text identical.

### C source sync (`ce_c.py build`, Studio open, under the ghidra lock)
- The first attempt was refused: "Retail function binding entry changed in Ghidra: Options_DrawPopupFrame". Committed
  receipts hash CRLF working copies; a fresh worktree checks out LF.
  - `decomp/controller_remapping/imported.json` hashes `tools/options_menus/rivals_menu.c`.
  - All 9 such files are listed in `crlf_mirrored.txt`.
  - In this worktree only they were converted to CRLF and marked `git update-index --assume-unchanged`; undone with
    `--no-assume-unchanged` + `git checkout` before committing.
- Then: "Compiled 10 C tables and 59 MIPS functions; 0 guarded regions"; no Studio bytes changed. New receipt
  `BAG2_build/generated/c_source/applied.json` (local) at 14:24. Log: `ce_c_build.log`. The trailing plain build failed on
  the build profile, as expected (Capoeira's did too).
- The only real C-input change since the candidate is `bag2_select_externals.h` (comments plus a `BAG2_DECOMP_LINK` #ifdef
  that ce_c never defines). The other mismatches were line endings.

### Build (isolated: the worktree's own `BAG2_build`, a copy of the primary's `generated/`)
- Inputs not in git, copied in:
  - 22 ignored assets under `tools/assets`, from `C:/workspace/candidate-build-20261112`.
  - `mkpsxiso.exe` / `dumpsxiso.exe` at the repo root.
  - `BAG2_build/candidate` (the primary's, without the .bin) as the reference for the four `*_stage.test_relink_dry_run`
    tests.
  - Junctions `extracted`, `roms`, `tools/toolchains`.
- Command: `ce_build.py build --experiment community --out BAG2_build/tests/integrate-unmerged-20261114`, with `BAG2CE_MAIN`
  set to this worktree and `BAG2_MIPS_BIN` set.
- **Port gate: 709 tests OK; BAG1 compatibility checks passed for all 11 ports.** Log: `test_build.log`.
- BIN sha256 `1973430fc35baa9c5ac14372cc7fa8fbae2f8dea5f88858081c0aa0f6c078542`, **318,635 sectors**. Capoeira's candidate
  build was 320,395; the 1,760 fewer are the theme removal's retail ending files.

### Cold boots (own DuckStation, portable `C:/workspace/ds_integrate_20261114`)
- Setup: PID 43056, MCP 127.0.0.1:2401, private copy of `BAG2_build/memorycards/BAG2CE.mcd`; no save states. Stopped
  afterwards after rechecking the PID and executable.
- Runners: copies of `capo_rt.py`, `kitty_rt.py`, `hiro_rt.py` and the new `ws_cull_rt.py`, in `runtime/`.
- The Kitty-N and Hiro `rosterdebug` runs overwrite the same `rosterdebug_results.json`; the per-run logs are separate.

| Check | Result |
|---|---|
| Capoeira (1G) Debug Stage Select: id 37, stage 24, track 179, chart first beat 650 (`run_rosterdebug.log`) | PASS |
| Capoeira campaign as P1, VS as P2, campaign CPU (`run_roster1p/rostervs/rostercpu.log`) | PASS |
| Capoeira JP song via SOUNDTRACK: track 182, chart 650 (`run_jpsong.log`) | PASS |
| Kitty-N (1G) control: stage 23, track 193 (BUST2E21), chart 870 (`run_kitty_rosterdebug.log`) | PASS |
| Hiro (1G) control: stage 22, track 206 (BUST2E22) (`run_hiro_rosterdebug.log`) | PASS |
| Ending Viewer, Heat (theme code removed): 33 frames over 166 s, English subtitles (`run_ending_heat.log`, `shots/ending_ending_08.png`) | PASS |
| WIDESCREEN cull: `CE_WsCullFlag` 8004BD18 runs in a Debug Stage Select stage id 5 match with WIDESCREEN on (`run_ws_cull.log`) | PASS |
| Old PAD entries PAD_init 8004BBC8 / InitPAD 8004BC58 / StartPAD 8004BCE8: execute breakpoints armed right after boot (covering the automatic card load) and through the match, hit count 0 | PASS |
| Match keeps running: the script's own check read the wrong address (8005FB90 is a player-slot field, not a counter) and reported FAIL; checked by hand instead: emulator running, game state 15, scores advancing (`shots/ws_stage5_later.png`) | PASS (manual) |

- In the built executable the only `jal 8004BD18` is the cull site 8002F314. The retail callers inside PAD_init and
  InitPAD are no longer there.

### Not done / not verified
- A memory card **save** through the UI was not run, only the automatic card load at boot.
- The canonical `BAG2_build/candidate` image, its OneDrive copy and a cold boot of it. The user's DuckStation on 2346 had
  the old image open earlier today.
- Widescreen user decisions from its handoff (stage 5 frame cost, stage 18/16 slivers) are still open.
- Nothing pushed, published or merged to main.

Screenshots named above stay in the worktree (`runtime/shots/` is gitignored), not in the commit.
