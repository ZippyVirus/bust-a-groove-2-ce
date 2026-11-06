# Burger Dog (BAG1) port: handoff (2026-11-05)

Task: user request 2026-11-05, "Port Burger Dog from Bust a Groove 1 to BAG2CE. Burger Dog is a clone of
Hamm, even in BAG1. For his name in game, it should say B. Dog like it does in BAG1." BAG1's own in-game
string is `B-DOG` (USA and JP executables, name table at 80010410..); told that, the user chose **B-DOG**.

Worktree `C:/workspace/burger-dog-port-20261105`, branch `claude/burger-dog-port-20261105`, based on
626722e (gaso-port). Receipt-sensitive line endings copied from the primary checkout and marked
assume-unchanged in this index only (`EOL_ONLY_PATHS` below). Junctions: `BAG2_build`, `extracted`,
`tools/toolchains`. Emulator: task-owned DuckStation, portable runtime in the session scratchpad,
MCP `http://127.0.0.1:2371/mcp`, private copy of the CE card. 2346 was never driven.

## What BAG1 says (evidence: OVERLAY_DIFF.md, bag1_bdog_overlay.c)

- BAG1 id 13, file stem SHOP (`PLAYER1E/P_SHOPA1.DFS` .. `PLAYER4/P_SHOPA4.DFS`). Own model (18 nodes),
  clips, model TIMs, SFX 0x1D00..0x1D09, name calls 0x20D0/0x20D1. The prop (child 2) is Hamm's burger,
  byte for byte. Costume 2: first model TIM (A3 child 4) and the model geometry (A4).
- Commands and solo chains equal Hamm's (`bag1_commands.normal(13) == normal(3)`).
- Stage: BAG1 80032264 / 80021358 send stage 13 to 3 (Hamm's) and 12 (Columbo) to 5; the song follows
  the stage. So he dances on Hamm's stage to Hamm's song; he has no stage of his own.
- Per-id tables: actor scale 800558FC[13] = 88 (Heat 128), winner voice 0x1D05, victim (202, 1).
- Overlay: Hamm's burger attack, flattening, blink and draw (same instructions), with: no hand swaps,
  burger in node 10 at (0,-8800,0), rise peak 1600 (Hamm 640), landing sound 0x1D04, his eye rectangle,
  and a hot-dog billboard sprite on hand codes 0x514/0x515 (clip 62).

## Design

Roster id 32 (docs/PORTING_BAG1.md s7a), the first registered roster character: template BAG2 Heat (0)
as Heat (BAG1); slot 25/26 rows from his record. Select object 22 (the former Burger Dog = Hamm alias)
now offers variants 01/02 with identity 32 (`select_variants.json`, requires `port:Burger Dog`).


Changed shared code (all build/link time, no Studio edit): `tools/roster.py` (record header values/stride,
`stage.shared`, `prop_hook` + `PropClass`, `parse_record` / `bound_bytes`), `decomp/main_executable/c_build/roster.c`
(Roster_StageLoad reads the record's values; 16 B smaller), `native_tables.RESERVED` PropClass (data area 16 B
free after it), `port_registry.code_rows` (no stage row), `check_port_compatibility.check_attacks` (roster ports
from the record), `test_port_identity` (roster rows from the record), select package `apply_identities` (Dance
View guard). New: `tools/bdog_*.py`, `build_bdog.py` (in ce_build's community generators), `test_bdog_port.py`
(in the gate), `decomp/bdog/{assets,overlay}`, readable C `decomp/main_executable/readable/model_prop_class.c`
and two annotations (80030A4C Actor_LoadModelPackage Likely, 800240AC CE_PropClassHook). Ghidra renames of those
two are not applied yet (Studio transaction at integration).

## Build

`python tools/ce_build.py build --experiment community --out BAG2_build/tests/burger-dog` (build2.log):
gate 338 tests OK, "BAG1 compatibility checks passed: Frida, Hamm, Gas-O, Heat (BAG1), Strike (BAG1), Burger Dog".
BIN sha256 `5c94e227458f1e61155c8b95b5a153bd611f24b375ace5b753458d0e6f15f614`. Candidate not rebuilt.

## Runtime (cold boots of that image, port 2371, private card; `runtime/bdog_rt.py`, shots in `runtime/shots`)

| Mode | Result |
|---|---|
| rosterdebug: Debug Stage Select, P1 Burger Dog v CPU, Hamm's stage 14 | PASS: slot 25 bound to his rows, name B-DOG, marker 0x8E, dances past beat 8 |
| rosterfull: whole match, P1 CPU 80 v CPU Comet | PASS: to the end and back; 23 clips (incl. 73 = BAG1 62 hot dog, 74 = attack); anchors x -262..562, z -110..321 from spawn (Comet -739..645 / -1331..515) |
| attackstep: frame-stepped attack | PASS: burger taken out, held, thrown, dropped onto Comet, wobble, victim squash 0 (flattened) with hit flag set; a first run was dodged (no hit, as BAG2 judged) |
| rostervs: VS P1 Hamm v P2 Burger Dog, ring to stage 14 | PASS: slot 26 bound, dances |
| roster1p: ordinary ONE PLAYER as Burger Dog | PASS: map, loading, first match (v Comet on her stage) |
| rostercpu: Burger Dog as the first campaign rival (route written in RAM) | PASS: his record loaded Hamm's stage (screenshot), B-DOG on the P2 HUD |
| rosterload vs / map / cpu | name-only VS screen "B-DOG VS B-DOG"; campaign "HEAT VS B-DOG" with the hamburger map icon and full connector map |
| rostermirror: Burger Dog v Burger Dog | PASS: P2 flips to costume 2 (blue) |
| rosterretry, rosterpractice | PASS |
| hotdog: pause at clip 73 mid-match | sprite seen at the frame edge (see limitations) |

## Not done / limitations

- Shared select C (`studio_c_select.patch`): until imported, random rivals give object 22 Hamm's route 20 and
  Hamm v Burger Dog may flip a costume the identities would not need. Import at integration (see PORTING_BAG1.md).
- Hot-dog sprite: implemented from BAG1's billboard (bag1_billboard.c). `bdog_rt.py hotdog` paused at his clip 73
  mid-match: an outlined red-over-orange sprite appears beside his arm at the frame edge (shots/hd_zoom.png) while
  the camera is on Comet; not yet seen framed, so its size/offset against BAG1 is unverified.
- Ending: a campaign finished as him (slot id) likely hangs like Gas-O's ending (not run). The ending helper
  800240D4 has 10 words; mapping every id >= 19 to the credits-only ending needs one more.
- Ranking icon for ids >= 18 reads past an 18-entry Title table (pre-existing for ids 21..24).
- Dance View offers his cell as Hamm, as before (no route for added ids).
- Not run: Fever, every hype level on Hamm's stage with him, Ending Viewer, two different roster characters.

## EOL_ONLY_PATHS (assume-unchanged in this worktree only)

decomp/character_select/readable/bag2_select_types.h, .../character_select/select_unreachable.c,
decomp/options/readable/{ce_pages.c, options.h, options_animation.c, options_draw.c, options_input.c},
tools/options_menus/{remap_policy.h, rivals_menu.c}, tools/test_select_portraits.py.
