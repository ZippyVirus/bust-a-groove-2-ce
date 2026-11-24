# Corrected BAG2 retail rips, 2026-11-15

Output: `C:/Bust a Groove 2 CE/BAG2_build/model_resource_20261115_corrected`. This supersedes the initial 89-package draft. Do not call the result a universally perfect reproduction. Source coverage, native parser/decoder checks and interchange validation pass; contextual limits below remain open.

## Repairs and deliverables

Replaced texture proximity/fit guesses with retail model/overlay/host/ending/stage lookup tables and sequential TIM child consumption. Both regions have 135 package bindings covering all 438 recognized model occurrences, with **zero missing texture bindings**. Heat's special host slots 3/4/5 alias 0/1/2, as the retail loader constructs them.

Kept the previously omitted Kitty-N stage `/237/16` and type-4 secondary geometry. Type-3 vertex records remain preserved without invented faces. Added separate Fever clips from the retail Fever table. Ending actors use the correct costume/hand mapping. Deduplication includes animation data. Fixed unreachable/late final animation keys using the decoder's actual source-frame rule, plus two Tsutomu P2 prop filename collisions.

The corrected set contains **156 geometry/texture/clip variants, 282 aliases and 90 packages**, including 12 additional Japanese variants and **6,151 exported animation objects**. Source inventory: 219 occurrences per region and 93 distinct raw model byte sequences in their union. Every recognized block is fully parsed and every node visited once. Unknown formats and procedural geometry are not excluded merely by this recognizer.

Every package has DAE, glTF/BIN, original PNGs, secondary geometry and the material helper in `asset.zip`; separate `preview.glb`, 148x125 `icon.png`, 750x650 `preview.png`, and `submission.json`. Source records and captured-VRAM alternatives are review evidence outside the submission ZIPs. All 90 previews imported and rendered in Blender; the 16 changed previews were rendered again after the mesh-scale repair. `SUBMISSION_INDEX.json` supplies all form paths; `REVIEW.html` provides thumbnails. No upload was performed. Choose BAG2, not the first game's listing shown in the user's form. Live sections/tags and credits still require submission review.

The official Khronos validator found invalid skin roots tolerated by Blender. An identity common root now fixes that without changing accessor/image bytes. Invalid alphaCutoff fields were also removed. **All 247 glTF/GLB files pass with zero errors and zero warnings**, including the captured-VRAM alternative described below. File checks cover DAE/glTF corner agreement, declared counts, main and secondary triangles, source PNG pixels and ZIP CRCs.

The supplied Models Resource checker, **version 2026.11.07**, has checked **243 DAE files: 242 actual ZIP members plus one review-only captured-VRAM alternative**. Result: **zero errors, 153 clean files and 90 files with the expected "No textures found" warning**. The latter are 86 type-4 secondary meshes and four original untextured props; every warning was checked against source primitive records and material/image libraries. No warnings were suppressed or dummy textures added. ZIP member bytes were verified and SHA256-pinned. Unchanged checker code ran locally in JSDOM. Evidence and per-package reports are under `evidence/models_resource_checker/`. The old handoff's 2026.01.27 label was incorrect: the archived checker has always identified itself as 2026.11.07 and retains SHA256 `c5b3ee2757919feb267d4321b073e8abecd2fcb6ed44251986106f3e8caa45a5`. The current official [checker page](https://models.spriters-resource.com/page/modelchecker/) lists the same version; byte identity with the live download was not established. The optional runtime DAE's earlier namespace-prefix issue remains repaired. The separate Preview Model Tester remains unrun.

## Further rig and animation repairs

- Setup copies include node `+0x28`, the local-matrix pointer. Alternate hands share the source hand's animated rotation. The previous fixed-rotation treatment was incorrect. Captured retail RAM confirms all existing setup copies for both costumes of all 12 main characters. The exporter now shares these channels, independently of visibility.
- Reparenting now rebuilds every descendant's rest transform and applies setup copies to their transforms. Previously only the relinked node moved. `model_resource_pose.py` replaces that placement logic in this extraction pipeline.
- Strike's multiparent microphones have active-hand rotation and translation baked relative to the common forearm. Four dancer/ending variants are repaired. `evidence/attachments/native_checks.json` checks **354 visible prop keys** against the untouched rotation and CompMatrix routines: zero failures within coefficient tolerance 4/4096 and translation tolerance 5 game units. Observed maxima were 0.000831 and 2.647. This is floating-point approximation of GTE matrices, not bit identity.
- The old claim that node scale never affects its mesh was incorrect. Ghidra `80012E7C` and stage `80013430` call `8001337C` with accumulated scale to scale mesh matrix columns. The corrected exporter bakes that scale into mesh vertices, preserving independent visibility scales and the game's unscaled lighting basis. Native scaling tests cover **18 distinct profiles and 2,962 mesh references**, with exact agreement for the tested fixed-point matrix operation. Actor/prop reference global scale 128 and stage reference 1024 are test inputs, not universal runtime scale claims.
- All **258 ending-host clips** are included. Host setup comes from original RAM captures, with native handler checks for **124 valid variant/event combinations**. Another 32 combinations name nodes absent from those host variants and are excluded. Initial exploratory calls outside this valid set are not counted as passes.
- Comet stage `/233/10` and Strike stage `/243/13` skeletal clips are now exported, including the Japanese Comet variant. Both regional slot-map leaf routines were decoded and checked; their instruction bytes differ while their mappings agree. **Six distinct clips and 18 first/middle/final samples** pass the original USA stage appliers. Root translation uses the half-decoded value added to object placement, not the actor root's factor of 32. Procedural object movement is a separate system.

`evidence/scene_setup` contains **24 cold-boot USA ending captures**, covering 12 main characters in both costumes and their hosts. The viewer-style transition enters the original scene loader; it does not complete a campaign. Of 971 reachable joint records inspected, all **923 non-root local offsets** agree; root translation was excluded. The live-rotation diagnostic shows differences, including captures at source frame zero. Initialization/blending are plausible causes that were not isolated. It is explicitly **not a full-pose pass**, and must not be cited as one.

## Native evidence

`evidence/native/USA_native_loader_checks.json` and `JPN_native_loader_checks.json`: **89/89 unique model blocks per region pass** execution through the corresponding untouched retail MIPS loader. All node links/types, copied transforms, mesh pointers and final consumed offsets agree with the parser. These are synthetic function tests, not natural campaign/ending rendering.

`evidence/native/native_animation_checks.json`: **2,229 distinct clips, 6,687 first/middle/final source-frame samples, zero coordinate differences** against the untouched USA CPU decoder. Distinct data was enumerated across both regions, including Fever/ending lists. This proves sampled source pose decoding, not all event or playback behavior.

Harness callers live only in disposable emulator RAM. They use PS-X EXE entry injection for pipeline flushing and data-driven counts to avoid stale translated caller instructions. The final reports are from the corrected harness. No emulator save states were used. Prior natural byte-load samples remain in the initial output: USA Bi-O stage 68,472 bytes and JPN Capoeira stage 33,436 bytes.

Ghidra evidence covers Actor_LoadModelPackage, TIM upload/resolve, scene loading and clip decode/apply. The binding registry reads untouched retail executable tables, not the modified CE tables. Code/data interpretation, native decoder checks, file validation and screenshots are separate evidence classes.

## Capoeira ending UV

Retail `/275/2` binds slot 2 to `/274/3`, a 256x128 TIM, but one original corner has V=130. That is an original out-of-image sample, not a missing texture. Clamping it would change the source.

A cold-boot USA run entered the ending via a synthetic viewer-style state transition into the original loader. Capture waited for the host and texture descriptors. RAM/VRAM/screenshot and comparisons are under `evidence/ending_runtime`. Slot-2 image and palette words exactly match the retail source; the out-of-image rows contain residual VRAM. Slot 0 already differs from its static image at capture while its palette matches. Static source data is not the complete animated renderer state.

The additional `bag2_275_2_runtime.dae`/`.gltf` and captured PNG now live only under `evidence/ending_runtime/render_alternative`. They sample the real captured 256-row VRAM page; the first 128 rows match the original PNG exactly. UV normalization changes in that alternative. It is **excluded from submission ZIPs** because the site's [guidelines](https://models.spriters-resource.com/page/guidelines_models/) require original texture dimensions and UVs. The primary model and original PNG remain unchanged. `RUNTIME_TEXTURE_NOTE.json` labels provenance and history dependence. This matches one capture, not every possible VRAM history. Raw game/source records likewise remain outside asset ZIPs.

## Remaining limits

- Natural per-character/costume/stage/ending comparisons remain incomplete. Loader/decoder tests do not establish dynamic attachments, visibility, attacks, anchors or all stage/ending animation.
- Clip times use source frames divided by 30 as an export convention. Beat/event scheduling retimes motions; 30 fps is not asserted as universal native timing. Scene-dependent clip blending remains unreconstructed. The known shared-hand and Strike wrist defects described above are repaired.
- PS1 display-space colour modulation, two-pass decals, STP blending, GTE lighting and dithering are not all expressible in standard DAE/glTF materials. Original data and the Blender helper remain available; preview shading is approximate.
- Type-3 point sets are preserved, and type-4 geometry is exported, but projected shadow behavior is contextual. The separate Preview Model Tester and final visual review remain open.

These are real limits. Zero format issues do not prove a perfect rip or site acceptance.

## Ownership and reproduction

Worktree `C:/workspace/bag2-model-resource-20261115`, branch `codex/model-resource-20261115`, following initial commit 51c5201. The primary checkout's unrelated dirty work was preserved. No disc, extracted input, candidate, persistent memory card or Studio byte changed. Asset-only work claims no decompilation coverage.

Read-only Ghidra: Studio port 8080; original Frida Green P2 selection restored on release. Emulator: `C:/workspace/ds_model_resource_20261115`, port 2391, PID 11116 during this revision. Verify current listener/PID before reuse. Cards disabled. Shared 2346 and other clients were not controlled. Cold-boot before any gameplay validation after a native harness.

Reproduce in order: audit; original scene captures; host setup recovery and native host-event checks; export; interchange repair; attachment bake; stage-animation export/native checks; optional review-only VRAM alternative; finalize/repack; file and Khronos checks; Blender rendering; checker input verification, supplied site checker and warning review; delivery seal. Native scale/attachment checks may run after export. Do not rerun host setup recovery without rerunning native host-event checks, which filter invalid per-variant nodes. The checked-in host table carries that final native result. The copied tools require the repository's existing model modules/tables, NumPy and Pillow. The validator uses `C:/workspace/bag2-model-validator/node_modules/gltf-validator`; the checker runner uses jsdom 22.1.0 from that same directory. Seal with the task worktree as the first argument to `model_resource_delivery.py`, so it copies this current handoff rather than stale notes from another checkout. Preserve all qualifications when regenerating.
