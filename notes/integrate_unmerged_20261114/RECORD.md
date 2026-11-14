# Unmerged-work integration (2026-11-14)

Branch `claude/integrate-unmerged-20261114`, worktree `C:/workspace/integrate-unmerged-20261114`, cut from
`candidate-20261110` at `1223ab0` (Tsutomu framing record). Not merged into `candidate-20261110` itself: another session was
integrating Capoeira (1G) into it at the same time (`claude/candidate-capoeira-20261114`, Studio lock held). Not built, not
pushed, not published.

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
