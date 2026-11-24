# BAG2 retail model verification and submission handoff

Date: 2026-11-15. Result: **verification failed the requested perfect/comprehensive standard**. The outputs are review drafts, not approved submissions. Do not describe them as perfect, complete, or fully emulator verified.

## Deliverables

Output root: `C:/Bust a Groove 2 CE/BAG2_build/model_resource_20261115`.

`SUBMISSION_INDEX.json` lists every package and all four form files. `submissions/<region>/<category>/<name>/` contains `asset.zip`, `preview.glb`, `icon.png` (148x125), `preview.png` (750x650), and `submission.json`. The ZIP contains DAE, GLTF/BIN, PNG textures, secondary geometry/records, a README and an optional Blender material script. The GLB and icons stay outside the ZIP. Contributors and tags are deliberately unasserted. The receiving agent must choose the live site's sections/tags, confirm contributor credit, and locate or create the correct BAG2 game entry. The supplied screenshot selected **Bust A Groove**, the first game.

The current official requirements were checked at https://models.spriters-resource.com/page/guidelines_models/ and https://models.spriters-resource.com/page/guidelines/ . Every model requires OBJ or DAE; rigged models require DAE. Preview GLB and icons are separate uploads. The attached form specified ZIP <=250 MB, 148x125 small icon and 750x650 preview icon. Packages here are far below that size. Online Model Checker and Preview Model Tester have **not** been run. An inaccessible guessed BAG2 page URL is not evidence that the game entry is absent.

## Scope and evidence

USA plus differences found in the Japanese retail archive, as requested. No arcade models or CE ports. The original discs, extracted inputs, candidate disc, persistent memory card and Studio bytes were not changed. Asset work earns no decompilation coverage. No CE build or publish was needed.

The recursive inventory found 219 recognized model occurrences in each archive, 438 total. Each region has 89 distinct model byte sequences; the union has 93. All recognized blocks are fully consumed by the parser, every declared node is visited once, and there are no structurally plausible header candidates that fail parsing. This does not exclude embedded models, procedural geometry or unrecognized formats in other data. `inventory_*.json` records unclassified raw leaves instead of declaring them irrelevant.

Four distinct Japanese model byte sequences differ from all USA model sequences. Differences in associated textures create additional regional variants. Japanese identities were paired with USA models in archive occurrence order; all 219 pairs have matching node counts/type histograms. Byte identity is separately recorded. This alignment is strong evidence of correspondence, not a traced Japanese loader identity for each variant.

The final export has 160 geometry/texture variants in 89 packages (148 USA variants and 12 additional Japanese variants). The 278 aliases complete the ledger of all 438 recognized occurrences. Fingerprints identify geometry plus selected texture data, not animation/event equivalence. Raw source blocks are preserved under `evidence/source_models`, with one receipt for each occurrence.

The pre-existing collection contained 45 ZIPs and 106 DAEs. The broader pass found the Kitty-N stage at `/237/16`, omitted by the old archive exporter's `range(16)`. It also found that the old exporter ignored type-4 geometry. The new drafts include that geometry in separate skinned secondary DAEs, with the original type-3 vertex records preserved in JSON. Type-3 records have no decoded face lists; they must not be invented into solid meshes.

File verification: 160 variants, 251 DAE files and 1,169 texture PNGs passed structural and cross-format checks. Main triangle counts match the primitive records. Secondary triangle counts match type-4 triangle/quad counts. DAE and GLTF positions, normals, UVs and primary colours agree within the declared floating-point tolerance. PNG pixels match independent integer 15-bit expansion, transparency and palette-row checks. All ZIP members pass CRC checks. These checks establish interchange consistency and extraction properties, not the correctness of every underlying interpretation. Blender headless import/render results and final file-size/dimension/hash receipts are in `evidence/`.

## Ghidra and emulator evidence

Read-only Ghidra work used Studio on port 8080, PID 39920, `/CE Workspace/Main Executable`; its original Frida Green P2 selection was restored. Saved decompilations cover Model_LoadNode 80022290, Mesh_Fixup 80021E24, shadow dispatch 8002A46C/8002A374/8002A2E4 and small primitive renderers 8003811C/800381BC. Ghidra confirms type-2 references are relative to the current node. The old viewer exporter treats them as absolute, but **neither retail archive's recognized models contains type-2 nodes**, so this defect did not affect these outputs. Type-4 triangle/quad indices were derived from the renderer reads/writes. Their geometry is exported, while contextual shadow appearance is not certified.

The task-owned DuckStation is `C:/workspace/ds_model_resource_20261115`, port 2391, PID 30732 at verification time. Listener ownership was verified. The unrelated 2346 and 2386 clients were left alone. No emulator save states were loaded. Memory cards were disabled for these retail runs.

USA was cold-booted from `roms/Bust A Groove 2 (USA).cue`. A breakpoint at 80022290 captured `/231/11`, Bi-O's stage: all 68,472 source bytes matched RAM at 8009F3C0 before the first fixup. A later natural demo was captured. The captured runtime loader/fixup range 80021E24..80022397 (1,396 bytes) and renderer range 80036230..8003822F (8,192 bytes) match the untouched USA executable exactly.

Japanese retail was separately cold-booted. The node-loader entry 80022518 was located with a unique 40-byte body signature and matching reordered prologue instructions. Its first natural captured model `/198/9`, Capoeira's stage, matched all 33,436 source bytes at 8009EF40. This is a byte-load check, not a Japanese-exclusive character comparison. Tool responses, RAM snapshots, screenshots and comparison receipts are preserved. Neither sample proves all models render correctly.

## Known blockers

1. No exhaustive emulator comparison for every character/costume, hand swap, prop, attack, stage object and ending object. Permanent/spawn anchors and full animation/event behaviour were not audited.
2. Thirteen exported variants have missing texture bindings. Their package metadata preserves the exact warnings. Some are byte-identical dancer geometry reused in endings, but choosing a costume palette by appearance would be an inference. The ending loader/VRAM state must resolve it.
3. All scene texture bindings use a slot/palette/UV fit heuristic. A fit is not proof of the loader's selection. Japanese scene IDs must not be passed through the USA character-number rule; this was corrected in the draft exporter.
4. The archive representation stores decal base colours in a second colour set. Conventional DAE/GLTF viewers do not reproduce the PS1 two-pass colour rule automatically. The provided Blender script helps inspect the stored data; preview GLBs use a conventional approximation. Stage-dependent GTE lighting, negative light contributions, 15-bit dithering and per-texel STP blending are not exact conventional materials.
5. Main mesh winding is reversed into the conventional CCW export convention, addressing the documented inside-out viewer export. Independent visual checks with backface culling remain required.
6. Character clips are included where supported: 3,723 decoded animation objects across the exported files. Keys use STEP, matching the documented no-interpolation within a clip. 30 fps remains an assumption. Clip blending, extra-model animation, stage/ending animation, certain character event effects and some held-prop wrist transforms are not fully reconstructed. DAE provides rig/rest pose; animation is in GLTF/BIN.
7. Preview imports and icon renders are compatibility checks. They are not equivalent to comparing each model against native gameplay. Do not submit an incomplete texture or misleading preview simply because it imports.

## Next verifiable work and submission

First resolve every texture warning through the relevant ending loader and captured VRAM slot/CLUT tables, starting with `/321/0`. Trace scene texture selection rather than accepting the fitting-set heuristic. Validate the Japanese-only Hiro, Comet alternate and Kitty-N stage changes in Japanese retail. Compare primary and secondary vertex positions, normals, UVs, CLUTs, winding and visibility with runtime node/packet data across all unique variants. Track exact byte checks separately from screenshots and behavioural checks.

Only after those checks should the receiving agent change a package's HOLD status, visually approve its icons/GLB, run the site's tools, fill tags/section/credits, and submit. No upload or message to site staff was authorized or performed in this task.

Reproduction worktree: `C:/workspace/bag2-model-resource-20261115`, branch `codex/model-resource-20261115`, based on cb358d6. New scripts are isolated there; unrelated dirty work in the main checkout was preserved. Run the audit, export, finalize, check and headless render tools with `--root`/`--out` or positional paths as defined by each script. The copied scripts in `reproduction_tools/` require the repository's existing `tools/bag2*.py`, primitive/hand tables, NumPy and Pillow. `model_resource_finalize.py` updates STEP animation metadata and repacks ZIPs. Retain this handoff's qualification when regenerating output.
