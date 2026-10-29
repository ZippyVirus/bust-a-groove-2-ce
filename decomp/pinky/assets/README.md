# Pinky character assets (C source)

These C files are the source of Pinky's character asset data. Each file defines
`const` objects, and the compiled bytes of each object are the asset. Python does
not convert anything here any more: `tools/pinky_asset_export.py` wrote the first
draft from the BAG1 discs once, the same way a decompiler writes its first output.
Edit the C from now on.

| File | Object(s) | Asset |
|---|---|---|
| `pinky_model.c` | `pinky_model` | BAG2 model block, main model (BAG1 `PLAYER2/P_PINKA2.DFS` child 0 in the BAG2 layout) |
| `pinky_alt_model.c` | `pinky_alt_model` | BAG2 model block, alternate model (`PLAYER4/P_PINKA4.DFS` child 0) |
| `pinky_clips.c` | `pinky_clips` | the 101-slot BAG2 clip block: her BAG1 clips placed by role, Kelly's clips in the donor slots, empty aliased slots |
| `pinky_textures.c` | `pinky_tim_main0`, `pinky_tim_main1`, `pinky_tim_costume2` | model TIMs (`P_PINKA1` children 4 and 5, `P_PINKA3` child 4) |
| `pinky_sounds.c` | `pinky_sfx_bank`, `pinky_name_calls` | her SFX SEDT (ids 0x23xx) and her BAG1 name calls (0x2060 P1 / 0x2061 P2) |
| `pinky_fever.c` | `pinky_fever_clip_a`, `pinky_fever_clip_b` | Fever Time routines: her BAG1 clips 82 and 83 after `pinky_assets.events()`, played a, b, a; bare 32-beat clips with no size word |
| `include/bag2_assets.h` | | the format types: model, nodes, type-1 mesh header, the 32 primitive record kinds, clips, events, TIM, SEDT/pBAV |

## What is structured and what is opaque

- **Models:** fully structured. Node table, then one typed record per node in load
  order: the type-1 mesh header with named counts, vertices, normal groups,
  copy-out/copy-in (`BAG2_COPY_OUT(local, slot)`, `BAG2_COPY_IN(slot, local)`),
  primitive lists as `Bag2PrimKK` records (vertex indices, normal indices or RGB,
  UVs, texture slot, palette row), and the node transform. Type-4 shadow meshes
  get their vertices, triangles and quads.
- **Clips:** structured. Header, track list, each x/y/z stream as its delta codes
  (`R8`/`R16` root, `B8`/`B12` bone angles; the same codes the game's decoder
  reads), beat marks, and events as `{type, frame, value}` triples
  (`BAG2_EVENT_HAND`, `BAG2_EVENT_SOUND`, `BAG2_EVENT_ATTACK`).
- **Textures:** TIM headers and CLUT colours are structured. Pixels are opaque
  hex bytes, one image row per brace.
- **Sounds:** the SEDT and VAB headers, program and tone tables, VAG size table
  and SFX id table are structured. The ADPCM samples are opaque hex bytes, one
  16-byte SPU block per line.

## Editing and rebuilding

1. Edit a `.c` file. When you change a count (`vertex_count`, `prim_count[k]`,
   a normal group count, a stream's `BAG2_STREAM(n, start)`, `beats`, a TIM
   size, a VAG size), change the array it describes as well.
2. Compile and validate:
   `python tools/c_assets.py`
   This compiles each file with the data-only clang path (`tools/ce_c.py
   compiler()`), checks each asset's format (the model must parse to its last
   byte, every clip stream must end on its declared size, TIM and SEDT sizes must
   agree) and prints the sizes. From Python, use `c_assets.build_all()` or
   `c_assets.compile_asset(path, symbol)` to get the bytes.
3. Run `python -m unittest test_pinky_c_assets` from `tools/`. It checks that the
   compiled C equals what the Python producers make. After an intentional edit
   that check fails, which is expected. Switching the build to read these bytes
   is a separate step that has not been done.

Do not re-run `tools/pinky_asset_export.py` to apply an edit. It will not
overwrite existing C unless you pass `--force`, and `--force` throws away every
edit made here. To add a new file without touching the others, use
`--only <file>` (for example `--only pinky_fever.c --check`).

## The no-BAG1-2D-art rule

Never take 2D artwork from the BAG1 discs (`docs/PORTING_BAG1.md` section 0). That
covers `P_PINKA1` children 0-2: the portrait, the name TIM and the caption. They
are not exported and must not be added here. Names are lettered from BAG2 glyphs,
and portraits come from the user. The test searches every compiled asset for
those children's bytes. Model textures (children 4 and 5) are 3D data and are
allowed.

## Notes

- `pinky_name_calls` contains only Pinky's two name calls. The exporter dropped
  the third program (0x20F0) of BAG1's name SEDT and renumbered the programs,
  tones and VAGs. `build_frida_model.name_bank` gives the same BAG2 announcer
  bank from this reduced SEDT as from the full one, and a test checks this.
- The TIMs keep BAG1's VRAM positions. The build moves each one to the position
  of the TIM it replaces (`with_position`).
- The clip block was exported with Kelly (archive row 133) as the donor. If the
  Python recipe changes later, these clips do not follow it, because the C is now
  the source.
