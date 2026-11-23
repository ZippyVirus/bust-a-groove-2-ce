# Game Flow Extension (EXPERIMENTAL)

16 KB of extra Game Flow code in high RAM, outside the 58,924-byte timing pool. NEW CE, 2026-11-23, branch
`claude/code-space-20261123`. Opt-in only: `python tools/ce_build.py build --experiment community --gf-extension
--out BAG2_build/tests/<name>`. Without `--gf-extension` no file and no byte of the build changes. Such a build
cannot be published (`validate_publication`). Not in the shared Studio project. Why this region and not another:
`HANDOFF.md` sections 1-8.

## RAM boundaries (match lifetime)

| Range | Size | Use | Source |
| --- | --- | --- | --- |
| 801DB1B8 .. stage overlay end (<= 801EC09C) | up to 69,348 | stage overlay (largest: entry 49) | archive headers |
| ~801EA290 .. ~801FFEC0 | 0x15068 frame | draw work area of Stage_DrawNodeList, the dancer wrapper (80029D4C) and the Comet / Tsutomu / Chichi & Sally overlay drawers; TimTable_DecompressUpload's 0x15058 frame at load time | disassembly, `tools/lit_base_probe.py` |
| 801F6148 .. 801F6268 | | lit-colour table base (the part that reaches highest): overlay drawers 801F6148, dancers 801F6150 / 801F6238, stage list 801F6268 | `litbase_*.json` |
| 801F5000 .. 801F9000 | 16 KB | measurement band, filled at install; `gfx_diag.band_high` = highest word written since | `gfx_layout.h` |
| **801F9000 .. 801FA000** | 4 KB | **guard band**: any write is counted (`guard_hits`) | |
| **801FA000 .. 801FE000** | **16,384** | **the extension**: 5 entry stubs, code, read-only data, data | |
| 801FE000 .. 801FEC00 | 3 KB | stack guard: writes counted (`stack_hits`, `stack_low`) | |
| 801FEC00 .. 801FFFF0 | 5 KB | live stack: sp ~801FFF20 in a match frame, down to 801FEDE0 in the 1P Robo-Z Gold boss intro | `stack_walk.py` |

Margins at today's data:
- **Draw work area, measured.** Highest written word in any run is 801F7AA8 (Comet vs Tsutomu on Robo-Z's stage,
  both CPU). That is 5,464 bytes below the guard band and 9,560 below the extension.
- **Draw work area, absolute bound (the build gate).** A stack frame cannot start above the initial stack pointer
  801FFFF0. With the smallest draw frame (0x15060), work at sp+0x10 and the lit table at work+0xB400, the lit table
  starts at or below 801F63A0 for any call depth. 801F63A0 + 4 x 2,087 (the largest lit index on the disc, an
  ending-show model; the largest dancer is 1,778) = 801F843C. The gate allows up to 2,840 entries, 753 more than
  today.
- **Scene complexity.** The lit reach does not depend on it. Particles, effects and attacks write packets into the
  stage arena and the ordering tables. The lit table is indexed by a drawn model's normal numbers; seam vertices sit
  at the frame's bottom.
- **Load-time TIM buffer.** Absolute bound: base 801EAFA8 + the largest BPE record (37,024 bytes) = 801F4048.
- **Stack.** VS, Practice and the demo never went below 801FF000. The deepest path is the 1P Robo-Z Gold boss
  intro: the retail Robo-Z stage overlay runs a 0xF88-byte frame under the per-frame pre-draw callback, with sp
  801FEDE0. That is 3,552 bytes above the extension (HANDOFF section 10). The stack guard therefore ends at 801FEC00,
  below that path. A build gate inventories every stack frame of 2 KB or more and fails on new ones.

## Disc and loader

- **Game Flow entry 4:** 63,303 bytes (31 sectors) before; the extension build makes it 12 + 64,768 (body through
  the globals) + 32 (descriptor) + image. Today's 6,996-byte extension gives 36 sectors; a full 16 KB would be 40.
  The disc grows by those sectors at the archive tail.
- **Loader limit:** 50 sectors. Mode_LoadOverlay (8002A6C0) stages the entry on its 0x19068-byte stack frame
  (`check_loader` refuses another frame size).
- **BSS:** the header's BSS count shrinks by the growth, so Overlay_Install still zeroes up to 801CC509.
- **Archive:** the grown entry is appended at the archive tail and entry 4's row points there (8 bytes in the
  header; the RAM directory is filled from it at boot). The old sectors stay unused until the next compaction.

## How a build makes it (tools/game_flow_extension.py)

1. **Before the relink** (`install_pool`, from tools/build.py):
   - The default pool is compiled and must reproduce the Studio receipt (`decomp/timing_display/imported.json`)
     exactly.
   - The variant is then linked from that same link script: meter_hud.c's sections become same-size holes; the
     loader `gfx_pool.c` (336 bytes) takes the largest hole. The pool gains 5,880 bytes of holes.
   - Hud_ResetMatchState's callers and its native entry go through `--wrap` to the loader, and every
     Exe_FrameUpdateA call goes to the diagnostics wrapper (also `--wrap`). Calls into meter_hud.c go to the entry
     stubs. In today's build, 8 words change.
   - Every other symbol must keep its address, and every changed word must be a hole or a redirected call/jump.
2. **After the relink** (`install_extension`):
   - meter_hud.c and `gfx_ext.c` are linked at 801FA000 against final addresses.
   - The same code is built against Studio addresses and relinked by tools/relayout.py with the prelink program;
     it must equal the direct link byte for byte. Extension code that touches a moved character table is refused.
   - Static gates: lit reach and BPE records below the guard band. Stage overlays past the draw frame are reported.
   - Entry 4 grows; `GFX_INSTALL.json` and `GFX_ENTRY.bin` record it.
3. **Port gate** (tools/check_port_compatibility.py): replays `GFX_INSTALL.json` and requires the disc to equal
   relink(prelink) + that growth.

## At run time

- **Install.** Every Game Flow install (Mode_LoadOverlay → Overlay_Install) reloads the body. The first
  Hud_ResetMatchState then:
  1. checks the descriptor at 8009F3C0 (`GFX1`, base) and stops in a loop if it is missing;
  2. copies the image to 801FA000 and zeroes the carried copy and descriptor (the stage arena starts zero, as
     before);
  3. calls EnterCriticalSection / FlushCache / ExitCriticalSection (the instruction cache, as Overlay_Install
     does);
  4. sets `gfx_ready`;
  5. calls Gfx_Init, which fills the bands and records a checksum of code and read-only data.
- **Choke point.** Hud_ResetMatchState precedes every scene load in all four entry paths: 1P, VS, Practice, and
  the attract demo through exe 8001E20C.
- **Per frame.** Every call to Exe_FrameUpdateA (8001361C) goes through the pool's `__wrap_Exe_FrameUpdateA`. Once
  `gfx_ready` is set, it calls the extension's `Gfx_Frame` (entry 5); before that it does nothing extra. The match
  frame, pause and Practice paths all pass through it. Once per displayed frame, Gfx_Frame scans:
  - the guard band (1,024 words),
  - the stack guard (1,024 words),
  - the measurement band down to its last high-water mark (every 8 frames),
  - the arena end,
  - the code checksum every 64 frames. On a checksum mismatch it records `image_bad` and stops (fail-stop) instead
    of running corrupted code.

  Cost: about 2,100 word loads per frame.
- **Reading the diagnostics.** `gfx_diag`'s address is `GFX_INSTALL.json` → `extension.diag`; the fields are in
  `gfx_ext.c`. `notes/code_space_20261123/tools/gfx_check.py` reads them and compares the code byte for byte.

## Rules for code in the extension

- Only code that can never run before the first Hud_ResetMatchState of a Game Flow install: match drawing, match
  rules, effects. Not GameFlow_Update, VsMatch_Init, Practice_Init, pause or anything the exe calls before a scene
  load.
- Reach it only through an entry stub (`gfx_layout.h` GFX_E_*; append, never reorder). The pool links against
  fixed stub addresses.
- **No moved character tables** (tools/native_tables.py TABLES). The build refuses them.
- **No new big stack frames.** Anything over about 4 KB in a match moves the draw areas down and must be measured
  first.
- **New models.** A model whose largest lit index exceeds the gate (2,840 entries) fails the build. Raise the gate
  only after moving GFX_GUARD_LO, and re-measure.
- **Stage overlays must end below 801EA000.** Entries 49 and 210 do not, today, which is a pre-existing crash
  (HANDOFF section 9).
