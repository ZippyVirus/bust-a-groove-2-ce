# Command-bar fill correction: handoff

2026-11-01. Branch `feature/command-bar-fill-fix`, based on 062bff9. Not merged, not published, not pushed.

## Defect and correction

The earlier fill had the right geometry and timing. Its colour was wrong: it raised modulation on the dark
CLUT row, and after the 50% blend that adds about 8 units of green, so the fill was close to invisible and the
static 3px strip under the row was the most readable thing there.

Measured from VRAM at runtime (tpage 0x18, 4bpp, abr 0): row 67 is normal green (0,0x40,0), row 66 is the game's
own flash green (0x50,0xD8,0), rows 69/68 are red and red flash. The silhouette indices match across rows.

- Filled pixels use native row 66 at modulation 0x60. Unfilled pixels keep row 67 at 127. Height stays 17.
- User correction, same day: the fill no longer moves at constant speed. One third lights on each of beats 1, 2 and 3 (56 pixels, two pieces); beat 4 belongs to the red box. This overrides "continuous" in the task brief. Steps land on piece boundaries, so the sprite split was removed and row packet size matches native.
- Beats 1, 2 and 3 are read from `g_BeatTimes`. For 8 ticks, modulation is `0x60 + (8-age)*19` (peak 0xF8, decays).
- The native red flash is held through the bounce. It used to end one tick after the bounce began.
- Bounce peak is 1.25 (was 1.125), below the native JUST glow's 1.5.
- Timing, the Mix bypass, JUST precedence and input handling are unchanged. No new textures, palettes, heap or OT slots.

Code and data are 7,108 of 7,268 bytes of reviewed capacity.
`docs/COMMAND_BAR_GUIDANCE.md` has the equations. `command_frame` is new CE code. The native routine stays
documented at `decomp/game_flow/readable/game_flow/flow_pause_sound_gauge.c:552`, and its annotation gained the CLUT evidence.

## Open decision: the 3px strip

The strip under the row is still drawn. It is not from the guidance code: it is the separate timing display
(`CE_TimingRow`, `docs/TIMING_DISPLAY.md`). It does not progress with the beat. Retail draws it only in Practice;
CE's default `CE_TimingMode=1` draws it in every mode, and it also carries the accuracy markers and the JUST rainbow.
It was left in place because removing it would remove that feature. The screenshot named in the task was not
attached, so it could not be confirmed whether this strip is what the task means by the scanner. The user must decide.

## Build

    export BAG2CE_MAIN="<worktree>"
    python tools/ce_build.py build --experiment community --out "<worktree>/BAG2_build/tests/command-bar-fill-fix"

- Unmodified baseline in this worktree reproduced candidate exactly: BIN 9dce2897...b1d2d7.
- Corrected image: `BAG2_build/tests/command-bar-fill-fix/BAG2CE_USA.cue` in this worktree, BIN SHA256
  cc9feb92024b8e3b452ceaafc2a53c56bc72a202fdac290294d9f80dabf0faf5.
- Mandatory port gate: passed for Frida, Hamm and Gas-O. Timing MIPS suite: 33 tests passed, with the guidance tests updated to the new contract.

**`BAG2CE_MAIN` is required in a worktree.** Without it `tools/pinky_env.py` redirects to the main checkout. See below.

## Isolation

- DuckStation: private copy, port 2351, PID 41784, private copy of the card (`client.json`). 2346 was never called.
- Ghidra: own window, port 56441, PID 32440, project `BAG2CE_FillFix` at
  `C:\Bust a Groove 2 CE\BAG2_build\tests\command-bar-fill-fix-ghidra`. Ghidra rejects project paths under `.claude`.
  This project is a fresh Game Flow import, not a copy of the locked canonical Studio, so it has less analysis.
- Canonical Studio (8080) received no writes and no byte import.

**Isolation breach, caused by this task.** The first baseline build ran before `BAG2CE_MAIN` was set. It wrote to the main
checkout's `BAG2_build/generated/frida_model` (2 files), `generated/pinky` (17) and, judging by timestamps,
`generated/bag1_stage_presentation` (14), at 14:59-15:00. It also ran the main checkout's `tools/` for those generators,
including another client's uncommitted edits at that moment. These are regenerable intermediates and the previous bytes
were not backed up. Source, candidate, Studio and the card were not touched. A normal full build regenerates them, but
this was not separately verified. Anything using them between builds would see this task's output.
`pinky_env.py` was not changed; other worktree builds can hit the same trap.

## Integration still required

`patches/ghidra/edits.json` here has only Game Flow changed, updated offline by `apply_export.py`. Do not merge that
file as text. The integration owner should merge the source, then under the Studio lock run
`python tools/timing_display.py --apply`, export, rebuild candidate and rerun the routes. The canonical Ghidra
labels update in that step. This was not exercised against canonical Studio.

## Runtime evidence

All from cold boots of the image above, on 2351, through native menus and controller input, with no save states.
Every row was checked at the breakpoint against the emitted GPU packets: fill width against the native beat table (only 0/56/112/168 allowed), CLUT row,
height 17, flash shade, held red flash, bounce size. 7,314 loaded bytes were compared with the disc per route. `evidence/`.

| Route | Stage | P1 / left | P2 / right | Result |
|---|---|---|---|---|
| Normal, 1P | 5 | human, 61 rows | CPU, 52 rows | steps, flash and bounce on both |
| Easy, 1P | 0 | human, 125 rows | CPU, 116 rows | steps, flash and bounce on both |
| Mix, 1P | 10 | human, 60 rows | CPU, 54 rows | no fill, no bounce, native palette flash |
| 2P Normal | 2 | human, 173 rows | human, 164 rows | both |
| 2P Easy / Mix | 5 | Easy, 180 rows | Mix, 171 rows | only the Easy side guides |
| 2P Normal / Easy, Gas-O (dancer id 22) | 0 | Normal, 189 rows | Easy, 180 rows | both |
| Practice | 0 | human, 126 rows | absent | steps and bounce |

Genuine input: a JUST scored 0 to 330; a following miss stayed at 330. `evidence/inputs_results.json`.
Visual: `evidence/normal_cycle.webp` is 252 consecutive native frames; the sheets and per-stage shots are in `evidence/`.

## Not tested

Original PlayStation hardware. Natural title demo (both CPU) on this image; the CPU route was covered on side 1 of 1P.
Every roster and stage pairing. Campaign beyond the first match. Audio/video latency. Flash visibility and bounce size are
tuned by eye on emulator captures, on a few stages. Very bright or busy backgrounds and how they read during
real play need a human opinion. The mid-row shots are single frames, not the moving impression.
