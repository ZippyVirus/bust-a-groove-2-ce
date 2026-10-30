# Retry camera on ported BAG1 stages (2026-10-30)

User report, still failing after ff36e10: "Clicking 'Retry' when pausing does not start with the
camera panning as it did in the first playthrough, it starts with the camera pointed to the players
instantly." Applies to every stage that runs `decomp/frida_stage/readable/camera.c` (Frida, Hamm,
Pinky, Gas-O).

## Root cause

ff36e10 restarted the camera when `clock < first beat && SONG_STARTED && flow < 3`, where
SONG_STARTED (EXTRA+0xFC) is set only once the song clock reaches the first beat. A pause RETRY
**before the first beat** (during the ~5 s fly-in or the ~4.7 s Ready/Go hold on the home shot) never
set SONG_STARTED, so the restart never fired. The intro tick counter (EXTRA+0xF0) kept the value the
pause left, and it had kept counting under the open pause menu (the camera C runs while the menu is
up), so by the time RETRY was chosen it was usually full (330): the retried song opened on BAG1's
home two-shot and held it until the first beat. A retry mid-song worked.

The song clock 8008A354 cannot detect this kind of restart: it is below the first beat on both
sides of the retry, and the pause menu itself restarts it while open (menu clock 36..50 after a pause
at clock ~200 or mid-song at beat 21).

## Evidence (candidate built from ff36e10, DuckStation 2348, cold boots, P1 CPU 80)

Scripts and logs: `notes/gaso_port/runtime/retry/` (`retry_log.py`, `compare.py`, `pause_probe.py`,
`emulate_fix.py`, `full_song.py`, `campaign_setup.py`, `camera_sizes.py`; JSON logs and four
screenshots in `runs/`). Columns of interest per row: song clock, first-beat clock, flow step, intro
ticks (EXTRA+0xF0), SONG_STARTED (EXTRA+0xFC), g_MatchTimer and the camera's last-timer word
(EXTRA+0xF8, new code only), eye/target. Every log is per frame (emulator frame-stepped),
first opening and Retry opening compared at equal song-clock values.

| Run | Stage / mode | Retry when | Result |
|---|---|---|---|
| `runs/gaso_debug.json` | Gas-O, Debug Stage Select | mid-song (beat 21) | fly-in replays; poses equal the first opening at all 612 pre-beat clocks except the 3 transition frames |
| `runs/hamm_debug.json` | Hamm, Debug | mid-song | same (520 clocks, 3 transition frames) |
| `runs/pinky_debug.json`, `runs/frida_debug.json` | Pinky, Frida, Debug | mid-song | same |
| `runs/gaso_campaign.json` | Gas-O, ordinary ONE PLAYER (RANDOM SELECT, pool = Gas-O only) | mid-song | same as Debug |
| `runs/gaso_debug_early400.json` | Gas-O, Debug | during the fly-in (ticks 172) | fly-in resumes at tick 177 instead of restarting; 332 clocks differ |
| `runs/pause_gaso_200.json` | Gas-O, Debug | pause during the fly-in, menu confirms RETRY | intro ticks stay 330, SONG_STARTED 0: home shot from the first frame |
| `runs/stock_gaso_early200.json` | Gas-O, Debug | pause at tick 200 (full 330 under the menu) | **home shot for all 614 frames before the first beat**; screenshot `runs/stock_gaso_early200_retry60.png` |

The campaign route was reached by real input only (Options > TWEAKS > RIVALS: RANDOM SELECT ON,
CHARACTER POOL = Gas-O; DEBUG P1 CPU 80; title > ONE PLAYER, Heat): the pool editor's unlock mask
(0x7C07BF) already had the ports, so `campaign_setup.py`'s fallback RAM write was not used.

## Fix

`camera.c` detects a restarted match from g_MatchTimer 8006EE78 instead of the song clock. Every
match (re)start zeroes it: Match_ReplayReset 80031E70 (pause RETRY, CONTINUE, Practice RETRY) via
Frame_ResetGraphics, and Match_Prepare step 3; Frame_Begin only adds g_FrameStep to it (nothing
resets it at Fever). The camera stores the value it saw last frame in EXTRA+0xF8; a smaller value
calls `Bag1Camera_Restart` (BAG1 state + private globals back to their stage-load zeros). SONG_STARTED
is gone. Guard: `tools/test_ported_stage_guards.py test_restarted_match_replays_the_intro` (all four
stages; fails on the ff36e10 candidate, passes with the new code patched into each stage, together
with the existing intro and attack tests).

Room use (bytes used / room; ff36e10 used 12 more in each):

| Stage | Room | Used / size |
|---|---|---|
| Frida | FridaCamera_Update (ce_c RELOCATED 801DF000) | 2024 / 2048 |
| Frida | FridaCamera_Angle + Bag1Camera_Restart (801DF800) | 196 / 256 |
| Hamm | HAMM_CAMERA_C 801DDFD0..801DE9C0 | 2228 / 2544 |
| Pinky | camera_c at 801E7580, stage window to 801F0000 | 2188 / 35456 |
| Gas-O | camera_c at 801E94F0, stage window to 801F0000 | 2228 / 27408 |

(`runtime/retry/camera_sizes.py`.)

## Runtime proof of the fix (RAM emulation, not a rebuild)

`emulate_fix.py` compiles the new camera.c for Gas-O's stage, relinks it like the build (relayout
flows; the one native-table pair the whole-program relink moves, 80052C7C -> 8005F200, carried over
from the shipped bytes), checks that the same procedure reproduces the shipped ff36e10 bytes exactly,
then writes the new code over the shipped one at the first FridaCamera_Update call and retargets the
director's angle jump.

Gas-O, Debug Stage Select, each run compared with the stock first opening (`runs/gaso_debug.json`):

| Run | Pause | Stock (ff36e10) | With the fix in RAM |
|---|---|---|---|
| `--early 60` | intro tick 60 (RETRY at 253) | `stock_gaso_early60`: fly-in resumes at 253, then 534 home-shot frames; 332 clocks differ | `fix_gaso_early60`: fly-in restarts from tick 0; 3 clocks differ (transition), 280 home-shot frames as the first opening |
| `--early 200` | tick 200 (330 under the menu) | `stock_gaso_early200`: 614 home-shot frames, no fly-in | `fix_gaso_early200`: g_MatchTimer 9 < last 433 -> ticks 1; 2 clocks differ, 281 home-shot frames; `fix_gaso_early200_retry60.png` |
| none | mid-song, beat 21 | (worked: `gaso_debug`) | `fix_gaso`: timer 9 < last 1349 -> restart; 2 clocks differ |

With the fix in place the first opening itself is unchanged: all 653 logged frames of
`fix_gaso.json` have the same eye/target per clock as the stock `gaso_debug.json`.

Not done: a whole-song run with the fix (`full_song.py`) to watch g_MatchTimer through Fever and the
result. Statically nothing in a match zeroes it except the (re)start paths above (Frame_ResetGraphics
callers: Match_Prepare, Practice_LoadScene, VsMatch_LoadScene, Match_ReplayReset, menus); the
runs show it rising steadily through the opening and 4 s of dance (0 -> 1343). The candidate was
rebuilt by another session during this work, so runtime testing stopped there.

## Not changed / observations

- The camera C keeps running while the pause menu is open; with the song clock restarted by the
  menu, a mid-song pause shows the home shot behind the menu. Not part of this report; left as is.
- After a Retry the first ~10 frames (stage reset, display blanked by the menu choice) show the
  native default pose, as the first opening's first frame does.

## Checks after the build

1. `python tools/hamm_camera_import.py --apply` (Hamm's copy is a Studio edit), then the build; the
   mandatory gate includes `test_ported_stage_guards` (new `test_restarted_match_replays_the_intro`
   must pass on all four stages).
2. On the built candidate (DUCKSTATION_MCP_URL to a free instance), per stage slot 12/13/14/15:
   `python notes/gaso_port/runtime/retry/retry_log.py SLOT debug` (mid-song Retry), and the same
   with `--early 60` (Retry mid fly-in) and `--early 200` (Retry on the Ready/Go hold, the user's
   case); then `python .../compare.py runs/<tag>.json` (the early runs' own first opening is in the
   same file). "pose differs" must stay at the 2..4 transition clocks, "frames before the first
   beat on the home shot" must equal the first opening's (Gas-O 280, Hamm 188, Pinky 268, Frida
   293), and on the first restarted row g_MatchTimer < the previous last-timer value.
3. Campaign: `retry_log.py 15 campaign` and `retry_log.py 15 campaign --early 200` (ONE PLAYER,
   Gas-O as the only pool rival).
4. Practice: pause > RETRY, and the result screen's RETRY, on one ported stage: the fly-in replays.
