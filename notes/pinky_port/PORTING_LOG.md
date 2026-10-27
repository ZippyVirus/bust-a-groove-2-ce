# BAG1 porting log (persistent)

Purpose: stop rediscovering the same problems. Each entry is
**Symptom -> Root cause -> Solution -> Prevention**. "Confirmed history" entries are
recorded in the cited project notes; "Potential risk" entries were found by
analysis and have not been observed in a running game. Pinky-specific findings
are dated. Shared rules belong in docs/PORTING_BAG1.md as well.

## Confirmed history (Frida 2026-10-16..20, Hamm 2026-10-22..26)

| # | Symptom | Root cause | Solution | Prevention | Source |
|---|---|---|---|---|---|
| 1 | Game crash at a leading score of 15000 (Hamm, beat 152) | Hype-2 routines reached only through a stack-built `jalr` table were not relocated; kept BAG1 frame-step/stage pointers | Relocate with those targets as entries (`stage_hype_reloc_fix.py`) | Give every indirect-jump target to the relocation; assert full code coverage | notes/HAMM_PORT.md |
| 2 | Burger Dog's animation spun whole background objects | BAG1 stage+0x10 (per-node matrices) mapped to BAG2 +0x28 instead of +0x24 | Hamm Stage 801E21EC loads +0x24 | Check each struct offset against a native BAG2 stage doing the same thing | docs/PORTING_BAG1.md s6 |
| 3 | Both players' HUD labels broken | Hook helper clobbered caller-live `t1` | Helper touches only v0/v1 | Never clobber caller temporaries in hooks | notes/FRIDA_PORT_RESEARCH.md |
| 4 | Hype effects wrong / never triggered | BAG1 load-delay bug in generated MIPS; thresholds in BAG1 score units | Fix delay slots; thresholds /3 | Scan generated code for lw->use hazards | memory bag1-frida-port |
| 5 | Human Hamm made CPU Frida load costume 5 | CPU-Frida mirror helper tested costume >= 2 | Exact costume ranges | Test exact ranges for every resident check | docs/PORTING_BAG1.md s1 |
| 6 | Stage 14 fought Chichi & Sally | Debug Stage Select route value missing | Route 20 in select_flow.c | Register the route value in all remap helpers | notes/HAMM_PORT.md |
| 7 | Ending hung at load | Ending tables `[costume][id]` have 2 costume rows; reading past them | Clamp costume; credits-only ending | Audit every costume-indexed table | docs/PORTING_BAG1.md s1 |
| 8 | Result screen waited 16 s | BAG1's 240-frame path placed in native result slots 24..26 | Native 60-frame result paths at 22..27 | Keep the two camera ABIs separate (`ported_camera_paths`) | docs/PORTING_BAG1.md s6 |
| 9 | Result entry froze at song end (Hamm JP) | XA duration entry shorter than the chart's last beat | `ceil(sectors/18.75)` | Assert cutoff*60 > first beat + chart frames | docs/PORTING_BAG1.md s5 |
| 10 | Long corrupt streaks on the 1P route map | Map table relocated as icon-only copy; connector records read code | Use the full 19-record native table | Never copy a partial ABI table | docs/PORTING_BAG1.md s7 |
| 11 | Vertically stretched map icons | Second independent pointer (80034868/6C) left at old copy | Both pointer pairs as guarded edits | Search for every pointer to a moved table | docs/PORTING_BAG1.md s7 |
| 12 | Hamm drifted across the stage | Second native anchor path (distance clamp 8002A858) not guarded | Shared movement policy for both paths | Sample anchors on both sides in tests | docs/PORTING_BAG1.md s4 |
| 13 | BAG2 announcer shadowed by a BAG1 one | Hamm's bank 0 was an announcer, loader treats bank 0 as effects | `stage_sound_bank` selects by id | Build stage SEDT with the shared helper | docs/PORTING_BAG1.md s6 |
| 14 | Thin recovery pose removed by mistake | BAG1 constant read in the wrong branch (0x18 depth) | Proportional 24/128 | Read BAG1 values in their actual runtime branch | memory hamm-port-fixes |
| 15 | Build fails "Cannot open output image" | DuckStation had the candidate mounted | Shut down emulation first | Check before mkpsxiso | memory hamm-port-fixes |
| 16 | Relink: wrong stage / missing dancers | References missed by the BSS relink (hooks reading caller temps, switch tables, shared lui) | Fix at source, LINKED_GLOBALS | Verify with relayout_diff | memory global-data-relink |
| 17 | Inputs dropped right after boot / select load | Title/select ignore pad input for a while | Re-read cursor, press 8-10 frames | Verify cursor via RAM/screenshot | memory hamm-port-fixes |

## Pinky (2026-10-27)

| # | Finding | Status | Action |
|---|---|---|---|
| P1 | The project function map pairs BAG1 8004FBAC with BAG2 8004E360 (fuzzy 0.80); the byte-identical twin is 8004AF0C | Confirmed (bytes) | `pinky_stage.CALLS`; prefer a byte search over fuzzy matches |
| P2 | BAG1 8004C11C (unmatched in the map) = BAG2 80046C8C apart from its table address; BAG2 has the identical 16 KB rcossin table at 80059820 | Confirmed (bytes) | Call BAG2's routine; no 16 KB private copy needed |
| P3 | Her stage writes the dancers' colour matrix (BAG1 char+0x4420) and node fields (mesh +0xDC, type +0xF0) that Frida/Hamm stages never touched | Confirmed (code); BAG2 offsets Likely/Confirmed | 28 asserted field rewrites in `pinky_stage.FIELDS` |
| P4 | A lui/ori multiplier (80010003) looks like an address pair to the relocation | Confirmed | Explicit `NOT_ADDRESSES` list instead of silently skipping |
| P5 | Her chart has 10 sections (30 B) and does not fit Hamm's 28-byte chart slot | Confirmed | Chart moved to BASE+0x40 |
| P6 | Frida's sound ids 0x1Cxx also occur in two native banks | Potential risk | Use an unused range (0x23xx) for Pinky; test Frida vs that character later |
| P7 | Isolated worktree sessions cannot edit the main checkout (hook) | Confirmed | Port tools on the branch, `pinky_env.py` points at main's data; outputs stay in the worktree |
| P8 | Git Bash converts `/1/0` arguments to Windows paths | Confirmed | `MSYS_NO_PATHCONV=1` for bag2gltf entry paths |
