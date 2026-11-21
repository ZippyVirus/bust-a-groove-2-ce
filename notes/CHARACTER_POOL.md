# TWEAKS > RIVALS: RANDOM SELECT and CHARACTER POOL

Latest behavior: leaving Character Pool applies edits in RAM and returns to
Rivals without saving the game. Use Options > SAVE DATA to persist changes.
The previous pool autosave was removed at the user's request on 2026-10-28;
see `rivals_roster_20261028/no_exit_save/HANDOFF.md` for current verification.

2026-10-22, USA SLUS-01159, Studio (frida) profile. Replaces RANDOM RIVALS / ADD SECRETS
(`RANDOM_OPPONENTS_RESEARCH.md`). Built as Studio edits and enabled C; candidate only, not published.

2026-10-28 update: Rivals now has three top-aligned rows, adding **REPEAT
RIVALS** above Character Pool. OFF excludes clone counterparts already fought
on the same campaign path; ON permits both. The pool shares normal select's
unlocked roster, including Hamm, Pinky and Burger Dog, and uses expanded-save
schema 3. Current implementation, addresses, save migration and tests are in
[`rivals_roster_20261028/HANDOFF.md`](rivals_roster_20261028/HANDOFF.md).
2026-10-29 update (user report "Bi-O can't be selected"): the cell that could not be added was
Gas-O's (object 21, which shows Bi-O's portrait); Bi-O (object 9) toggled normally in a runtime check.
Object 21 had no save bit, so pool_store dropped it. It is now expanded-save byte +91 bit 6 (was a
reserved, preserved bit; bit 7 stays preserved). Also by request, Pander (6) and Robo-Z (11) are no
longer pool members: in the editor (marker 4) CharacterSelect_LoadUnlocks locks them and
IconGrid_Initialize moves their icons below the screen (no tile at all), and pool_load masks them so a
pool saved with them never yields them as rivals. Tests: tools/test_rival_pool.py; runtime:
notes/gaso_port/runtime/pool_check.py.

2026-11-02 update (user rule): the editor inherits the single-player select: L1/R1, number, portrait,
1st Groove label and the character-move transition, in the variant package (`select_variants.c pool_frame`;
it used to be `select_pool.c`). One entry per identity: Heat has his BAG2 self and his 1st Groove self, not
four costumes; a costume-only family has one entry and no hint. The 1st Groove entry is independent of the
BAG2 one: pool bit 24, saved in Robo-Z's unused raw bit 11, drawn as route value 23 (native id 23, his stage
17). With REPEAT RIVALS off they exclude each other on a path, like a clone pair; the equal-chance rule
treats them as a pair. Legacy saves (version < 3) do not invent the entry. Tests: `test_rival_pool.py`,
`test_ported_end_shots.py`.

2026-11-17 update (user request: "Make Robo-Z Gold, along with Robo-Z, appear in the random rival pool
selection. However, it will only randomize the final fight, and either 1st Groove or 2nd Groove have to be
selected"): Robo-Z's cell is back in the pool editor (Pander stays hidden). Its entries, Robo-Z Gold (object 11)
and Robo-Z (1G) (pool entry 7, route 38, picked with L1/R1), are final-fight entries: with RANDOM SELECT on, the
boss nodes 7, 12 and 15 that retail gives Robo-Z take one of the chosen ones (50/50 when both are on; the same one
on every path of that campaign), and no other node ever draws them. The pool always keeps at least one: removing
the last one does nothing (no sound), and a pool with neither loads Gold. Gold is saved as "left out" in bit 6 of
the pool-entry byte (+0x3A, cleared[27]), so old cards and the default pool keep retail's Gold final fight. Triangle
needs at least one ordinary member besides the Robo-Zs. Source: `select_pool.c` (`ROBO_BITS`, `rivals_final`,
placed in `CE_DebugSelect_Update`'s spare room), `select_grid.c`, `select_variants.c` (`pool_frame`, `robo_bits`).
Tests: `test_rival_pool.py` (`test_final_fight_*`, `test_gold_is_saved_*`). Record:
`robo_z_pool_20261117/HANDOFF.md`.

The sections below describe the original 2026-10-22 version, including its now
removed reserved-character filter and superseded save layout.

## What the player sees

- Options > TWEAKS > RIVALS has two rows:
  - **RANDOM SELECT** OFF/ON. This is bit 0x10 of `0x8004F687`, the old RANDOM RIVALS bit, so existing
    saves keep their setting.
  - **CHARACTER POOL**. While RANDOM SELECT is OFF, the row is drawn darker than the other rows (font
    brightness 0x60; 0x80 is normal) and the cursor skips it.
  - The full name "RANDOM CHARACTER SELECT" does not fit beside the OFF/ON column at this font size. It
    runs past the panel edge, so the row is labelled RANDOM SELECT.
- CHARACTER POOL fades out like STAGE SELECT and opens the character-select grid as a pool editor.
  - Pool members are drawn normally. Other characters' icons are dark, and the portrait panel dims while
    the cursor is on one.
  - X or Circle adds or removes the character under the cursor (sounds 0x201 add, 0x200 remove).
  - Pander and Robo-Z show the game's blank locked tile, and the cursor skips them and cells 19-23.
  - Locked characters show as on a fresh save and cannot be added; only unlocked ones can.
  - Start, Select and the second pad do nothing. L1/R1 are not used here (see Skins).
  - Triangle leaves only while at least one character is in the pool. While the screen is fully dark,
    the save block is written to the card in slot 1. The game then returns to TWEAKS > RIVALS with the
    cursor on CHARACTER POOL.
- With RANDOM SELECT ON, every new 1P campaign refills the non-boss nodes of its route from the pool.
  - Nodes 7, 12 and 15 (Robo-Z) and 16 (Pander) are kept.
  - Characters are not repeated on any path while the pool is large enough; after 255 tries a repeat
    is accepted.
  - Frida's pool entry becomes route marker 19, and the experiment helpers resolve it.

## Save format (inside the 0x84-byte block at 0x8004F650, written to the card)

Bit n of the pool = select object n. The stored value is `pool XOR 0x7BF`, so a save without CE data (all
zero) means the default pool, the ten starters (0-5, 7-10).

| Byte | Bits |
|---|---|
| 0x8004F685 | objects 0-7, except bit 6 (Pander, never in the pool) = Frida (object 18) |
| 0x8004F686 | objects 8-15 (bit 3, Robo-Z, unused) |
| 0x8004F687 | bits 0-3 soundtrack, bit 4 RANDOM SELECT, bit 5 unused (old ADD SECRETS, ignored), bits 6-7 objects 16-17 |

An empty pool can be stored while editing; the refill treats it as the default.

## Implementation

Enabled C, built by **Build Edited C** (`tools/ce_c.py build`):

- `decomp/character_select/readable/character_select/select_pool.c`, which contains:
  - `CE_Pool_SelectUpdate`: the state-13 update. It runs `pool_frame` (marker 4) or `rivals_refill`
    (marker 0, game type 1, node 0, RANDOM SELECT on), then the native `CharacterSelect_Update`
    8008F9B0. In pool mode it redirects the exit from the title (state 6) to Options (state 20), and at
    fade frame 16 it saves if the pool changed.
  - `pool_autosave`: `MemCard_ProbeRetry(0)`, then it copies the live sound settings into the block as
    SAVE DATA does, then `MemCard_SaveRetry(0)` (synchronous, no prompt, creates the file if missing).
  - Placement: these are static helpers in the zero padding after `SelectState_ExitFade`
    (800A1B10..800A1FB0). `pool_load`/`pool_store` sit after `StagePreview_Upload` (800A22AC..).
    `tools/ce_c_functions.py` lists them in `LOCAL_FUNCTIONS`.
  - `POINTER_HOOKS` adds the guarded data region `Pointer_CE_Pool_SelectUpdate`: the state table entry
    at 8004F7AC, 8008F9B0 -> 800A1B10. `BAG2CE_CompileC.java` clears and does not disassemble
    `Pointer_` regions.
- `select_grid.c` `CharacterSelect_LoadUnlocks`: with marker 4, objects 6, 11 and 19-23 leave the
  unlocked/selectable masks. The grid builder then gives Pander and Robo-Z the locked tile and routes the
  cursor around all of them.

Studio byte edits (exported in `patches/ghidra/edits.json`):

- **Main Executable** 8002EE50..8002EEF8. The CE random-rivals stub (`random_rivals.patch`) still
  restores the route row at campaign start, but its random-fill entry is now `j out`. The freed bytes
  hold two Options helpers:
  - `pool_gate` 8002EE58;
  - the US/JP/OFF/ON popup frame hook 8002EE84, moved out of the payload.
- **CE Options Pages** (the packed payload, 2010 of 2053 bytes, 1453 of 1561 packed). Changes:
  - RIVALS rows and labels;
  - the dim row (brightness 0x60 at 8009E300; changed from 0xA0 at the user's request);
  - launch marker 4 through the shared Stage Select fade (state+3 >= 2 = marker to set);
  - reopening RIVALS row 2 when Options starts with marker 4;
  - the dead Robo-Z/Pander STAGE SELECT page launch removed;
  - value labels indexed by `page & 1`;
  - launches always use progression 0.
- **Main Executable, autosave merge fix**. Both card-merging saves reload the card into the block, then
  copy only `+0x38..+0x7F` back from their RAM copy, so the CE bytes `+0x35..+0x37` (pool, soundtrack,
  RANDOM SELECT) reverted to the card's values. Now:
  - the state-32 autosave (Options exit, campaign clear, name entry) ends at 800251B8 with
    `j 8002EF70` (was `j 80025738`). 8002EF70 copies temp `0x800609C5..C7` into `0x8004F685..87` and
    continues. These are 6 instructions in the stub's dead `masks` data;
  - AUTO SAVE ON (8002414C) ends at 8002450C with `j 8002EFD0` (was `j 800249EC`). 8002EFD0 does the
    same from temp `0x80060935..37`. These are 7 instructions in the stub's dead pool/order data.
  - The random fill that read that data is bypassed (`j out`), and no other code references it.
- **Title and Options**: the popup call at 80092864 points to 8002EE84, and the transition-hook call at
  80093364 points to 8009E508.

`notes/character_pool/pool_options_payload.py` derives the payload and helpers from
`tools/build_debug_menu.py` with checked replacements. `options_payload.asm` and `exe_helpers.asm` are
the disassembly. The base generators are unchanged, so no baseline moved. The staged C payload
(`notes/c_source/ce_payload_staging/ce_pages.c`) does **not** include these changes yet.

CE marker byte 8002ED48: 0 normal, 1 ending viewer, 2 debug picker, 3 debug match, **4 pool editor**.

## Skins (future L1/R1 selection)

- The pool is stored per character, one bit per select object, not per costume.
- The editor uses only X/Circle, Triangle and the d-pad. L1, R1, Select and Start are free, so a later
  L1/R1 skin selector in the global character select can work on this screen too.
- If skins should also be pooled per skin, the spare bits are:
  - 8004F686 bit 3 (Robo-Z);
  - 8004F687 bit 5 (old ADD SECRETS).

  That is not enough for per-skin bits. Per-skin pooling would need more room in the save block.

## Runtime tests (native DuckStation MCP, cold boots of the candidate, 2026-10-22)

Evidence: `notes/character_pool/pool_runtime.json`, screenshots and `pool_runtime.py`. No save states were
loaded. The persistent card was backed up first (SHA256 `d80b0536…`) and restored byte for byte afterwards.

- RIVALS: OFF shows a dimmed CHARACTER POOL that the cursor cannot reach (`21_final_rivals_off.png`). ON
  lights it (`20_final_rivals_on.png`). The label fits next to its value.
- Pool editor (`10_pool_screen.png`, `22_final_pool_screen.png`):
  - marker 4, state 13;
  - unlocked mask 0x7F7BF;
  - blank tiles for Pander and Robo-Z;
  - the cursor went Strike -> Down -> Hiro -> Down -> Chichi & Sally, skipping Robo-Z.
- Toggles:
  - adding Columbo stored 8004F686 = 0x10, selectable 0x17BF;
  - removing Heat stored 8004F685 = 0x01 and dimmed the icon and portrait (`13_heat_removed.png`).
- With the pool emptied (test-only RAM write to leave Heat alone, then Heat removed), Triangle was
  refused: still state 13, not exiting. After re-adding, Triangle returned to RIVALS row 2 with marker 0
  (`15_back_in_options.png`).
- Autosave changed exactly the three CE bytes and the checksum of both save copies (12 card bytes). After
  a cold boot, the setting and the pool came back from the card.
- Campaign (test pool written in RAM: starters + Columbo + Sushi-Boy + Frida), route C:
  - the refill gave `10 13 2 0 7 5 4 11 12 3 19 9 11 7 1 11 6`, with all picks in the pool, bosses
    kept and no repeat on any path;
  - first match Heat vs Capoeira on Capoeira's stage (`17_first_match.png`).
- Autosave merge fix (second candidate, AUTO SAVE was OFF on the card). The CE bytes were set in RAM
  only: Kelly JP and RANDOM SELECT through the menus, the pool by a test-only write (`01 10 12`).
  - Switching AUTO SAVE ON hit the breakpoint at 8002EFD0. The block held the card's `00 00 00`
    there, and afterwards held `01 10 12` again. The card got `01 10 12`, the AUTO SAVE flag and both
    checksums.
  - CE bytes `03 10 1A` were then set in RAM, VIBRATION set OFF, and Options exited. The exit ran
    state 32, which hit 8002EF70 with the card's `01 10 12` in the block, restored `03 10 1A`, saved
    and returned to the title.
  - A cold boot loaded `03 10 1A` from the card.
  - Before the fix both saves would have written the card's old values back.
- Regression: DEBUG > STAGE SELECT still opens the roster (marker 2, all 24 unlocked). Triangle went back
  to the title with marker 0. VIBRATION was unchanged (1).

Not tested:
- hardware;
- an empty/unformatted card or no card during the autosave;
- a pool smaller than a path in a played campaign;
- Frida or a secret actually reached through the refill and played;
- the title attract demo after the change (it no longer randomizes, by design);
- ENDING VIEWER after the change.

## Known issues found on the way

- TWEAKS > Back returns the Options cursor to row 0 rather than TWEAKS. The `back` code is the same as
  before this change.
- Fixed: the game's own autosave reverted the CE bytes (see the autosave merge fix above).

## 2026-10-28: first rival repeated after every reset (fixed)

Cause: nothing in the game calls BIOS srand (A0:30h; only rand A0:2Fh has an exe stub, 8004B5DC), so
`rand()` replayed the same sequence each boot and the refill always produced the same route
(Capoeira first). `rivals_seed()` (select_pool.c) now seeds once per refill from libetc `Vcount`
(vblanks since power-on, 80058790; not moved by the relink) XOR root counters 0/2. The refill runs on
the first select-screen frame, where the root counters are frame-deterministic, so the variation comes
from Vcount, i.e. how long the player spent on title/menus. Runtime (cold boots, RANDOM SELECT on from
the live card): identical scripted timing gives identical routes (expected); title waits 0 / 1.3 /
2.7 s gave first rivals Hiro / Strike / Shorty. Reservation SelectState_ExitFade is now full (0x700).

## 2026-10-30: skew report checked (no defect found)

User report: first rivals felt skewed (Capoeira/Chichi, Hiro/Hustle Kong, Hamm often; Kitty-N/Michael Doi
rarely), only ~4 distinct first rivals, "paths baked into the ROM". Checked on the candidate
(`random_select_bias_20261030/`):
- Linked code is right after the relink: refill reads g_RouteIndex 0x80060FF0 and pristine 0x8004F41C; the
  new-campaign stub (0x8002EDE8) restores the chosen row from the same pristine copy; BIOS rand at
  BFC02200 is the standard LCG (state A0009010).
- Seed at the srand call: counter 2 is almost constant (high half 0x0F34/0x0F35); the low half (counter 0 ^
  Vcount) varies widely with input timing. Over all 65536 low halves the first pick from the user's
  17-dancer pool is 5.84-5.95% each (fair 5.88%), `seeds.py` + offline LCG model.
- Runtime: 12 cold boots with different title waits gave 9 distinct first rivals (8.8 expected for a fair
  17-way draw); 6 back-to-title re-entries in one boot each reseeded and refilled a fresh route. Across all
  221 randomized nodes no dancer is significantly over-represented (chi-square 18 on 16 dof).
- Identical input timing (scripted boots, the same save state with the same frame inputs) reproduces the
  same seed and route by design; the wait-0 boot repeated exactly.
- 60-boot follow-up (`first_match.py`, `tally.py`, `tally.txt`): every boot picked Heat and went into the
  first match; the loaded opponent (0x8005FB94) always equalled route node 0, and the offline LCG model
  predicted all 60 first rivals. 16 of 17 pool members came first (2-6 times each, expected 3.5;
  chi-square 10.8 on 16 dof); Frida 0 is within chance (some dancer at 0 in 60 boots is ~35% likely).
- Real but separate effect, later nodes only: with REPEAT RIVALS OFF a fought clone-pair member removes its
  counterpart for the rest of that path, so the five dancers without a counterpart (Heat, Strike,
  Tsutomu, Bi-O, Frida) fill 58-65 of 780 later slots while pair members fill 31-48 (expected 46).
  REPEAT RIVALS ON disables that exclusion. Node 0 is unaffected.

## 2026-10-30: equal chances under the clone rule (built, test build only)

Requested after the skew check above. `rivals_refill` now gives every pool member chance 1/N at every
node, with or without REPEAT RIVALS:
- All four paths share seven slots (nodes 0-2, 3|8, 4|9, 5|10|13, 6|11|14). `rivals_slots` picks k of them
  as "single" slots for members whose counterpart is not in the pool (all members while REPEAT RIVALS
  is on); k = 7*S/N, rounded up with probability equal to the remainder, so its mean is exact. The other
  slots take pair members. Picks inside a class stay uniform, so each member gets S/N * 1/S = 1/N.
  Exact for pools of 14+ members or with no complete pair; a smaller pool with pairs clamps k (a few % off).
- Fill order is 0 1 2 10 11 3 4 8 9 5 6 13 14, so every node only avoids dancers of one path and a
  free member of its class always exists: no repeat or counterpart on a path for any pool that allows it
  (the old order produced conflicts for pair-heavy pools, e.g. 10% of paths with 6 pairs + 2 singles).
- Burger Dog (object 22) is dropped from the draw when Hamm (19) is pooled: both are route 20.
- `rand_below` (exact, rejection) replaces modulo. Placement: `pool_pair_members`, `rivals_slots` in
  CE_DebugSelect_Update padding (764/768), `rand_below`, `bit_count` in LineG2_Draw (364/412);
  SelectState_ExitFade 1736/1792.
- Tests: `tools/test_rival_pool.py` (`CE_TEST_BUILD=BAG2_build/random_fair_test`), new
  `test_clone_rule_gives_every_member_an_equal_chance` runs the linked code with the BIOS LCG (2000
  campaigns x 2 pools + 1000 with REPEAT ON): no path conflicts, every member within 10% of 1/N on later
  nodes (the old rule failed at 1.35x). 14/14 pass. Simulation: `random_select_fair_20261030/`.
- Runtime: test build `BAG2_build/random_fair_test` (port gate 93 tests passed), 16 cold boots playing
  Heat into the first match (`first_match.py` with DISC/OUT): every route valid, opponent = node 0
  (Frida first loads as Heat id 0 + costume 2, as designed).
- Candidate rebuilt the same day once the Gas-O session released the disc (`ce_c.py build`, port gate 94
  tests incl. the Retry camera test after `hamm_camera_import.py --apply` + saving Hamm - Stage); 8 cold
  boots playing Heat (`candidate_runtime.json`, `random_select_fair_20261030/candidate_check.txt`): 8
  distinct first rivals, every route valid. Not published, not committed.
