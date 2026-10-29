# Character Pool: no save on exit

User request: remove the game save when exiting Character Pool.

Latest candidate: `BAG2_build/candidate/BAG2CE_USA.cue`.
Disc SHA256: `01b9ee2abbd5a762b3f35b255395a6d76f72d9b28c991a51ed05a951ca596b1c`.
Built through `python tools/ce_build.py build --experiment community`.
Published snapshot unchanged; candidate remains running on Rivals.

Removed `pool_autosave`, its card calls and sound-setting copies from enabled
C in `decomp/character_select/readable/character_select/select_pool.c`.
Pool changes still update the in-memory settings immediately. Triangle returns
to Rivals through the existing fade and exit-state redirection. Neither dirty
flag tracking nor the dark-frame save trigger remains. Native Options > SAVE
DATA is still the persistence path; Controller Remap saving is unchanged.

Synced and exported the C through the existing Studio workflow. Only the
C_SelectExitCode byte region changed. CE_Pool_SelectUpdate remains at
800A1ACC (now 25C bytes); CE_Rivals_Refill moves to 800A1D28. No mapped area or
baseline was replaced. Studio function extents were updated, and known calls
to other overlays were annotated as external references without changing bytes.

Verification:

* Mandatory compatibility gate: all 49 tests passed.
* Final linked MIPS suite: all 12 tests passed. The new test exercises fade
  timers 15/16/17 with an old dirty flag set, fails on any probe/save call,
  verifies return state 20 and confirms that the selected pool remains intact.
* Native DuckStation cold boot: toggled Hamm, exited, reopened the pool and
  confirmed the edit remained active. Breakpoints on MemCard_Save (800239CC)
  and MemCard_SaveRetry (80023E3C) were not hit on either pool exit. Restored
  the original pool through the menu and cold-booted again.
* The complete persistent memory-card SHA256 remained
  `ef9334a26d9042e28c3243e500c73f6ce08df8b2a365c35e6dac7f398189bac9`
  across build, pool edits/exits, cold boots and loading regressions.
* Ordinary Heat campaign, conditional Hamm VS and Debug Stage Select reached
  gameplay. The conditional VS probe uses the existing initialization
  breakpoint and a temporary game-mode change in RAM. No save states used.
  These are loading/early gameplay checks, not complete songs/campaigns.

Evidence: `tests.log`, `runtime.json`, `regressions.json`, per-match captures
and `select_update_ghidra.c`. Persistent card was never reset or replaced.
