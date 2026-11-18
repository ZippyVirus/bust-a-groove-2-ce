# Candidate 2026-11-18: Robo-Z pool / VS screen, Frida and Hamm ids, Gas-O jar timing

User (2026-11-18): "Merge all these changes to candidate and rebuild, including the separate gas o fix." Also: from now on
commits, merges and pushes are authored by ZippyVirus only (no Co-Authored-By trailer); this merge and record follow it.

## Branches

| Branch | Tip | Content | Record |
|---|---|---|---|
| `claude/robo-z-pool-20261117` | c35853b | Robo-Z final-fight pool entries, ROBO-Z (1G) nameplate, US VS screen for 1st Groove ports, parry audit | notes/robo_z_pool_20261117/HANDOFF.md |
| `claude/hamm-frida-ids-20261118` | 0facbde (on c35853b) | Frida id 19, Hamm id 20 instead of Heat costumes 2..5; Dance View Mode 1 range | notes/hamm_frida_ids_20261118/HANDOFF.md |
| `claude/gaso-jar-timing-20261117` | b88ec90 | Gas-O jar waits for the hit, sized for Bi-O, EARLY/LATE miss text, Dodge hint for the whole bar, reflect checks | notes/gaso_jar_timing_20261117/HANDOFF.md |

Merge commit `a31f09f` on `claude/integrate-candidate-20261118` (worktree `.claude/worktrees/gas-o-animation-timing-1f911d`):
no textual conflict. `patches/ghidra/edits.json` checked per component against the base (cf3d5c4): this work changed
Character Select, Select Extension, CE Select Assets and Hooks; the Gas-O work Game Flow and Main Executable; none was
changed by both, and the merged file is that union. `candidate-20261110` fast-forwarded cf3d5c4 -> a31f09f (in its
worktree C:/workspace/candidate-build-20261112, whose uncommitted generated files were left alone; none overlap the
merge). Not pushed.

## Studio

- Live Studio exported (`BAG2CE_ExportEdits`, under the shared ghidra lock, after the widescreen session's build released
  it): every component equal to the merge's edits.json.
- `ce_c` sync from this worktree (`sync.log`): 0 guarded regions, export unchanged. The Gas-O session had already imported
  its Game Flow / timing-display C; its receipt (decomp/timing_display/imported.json) matches the merged sources.

## Build

`ce_build.py build --experiment community --out BAG2_build/tests/candidate-20261118` (`build.log`): gate 857 tests OK,
BAG1 compatibility checks passed for all 12 ports. BIN sha256
`F905AF1456106A09DDCDDF1179AF815CEE8B1B24AE3DC40F1888B9B8DF8AD83F`. A build straight into `BAG2_build/candidate` from a
`.claude/worktrees` worktree is refused (the junction resolves outside its BAG2_build: "Ghidra edits may only write inside
BAG2_build"), so the output was mirrored into `C:/Bust a Groove 2 CE/BAG2_build/candidate` (robocopy /MIR; was F46DFB83)
and `sync-rom.ps1` copied it to OneDrive (SHA256 verified).

Receipt line endings (worktree pitfall): the C receipt wants CRLF copies of tools/options_menus/{remapping,remap_input,
rivals_menu}.c and remap_art.c, the timing receipt LF game-flow headers; converted locally for the sync/build and
restored to the committed bytes afterwards.

## Cold boots of the candidate image (own DuckStation C:/workspace/ds_robo_pool_20261117, MCP 2421, card copy)

Drivers: notes/hamm_frida_ids_20261118/runtime/ids_rt.py and notes/robo_z_pool_20261117/runtime/vs_rt.py with
`FIX_IMAGE=../candidate`, and `jar_rt.py` here (copy of the Gas-O session's harness pointed at BAG2_build/candidate and
MCP 2421). Logs `ids_cand.log`, `vs_cand.log`, `jar_cand.log`; JSON `ids_rt_candidate.json`, `vs_rt_candidate.json`,
`runtime/`; sheets `vs_cand_sheet.jpg` (jar frames), `vs_cand_sheet2.jpg` (VS screen).

| Case | Result |
|---|---|
| VS Frida v Hamm: packed 13/14, actors (19,0)/(20,0), Hamm's burger loaded | PASS |
| Debug Stage Select, CPU rival Frida on stage 13: P2 13, actor (19,0), her stage | PASS |
| Dance View as Hamm: packed 14/FF, actor (20,0), his stage, prop | PASS |
| ONE PLAYER as Hamm: packed 14, actor (20,0), first match (CPU id 17, from this card's RANDOM SELECT route) loads | PASS |
| VS Robo-Z (1G) v Kelly (1G): US screen with BAG2 portraits (Robo-Z Gold, Kelly) | PASS |
| VS Gas-O v Strike (1G): packed 16/18, name-only screen | PASS (as designed) |
| Gas-O jar, one match P1 Gas-O v Bi-O: 9 landings all after a hit judgement, jar waits unjudged, 5 parries retarget Gas-O, re-counters retarget Bi-O, frames of the jar on Gas-O and on Bi-O | ALL PASS |

Not run on this image: a full campaign to its ending, Frida's/Hamm's Ending Viewer and parry (run on the branch test
image), the rival-pool route row (branch test image), widescreen.
