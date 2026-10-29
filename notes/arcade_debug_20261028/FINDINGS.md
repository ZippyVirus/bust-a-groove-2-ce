# Arcade menu investigation, 2026-10-28

Target: MAME bam2, ROM Ver. 1999/07/17 10:00:00, ARCADE 95,
English region selected by existing bam2.cfg. Bundled Windy Fairy MAME 0.274.
Read-only analysis of original ROMs plus cold-booted emulation. No CE build
or modification. NVRAM saving and configuration writing disabled. Headless
research runs use their own CHD diff directory here. The interactive MAME
process started for this investigation was stopped afterward; DuckStation
was not changed.

## Verified screen

`service.png` shows ARCADE OPTIONS MENU with seven entries:
MONITOR TEST, GAME OPTIONS, COIN OPTIONS, I/O TEST, SOUND OPTIONS,
ADS DATA, DATA CLEAR.

## Verified program text, behavior inferred from labels

`menu_strings.txt` is extracted from cold-boot RAM (`ram.bin`), with virtual
addresses. Main menu text begins at 80015560.

- Monitor: GRADATION PATTERN, CROSSHATCH PATTERN, FULL WHITE.
- Game: GAME LEVEL (EASY/NORMAL/HARD), JAMMAR STOCK, CONTINUE,
  SELECT WAIT, NAME ENTRY WAIT.
- Coin: GAME COST, START COST, CONTINUE COST, COIN CHUTE MECHANICAL VALUE,
  1 COIN COUNT AS, FREE PLAY.
- I/O input: both players' directions, rhythm, jammar/start, foot pedal,
  service, enter, up/down select. Output: buttons lamps, rhythm/jammar,
  LAY_LAMP, halogen lights 1-4, CD motor and CD lamp.
- Sound: SOUND VOLUME, MUSIC IN ATTRACT, REQUEST SE, BGM.
- ADS: POWER ON TIME, TOTAL PLAY TIME, AVE PLAY TIME, PLAY / ON RATIO,
  COIN COUNT, 1P PLAY COUNT, 2P PLAY COUNT, VS PLAY COUNT.
- Clear: ADS DATA CLEAR, SET DEFAULTS ALL OPTIONS, ALL CLEAR.

Music strings include TITLE, SELECT1/2/3, character themes, FEVER TIME,
STAFF ROLL, OP MOVIE. NEO labels at 800152E8..80015358 are TUTOMU,
STRIKE, HIRO, CAPOEIRA, SHORTY, ROBOZ, KELLY, HEAT, COMET, BIO.
These are verified strings, not a verified count of distinct playable songs.
No per-entry playback, regional remapping, or chart availability was tested.

## Limits

Only the seven-entry arcade operator-menu screen was directly verified.
Submenu details above come from program text. Automated submenu entry runs
(`page_1.png`, `page_4.png`) instead reached a separate TEST MODE screen
with BlackFill, VideoLevel, ColorBar, HachiTest, Transparency,
24bitGradation, Ball Sample, Sound Check. They do not verify the intended
game/sound pages. The provenance/relationship of that test screen was not
resolved. Do not represent these runs as successful submenu navigation.

A separate game developer debug menu, access code, stage select, animation
viewer, camera editor, and character swapping were not established.
No exhaustive functionality test or real arcade PCB test was performed.

External cross-check: MAME src/mame/sony/zn.cpp identifies bam2 as Sony ZN
and defines cabinet/region/service inputs. A fan wiki mentions NEO labels
but does not document a complete separate developer-menu hierarchy.
