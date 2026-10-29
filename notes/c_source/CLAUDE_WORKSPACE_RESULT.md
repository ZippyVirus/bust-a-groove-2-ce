# Claude workspace handoff: results

In progress. Steps 1 and 2 of `CLAUDE_WORKSPACE_HANDOFF.md` are done. Steps 3 to 7
(DEBUG/TWEAKS behavior built from C, input and draw integration, coverage audit,
names, user docs) are not started. The immediate milestone is **not** complete:
menu behavior is still authored in `tools/build_debug_menu.py`.

## Step 1: baseline

`CLAUDE_WORKSPACE_BASELINE.md` records the pre-change hashes. Starting candidate
BIN `44f9788e…`, `edits.json` `7111d0f3…`, C receipt `9b8c5057…`, card `d80b0536…`.

## Step 2: DEBUG/TWEAKS controller mapped in Studio

### Mapping

New component **CE Options Pages**, program `/CE Workspace/CE Additions/Options/CE Options Pages`:

| Field | Value |
|---|---|
| kind / codec | `packed` / `bag2ce-lz-11-5` (8-token flag groups; 11-bit distance, 5-bit length-3) |
| container | Title and Options (BUST2.BIN entry 2), base 8008F6C0 |
| loader | 8009D7AC (`CEOptions_Loader`, state 21 update via `debug_menu_dispatch.patch`) |
| stream | 8009D890, capacity 1561 bytes to the overlay body end (8009DEA8); 1463 used |
| load / size | 8009DF00, 2053 bytes (ends 8009E704; temporary buffer starts 8009E800) |
| ready flag | 8009DEFC (load-4), runtime BSS, not in the program |
| baseline SHA256 | `125982743b84a264cc120856a3cb9a06048515800d965eaeee128cea2e7b9bad` |

The baseline equals both the decoded candidate stream and the generator output
`notes/debug_menu_research/debug_payload.bin`. The repo encoder reproduces the disc
stream exactly.

### Changes

- `tools/ce_ghidra.py`: added `lz_decode` (mirrors the MIPS loader and rejects
  out-of-range distances, overruns and truncation), `lz_encode` (the generator's `pack`
  plus a round-trip check), `packed_layout` (validates the container and all four
  loader `la` constants), `read_packed` (requires zero padding after the stream) and
  `write_packed`. The new `map-packed` command uses the reviewed
  `PACKED_COMPONENTS` table. `apply_edits` handles packed components after the
  container's edits and claims the whole stream range. A container edit there is
  rejected with a message naming the owner. Unchanged payloads are not re-encoded.
  The candidate check has moved into `verified_candidate()`, which `expand` and
  `map-packed` share. It compares packed components through their unpacked bytes.
- `ghidra/scripts/BAG2CE.java`: packed components are always exported, so
  ownership is enforced even when only the container changed. Review counts only
  components with changes.
- `ghidra/scripts/BAG2CE_Workspace.java`: the component browser shows packed
  locations.
- `ghidra/scripts/BAG2CE_ApplyAnnotations.java`: optional `analysis_options`
  (per-program booleans) and `branch_targets` (removes an auto-created function at
  a listed branch target only if its name is default or the listed name). Both
  only apply in studio mode.
- `decomp/tools/ce_pages_annotations.py` generates
  `decomp/options/ce_pages_annotations.json` from the generator's labels and refuses
  to run if the baseline differs.
- Tests: 8 new cases in `tools/test_ce_ghidra.py` covering repack round trip,
  container conflict with edited and unedited payload, loader-constant change,
  capacity overflow, stale baseline, malformed streams, unchanged passthrough
  and the real candidate.
- Docs: `docs/GHIDRA_WORKFLOW.md` ("Packed components") and `decomp/options/README.md`.

### Names in Studio (saved)

Functions: `CEOptions_Update` 8009DF00 (1320-byte body), `CEOptions_CursorRowBit`
8009E150, `CEOptions_RowBit` 8009E154, `CEOptions_DrawItem` 8009E46C,
`CEOptions_TransitionHook` 8009E49C, `CEOptions_PopupHook` 8009E4C4,
`CEOptions_PlayEffect` 8009E538, `CEOptions_DrawText` 8009E548. Thirty-two `ce_*`
branch labels. Data: `CEOptions_State` (u8[4]), `CEOptions_MainLabels` (ptr[3]),
`CEOptions_ValueLabels` (ptr[12]), `CEOptions_PageRows` (ptr[30]),
`CEOptions_RowRange`, `CEOptions_ParentPage`, `CEOptions_RowBits`, `CEOptions_RowY`,
and 19 `CEOptions_Str_*` strings. Title and Options gained `CEOptions_Loader` and
`CEOptions_PackedStream`. Calls into Title and Options and the main executable
still appear as `func_0x…`, because cross-program names are step 6 work.

The private helpers `DrawItem`, `CursorRowBit` and `RowBit` use the caller's
s0/s1 and are not o32 functions. `CEOptions_Update`'s body skips the helper range
8009E150..8009E193.

### Tests actually performed

1. Unchanged rebuild through `tools/ce_c.py build` with 112 components: BIN
   `44f9788e…` (identical), `edits.json` identical before the exporter change.
2. Payload edit 8009E67F `53`→`5A` in Studio, then `ce_c.py build`. The disc stream
   decoded to the baseline with only offset 1919 changed. BIN `34b35820…`.
   - Native cold boot (`packed_payload_runtime.py edited`, no save states, no RAM
     writes): state 21, loader flag 1, 2053 RAM bytes at 8009DF00 equal the disc
     stream. The screenshot `packed_payload_edited.png` shows **TWEAKZ**.
3. Conflict: Title and Options 8009DEA8 `00`→`01` (stream padding).
   - Before the exporter fix the build **accepted** it (BIN `577aa4c7…`), because
     an unedited packed component was not exported. The real-candidate test then
     flagged non-zero padding.
   - After the fix the build failed with "Overlapping Ghidra edits"
     (`packed_conflict_build.log`). The byte was restored.
4. Restored: final `ce_c.py build` produced BIN `44f9788e…`, identical to the
   starting candidate.
   - Cold boot (`packed_payload_restored.json`): RAM equals the baseline and the
     loader flag is 1.
   - Card hash `d80b0536…` before and after every boot.
5. `test_ce_ghidra`, `test_ce_c`, `test_ce_c_functions`, `test_ce_patchsets` and
   `test_ce_publication`: 50 tests, OK.

### Preservation

- Final `edits.json` `128846a5…`. It differs from the baseline only by the added
  `CE Options Pages` entry with an empty change list; all other components are identical.
- C receipt `9b8c5057…` is unchanged.
- The 111 existing baselines are unchanged. The previous manifest backup is in the
  session scratchpad; the new `workspace.json` is `c807f6b7…`.
- No program was reimported and no baseline was regenerated.
- Saved: CE Options Pages and Title and Options (which also saved the earlier
  session's unsaved Title names; its bytes already matched the export).
- Main Executable: the annotation script opened an empty transaction and nothing
  was changed.
- DuckStation is shut down. Nothing was published.

### Limitations

- The payload is editable as bytes and instructions, not yet from C (step 3). Its
  size is fixed at 2053 bytes, and an edit must still compress into 1561 bytes.
- When step 3 changes the generator output, the payload baseline changes too. That
  needs an explicit reconciliation of the component, which is not implemented yet.
- After a payload edit, Title and Options still shows the baseline stream bytes.
