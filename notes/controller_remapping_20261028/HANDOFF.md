# Controller Remapping, 2026-10-28

Superseded for menu layout, player profiles and save verification by
`notes/controller_remap_players_20261028/HANDOFF.md`. This file records the
earlier shared-profile implementation and its tests.

Candidate only. Build command: `python tools/ce_build.py build --experiment community`.
Disc SHA256: `f4f98c389f73bac8b9dd384e8fc45c07ac028351d39565771aadefd38ed79695`.
Original discs, extracted inputs, component baselines and existing Studio edits
were preserved. No publication, memory-card reset/replacement or emulator
save-state load occurred. Persistent card SHA256 remains
`d80b05369577b7238001419b00834ce5d74873559f1daee7f57f7e2fa2d06bd2`.

## Implementation

Tweaks has a third row, CONTROLLER REMAPPING. Its four rows are L1, L2, R1,
R2. The dropdown provides Default, Unused, Jammer, Dodge, four arrows and four
face buttons. The same mapping applies to both controllers; Jammer/Dodge are
translated according to each controller's Normal/Mix/Easy command mode.
The page shares the native panel transition and popup opening routine. Arrow
and face choices use exact retail command-row texels and palettes from USA
BUST2.BIN bank 8, not newly drawn replacements. They are packed into a 192x13
TIM at 800A3000, uploaded to (960,256), palettes at (960,496..503). The Tweaks
logo is restored on return. Icon packets use the font ordering-table bucket
so the popup fill cannot obscure them.

The new implementation is C: `tools/options_menus/remapping.c` and
`remap_input.c`. Python is compilation/import/packing glue. Guarded Studio
transactions own the new menu region, wrapper entry redirects, native popup
call and Tweaks row metadata. The frozen generator baseline is unchanged.
`decomp/controller_remapping/imported.json` pins imported C and allocation
hashes. A changed C source or independent allocation edit blocks the build
until reconciled, imported and exported.

The resident input code is transported as hex data in the mapped menu program,
then placed by the final linker into the vacated command-table slot at
8004EDCC. A small o32 call bridge in the old timing-history writer reservation
at 800229FC preserves t0..t9 and ra. All mapping logic is C. Both 148-entry
input-history rings retain their native layout. Raw menu/pause controls and
the attract/demo input path are unchanged. Mapping nibbles occupy +63/+64 of
the expanded save, without changing unlocks, route flags, pool settings or rankings.

Vanilla routines were inspected in Ghidra and exported as C to
`decomp/controller_remapping/raw/`. The three compiled menu entries were named
in Studio and decompiled back to C there too. `BAG2CE_ControllerRemapping.java`
records exact compiled function boundaries; no game bytes change in that pass.
The README distinguishes raw diagnostic decompilation from enabled source.

## Shared issues found and fixed

Options and Character Select share RAM addresses. Relink return-edge and
tail-call analysis now respects their overlay families and explicit native
overlay ownership. It continues to reject unresolved references; no invariant
or compatibility gate was disabled.

The existing autosave shim at Main 8002EF70 ends in `sh t2,...` at 8002EF88.
Its high halfword, 6A A5, overwrote the first two old backup-route bytes at
8002EF8A. Route A was reset to invalid opponents 106 and 165. This was present
in the pre-existing Studio bytes and is documented by the old save-block
handoff's expansion into the presumed dead word at 8002EF88.

`native_tables.CampaignRoutePristine` now relocates that fixed-size 4x17-byte
backup to 8004EF88. Both Main's reset copy and Select Extension's pool reader
are retargeted through the standard data-flow linker. The remaining 66 bytes
and the exact known overlapping halfword are checked against the original
USA table before reconstructing the relocated copy. The autosave instructions
and the source-space Studio table bytes are preserved. The remapping resident
allocator rejects any growth into the relocated backup. This avoids repairing
the table by destroying an autosave instruction.

## Verification

* Mandatory build gate: 39 tests and Frida/Hamm compatibility checks passed.
* Eight additional tests, including execution of compiled MIPS input code: every mapping,
  both sides, Normal/Mix/Easy, raw-source preservation, buffer wrap, duplicate
  OR combination, callback temporary-register preservation, overlay ownership,
  and the campaign backup relocation/collision guard.
* Cold-boot UI tests: Tweaks entry, all four row assignments, selection cursor,
  exact retail icons, cancellation retaining settings, return to Tweaks with
  logo restored, existing Soundtrack dropdown and return to native Options.
  `validation.json`, `choice_*.png`, `mapped_rows.png`, `tweaks_return.png` and
  `soundtrack_regression.png` record these observations.
  `growth.json` records native growth from 0x0 through 16x8, 32x16 and the
  subsequent clamped steps to 240x110. `opening_*.png` and
  `final_dropdown.png` show intermediate and expanded geometry. Final state is
  the candidate running at speed 1 on this dropdown, all four mappings at
  Default; the persistent card is unchanged.
* Actual gameplay timing-history checks demonstrated L1 -> Up, L2 -> Cross,
  R1 -> Jammer and R2 -> Dodge. `live_input.json` initially used a RAM settings
  write to isolate the input path; distinguish this from UI-only tests.
  The final `end_to_end.json` and `continue_end_to_end.py` repeat all four checks
  using settings selected through the actual menu, carried through Options exit,
  the title/demo return and ordinary campaign selection. No settings RAM write
  was used in this final test.
* Final cold boots: `heat_campaign.json` and `frida_campaign.json` reached
  ordinary 1P gameplay, including Route A/Comet; `hamm_conditional_vs.json`
  reached scene-loaded phase 1 with game type 2. Only game type was changed at
  the native loader breakpoint for that conditional test. It is not a played
  two-controller VS match.
* `debug_stage_select.json`: sequential confirmation of the two native picker
  entries, stage 0, ordinary human/CPU gameplay reached. The final harness polls
  the picker phase instead of assuming the old cursor/side timing.

Earlier exploratory discs exhibited Route A loading failures. They must not
be used as passing evidence. The first icon prototype referenced the unloaded
match sprite bank; the second uploaded correct texels but drew them behind the
popup fill. The final code explicitly uploads and draws the retail sprites in
the foreground. A legacy runtime harness also mixed MCP sessions and used an
outdated sequential picker assumption; its failures are retained separately.

Memory-card save/load round-trip of the new mapping bytes, complete matches,
physical hardware and a real two-controller VS match remain unverified. The
memory card was not changed by this test pass.
