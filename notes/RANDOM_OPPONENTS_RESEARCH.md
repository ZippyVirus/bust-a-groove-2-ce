# Random campaign opponents (RANDOM RIVALS / SECRET RIVALS)

2026-10-16, USA SLUS-01159. Research from the exe + overlays extracted from BUST2.BIN with
`tools/overlays.py`; implemented and tested in DuckStation (see the end). Goal: a TWEAKS option that randomises
every 1P campaign opponent except the final bosses, plus a second option that puts the six
secret characters (12-17) in the pool.

## How the game picks opponents

### Route table: exe `0x800526AC`, 4 routes x 17 signed bytes

The opponent is `table[route*17 + node]`. Route = byte `0x8005FB50`, current node = byte
`0x8005FC7C`. The table is plain data in exe RAM, so it can be rewritten at run time.
**Confirmed (static)**

```
node:     0  1  2 | 3  4 | 5  6  7 | 8  9 | 10 11 12 | 13 14 15 | 16
route A:  2  1  8 | 9  4 | 3  7 11 | 5  4 |  0  7 11 | 10  7 11 |  6
route B:  7  4  1 | 3  2 | 9  8 11 | 10 2 |  5  8 11 |  0  8 11 |  6
route C:  8  2  4 | 0  7 | 5  1 11 | 9  7 | 10  1 11 |  3  1 11 |  6
route D:  1  7  2 | 5  8 | 10 4 11 | 0  8 |  3  4 11 |  9  4 11 |  6
```
Characters: 0 Heat, 1 Strike, 2 Comet,
3 Tsutomu, 4 Kelly, 5 Shorty, 6 Pander, 7 Kitty-N, 8 Hiro, 9 Bi-O, 10 Capoeira, 11 Robo-Z,
12-17 secret. This matches the strategy-guide route chart (A-D) column for column: e.g. route A
stages 1-3 = Comet, Strike, Hiro; stage 7 = Kitty-N on every branch; stage 8 = Robo-Z.

### Route choice: exe `0x8001FE24` (new-campaign init)

`route = rand() % 4` (`jal 0x8004B5DC` at `0x8001FE38`, stored at `0x8001FE74`), then node = 0
(`0x8001FEAC`), node-state array `0x8005FB78[0..16]` = {1, 0, ...}. **Confirmed (static)**

### Node advance: game-flow overlay #4, `0x80096B88`

- If the node just won is 7, 12 or 16, the campaign ends (ending). **Confirmed (static)**
- Otherwise, a 3-entry branch table at overlay `0x8009EC80` (8 bytes each:
  `node, next_a, next_b, ...`) handles the branch nodes: node 2 -> 3 or 8, node 4 -> 5 or 10,
  node 9 -> 10 or 13. Which one depends on two flags (`0x8005FBD8`, `0x8005FBBE`; set from
  the match result, **Likely** grade-based). Any other node: node + 1.
- Paths through the 17 nodes:
  - `0 1 2 3 4 5 6 7`
  - `0 1 2 3 4 10 11 12`
  - `0 1 2 8 9 10 11 12`
  - `0 1 2 8 9 13 14 15 16` (the only path that reaches Pander after Robo-Z)

So the **final bosses are nodes 7, 12, 15 (Robo-Z) and 16 (Pander)**. Everything else
(nodes 0-6, 8-11, 13-14) is randomisable.

### The three readers of the table

| where | what |
|---|---|
| exe `0x80034758` | route-map screen: draws each node's character icon (icon 12 "?" when node state >= 2) |
| overlay #5 `0x80091908` | character select: sets the first opponent `0x8005FB56` |
| overlay #4 `0x80096324` | before each later match: sets `0x8005FB56` |

`0x8005FB56` (halfword) then drives the stage (hidden 12-17 remapped via exe `0x80052E14`)
and the opponent model.

### Secret encounter at node 9 (important for randomising)

- At node 9 (overlay #4 `0x80096CDC`) the game may set node state 9 = 2 ("secret"), using a
  per-route secret `0x8009EC70` = {16, 13, 15, 17} (A-D) and the unlock bytes
  `0x8004F65D + id`.
- When state >= 2, overlay #4 `0x800963BC` replaces the opponent with
  `secret_of[opponent]`, table `0x8009EC74` indexed by character:
  `FF FF 0D FF 10 0C FF 0F 11 FF 0E FF` (Comet->13, Kelly->16, Shorty->12, Kitty-N->15,
  Hiro->17, Capoeira->14, others FF).
- **Hazard:** if node 9 is randomised to a character with FF (or to a secret 12-17), this
  lookup returns -1 / garbage. Fixed, see Implementation.

### Mirror matches

Overlay #4 `0x800963D4`: if the opponent equals the player's character (12 counts as 5,
Shorty), the opponent's costume bit `0x8005FB58[side]` is toggled. The original routes already
contain all 12 regular characters, so the player always meets their own character on some
path; duplicates with the player are normal. Only 12 is aliased, so **secret vs. secret mirror
or secret vs. its base character (e.g. Comet vs 13) needs a runtime check** for shared
textures/models.

### Secret IDs must not reach the opponent byte (found at run time)

In the original node-9 encounter, overlay #4 stores the **base** character in `0x8005FB56` and
only the dancer word `0x8005FB90[cpu side]` gets the secret. The match loader reads
per-opponent data through `FB56` with 12-entry tables (e.g. exe `0x800527C0`, the stage byte
`0x80089308` given to `0x80033324`). With `FB56 = 17` the loading screen stalled in BIOS
`SystemError` (A0:A1) from the VAB loader `0x8002CC..` (code `0x56`/4, SPU transfer failed).
**Confirmed (runtime)**. The base character of each secret is the stage remap table exe
`0x80052E14`: 12->5, 13->2, 14->10, 15->7, 16->4, 17->8.

Secret names seen on the loading screen: 13 Sushi-Boy, 15 Michael Doi (M-DOI), 16 McLoad,
17 Hustle Kong. **Confirmed (runtime)**.

## Implementation

2026-10-22: superseded in the Studio build by `CHARACTER_POOL.md`. The stub below still restores
the route row, but its random fill is bypassed (`j out` Studio edit); refills come from the saved pool
in `select_pool.c`. SECRET RIVALS (bit 0x20) is no longer read.

Generated by `tools/build_random_rivals.py` (run by `tools/ce_build.py build`):

- `patches/random_rivals.patch` (exe):
  - new-campaign init `0x8001FE24`: its `jr ra` at `0x8001FEEC` becomes `j 0x8002EDE8`;
  - stub `0x8002EDE8` (free space in the dead function, 516 of 528 bytes used): copies the
    route's row back from a pristine copy of the 68-byte table, then, when bit 4 of
    `0x8004F687` is set, fills nodes 0,1,2,3,4,8,9,5,6,10,11,13,14 with BIOS `rand()` picks
    from the pool, retrying any pick already used by an earlier node on a shared path
    (per-node 16-bit masks). Pool: 0-5, 7-10; plus 12-17 when bit 5 is set. Nodes 7/12/15
    (Robo-Z) and 16 (Pander) are never touched;
  - helpers `remap_v1` / `remap_a0` (secret -> base via `0x80052E14`) and `map_icon`;
  - route map `0x80034764`: `jal map_icon`, so a secret node shows the "?" icon (12). The secrets
    have no icon art of their own (character select shows "?" for all six too, see
    `CHARACTER_SELECT_ICONS.md`); without the hook the map read past the icon table and drew garbage.
- `patches/random_rivals_secret.patch` (BUST2.BIN):
  - overlay #4 `0x800963BC`: node-9 secret = `0x8009EC70[route]` (was `0x8009EC74[opponent]`,
    FF for most characters; identical result for the original table);
  - overlay #4 `0x80096374`: `FB56 = remap(v1)`, dancer `t0 = v1` (secret kept);
  - overlay #5 `0x80091954`: `FB56 = remap(a0)` (character-select preset).
- Menu (`tools/build_debug_menu.py`): TWEAKS page rows RANDOM RIVALS (bit 0x10) and SECRET
  RIVALS (bit 0x20) of `0x8004F687`, OFF/ON box like the soundtrack US/JP box. The per-row bit
  table is now indexed `(page - 1) * 5 + row` and each page has its own value labels. The value
  column moved from x 260 to 312 (the longer labels overlapped it); SOUNDTRACK checked after.
- SECRET RIVALS without RANDOM RIVALS does nothing (it only widens the pool). Secrets are in
  the pool whether or not the save has unlocked them.

## Runtime tests (DuckStation MCP, candidate cold boots, 2026-10-16)

- Menu: TWEAKS shows SOUNDTRACK / RANDOM RIVALS / SECRET RIVALS; OFF/ON box opens, Up/Down,
  X confirms; byte `0x8004F687` 0x00 -> 0x10 -> 0x30. Layout re-checked after the column move
  (TWEAKS and SOUNDTRACK pages). Saving to the memory card was not tested (same byte and save
  path as the soundtrack setting).
- First build hung after the stub: `lw ra` directly before `jr ra` (load delay) returned to the
  old ra inside the stub. Fixed by loading ra first; the stub then returned normally every time.
- OFF: the table stayed byte-identical to the original.
- ON + secrets, breakpoint at the stub's end, five campaigns (including two from the title
  demo, which also calls `0x8001FE24`): every row had no repeat on any of the four paths, nodes
  7/12/15/16 kept 11/11/11/6, the other three routes unchanged. Example route B:
  `17 2 16 | 14 10 | 4 0 11 | 8 3 | 13 15 11 | 14 9 11 | 6`.
- Before the remap fix: node 0 = 17 -> loading screen "HEAT VS HUSTLE KONG", map icon garbage,
  then SystemError (above).
- After: node 0 = 15 -> `FB56` = 7, CPU dancer `0x8005FB94` = 15, "HEAT VS MICHAEL DOI", map "?",
  match played on Kitty-N's stage. Second campaign: overlay #4 hook hit for stage 1
  (v1 = 2, t0 = 13: Sushi-Boy on Comet's stage) and, after a win, stage 2 (node 1 forced to 16 in
  RAM for the test: v1 = 4, t0 = 16, McLoad on Kelly's stage, both map nodes "?").
- To reach stage 2, the DuckStation database cheats "P1 Max Dance Score" / "P2 No Dance Score"
  (score words `0x8005FBE8/EC` only) were enabled for that run and switched off afterwards.

- Published 2026-10-16 (`python tools/ce_build.py publish`; previous build archived as
  `BAG2_build/archive/2026-10-16_1836_BAG2CE_USA`). Cold boot of `BAG2_build/BAG2CE_USA.cue`
  ("Bust A Groove 2 CE (Latest)", persistent card mounted, flags set): hooks present in RAM,
  TWEAKS rows shown OFF, both set ON through the menu (0x30), route C shuffled
  `15 7 17 | 1 8 | 4 12 11 | 14 0 | 5 10 11 | 3 4 11 | 6` with no repeats, first match Heat vs
  M-DOI (FB56 = 7, dancer 15) played. No cheats on this boot; nothing saved to the card.

Not tested: a whole campaign to Robo-Z / Pander and the ending; the node-9 secret encounter
with a randomised node 9; a mirror match and a secret vs. its own base character (shared
model/costume); SECRET RIVALS saved to the card; real hardware.

## Open questions

- What exactly sets the branch flags `0x8005FBD8` / `0x8005FBBE` (grades?).
- Names of secrets 12 and 14 (paired with Shorty and Capoeira).
- Should the pool exclude the player's own character? The original routes already contain
  every regular character, so the player meets their own character (alternate costume).
  `0x8001FE24` runs before character select, so excluding it would need a later hook.
