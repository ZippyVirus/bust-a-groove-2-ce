# Candidate 2026-11-13: Hiro (1G) + song title intro HUD

User request (2026-11-13): complete the integration of the Hiro 1st Groove character and stage port and of the
song-title-9 image into candidate.

## What went in (local `candidate-20261110`, worktree `C:/workspace/candidate-build-20261112`)

| Commit | What |
|---|---|
| 9469787 (`claude/hiro1-port-20261113`) | Hiro (1G) port, as tested in its worktree (`notes/hiro1_port/HANDOFF.md`); EOL-only receipt mirrors restored first |
| 8f41078 (`claude/song-title-20261112`) | Song title intro HUD at its song-title-9 state, plus track **206 = "THE NATURAL PLAYBOY"** |
| 626c8a4, 436a282 | `--no-ff` merges, both clean |
| integration commit | Studio export, `ce_c_functions.py` timing-entry rule, BAG1 song table in `docs/PORTING_BAG1.md`, this record |

Song name source: the user's BAG1 song table (now in `docs/PORTING_BAG1.md` s5 "Song titles in the match intro").

## Studio (canonical, shared)

`integrate.py` (this folder) under `multi_llm.py run --resource ghidra`:
- `check`: live Studio = song-title-9 + the unmerged parry-reflect edits (8 Frida/Hamm components) and lacked
  Hiro's two Main Executable bytes. Nothing else differed.
- `apply`: `timing_display.py --apply` (42 Game Flow bytes: the 206 title), Hiro's track 206 duration 155 and level 187,
  export, foreign components restored to HEAD.
- `ce_c.py build`: `SelectCursors_Setup` re-imported, RANDOM stage slot `li` 20 -> 21 (Character Select +0x750,
  +0x960). Its trailing plain `ce_build.py build` failed by profile (expected); `integrate.py restore` afterwards.

Final `patches/ghidra/edits.json` v HEAD of the merges: Game Flow 42 bytes, Character Select 2 bytes, nothing else.
**The live Studio keeps the parry-reflect edits** (not in this candidate), as before.

### New shared rule: timing-display public entries (`tools/ce_c_functions.py`)

The C binding check refused `Hud_DrawBanner_80092B28` (Frida stage C calls retail READY/GO). The song title made
80092A10/80092B28 timing-display slots whose entries are 8-byte `j banner; li a0,n` wrappers into the shared banner
table (packet-identical, `test_timing_display`). A Game Flow function binding is now accepted when a named
`timing_display.SLOTS` entry starts at that address and its first word is a `j` into the timing slots. No byte pins,
so later timing-display changes do not trip it.

## Pitfalls met

- `hiro1_studio.py --apply` decides from this checkout's `edits.json`; after the merge that file already held the
  bytes, so it sent nothing. Run it while the checkout holds the live export (here: the second `apply` pass).
- Studio's CompileC runs Python in Ghidra's environment (no `BAG2_MIPS_BIN`): the worktree needs a `tools/toolchains`
  junction, and `song_title.py` needs a `roms` junction (arcade ROM). Both junctions are untracked.
- `Path.write_text` on Windows writes CRLF; adding `\r` again doubles it. Check `git diff --stat` after any rewrite.
- DEBUG STAGE SELECT ring index is not the stage id: Hiro's stage 22 is ring index 11; stage id is at 80096F59.
  `runtime/title_stage.py <stage>` drives `titles_rt` by stage id.

## Build

`ce_build.py build --experiment community` -> `BAG2_build/candidate` (primary's, through the junction).
BIN sha256 `c9e80840fff75a0772d662e5be4320e83cc9fb8f1a68288a0c051cba0ec419bb`, 642,486,432 bytes = 273,166 sectors
(previous candidate 17bbea98..., 272,204: +962). Port gate **554 tests OK**; BAG1 compatibility passed for all nine
ports incl. Hiro (BAG1). Log `build.log`.

## Runtime (cold boots, private DuckStation `ds_hiro1`, MCP 2381, private card)

| Check | Result |
|---|---|
| Hiro (1G) Debug Stage Select, stage 22, track 206 | PASS |
| Hiro campaign as P1, as the campaign CPU; VS as P2 (ring reaches stage 22); Retry; Practice | PASS |
| Song title on stage 22: "THE NATURAL PLAYBOY" + note, bands intact early and +30 s (`shots/titles_stage22_22_*`) | PASS |
| Song title ring slots 0 (THE HEAT IS ON) and 1 (2BAD), bands intact | PASS |
| Whole match on stage 22, CPU 80 (rosterfull): song to the end, result, menu; 38 clips incl. attack 74 | PASS |

Logs: `runtime/runs.log`; screenshots in `notes/song_title_20261112/runtime/shots` (git-ignored PNGs).

## Not done / not verified

- Not pushed, not published, not merged to main.
- Song-title items from its handoff stay open: ordinary campaign/VS/Practice/Retry title display, widescreen ON,
  Fever stages, the four rewritten HUD routines on screen (only differential-tested); Ghidra ApplyAnnotations and a
  context-pack rerun.
- Hiro items from his handoff stay open: nobody listened to the song/voices; BAG1 side-by-side of the stage; second
  costume on screen; parry reflect (when `claude/port-parry-reflect-b27782` lands); JP alternate song.
