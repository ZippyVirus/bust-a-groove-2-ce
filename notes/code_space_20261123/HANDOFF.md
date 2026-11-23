# Game Flow code space: why 58,924 bytes, and where more can come from (2026-11-23)

Branch `claude/code-space-20261123` (worktree `C:/workspace/code-space-20261123`), cut from the combat branch tip
`3c36fd5` (`experiment/combat-rebalance-phase1-20261118`; the 2026-11-22 reference `0396e9f` is its ancestor).
Measured on that branch's image `BAG2_build/tests/combat-rebalance-n` (build log `build_pushed_20261122.log`; the
`-k` image named in the request is older). Nothing merged, pushed or imported into Studio. No gameplay code changed.

## Result in one paragraph

The 58,924 bytes are not a RAM region. They are the sum of the native Game Flow routines that
`tools/timing_display.py` has rebuilt as C (its `SLOTS` list) and repacks in place inside the Game Flow overlay.
Every byte of that overlay's own image is spoken for, and it cannot grow in place: its globals sit directly after
its code (0x8009EE00..0x8009F3BB), and the stage arena starts at 0x8009F3C0, a base that the executable and the pool
hard-code. The arena has no reliable slack: Tsutomu's stage fills it to the last byte. The loader would accept a
bigger overlay: Game Flow is 31 sectors, the limit is 50. The real constraint is RAM. During a match the only
memory measured as never written is 30,144 bytes at **0x801F7A40..0x801FF000**, the unused top of a per-frame draw
work area on the stack. A proof of concept carries a 24 KB code image inside a grown Game Flow overlay, copies it to
0x801F8000..0x801FE000 before the first scene load, and runs code there every frame. It passed VS (with Retry and
re-entry), 1P, Practice and the attract demo, including the largest dancer models. The image stayed byte-identical
throughout. It is safe only under an invariant that a build gate must enforce (see "Remaining constraints").

## 1. What 58,924 is (Phase 1)

| Item | Value | Source |
| --- | --- | --- |
| Capacity | 58,924 = sum of `SLOTS` sizes (native routine ranges reclaimed for compiled C, 79 slots) | `tools/timing_display.py:74-206`, printed at `:468` |
| Used (image n) | 58,836 (code, data and 8-byte entry veneers) | `logs/build_pushed_20261122.log` |
| Free | 88, fragmented (largest piece under 32 bytes) | SPACE.md 2026-11-22 |
| Where enforced | per slot: `ASSERT(SIZEOF(.slotN) <= size, "Timing slot overflow")` in the generated ld script, and the packer `pack()` | `tools/timing_display.py:441-447` |
| Fixed or derived | derived: each slot is an exact native instruction range, so the total only grows when another native routine is rebuilt (the "space rounds" in SPACE.md) | |
| RAM range | scattered inside 0x8008F6C0..0x8009EDFB (the Game Flow body) | |

The check exists for a real reason: a slot is the old function's bytes, and anything past it is the next native
function. Removing the check would overwrite live code. The pool stopped growing because nearly every Game Flow
routine that could be rebuilt has been (SPACE.md, "Remaining candidates").

## 2. Memory during a match (Phase 2)

Measured with a canary. At the first `Scene_LoadStep` call of a VS load (breakpoint 0x80033324, before anything of
the scene is loaded), a pattern is written into the stage arena, into the all-zero pages of the character windows,
and into everything from 0x801CC510 to 2 KB below the live stack. RAM is then sampled during the match. All 24 VS
stages (Heat vs Kitty-N), plus Hiro vs Hiro (second costume, the largest dancer model), plus a whole match to its
end pose. Data: `ram_sweep.json`; tools: `tools/ram_probe.py`, `tools/gf_bss_refs.py`.

| Start | End | Size | Contents | Lifetime | Confidence |
| --- | --- | --- | --- | --- | --- |
| 80010000 | 80060800 | 329,728 | executable image (relinked; header t_size 0x50800) | always | Confirmed (header) |
| 80060800 | 8008F6C0 | ~192 KB | executable BSS (relinked globals, libcd cache) | always | Confirmed (notes/native_ids/RELAYOUT.md) |
| 8008F6C0 | 8009EDFB | 63,291 | Game Flow overlay body; the 58,924-byte pool is inside it | Game Flow | Confirmed |
| 8009EE00 | 8009F3BC | 1,468 | Game Flow globals: HUD state 8009EE00..8009EE7F, LampMeter 8009EE80..8009EF6D, g_HudPopups 2 x 0x226 from 8009EF70 | Game Flow | Confirmed (static refs + sizes) |
| 8009F3C0 | g_ArenaEnd | 128-256 KB | stage arena: stage model and camera data, then the stage INIT's work (GPU packet buffers). `g_ArenaEnd` (8008A2CC) per stage: 800BF97C (stage 10) .. 800DDF88 (stage 3) | per scene load | Confirmed (cursor = last written byte on every stage) |
| 800DDF88 | 800DDF98 | 16 | shared-archive record (HUD pack) | Game Flow | Likely |
| 800DDF98 | 80155234 | 488,092 | P1 window: the stage's archive entry is staged here first, then the P1 package | per scene load | Confirmed (canary: all written) |
| 80155234 | 801CC4D0 | 488,092 | P2 window; a block placed at its top ends exactly at 801CC4D0 (P2 base + 0x7729C) | per scene load | Confirmed |
| 801CC4D0 | 801CC509 | 57 | Game Flow globals (tail) | Game Flow | Confirmed |
| 801CC510 | 801D3B64 | 30,292 | P1 character overlay window (effect modules in its tail) | per scene load | Confirmed |
| 801D3B64 | 801DB1B8 | 30,292 | P2 character overlay window | per scene load | Confirmed |
| 801DB1B8 | up to 801EC09C | up to 69,348 | stage overlay (Hamm's is the largest, and it also uses 801EF1F4) | per scene load | Confirmed (headers) |
| ~801EA290 | ~801FF2D0 | 0x15068 frame | Stage_DrawNodeList's draw work area on the stack (every frame); TimTable_DecompressUpload's 0x15058 frame at load time. Written up to 801F7A3F at most | every frame | Confirmed (watchpoint) |
| **801F7A40** | **801FF000** | **30,144** | **never written in any measured match** | | Measured |
| 801FF000 | 801FFFF0 | 4 KB | live stack (sp at the scene-load break 801FFF88; not canaried) | always | |

Not free, although it looks it:
- **The arena tail.** Slack below 0x800DDF88 is 0 on stage 3 (Tsutomu), 3,580 on stage 9 (Bi-O), 8,040 on stage 11
  (Robo-Z), 8,524 on stage 16 and 11,328 on stage 18.
- **The P1/P2 windows.** The stage's archive entry (up to 517 KB) is staged at 0x800DDF98 on every scene load, so
  any tail free after loading is rewritten on Retry or the next 1P stage.
- **Zeroed pages.** Many of them are packet buffers that a busier scene fills.

Mode switches are separate lifetimes. The mode loader's 100 KB frame and the next overlay overwrite all of the
above. Measured: high RAM is the Title overlay's after QUIT and after the attract demo.

## 3. Decompiled loading and allocation (Phase 3)

New readable C: `decomp/main_executable/readable/overlay_loader.c`. New names, with evidence, in
`decomp/main_executable/annotations.json`. Every statement was checked against the instructions.

| Address | Name | What it fixes in place |
| --- | --- | --- |
| 8002A6C0 | Mode_LoadOverlay | stages the mode's DBI_ entry on its own stack frame (0x19068 in CE, 0x15068 retail), then installs it at *80010E50 = 0x8008F6C0. Whole-sector reads limit a top-level overlay entry to 50 sectors (102,400 bytes). |
| 8001F7E0 | Overlay_Install | copies `body` bytes and byte-zeroes `bss` bytes after them; no size check. Also used for character and stage overlays. |
| 8001F884 | IsDbiMagic | 'DBI_' test used by the loader's retry loop. |
| 800326F8 | Stage_Install | `g_ArenaEnd = g_SceneParam304 + Stage_BuildModel(...)` (800328A4..800328C4). |
| 800329B4 | Scene_AllocStageWork | `g_ArenaEnd += Stage_RunInit(g_ArenaEnd)`, unbounded. |
| 80031DE0 | Stage_RunInit | calls the stage overlay's INIT with the cursor; the INIT allocates upward and returns the new end. |

Already known and reused: Archive_StartRead/PollRead/LoadEntry (8001F5E8/69C/6C0), Scene_LoadStep (80033324),
TimTable_DecompressUpload (800302CC), Stage_DrawNodeList/Mesh_Draw (readable/mesh_draw.c).

Who sets the fixed bases:
- **g_SceneParam304 = 0x8009F3C0:** the exe at 8001E2C0 (attract-demo setup), and the pool's OnePlayer_Load, VS and
  Practice loads (`match_load.c:122`).
- **0x800DDF88 / 0x800DDF98:** the exe at 8001E234/8001E23C, and the pool.
- **P2 base 0x80155234:** the exe at 8001E2A4, and the pool. The P2 top block is computed as P2 base + 0x7729C - size
  (8003265C).

A static scan of every lui-based reference from every module (119 code modules) into 0x8009EDFB..0x801CC510 finds
no other fixed address in the match lifetime. The words that look like pointers in the BAG1 stage overlays
(0x800A2B38..0x800ACFD8) are leftover BAG1 code-range pairs, not arena pointers.

Game Flow is entered through states 15 (1P), 18/19 (VS) and 22/23 (Practice), plus the exe attract-demo setup. In
all four paths `CE_SongTitle_Load` (pool, 0x80092C4C) runs before `Scene_LoadStep(0)`. That makes it a single choke
point that precedes every first use of the arena after an install.

## 4. Root cause

| Layer | Limit | Physical? |
| --- | --- | --- |
| Pool | 58,924 = rebuilt native ranges; 88 free | Build artifact of in-place rebuilding |
| Game Flow image | ends at 0x8009EDFB; its globals follow, then the arena base the exe and pool hard-code | Yes, inherited retail layout |
| Disc | entry 4 has 185 bytes of sector padding, but entries can move to the archive tail (as Title/Options did) | No |
| Loader | 50 sectors per top-level entry (stack-staged); Game Flow uses 31 | CE-chosen (frame 0x19068), raisable |
| RAM | match RAM is fully allocated by retail's layout; the only never-written block is 30,144 bytes of high RAM | Yes |

## 5. Options compared (Phase 4)

| Option | Capacity | Verdict |
| --- | --- | --- |
| A. Grow the Game Flow image into the arena (move g_SceneParam304 up) | 0 for all stages (Tsutomu's arena already ends at 0x800DDF88) | Rejected by measurement |
| A2. Shift the arena and P1/P2 windows up together, taking room from a character window's slack | measured below 1 KB: P1 window slack 912 bytes with Heat, P2 window slack 0 for every pair tested (section 8) | Rejected by measurement |
| **B. Carry code in the grown Game Flow overlay and copy it to the never-written high-RAM block** | **24 KB in the PoC (0x801F8000..0x801FE000); up to ~28 KB with less margin** | **Proven at runtime; needs a build gate** |
| C. A separate archive entry loaded at match setup (like Select Extension, entry 40) | same RAM as B | Adds a CD read before every scene load; B needs none |
| D. More space rounds (rebuild natives, compiler switches) | hundreds of bytes per round; little left (SPACE.md) | Diminishing returns |

## 6. Proof of concept (Phases 5 and 6)

`poc/make_poc.py` works at binary level on image n's files: no Studio, no pipeline change, original image untouched.
Output: `BAG2_build/tests/code-space-poc` (disc sha256 `ec6ab500…`, `POC.json`).

- **Game Flow entry 4:** grows from 63,303 to 89,484 bytes (44 sectors, under 50), moved to the archive tail. Header
  body 0x15D80, BSS 0x1270C9, so the zeroed extent still ends at 0x801CC509.
- **Body layout:** the original body is unchanged; zeros cover the globals (as before); then a 0x6C-byte stub at
  0x8009F3C0, then the 24 KB image at 0x8009F440.
- **Two call sites changed in Game Flow:**
  - 0x80092C7C (CE_SongTitle_Load → Match_LoadSharedArchive) now calls the stub. The stub copies the image to
    0x801F8000, zeroes the carried copy, rewrites this call to the image's wrapper, flushes the caches and continues.
    Every install reloads the body, so the call site resets with it.
  - 0x8009AEC0 (Match_Frame → Exe_FrameUpdateA, every frame) calls a counter hook in high RAM, which then
    tail-calls the original.

Runtime, private DuckStation (PID 41288, MCP 2460), cold boots, controller input only (`poc/poc_check.py`; results in
`poc/run_*/check.json` with screenshots):

| Scenario | Stub ran / call site rewritten | Hook ran every frame | 24 KB image intact |
| --- | --- | --- | --- |
| VS stage 0, 50 s, pause, RETRY, 35 s | yes | yes (counter 1,978 → 7,565; holds while paused) | yes, all 6 checks |
| QUIT to title, then a second VS (re-install) | yes, again | yes (restarted at 1,980) | yes |
| VS stage 23, Hiro vs Hiro second costume (largest model) | yes | yes (4,227 at 50 s) | yes |
| Attract demo (exe setup path, state 11) | yes | yes (1,491 at 20 s) | yes |
| 1P game, first match (state 15) | yes | yes (2,069 at 20 s) | yes |
| Practice (state 23) | yes | yes (4,561 at 50 s) | yes |

The first per-frame hook had a load-delay-slot bug (`addiu` straight after `lw`), found by single-stepping and
fixed. Before the fix the hook ran but stored a stale value.

| Metric | Original | Experimental |
| --- | --- | --- |
| Executable allocation for new Game Flow code | 58,924 (pool) | 58,924 + 24,576 (high RAM) |
| Used | 58,836 | 58,836 + PoC test code |
| Remaining | 88 | 88 + about 24,500 |
| Runtime overlap | n/a | none measured: image byte-identical in every check above |
| Game Flow entry | 63,303 bytes, 31 sectors | 89,484 bytes, 44 sectors |
| Build | pipeline | binary-level generator only (not the pipeline) |
| Emulator stability | n/a | all scenarios above; nothing beyond them tested |

## 7. Remaining constraints and open items

1. **The invariant behind B.** 0x801F7A40..0x801FF000 is free only because:
   - nothing draws a model whose lit-colour index runs past today's maximum (1,778, Hiro costume 2), and
   - no BPE texture record decompressed at load time is larger than today's.

   The measured top of the draw work area, 0x801F7A3F, is 1,472 bytes below the PoC's 0x801F8000. A production
   version should start at 0x801FA000 (16 KB, 0x801FA000..0x801FE000; about 9.7 KB margin below, 4 KB above for the
   stack). It also needs a build gate: the largest lit index of every match-time model (`tools/lit_max.py`) and the
   largest flagged TIM record must stay under a declared limit, checked like `check_port_compatibility.py`. A new
   port with a much bigger model would otherwise overwrite code.
2. **Not tested:** the 1P campaign beyond the first match (Fever, continue, memory-card saves, the ending hand-off),
   the CLASSIC rules, every character, and real hardware. The stack measurement covers 0x801FF000 downward only.
3. **Pipeline integration (Phase 7) is not done.** It needs:
   - a `tools/game_flow_extension.py` generator (pattern: `tools/build_options_menus.py`) that grows entry 4 and
     keeps the BSS end,
   - a `Game Flow Extension` Studio component (`overlay_region` of entry 4, base 0x801FA000) and `mapped_size` on
     Game Flow, so that relayout relinks extension code like any module,
   - a second slot class in `timing_display.py` (link address in high RAM, bytes stored in the carry),
   - the copy as a few lines of pool C (a flag in pool data resets with each install) instead of the
     self-rewriting stub.

   Creating the Studio component changes the shared Studio project, so it is left for an explicit go-ahead.
4. **Option A2 was measured and rejected** (section 8).
5. **Found in passing, not investigated:**
   - VS stages 21 and 23 showed a black screen 20-25 s in with Heat vs Kitty-N on unmodified image n (stage 23 drew
     normally with Hiro vs Hiro).
   - Hamm's stage overlay (end 0x801EC09C) overlaps the bottom of the draw work area (from about 0x801EA290). If its
     tail is read after the first frame, seam vertices would overwrite it.

## 8. Option A2 measured (2026-11-23, follow-up)

Idea: grow the Game Flow image by N, move the stage arena, the shared-archive record and the P1 base up by N, and
take N from a character window's slack. Moving the P2 base as well would also shrink the window constant 0x7729C at
exe 8003265C. Data: `a2_windows.json`; tool: `tools/win_probe.py`.

Method: at the P1 package read (exe 800342B0, inside Scene_LoadStep) the stage is installed and its staged copy at
0x800DDF98 is dead. A canary goes into 0x800DDF98 up to the P2 top block (`*0x8008A2F8`, already placed by then).
RAM is read 8 and 20 s into the match (stage 0).

| Pair (P1 vs P2) | P1 window end used | P1 slack | P2 end used | P2 top block | P2 slack |
| --- | --- | --- | --- | --- | --- |
| Heat vs Kitty-N | 80154EA4 | 912 | 801B6A40 | 801B6A40 (88,720 B) | 0 |
| Heat vs Heat | 80154EA4 | 912 | 801B5BC0 | 801B5BC0 (92,432 B) | 0 |
| Hiro vs Hiro | 8014B1DC | 41,048 | 801B5CE0 | 801B5CE0 (92,144 B) | 0 |
| Sushi-Boy vs Sushi-Boy (largest package, 358,316 B) | 8014CE5C | 33,752 | 801B71F0 | 801B71F8 (86,744 B) | 8 |

- **P1.** Footprint does not follow package size. Heat, whose package is smaller than Sushi-Boy's, fills the P1
  window to 912 bytes from its end, so moving the P1 base can buy at most 912 bytes.
- **P2.** Written to the byte before its top block in every pair. A write watchpoint on that word stops in exe
  0x800202BC (caller 0x80020244), which prebuilds the second dancer's sprite packets (SetPolyFT4/SetSprt-style
  helpers 0x8004AE0C/0x8004AE2C) right up to the top block. A canary map of Sushi-Boy's P2 window shows no gap in the
  middle either (largest untouched piece 388 bytes).
- **Staging is not the limit.** The largest stage entry is 517,844 bytes (Pander's three); staged at 0x800DDF98 it
  ends at 0x8015C4EC, more than 360 KB below any P2 top block measured.

So A2 frees under 1 KB. The retail windows are sized to their worst occupant (Heat in P1, the packet prebuild in
P2), just as the arena is (Tsutomu's stage). Option B, the high-RAM region, remains the only measured source of
several KB.

Side note, not investigated: Heat in P1 comes within 912 bytes of the P2 base. A port or costume whose P1 footprint
is larger would overwrite the start of the P2 window, and no check exists. Worth a gate like the lit-index one.
## 9. Experimental integration and stress tests (2026-11-23, second request)

Developer guide: `GFX_EXTENSION.md` (boundaries, margins, process, rules). Code: `tools/game_flow_extension.py`,
`decomp/game_flow/extension/` (gfx_layout.h, gfx_pool.c, gfx_ext.c; all NEW CE). Pipeline hooks: `tools/build.py`
(+9 lines), `tools/ce_build.py` (+12: `--gf-extension`, receipt, publication refused),
`tools/check_port_compatibility.py` (+4: replay). Nothing in Studio, the canonical branch or the combat branch changed.

### Existing path preserved
`ce_build.py build --experiment community --out BAG2_build/tests/default-check` (no flag) on this branch is
byte-identical to the combat branch's image n in every file (both executables, both BUST2.BIN, disc sha256
`1CAF3021...`). Without the flag no extension code runs.

### What the experimental build does and proves (build gfx-c, disc sha256 `2CF6DF8A...`, identical to gfx-b)
| Check | Result |
| --- | --- |
| Default pool compile reproduces the Studio receipt | yes (58,836 / 58,924) |
| Pool variant: every other symbol at its old address; only allowed words change | 8 words: 2 stock veneers and 2 meter calls to entry stubs, the Hud_ResetMatchState veneer to the loader, 3 Exe_FrameUpdateA calls to the diagnostics wrapper |
| Pool space freed (meter_hud.c moved out, loader 336 bytes) | 5,880 bytes of holes |
| Extension | 6,996 of 16,384 bytes at 801FA000 (9,388 free), meter_hud.c + diagnostics |
| References | built against Studio addresses and relinked by tools/relayout.py = the direct final-address link, byte for byte (18 words translated); no moved character table used |
| Instruction cache | loader disassembly: copy, clear, EnterCriticalSection / FlushCache / ExitCriticalSection, flag, then the first jump into the extension; runtime runs below also with DuckStation's I-cache emulation on (`RecompilerICache = true`) |
| Loader / disc | Mode_LoadOverlay frame verified 0x19068; Game Flow entry 31 -> 36 sectors (limit 50); BSS end still 801CC509; the 36-sector entry is appended at the archive tail (its old 31 sectors stay unused until a compaction) |
| Port gate | 945 tests OK, BAG1 checks passed, disc = relink(prelink) + replayed extension |

### Item 4: can the draw buffer grow into the extension?
- **Not with complex scenes.** The part of the draw work area that reaches highest is the lit-colour table. It is
  indexed by a drawn model's normal numbers (fixed per model), not by how much is on screen. Particles, attack
  effects and Fever write packets into the stage arena and ordering tables.
- **Call depth.** It moves the table, but a frame cannot start above the initial stack pointer 801FFFF0. With the
  smallest draw frame (0x15060) the table starts at or below 801F63A0, whatever the depth.
- **Gate.** The build gate uses that absolute bound: 801F63A0 + 4 × the largest index on the disc (2,087) = 801F843C,
  below the guard band 801F9000. A model above 2,840 entries fails the build.
- **What can still break it:** a new routine with a bigger stack frame than 0x15068, or a new draw path that puts the
  table elsewhere. Both are outside the gate. The run-time guard band catches either.

### Items 5-7: run-time matrix (private DuckStation; `tools/gfx_check.py`; data `runs/*/check.json`)
| Run (build) | Mode, rules | Frames checked | Draw high-water | Guard | Stack guard | Code image |
| --- | --- | --- | --- | --- | --- | --- |
| vs0_revised (a) | VS Heat v Kitty-N, Retry, quit, re-install | 5,312 | 801F7A3C | 0 | 0 | identical |
| hiro2_pander_revised (a) | VS, both CPU 80, Hiro costume 2 both sides, Pander's stage, full match | 3,990 | 801F7610 | 0 | 0 | identical |
| comet_tsutomu_robo_classic (a) | VS, both CPU, Comet v Tsutomu (overlay drawers), Robo-Z's stage, CLASSIC, full match | 4,714 | **801F7AA8** | 0 | 0 | identical |
| chichi_capoeira_bio_revised (a) | VS, both CPU, Chichi & Sally v Capoeira, Bi-O's stage | 5,220 | 801F6D8C | 0 | 0 | identical |
| heat_kitty_tsutomu_classic (a) | VS, both CPU, Tsutomu's full-arena stage, CLASSIC | 5,227 | 801F7A3C | 0 | 0 | identical |
| demo (a), ic_demo (b) | attract demo | 1,502 / 1,383 | 801F790C | 0 | 0 | identical |
| ic_practice (b, I-cache on) | Practice | 5,509 | 801F7A18 | 0 | 0 | identical |
| ic_vs0_retry (b, I-cache on) | VS, Retry, quit, re-install | 5,414 | 801F79E0 | 0 | 0 | identical |
| campaign_revised (a) | 1P campaign, P1 CPU 80, several stages to the ending (state 27) | 40,710 | 801F7A84 | 0 | **9,337 frames, lowest 801FEDF0** | identical |
| b_campaign_watch2/3 (b) | 1P campaign, CLASSIC, watched | 4,614 | 801F7A78 | 0 | 0 | identical until the stage 21 crash |

Notes:
- **Practice.** Build a (stock-draw hook) never ran the per-frame check in Practice. Build b moved it to an
  Exe_FrameUpdateA wrapper, which covers every mode.
- **Draw high-water.** The highest seen is 801F7AA8, 5,464 bytes below the guard band.
- **Not covered:** a full CLASSIC campaign; the random campaign route twice ran into the stage 21 crash.

### The one guard event (open)
- **What.** In the first full campaign, while it loaded its Robo-Z Gold stage, something wrote 801FEDF0..801FF000:
  4.4 KB below the match stack pointer, 528 bytes into the 4 KB stack guard, 3,568 bytes above the extension.
- **Effect.** The extension stayed byte-identical; the guard did its job.
- **Not reproduced** in VS (Heat v Robo-Z Gold on stage 11). It looks specific to the 1P path.
- **Ruled out.** Archive_OpenToc (8001F454, 0x1888 frame) runs only at boot.
- **Next step.** The watch tool (`gfx_check.py campaign --watch 801FEDF0`, ignoring the extension's own pattern
  fill) is ready. It needs a campaign that reaches Robo-Z without the stage 21 crash.
- **Until then.** Either keep the 16 KB layout and rely on the guard plus fail-stop, or lower GFX_END to 801FD000
  (12 KB) for an 8 KB stack guard.

### Item 8: the stage 21 / 23 black screens (pre-existing, not the extension)
- **Cause.** Two stage overlays are longer than the stage window allows. Entry 49 (69,348 bytes, ends 801EC09C)
  and entry 210 (61,764 bytes, ends 801EA2FC) reach into the per-frame draw frame (bottom ~801EA290). The draw
  overwrites their tails.
- **Stage 21:** reserved-instruction exception at 801EBD58; the disc's code there was replaced by draw data, and
  755 words of the overlay body differ.
- **Stage 23:** instruction bus error at 009D6830 after a corrupted pointer.
- **Why it depends on the pair.** Heat v Kitty-N draws with a deeper stack than Hiro v Hiro, so stage 23 worked
  with Hiro.
- **Also seen** in 1P campaigns (random route) on the extension build: same exception, same overlay.
- **Reporting.** The extension gates report every stage overlay ending past 801EA000; entry 241 (retail, ends
  801EA098) is inside the margin only.
- **Fix needed** (separate task): shorten entries 49 and 210 (move their tails), and make the port gate check this.

### Remaining risks before any shared-Studio merge
1. The unidentified 1P write into the stack guard (above).
2. **Rules the gate cannot see.** The draw-area bound assumes no new frame larger than 0x15068 and no new draw path.
   The guard band reports breaches, and a code checksum every 64 frames fail-stops on corruption; a
   guard-band hit only warns.
3. **Pre-existing.**
   - Entries 49/210 crash.
   - Heat's P1 window leaves 912 bytes.
   - The stage arena is full on Tsutomu's stage.
   - Nothing in the original game checks any of these.
4. **Coverage gaps.** No real hardware; no full CLASSIC campaign; not every character/costume/stage pair; the
   ending's return path only once.
5. **Diagnostics cost.** About 2,100 word loads per frame (guard band and stack guard, every frame). It could be
   reduced once the layout is trusted.
6. **Studio.** Merging needs a `Game Flow Extension` component (overlay_region of entry 4, base 801FA000) and Game
   Flow's `mapped_size` in the shared Studio project. Not done, as requested.
## 10. The stack-guard write: found (2026-11-23, third request)

- **Reproduced deterministically.** RANDOM SELECT is turned off in RAM only (save byte `8004F687` bit 0x10), so
  rivals come in the retail order and never use stage 21. Each 1P match is then skipped with L2 + Start (completed
  card). A write watch on 801FEDF0, ignoring the extension's own pattern fill, stopped at the same place in two
  runs: the 8th match (Robo-Z Gold on Robo-Z's stage, stage byte 11), during its intro (flow 1/1).
- **The whole of RAM was dumped at the stop and walked frame by frame** from the code in RAM
  (`tools/stack_walk.py`, `runs/c_campaign_skip2/ram_watch_0.bin`):

| Depth | Function | Frame | sp |
| --- | --- | --- | --- |
| 7 | 8001E840 main loop | 0x38 | 801FFFC8 |
| 6 | 800988D4 (pool, 1P match flow) | 0x58 | 801FFF70 |
| 5 | 8009A060 Match_Frame | 0x48 | 801FFF28 |
| 4 | 8002F1EC Exe_FrameUpdateB (calls the stage pre-draw table 80052F44) | 0xA0 | 801FFE88 |
| 3 | 801E6070 Robo-Z stage pre-draw callback | 0x18 | 801FFE70 |
| 2 | 801DB990 | 0x40 | 801FFE30 |
| 1 | **801DE26C, Robo-Z stage overlay (BUST2.BIN entry 241)** | **0xF88** | 801FEEA8 |
| 0 | 801E0C24 (writes `sw v1, 0x10(sp)` -> 801FEDF0) | 0xC8 | 801FEDE0 |

- **The 3,976-byte frame is original game code.** Retail entry 241 has the same `addiu sp, sp, -0xF88` at 801DE26C
  (CE edits other bytes of that function, not the frame). It runs only in the 1P boss intro: VS on that stage, with
  Robo-Z Gold or not, never reached it.
- **So the deepest stack in Game Flow is about 801FEDE0, 3,552 bytes above the extension (801FE000).** Nothing was
  ever written below 801FEDF0 in any run.
- **Changes (build gfx-d):**
  - The stack guard is now 801FE000..801FEC00. A hit there means the stack went deeper than any known path; the
    retail boss intro no longer counts.
  - New build gate: an inventory of every stack frame of 2 KB or more (executable and every unique overlay body).
    Any new or additional one fails the build until its depth and lifetime are measured (`FRAME_BASELINE` in
    `tools/game_flow_extension.py`). This closes the "new big frame" gap from section 9.
  - Today's inventory: exe 0x820 x2, 0x828, 0x830, 0x848, 0x1888 (boot TOC), 0x15058 / 0x15060 x2 / 0x15068 (draw
    and texture frames), 0x19068 (mode loader); overlays 0xF88 (Robo-Z), 0x15058, 0x15068 x10, 0x15070 x2.
- **Campaigns:** two retail-order campaigns on gfx-c played all nine matches (rivals 7/4/1/10/2/0/8, Robo-Z Gold,
  Pander) and left Game Flow (state 32). The extension code stayed byte-identical, the guard band was never hit,
  and the draw high-water was 801F7A70.