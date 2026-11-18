# Robo-Z final-fight pool entries, ROBO-Z (1G) nameplate, 1st Groove VS screen (2026-11-17/18)

Branch `claude/robo-z-pool-20261117` (worktree `.claude/worktrees/gas-o-animation-timing-1f911d`, base candidate
`cf3d5c4`). Not merged, not pushed. Test image `BAG2_build/tests/robo-z-pool-20261117` (this worktree's isolated
BAG2_build), BIN sha256 `21783451bb7a93861fe7ebfc045e87f66b64e4b96935afde62b3b15d54f006c0`, gate 849 tests OK,
all 12 port checks passed (`build6.log`). Emulator: own DuckStation copy `C:/workspace/ds_robo_pool_20261117`
(MCP 2421, completed card copy), cold boots, no save states.

User requests (2026-11-17):
1. "Make Robo-Z Gold, along with Robo-Z, appear in the random rival pool selection. However, it will only randomize
   the final fight, and either 1st Groove or 2nd Groove have to be selected."
2. "Fix the Robo-Z 1st Groove text as it appears cut off above 1st Groove."
3. "For 1st Groove characters (besides Frida, Hamm, B-Dog, Gas-O and Pinky) they maintain the US versus screen rather
   than the JP one, simply using their 2nd Groove versus portrait."
4. "Ensure that Hamm, and any other ported characters are not using Heat's costume index. As well, ensure that every
   ported character has proper parry effects, as it seems like Gas-O was skipped."

## 1. Robo-Z in the rival pool (final fight only)

Retail and CE baseline: the pool editor hid Robo-Z's cell (and Pander's); RANDOM SELECT left the boss nodes 7, 12,
15 (Robo-Z Gold) and 16 (Pander) as retail.

Now (NEW CE code, marked in the sources):
- `select_grid.c`: only Pander is hidden in the editor; Robo-Z's cell shows (locked on a card that has not unlocked
  him, as every other cell).
- `select_pool.c`: `ROBO_BITS` = Gold (object 11) + Robo-Z (1G) (pool entry 7, route 38; `test_rival_pool` checks
  the registry entry). `pool_load` keeps at least one: Gold unless a layout-3 save marks him left out (new bit 6 of
  `+0x3A`, so old cards and the default pool keep the retail Gold final), and always when no Robo-Z is chosen.
  `rivals_refill` takes the Robo-Zs out of the ordinary draw and calls `rivals_final` (placed in
  `CE_DebugSelect_Update`'s spare room; the exit-code reservation is full: 0x6F8 / 0x700), which puts one chosen
  Robo-Z (50/50 when both) on every retail Robo-Z boss node of the route. No unlock is needed for the boss.
- `select_variants.c` (package): the editor refuses to remove the last chosen Robo-Z; Triangle needs one ordinary
  member besides the Robo-Zs.
- Pitfall fixed on the way: splitting `rivals_final` off made GCC address the moved `CampaignRoutePristine` table with
  `lui/ori`, which the global-data relink does not follow; the refill then saw every route as already filled. The
  address is now an explicit `lui/addiu` pair (as `POOL_ENTRIES`).

Evidence: `test_rival_pool.py` (31 tests incl. `test_final_fight_*`, `test_gold_is_saved_*`, run in the gate).
Runtime `runtime/pool_rt.py` -> `runtime/pool_rt.json`: RANDOM SELECT on, pool editor, Robo-Z cell, removing the only
Gold refused, R1 to Robo-Z (1G) and added, Gold removed, removing the last Robo-Z (1G) refused, exit, ONE PLAYER:
route row `[16, 2, 24, 32, 3, 23, 10, 38, 21, 9, 14, 5, 38, 23, 7, 38, 6]` (nodes 7/12/15 = 38, Pander 16 kept, no
Robo-Z elsewhere). Shots: PNGs not committed (project .gitignore); `runtime/shots/cursor_first_groove.jpg`.

Not verified: actually playing a campaign to the final fight against Robo-Z (1G) (only the route row was read);
Robo-Z (1G) as the 1P CPU boss is the giant on stage 25 per the 2026-11-15 giant work.

## 2. ROBO-Z (1G) nameplate

Cause: the 1st Groove label sits at the overscan-safe floor (`SAFE_BOTTOM`), and `LABEL_RAISE` assumes the retail
names' empty bottom rows; the generated ROBO-Z image has ink down to its last row, so the label covered its bottom
outline (`runtime/shots/name_base_zoom.jpg`). Fix (`select_variants.c`): `label_draw` returns the label's top line and
`name_image_draw` lifts the image until its last ink row (`NAME_IMAGE_INK` 28, checked by
`test_robo1_port.test_select_name_clears_the_first_groove_label`) is `LABEL_GAP` above it. After:
`runtime/shots/name_fixed_zoom.jpg` (full outline, gap above 1st Groove).

## 3. VS screen for 1st Groove characters

Retail/CE baseline: `CE_VsPresentationMode` (Main 800483AC, Studio edit) sent every id >= 19 and costumes 2..5 to the
name-only (JP-style) screen in VS mode.

Now: `tools/vs_presentation.py` (NEW CE, installed by `roster.install` at final link, guarded against the Studio
words) jumps from the helper to a 26-word routine in the freed S4 words after the BRANCH table (80028A20..80028A88)
that keeps the costume test and reads ids 19..26 from an 8-byte table in the helper's old body: Pinky, Gas-O 1;
Heat/Strike (BAG1) 0; slots 25/26 written by every roster record from the registry (`"vs_screen": "portrait"` on the
eight 1st Groove records; Burger Dog stays 1). Either side's 1 keeps the whole screen name-only, as before. The 1st
Groove ids already load their BAG2 counterpart's VS portrait (inherited `LoadPortraits`). Docs: `PORTING_BAG1.md` s0.
`tools/test_vs_presentation.py`: identical to the Studio helper for every pair without ids 23..26 in all game types;
1G ids take the US screen; slots follow their record.

Runtime `runtime/vs_rt.py` (`runtime/vs_rt.json`, `shots/sheet_heat1.jpg`, `shots/sheet_vs_cases.jpg`): Heat (1G) v
Comet, Robo-Z (1G) v Kelly (1G), Strike (1G) v Shorty (1G): US screen with BAG2 portraits; Burger Dog v Hiro (1G) and
Gas-O v Strike (1G): name-only. Robo-Z (1G) shows Robo-Z Gold's portrait including its "ROBO-Z GOLD" banner (that is
the 2nd Groove portrait as asked). Retail's extra id-11 portrait step (80033 3D0 / 8003343C, 800302CC with
800563EC) does not run for a roster slot; the portrait looked complete in the shots.

## 4. Ports and Heat's costume index; parry effects

Survey (static): Frida and Hamm are still Heat id 0 with costumes 2/3 and 4/5 (select commit chain, campaign routes
19/20, loaders, Fever loader, prop hook, VS/HUD name helpers, endings, HitReactionClip[0]); Burger Dog falls back to
Hamm's identity in Dance View and the mirror group. Pinky (21), Gas-O (22), Heat/Strike (BAG1) and roster ids 33..38
use their own ids. Moving Frida and Hamm to their own ids is the roster recipe Burger Dog used (id 32) applied to two
Studio-baseline characters; NOT started (scope question to the user).

Parry: the built image passes `check_reflect` for every code row of all 12 ports + Pinky (gate). Runtime records:
2026-11-12 sweep (Hamm, Burger Dog, Gas-O, Heat/Strike/Kelly/Shorty (1G), Pinky, Frida), Hiro (1G) and Kitty-N (1G)
results in `notes/port_parry_reflect_20261112/runtime/`. This task: live runs for Gas-O, Capoeira (1G), Robo-Z (1G)
(`runtime/reflect_rt.py`, copy of the 2026-11-12 harness on MCP 2421 with the two ports added; results below).
The Gas-O jar's reflect timing is being fixed in the Gas-O session (`local_1251c6d6...`).

Live results on this image (P1 = port, P2 = Comet, both CPU at level 255 during the match, the CPU's 1-in-32 attack
roll NOPed in RAM; harness unchanged apart from the two added ports):

| Port | Countered attacks | Reflect swaps pair to the port | Parrier plays 0xAC | Re-counters swap back | Reflected hits on the port | Result |
|---|---|---|---|---|---|---|
| Gas-O | 3 | yes | yes | yes | 3 | ALL PASS |
| Capoeira (1G) | 3 | yes | yes | yes | 2 | ALL PASS |
| Robo-Z (1G) | 2 | yes | yes | yes | 1 | ALL PASS |

Logs `runtime/reflect_*.log`, JSON `runtime/runtime/*_results.json`, frames `runtime/runtime/shots/`, contact
sheet `runtime/shots/sheet_reflect_audit.jpg (PNG frames are not committed)` (row 1: the jar drops onto Gas-O after the parry, inside the bar, the
timing the Gas-O session is changing; row 2: Capoeira's beam returns; row 3: Robo-Z's rings come back). So no port
lacks a working reflect; Gas-O's visible problem is the reflected jar landing before the judgement (Gas-O session).

## Build notes / pitfalls

- `.claude/worktrees` builds: set `BAG2CE_MAIN` to the worktree (pinky_env otherwise builds Pinky from the primary
  checkout's older tools into the primary's generated folder; gate: "Pinky: overlay row 124 has no parry reflect").
- Isolated `BAG2_build` here (own `generated` copy; junctions for candidate, ghidra, memorycards); two sessions
  building into one `generated` overwrote each other mid-build.
- Studio is shared: `sync_mine.py` syncs the C and keeps only this task's three components in `edits.json` (Game Flow
  and Main Executable held another session's in-progress edits).
- C receipt hashes the CRLF working files (53 mirrored locally, restored to LF for the commit).
