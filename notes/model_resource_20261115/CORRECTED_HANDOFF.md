# Corrected BAG2 retail rips, 2026-11-15

Output: `C:/Bust a Groove 2 CE/BAG2_build/model_resource_20261115_corrected`. This supersedes the initial 89-package draft. Do not call the result a universally perfect reproduction. Source coverage, native parser/decoder checks and interchange validation pass; contextual limits below remain open.

## Repairs and deliverables

Replaced texture proximity/fit guesses with retail model/overlay/host/ending/stage lookup tables and sequential TIM child consumption. Both regions have 135 package bindings covering all 438 recognized model occurrences, with **zero missing texture bindings**. Heat's special host slots 3/4/5 alias 0/1/2, as the retail loader constructs them.

Kept the previously omitted Kitty-N stage `/237/16` and type-4 secondary geometry. Type-3 vertex records remain preserved without invented faces. Added separate Fever clips from the retail Fever table. Ending actors use the correct costume/hand mapping. Deduplication includes animation data. Fixed unreachable/late final animation keys using the decoder's actual source-frame rule, plus two Tsutomu P2 prop filename collisions.

The corrected set contains **156 geometry/texture/clip variants, 282 aliases and 90 packages**, including 12 additional Japanese variants and 5,883 exported animation objects. Source inventory: 219 occurrences per region and 93 distinct raw model byte sequences in their union. Every recognized block is fully parsed and every node visited once. Unknown formats and procedural geometry are not excluded merely by this recognizer.

Every package has DAE, glTF/BIN, original PNGs, secondary records/geometry and the material helper in `asset.zip`; separate `preview.glb`, 148x125 `icon.png`, 750x650 `preview.png`, and `submission.json`. All 90 previews imported and rendered in Blender. `SUBMISSION_INDEX.json` supplies all form paths; `REVIEW.html` provides thumbnails. No upload was performed. Choose BAG2, not the first game's listing shown in the user's form. Live sections/tags and credits still require submission review.

The official Khronos validator found invalid skin roots tolerated by Blender. An identity common root now fixes that without changing accessor/image bytes. Invalid alphaCutoff fields were also removed. **All 247 glTF/GLB files pass with zero errors and zero warnings**, including the captured-VRAM alternative described below. File checks cover DAE/glTF corner agreement, declared counts, main and secondary triangles, source PNG pixels and ZIP CRCs.

The supplied Models Resource checker (version 2026.01.27) has now checked **all 243 packaged DAE files: zero errors, 153 clean files and 90 files with the expected "No textures found" warning**. The latter are 86 type-4 secondary meshes and four original untextured props; every warning was checked against the original primitive records and material/image libraries. No warnings were suppressed or dummy textures added. The optional runtime DAE initially failed because its serialized root used the valid but checker-incompatible `ns0:COLLADA` prefix; it now uses the default COLLADA namespace with identical model data. The actual ZIP member hashes were verified before checking. Unchanged checker code ran locally in JSDOM, not a rewritten validator. The supplied checker and hashes, initial/final results and per-file warning review are under `evidence/models_resource_checker/`; each package also has `model_checker_results.json`. A live byte comparison with the download was not established because direct download returned HTTP 403. The site's published version label matches the supplied version. The separate Preview Model Tester remains unrun.

## Native evidence

`evidence/native/USA_native_loader_checks.json` and `JPN_native_loader_checks.json`: **89/89 unique model blocks per region pass** execution through the corresponding untouched retail MIPS loader. All node links/types, copied transforms, mesh pointers and final consumed offsets agree with the parser. These are synthetic function tests, not natural campaign/ending rendering.

`evidence/native/native_animation_checks.json`: **2,229 distinct clips, 6,687 first/middle/final source-frame samples, zero coordinate differences** against the untouched USA CPU decoder. Distinct data was enumerated across both regions, including Fever/ending lists. This proves sampled source pose decoding, not all event or playback behavior.

Harness callers live only in disposable emulator RAM. They use PS-X EXE entry injection for pipeline flushing and data-driven counts to avoid stale translated caller instructions. The final reports are from the corrected harness. No emulator save states were used. Prior natural byte-load samples remain in the initial output: USA Bi-O stage 68,472 bytes and JPN Capoeira stage 33,436 bytes.

Ghidra evidence covers Actor_LoadModelPackage, TIM upload/resolve, scene loading and clip decode/apply. The binding registry reads untouched retail executable tables, not the modified CE tables. Code/data interpretation, native decoder checks, file validation and screenshots are separate evidence classes.

## Capoeira ending UV

Retail `/275/2` binds slot 2 to `/274/3`, a 256x128 TIM, but one original corner has V=130. That is an original out-of-image sample, not a missing texture. Clamping it would change the source.

A cold-boot USA run entered the ending via a synthetic viewer-style state transition into the original loader. Capture waited for the host and texture descriptors. RAM/VRAM/screenshot and comparisons are under `evidence/ending_runtime`. Slot-2 image and palette words exactly match the retail source; the out-of-image rows contain residual VRAM. Slot 0 already differs from its static image at capture while its palette matches. Static source data is not the complete animated renderer state.

The host package includes additional `bag2_275_2_runtime.dae`/`.gltf` and `textures/bag2_275_2_runtime_page.png`. This samples the real captured 256-row VRAM page; the first 128 rows match the original PNG exactly. Only UV normalization changes in the alternative. The original model/PNG remain unchanged. `RUNTIME_TEXTURE_NOTE.json` labels provenance and history dependence. This matches that capture, not every possible previous VRAM history.

## Remaining limits

- Natural per-character/costume/stage/ending comparisons remain incomplete. Loader/decoder tests do not establish dynamic attachments, visibility, attacks, anchors or all stage/ending animation.
- Clip times use source frames divided by 30 as an export convention. Beat/event scheduling retimes motions; 30 fps is not asserted as universal native timing. Clip blending and some held-prop/wrist behavior remain unreconstructed.
- PS1 display-space colour modulation, two-pass decals, STP blending, GTE lighting and dithering are not all expressible in standard DAE/glTF materials. Original data and the Blender helper remain available; preview shading is approximate.
- Type-3 point sets are preserved, and type-4 geometry is exported, but projected shadow behavior is contextual. The separate Preview Model Tester and final visual review remain open.

These are real limits. Zero format issues do not prove a perfect rip or site acceptance.

## Ownership and reproduction

Worktree `C:/workspace/bag2-model-resource-20261115`, branch `codex/model-resource-20261115`, following initial commit 51c5201. The primary checkout's unrelated dirty work was preserved. No disc, extracted input, candidate, persistent memory card or Studio byte changed. Asset-only work claims no decompilation coverage.

Read-only Ghidra: Studio port 8080; original Frida Green P2 selection restored on release. Emulator: `C:/workspace/ds_model_resource_20261115`, port 2391, PID 11116 during this revision. Verify current listener/PID before reuse. Cards disabled. Shared 2346 and other clients were not controlled. Cold-boot before any gameplay validation after a native harness.

Reproduce in order: audit, export, interchange repair, optional captured VRAM alternative, finalize/repack, file checks, Khronos validation, Blender rendering, Models Resource checker, delivery seal. The copied tools require the repository's existing model modules/tables, NumPy and Pillow. `model_resource_validate.cjs` uses the official npm package currently installed at `C:/workspace/bag2-model-validator/node_modules/gltf-validator`. For the supplied checker, run `model_resource_checker_inputs.py`, `model_resource_site_checker.cjs` with its HTML path, and `model_resource_checker_review.py` in that order. The checker runner uses jsdom 22.1.0 from the same validator-tools directory. Preserve all qualifications when regenerating.
