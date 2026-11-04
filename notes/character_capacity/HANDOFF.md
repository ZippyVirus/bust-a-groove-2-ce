# Character capacity restructure: handoff, 2026-11-02

Written for a fresh context. Read this, then `AGENTS.md`, `docs/BUILD_WORKFLOW.md`, `docs/GHIDRA_WORKFLOW.md` and
`docs/PORTING_BAG1.md` (especially "BAG1 version of a BAG2 character" and "Second BAG1 version").

## The request

User, 2026-11-02: "another port is coming soon so the way characters are handled need to be restructured to allow for
more than the game intended." Which character comes next was not stated, so design for any of them.

The goal is that adding a character stops being a hunt for free bytes and rows. The user's standing preference is
native-looking results rather than hooks (memory `native-not-hooks`).

## Current state, 2026-11-03

`BAG2_build/candidate` now holds this work: BIN sha256 `0c716ce2ef57aff843c4fd68b411c0e14e12cd2283c2a5dc11d3ed1c87521700`, byte-identical to `tests/capacity_final`, gate 299 OK, `ghidra_edits` `547ddb15...`. `gaso-port` was fast-forwarded to 160a567, which another client had already committed with the same file contents. Not pushed, not published.

Cold boots of the candidate itself, port 2361, private card: directory 501 rows equal the file, `start1p` 2/2, `select1p` 9/9, `vs` 8/8, `debug` 4/4; results in `runtime/logs/candidate/`. It is **not** running in shared client 2346, which holds the gameplay-fixes image `tests/gameplay-fixes-20261103/hud_camera`, so the candidate was tested on a task-owned instance and that instance was stopped.

The candidate does **not** contain the gameplay-fixes work (6e0aff8 plus that worktree's uncommitted changes). Canonical Studio does hold those bytes, so a Studio Build Candidate or a fresh export would bring them in; `patches/ghidra/edits.json` here has only the export described under Shared Studio below.

## State of the tree when this work started

- Branch `gaso-port`. Latest commits: 96d6040 (handoff note), 768d5f0 (Strike (BAG1) port). Not pushed or merged.
- Left uncommitted on purpose, not yours: `.gitignore`, `docs/MULTI_LLM_WORKFLOW.md`, `tools/duckstation_http.py`,
  `tools/test_duckstation_http.py`, `.codex/`, `tools/duckstation_window_identity/` (another client's window-identity
  work), and Heat's overwritten `notes/heat1_port/runtime/{select1p,vs}_results.json`. Never `git add .`.
- **Reference image:** `BAG2_build/tests/strike1/BAG2CE_USA.cue`, BIN sha256
  `af17ab3d748085e0b91882d7bb70b3337f2e12331cb5a93c2da788fb013a50fa`, gate 284 tests.
- `BAG2_build/candidate` does **not** have Strike. The shared DuckStation on port 2346 (PID 7476) has it mounted, and
  stopping it was refused by the permission check. **Do not stop, reset or send input to 2346, and do not work around
  that.** Build with `--out BAG2_build/tests/<task>` until the user frees it.
- Commit only if the user asks. They asked once, for the Strike port; that does not carry over to this work.

## The walls, as measured

| Limit | Where | Now | Notes |
|---|---|---|---|
| Archive rows | RAM directory at 8005E7F8 (candidate 8005FC90 via pointer g_ArchiveToc), 0xFB0 B, 501 x 8 B | **0 free** | Audit: `notes/strike1_port/ROW_AUDIT.md`; code: `decomp/main_executable/readable/archive_load.c` |
| Data area for per-id tables | `native_tables.layout()`, new data area 8005E2E0.. | 0x1490 of 0x14A0: **16 B free**; an id needs about 120 B | Blocks id 25 before rows do |
| Relink shift | `relayout.SHIFT` 0x14A0, taken from libcd's directory cache (8 slots left) | frozen | `tools/widescreen.py:167`, `tools/controller_remapping.py:188` refuse any other value |
| Character ids | Packed byte `costume << 5 | id` (8008A318), `CAPACITY` 32 | ids 25..31 free: **7 more**, then the byte itself | Costume field 3 bits; Frida/Hamm are id 0 costumes 2..5 |
| Save | struct 0x94 in five 152-byte RAM slots | 4 B spare per slot; card record 0x100 has room | `tools/save_block.py`; `cleared[32]` has 25..31 reserved for ids, do not reuse |
| 1st Groove pool entries | `select_pool.c` pool bit 24+k, route 23+k, for family object k | Heat, Strike. `+0x91` bit 7 looks free (only `select_pool.c` checked) | Only works because object 0 = id 23 and object 1 = id 24. Object k < 8 only. Needs a family -> id table |
| Added-stage list | `added_stages`, 8004F460..8004F4C8 | 5 of 8 entries | Row is a byte (< 256). Entry has a spare pad byte that could hold the high half |
| Stage ring | Character Select 800960F8, row-43 name table 800A8880 | 19 slots; name table ends at host bytes 800A88CC | A 20th slot needs new room; `tools/strike1_studio.py` shows every synchronized site |
| Route remap | `CE_RemapRouteMarker` 800187B4/800187D0 | routes 19..24 | Patched per port |
| Campaign icons | `campaign_icons.c`, 132-byte room | full | Routes 23/24 reuse BAG2 selves' records |
| Select grid | 24 objects; variants are data (`tools/select_variants.json`) | variants unlimited | BAG1-only characters still need a cell; 20, 21, 23 are reserved/used, check |
| Stage package | `PACKAGE_LIMIT` 801E9DA4 (VS loading stack above) | per stage | Keep |
| SFX ids | 0x23xx Pinky, 0x24xx Gas-O, 0x25xx Heat, 0x26xx Strike | continue 0x27xx | |
| XA tracks | filler Fever copies in BUST2_0x.XA | used 17, 24, 25, 27, 29, ... | Fever is track 22; check which remain |

## Recommended approach for the directory (already reasoned, please verify)

Keep the on-disc entries and shrink the RAM copy. All 501 offsets are sector-aligned; the file is 50,236 sectors (fits 16
bits); the largest row is 253 sectors, 517,844 B. Only Archive_OpenToc 8001F454 and Archive_StartRead 8001F5E8 should
need changing (8001F720 is uncalled in retail and reused by the candidate).

- 4 B per entry (sector, size in sectors): about 1,000 rows, or about 600 rows plus 1.6 KB of RAM freed for the data area.
  Rounds sizes up. Known exact-size reader: `select_assets.c` uses row 13's size to place its decompression buffer. Audit
  the rest: Main's callers mostly discard it (scan in this session), overlays were not fully checked.
- 6 B per entry: about 668 rows in the same slot, exact sizes, no spare RAM.
- Also needed: read more than two directory sectors, move row 0 (starts at 0x1000), widen `AddedStage.row`.
- Rejected: growing the slot (moves globals, breaks the frozen shift, only 10 rows from two sectors).

Freed RAM is what relieves the data area: give tables homes there through `native_tables` (`home=` / `RESERVED`).

## Other restructuring wanted

Today a port is spread across per-port constants: `native_tables` (`HEAT1`, `STRIKE1`, `*_ROWS`, `TEMPLATES`, `OVERRIDES`,
`CODE_ROWS`, the `linked_ranges` if-chain), `added_stages.py` and its `-D` defines, `tools/<port>_studio.py` scripts that
each re-guard the ring and bounds, `select_pool.c`, `campaign_icons.c`, shared tests that list ports by hand. Aim for one
port record that these read, so a new port is a registry entry plus its assets. `tools/bag1_ports.json` is the
natural home. Ring and bound immediates should be derived from the count.

**Do not** migrate Frida and Hamm off id 0 unless it is needed: they have frozen Studio baselines.

## How to work

1. Inventory first. Confirm the table above against the code and write the design to `notes/character_capacity/DESIGN.md`.
   Decompile what you touch (readable C, annotations with Confirmed/Likely/Unknown evidence, Ghidra renames, context packs).
2. **Byte-identical refactors first.** Data-driven restructuring should reproduce the reference image's bytes; compare
   `prelink` and `files` per file, and the BIN sha256 above. Do behaviour changes (directory format, new capacity) as separate
   steps, each with its own build, gate and runtime test.
3. Keep every invariant in `tools/check_port_compatibility.py`. Never weaken a gate or discard Studio edits to pass a build.
4. Prove capacity with a test: for example build a throwaway id 25 from an existing template and boot it in VS, Debug and
   campaign. Do not register it as a port or ship it.

## Runtime testing

Own emulator, never 2346. Copy `tools/duckstation-windows-x64-release` to your scratchpad, add `portable.txt`, copy
`bios/` and `settings.ini` from `%USERPROFILE%\OneDrive\Documents\DuckStation`, add `MCPServerPort = <free port>` after
`EnableMCPServer = true` in `[Debug]`, strip the game list paths, and write `gamesettings/SLUS-01159.ini` pointing Card1 at a
private copy of `BAG2_build/memorycards/BAG2CE.mcd`. Verify the listener's PID, record it, and stop only your own PID at the end.

Harnesses (set `STRIKE1_MCP_URL` or edit the port; they default to 2353): `notes/strike1_port/runtime/strike1_rt.py`
(`select1p`, `vs`, `debug`, `start1p`, `retry`, `rows`), `strike1_pool.py`, `moves/strike1_moves.py --cpu 80`, `fever_matrix.py`,
`attack_watch.py`, `stage_probe.py`, `bag1_jp/` (BAG1 discs). `notes/css_variants_20261101/runtime/regress.py` covers
frida1p, practice, danceview, pool, debug, challenger, mirror, **but overwrites tracked results there**: copy them out and restore.
P1 plays as CPU at level 80 (project rule). A directory change touches every load, so run the whole set, including a Pander
ending through DEBUG > ENDING VIEWER, which has not been run since the row moves.

Studio: canonical `BAG2CE_Studio` on 8080. Transactions go through
`python tools/multi_llm.py run --resource ghidra -- python <driver>`; see `notes/strike1_port/studio_import.py`. `Plan()` reads
`edits.json`, not live Studio, so export between steps. C changes need `tools/ce_c.py sync`, campaign icon C needs
`tools/campaign_icons.py --apply`. Shut your emulator down before rebuilding an image it has mounted.

## Pitfalls that already cost time

- Bash-tool heredocs eat backslashes, and big multi-heredoc commands can fail to parse. Write scripts with the Write tool into
  the scratchpad and run them.
- Zero on disc is not free: check a RAM dump from a running match (the XA position table is filled at boot).
- `workspace.json` is generated and not in Git; three components were retired locally (`strike1_studio.RETIRED`).
- Static tests did not catch the Strike stage's missing geometry. Compare new stages with a real BAG1 run.
- A 4:3 screenshot with WIDESCREEN on makes dancers look too close together; read anchors instead.

## Open items from Strike, not part of this task

Nobody has listened to the song or checked level byte 251 for clipping; endings on moved rows were not run; the stage preview is
a dark stand-in; variants 03/04 use BAG2 Strike's portrait. Correct the statement in `docs/PORTING_BAG1.md` and
`notes/strike1_port/HANDOFF.md` that a third 1st Groove family needs another save bit, once `+0x91` bit 7 is checked.

## Results (2026-11-03)

Requirement added by the user during the work: "well more than 7 characters need to be implemented", so the 5-bit id had to stop being a ceiling. Design, options and every measured limit: `DESIGN.md`. New rules for adding a character: `docs/PORTING_BAG1.md` section 7a.
At the time of these results nothing was committed or published and candidate was not rebuilt; see Current state at the top. Emulator: task-owned, port 2361, PID 47608, private card, stopped at the end.

| Step | Image (`BAG2_build/tests/...`) | BIN sha256 | Gate | Runtime |
|---|---|---|---|---|
| Baseline rebuild | capacity_base | af17ab3d...50fa, equal to the reference | 284 OK | `start1p`; controls below |
| Registry refactor | capacity_refactor | af17ab3d...50fa, equal to the reference | 284 OK | not needed: identical bytes |
| Compact directory | capacity_dir | 24c58182...d507 | 284 OK | full set, Pander ending: all pass |
| Slot rows, table in freed RAM | capacity_tables | 56a2302a...c666 | 284 OK | dir, start1p, vs, debug, practice: pass |
| Roster code, pool table, ring, routes (superseded) | capacity_roster | 486116fa...15ce | 299 OK | full set, Pander ending: all pass |
| **Final, nothing roster-specific in it** | capacity_final | 0c716ce2...1700, rebuilt twice with the same hash | 299 OK | full set below |
| **Final + throwaway id 32** | capacity_fixture | 0a4d6d0d...7d91 | 299 OK, 1 skip (the no-fixture test) | id 32 set below |

Logs: `runtime/logs/<label>/`, results one line each in `SUMMARY.txt`; builds in `logs/`. Harness: `runtime/rt.py`, `regress.py`, `pool_roster.py`, `dir_check.py`, driven by `runtime/suite.sh`.

**capacity_final, cold boots:** RAM directory equals the file for all 501 rows, and freed RAM holds its image bytes; `start1p`, `select1p`, `vs`, `debug`, `rows`; regress `practice`, `danceview`, `pool`, `challenger`, `mirror`, `frida1p`; each of Frida, Hamm, Pinky, Gas-O, Heat (BAG1), Strike (BAG1), Burger Dog loads and dances in VS (`ports`); VS rematch with Strike reopens select on his cell; Pander's ending through DEBUG > ENDING VIEWER plays to the title (first run since the rows moved). Strike's entry through the new pool table was run on capacity_roster, before the last edits, which did not touch it.

**capacity_fixture, id 32, cold boots:** Debug Stage Select on stage 19, P1 CPU 80; VS as P2 on stage 19 through the ring; ordinary ONE PLAYER as P1 through the map; ONE PLAYER against it, route written in RAM; against it through the real pool path (pool written in RAM, route rewritten by the game, its stage and song in the record); id 32 against itself, costume flips; Retry; Practice; whole match with P1 CPU 80 to the end; VS to the end, back to select, another pair loads natives. Seen in screenshots: `GAS-O VS TEST ID 32`, `HEAT VS TEST ID 32` with its '?' on the map, and dances on its stage.

Anchors over a whole match, offset from spawn, P1 id 32 v the CPU on id 2 (Comet): P1 x -424..694, z -808..397, 43 clips. Control, registered Gas-O on stage 16: x -409..472, z -1154..400, 40 clips. Spawn and scale equal those of Gas-O: +-784, 132/120.

**Not tested:** a roster character's ending (the viewer cannot pick one); finishing a campaign, or a second campaign node, with one; two different roster characters, which is the rebind path; audio by ear; two-player input; ranking with a slot id; Heat, Pinky, Gas-O through a rematch. The gate does not see runtime faults.

**Bugs found on the unchanged reference image:**
- Ending viewer with Gas-O (id 22) hangs on a black screen, at least 170 s at 2x. **Not fixed**, and it may mean any native-id port hangs at the end of a campaign. See `DESIGN.md` s7.
- VS rematch with Strike (BAG1) opened the select cursor off the grid with a garbage portrait. **Fixed** (`Roster_SelectOpen`).

**Shared Studio:** while this ran, the gameplay-fixes client (`C:/workspace/gameplay-fixes-20261103`) imported into canonical Studio too. A fresh export holds both clients' bytes, and its sources are not in this tree, so `patches/ghidra/edits.json` here is the export this task started from plus this task's bytes (`reconcile_edits.py`; the full export is `logs/edits_export_with_both_clients.json`). Nothing was removed from Studio. Studio's bytes therefore differ from this tree's export, in Game Flow, CE Options Menus, CE Options Pages and Title and Options, until the integration owner reconciles them.

**Gate tests changed, none weakened:** the route bound in `test_gaso_port`, `test_heat1_port`, `test_strike1_port` asserts the new value; `test_rival_pool` lists save byte +3A as the pool's and gained a round trip of all eight entries; `test_ported_stage_guards` loads the freed RAM so its map test runs the real fallback; `test_pinky_stage` takes its exemption from the registry's overlay name, the same set as before. `test_port_registry` is new, in the gate.

**Still per-port, not moved into the registry:** `select_variants.NAMED_PREVIEWS`, `campaign_icons.py` records for ids 21/22, and the gate tests' hand-written port lists.

**Ghidra:** no renames. The routines touched were named already, and the new code is not in a Studio program, since the final link installs it; annotations and context packs are updated.

**Open question:** Q1 in `DESIGN.md`: how a roster larger than the 24-cell grid is presented.
