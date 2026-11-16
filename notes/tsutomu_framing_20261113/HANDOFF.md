# Tsutomu's attack missing against Shorty (1G) (2026-11-13)

User report: Tsutomu's attack does not appear when fighting Shorty (1G).

## Cause (Confirmed: static + live)

Tsutomu's overlay frames his attack with a camera placed from a per-victim distance h = `Tsutomu_Framing[victim id]`,
an s16 table of **18 rows** (ids 0..17) at 801D14BC (P2 801D6E38; costume 2 byte-identical). The attack start
(801CCA74) and reframe (801CCF44) re-read it 22 times per layout. Roster characters dance as slots 25/26 and the native
ports as 19..24, so they read the overlay's next data: slot 25 -> -32768, slot 26 -> 0, ids 19..24 -> 0, 16384, 4096,
0, 0, 8192. With 0 the camera sits on the victim, with -32768 it flies far away: the attack is not on screen.
**Every port was affected**, not only Shorty (1G). Scan of all 72 native character overlays: only Tsutomu's index a
table by the victim id this way (`idscan.py` in the session scratchpad; single hits elsewhere were not this pattern).

Live, unfixed candidate (`runtime/before_results.json`): Tsutomu (P2) vs Shorty (1G) (P1, actor id 25), his camera
record held 3h = -98304, 4h = -131072. Top row of `before_after_sheet.jpg`: nothing appears over Shorty.

## Retail baseline / decompiled

`decomp/tsutomu/readable/tsutomu_attack_camera.c` (Tsutomu_GetActors 801CC92C, Tsutomu_AttackCamera_Start 801CCA74,
Tsutomu_AttackCamera_Reframe 801CCF44, P2 at -0x408), `decomp/tsutomu/annotations.json`; names applied and saved in
Studio (P1 + P2, `apply_annotations.py`; 66 applied, 0 skipped). The script also imported header types into Main
Executable, which was **left unsaved** (other sessions may hold unsaved edits there).

## CE change (NEW, link time) - `tools/victim_framing.py`

Native re-layout, no new data, no cave. Tsutomu_GetActors (its only caller is the attack start, before any read) re-read
the side byte four times; compacted, its freed words compute `h = Tsutomu_Framing[id < 18 ? id : BaseCharacter[id]]`
once and store it in `g_FramingH`, a halfword after the overlay's bss (DBI_ bss 0x3F8 -> 0x3FC; 801D265C / 801D7FD8).
Each of the 22 reads becomes `lui; lh/lhu g_FramingH; nop; nop` in place. Ids 0..17 read exactly the retail row; an
added id is framed like its template (BaseCharacter: ports 19..24 from native_tables.TEMPLATES, roster slots written by
every record from the template row, e.g. Shorty (1G) -> 5 -> 380). Applied in `relayout.apply` after the relink, every
word guarded; Studio keeps the retail bytes.

Rejected: a 27-row table in the executable (data area 16 bytes free; freed RAM full: roster code ends exactly at its
limit and `Roster_MapIcon` is pinned at 8005FE90).

## Tests

- `tools/test_victim_framing.py` (in the port gate): R3000-interpreter differential of retail vs patched attack start +
  reframe for victim ids 0..26, P1 and P2 layouts, with/without a victim companion, game type 2 and 11 (both sides of
  the 801CD160 test): ids 0..17 identical to retail, added ids identical to retail with their template; built-image
  checks (overlays, headers, BaseCharacter rows, every roster record's slot byte). 7 OK on the test build.
- Test build `BAG2_build/tests/tsutomu-framing` (BIN sha256 fab2edbf9486a5c9...): gate 645/646; the one failure is
  `test_kitty_claw_visibility`, caused by another session's **uncommitted** Kitty-N claw edit in this worktree (files
  dated 15:27, after the candidate build), not by this change. That edit is in the test image too.
- Live (`tsutomu_rt.py`, own DuckStation MCP 2399, cold boot, Debug Stage Select, P1 Shorty (1G), P2 Tsutomu steered to
  attack): 5 attacks, h = 380 every time (3h 1140, 4h 1520), `g_FramingH` 380: ALL PASS (`runtime/after_results.json`).
  Bottom row of `before_after_sheet.jpg`: his attack drops in over Shorty (1G).

## Not verified

- Tsutomu as P1 against a port on P2 (slot 26, P1 layout) live; covered by the differential only.
- Native ports 19..24 (Frida, Hamm, Pinky, Gas-O, Heat (1G), Strike (1G)) live; same code path.
- `BAG2_build/candidate` not rebuilt; not merged, not pushed.

## Merged into candidate-20261110 (2026-11-14)

`candidate-20261110` fast-forwarded to 58250f3 (local, not pushed). Merged-image build
`BAG2_build/tests/candidate-20261114` (BIN sha256 fab2edbf9486a5c9..., same bytes as the earlier test build): gate
**646/646 OK** (`candidate/test_build.log`). For the build the other session's uncommitted Kitty-N claw edit (3 files)
was set aside and afterwards restored byte for byte (sha256 checked); it does not change the image. Cold boots on that
image: `tsutomu_rt.py` ALL PASS (5 attacks, h = 380; `candidate/runtime.log`), ONE PLAYER reaches character select.
**`BAG2_build/candidate` was NOT rebuilt**: the user's emulator (MCP 2346) had it mounted and running. Rebuild it with
`ce_build.py build --experiment community` (Python 3.14) once that game is closed, setting the claw files aside again
if they are still uncommitted.

## BAG2_build/candidate rebuilt (2026-11-14)

After the user closed their game (emulation on 2346 shut down without a resume state), `ce_build.py build
--experiment community` from candidate-20261110 1223ab0 (claw files set aside and restored, hashes checked): gate
646/646 OK, BIN sha256 fab2edbf9486a5c9... (identical to the merged test build), OneDrive copy verified
(`candidate/candidate_build.log`). Cold boot on BAG2_build/candidate: `tsutomu_rt.py` ALL PASS
(`candidate/candidate_runtime.log`). Not pushed, not published.
